#include "cam_app.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "cockpit.h"
#include "em.h"
#include "em_door.h"
#include "filter01.h"
#include "filter0a.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "libc.h"
#include "math.h"
#include "mes.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

enum {
    ID_SCOPE = 0x25,
    ID_BINOCULAR = 0x24,
    ID_BATTERY = 0x35
};

u8 focus_start_time = 30;
u8 focus_start_alpha = 0xFF;
f32 focus_time = 5.0f;
u8 focus_alpha = 220;
f32 attach_side_rate = 0.9f;
int focus_by_mask = 0;         /* the picture gets darker, or else blurred */
f32 focus_blur = 7.0f;

f32 scope_hold = 0.0f;         /* how long the direction is held already */
f32 scope_fovy = 9.0f;
f32 scope_fovy_near = 3.0f;
f32 scope_turn_x = PI / 50.0f;
f32 scope_turn_y = PI / 50.0f;

f32 shake_speed = PI / 50.0f;
f32 shake_power = 0.0005f;
f32 shake_now = 0.0f;
u8 shake_cnt = 0;
int shake_always = 0;
f32 shake_speed_x;
f32 shake_speed_y;
f32 shake_ang_x;
f32 shake_ang_y;
f32 shake_next;

/* The scope of the one rifle sways a little */
f32 sway_x_from = -90.0f;
f32 sway_x_to = 180.0f;
f32 sway_x_rate = 0.08f;
int sway_x_time = 45;
f32 sway_y_from = 90.0f;
f32 sway_y_to = -90.0f;
f32 sway_y_rate = 0.05f;
int sway_y_time = 60;
int scope_font_w = 18;
int scope_font_h = 18;
int scope_space_x = 0;
int scope_space_y = 0;

f32 binocular_hold = 0.0f;
f32 binocular_fovy = 3.0f;
f32 binocular_turn_x = PI / 50.0f;
f32 binocular_turn_y = PI / 50.0f;
f32 gauge_rate = 0.5f;
f32 gauge_move = 0.5f;
f32 gauge_size = 1.0f;

CAMERA_POINT push_point = { { 0.0f, 2000.0f, -2000.0f }, { 0.0f, 1250.0f, -300.0f }, 0.0f, 45.0f };
int push_hit_check = 1;
CAMERA_POINT battery_point[] = {
    { { 0.0f, 600.0f, -1020.0f }, { 0.0f, 0.0f, 10000.0f }, 0.0f, 40.0f },
    { { 0.0f, 600.0f, -1020.0f }, { 0.0f, 0.0f, 10000.0f }, 0.0f, 40.0f }
};

static inline void getAxis(Vec& v, Mtx m, int no)
{
    v.x = m[no][0];
    v.y = m[no][1];
    v.z = m[no][2];
}

static inline void clearVec(Vec& v)
{
    v.x = v.y = v.z = 0.0f;
}

CameraAttachedToMotion::CameraAttachedToMotion(cModel* m)
{
    model = m;
}

CameraAttachedToMotion::~CameraAttachedToMotion()
{
    memset(this, 9, sizeof(CamCtrl.work));
}

void CameraAttachedToMotion::move()
{
    ATTACH_CAMERA* cam = model->motion.attach_camera;

    if (cam) {
        if (cam->track[0] != 0xFF) {
            pos = cam->value[0];
            PSMTXMultVec(*cam->base, &pos, &pos);
        }
        if (cam->track[1] != 0xFF) {
            target = cam->value[1];
            PSMTXMultVec(*cam->base, &target, &target);
        }
        if (cam->track[2] != 0xFF) {
            roll = cam->value[2].y;
        }
        if (cam->track[3] != 0xFF) {
            fovy = cam->value[3].y * 180.0f / PI;
        }
        if (!(model->motion.flag & 0x200)) {
            Vec from;
            Vec hit;
            Vec normal;
            Vec p0;
            Vec p1;
            Vec d;
            Mtx inv;

            PSMTXInverse(model->mat, inv);
            PSMTXMultVec(inv, &pos, &p0);
            PSMTXMultVec(inv, &target, &p1);
            if (p1.z > 0.0f && p0.z < 0.0f) {
                PSVECSubtract(&p1, &p0, &d);
                PSVECScale(&d, &d, -p0.z / d.z);
                PSVECAdd(&p0, &d, &from);
                if (ABSF(from.x) > 400.0f) {
                    if (from.x > 0.0f) {
                        from.x = attach_side_rate * 400.0f;
                    } else {
                        from.x = -(attach_side_rate * 400.0f);
                    }
                }
                PSMTXMultVec(model->mat, &from, &from);
            } else {
                from = target;
            }
            if (cameraHitCheck(&hit, &normal, from, pos)) {
                pos = hit;
            }
        }
        CameraSetOrientationRoll(this);
    }
}

void FocusAnimation::init(int mask)
{
    filter0a_mask_alpha = focus_alpha;
    if (mask < 0) {
        use_filter0a = 0;
        filter0a_mask_flag = 0;
    } else {
        use_filter0a = 1;
        filter0a_mask_flag = 1;
        filter0a_mask_id = mask;
    }
    state = 1;
    time = focus_start_time;
    alpha = focus_start_alpha;
    cnt = time;
}

void FocusAnimation::move(u32 zoom)
{
    if (zoom) {
        time = focus_time;
        alpha = focus_alpha;
    }
    switch (state) {
    case 0:
        if (zoom == 1) {
            cnt++;
            if (cnt >= (int)time) {
                state = 1;
            }
        } else {
            cnt = 0;
        }
        break;
    case 1:
        if (zoom == 0) {
            cnt--;
            if (cnt < 0) {
                state = 0;
                time = focus_time;
                alpha = focus_alpha;
            }
        } else {
            cnt = time;
        }
        break;
    }
    if (focus_by_mask) {
        int n = cnt > time ? (int)time : cnt;

        filter0a_mask_alpha = alpha * n / time;
    } else {
        int n = cnt > time ? (int)time : cnt;
        f32 level = focus_blur * n;

        level /= time;
        Filter01SetParam(1, level, 100, 1);
        filter0a_mask_alpha = 0;
    }
}

void FocusAnimation::quit()
{
    use_filter0a = 0;
    filter0a_mask_flag = 0;
    filter0a_mask_id = 0;
}

void FocusAnimation::clear()
{
    state = 0;
    cnt = 0;
    time = focus_time;
    alpha = focus_alpha;
}

CameraScope::CameraScope(tagVec* p, tagVec* t)
{
    Mtx inv;

    PSMTXInverse(pPL->mat, inv);
    if (p && t) {
        eye = *p;
        PSVECSubtract(t, p, &dir);
    } else {
        cParts* hand[2];

        hand[0] = pPL->getPartsPtr(0x20);
        hand[1] = pPL->getPartsPtr(0x21);
        PSVECAdd(&hand[0]->world, &hand[1]->world, &eye);
        PSVECScale(&eye, &eye, 0.5f);
        getAxis(dir, pPL->mat, 2);
    }
    PSMTXMultVec(inv, &eye, &eye);
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
        clearVec(dir);
    } else {
        PSVECNormalize(&dir, &dir);
    }
    PSVECScale(&dir, &dir, 300000.0f);
    PSMTXMultVecSR(inv, &dir, &dir);
    switch (pG->wep_no) {
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_ADA_HK_SNIPER:
        if (pG->wep_type == 0) {
            type = 0;
        } else if (pG->wep_type == 1) {
            type = 1;
        } else if (pG->wep_type == 2) {
            type = 2;
        }
        break;
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_HUNK_MACHINEGUN:
        type = 0;
        break;
    }
    roll = 0.0f;
    fovy = 45.0f;
    zoom = 0.0f;
    ang.x = 0.0f;
    ang_min = -70.0f * PI / 180.0f;
    ang_max = 70.0f * PI / 180.0f;
    shake.x = 0.0f;
    shake.y = 0.0f;
    shake.z = 0;
    id.init(&type);
    focus.init(0x9A);
}

CameraScope::~CameraScope()
{
    id.quit(NULL);
    focus.quit();
    memset(this, 9, sizeof(CamCtrl.work));
}

void CameraScope::setParam(float a, float b)
{
    zoom = a;
    ang.x = b;
    focus.clear();
}

void CameraScope::getParam(float& a, float& b)
{
    a = zoom;
    b = ang.x;
}

void CameraScope::move()
{
    f32 old_zoom = zoom;

    fovy = 45.0f;
    if (Key.on & 0x10) {
        f32 y = Joy[0].substick_y;
        if (y != 0.0f) {
            zoom += y * 0.001f;
        }
    }
    zoom = zoom < 0.0f ? 0.0f : (zoom > 1.0f ? 1.0f : zoom);
    if (zoom != 0.0f) {
        f32 zoom_fovy = scope_fovy;

        switch (type) {
        case 0:
        case 2:
            zoom_fovy = scope_fovy;
            break;
        case 1:
            zoom_fovy = scope_fovy_near;
            break;
        }
        fovy = (zoom_fovy - fovy) * zoom + fovy;
    }
    f32 speed = zoom * -0.9f + 1.0f;
    if (Joy[0].stick_x || Joy[0].on & 3 || Joy[0].stick_y || Joy[0].on & 0xC) {
        if (scope_hold < 7.0f) {
            scope_hold += 1.0f;
        }
    } else {
        scope_hold = 0.0f;
    }
    if (Key.on & 0x10 && (Joy[0].stick_x || Joy[0].on & 3)) {
        f32 rot = speed * Joy[0].stick_x * -0.05f * RAD(1.0f);

        if (Joy[0].on & 1) {
            rot += speed * scope_turn_x * scope_hold / 7.0f;
        }
        if (Joy[0].on & 2) {
            rot -= speed * scope_turn_x * scope_hold / 7.0f;
        }
        pPL->ang.y += rot;
    }
    if (Key.on & 0x10 && (Joy[0].stick_y || Joy[0].on & 0xC)) {
        f32 rot = speed * Joy[0].stick_y * -0.05f * RAD(1.0f);

        if (Joy[0].on & 8) {
            rot -= speed * scope_turn_y * scope_hold / 7.0f;
        }
        if (Joy[0].on & 4) {
            rot += speed * scope_turn_y * scope_hold / 7.0f;
        }
        if (pSys->option_flag & 0x80000000) {
            rot = -rot;
        }
        if (rot + ang.x < ang_min) {
            rot = ang_min - ang.x;
        } else if (rot + ang.x > ang_max) {
            rot = ang_max - ang.x;
        }
        ang.x += rot;
    }
    u8 cnt = shake_cnt--;
    if (cnt == 0) {
        shake_speed_x = shake_speed * (fRand1_1() * 0.5f + 1.0f);
        shake_speed_y = shake_speed * (fRand1_1() * 0.5f + 1.0f);
        shake_next = fRand0_1() * shake_power;
        shake_cnt = 150;
    }
    shake_now = shake_now * 0.95f + shake_next * 0.05f;
    shake.x = COSF(shake_ang_x) * shake_now;
    shake.y = COSF(shake_ang_y) * (shake_power - shake_now);
    shake_ang_x = LIMIT_ANGLE(shake_ang_x + shake_speed_x);
    shake_ang_y = LIMIT_ANGLE(shake_ang_y + shake_speed_y);

    Mtx m;
    Vec v;
    Vec look;
    Vec rot;
    if (shake_always != 1 || *(u16*)&Joy[0] != 0) {
        PSVECAdd(&ang, &shake, &ang);
        rot = ang;
    }
    PSMTXRotRad(m, 'x', rot.x);
    PSMTXMultVecSR(m, &dir, &v);
    PSMTXRotRad(m, 'y', rot.y);
    PSMTXMultVecSR(m, &v, &v);
    PSVECAdd(&eye, &v, &look);
    pPL->cCoord::matUpdate();
    PSMTXMultVec(pPL->mat, &eye, &pos);
    PSMTXMultVec(pPL->mat, &look, &target);
    CameraSetOrientationZeroRoll(this);
    id.move(&zoom);
    if (old_zoom != zoom) {
        focus.move(1);
    } else {
        focus.move(0);
    }
}

void IdScope::init(void* p)
{
    s8 type = *(s8*)p;

    IdTexDataLoad(DataAdr(pG->wep_data, 4), (TEX_OWNER)11);
    switch (type) {
    case 0:
        IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->wep_data, 5), 0xFF, (ID_CLASS)ID_SCOPE, 13, 6, 0);
        break;
    case 1:
        IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->wep_data, 6), 0xFF, (ID_CLASS)ID_SCOPE, 13, 6, 0);
        break;
    case 2:
        IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->wep_data, 7), 0xFF, (ID_CLASS)ID_SCOPE, 13, 6, 0);
        break;
    }
    on = 1;
    setLanguageAnm(IdSys.unitPtr(4, (ID_CLASS)ID_SCOPE));
}

void IdScope::move(void* p)
{
    f32* rate = (f32*)p;

    if (pG->wep_no == WEP_MINE) {
        f32 s = SINF((f32)(pG->frame_cnt[0] % sway_x_time) * PI_X_2 / (f32)sway_x_time) * sway_x_rate;
        f32 x = s + *rate;
        f32 c = COSF((f32)(pG->frame_cnt[0] % sway_y_time) * PI_X_2 / (f32)sway_y_time) * sway_y_rate;
        f32 y = c + *rate;
        ID_UNIT* unit0 = IdSys.unitPtr(1, (ID_CLASS)ID_SCOPE);
        ID_UNIT* unit1 = IdSys.unitPtr(2, (ID_CLASS)ID_SCOPE);

        unit0->ang_time = NULL;
        unit1->ang_time = NULL;
        unit0->ang.x = unit0->ang.y = 0.0f;
        unit0->ang.z = sway_x_from + (sway_x_to - sway_x_from) * x;
        unit1->ang.x = unit1->ang.y = 0.0f;
        unit1->ang.z = sway_y_from + (sway_y_to - sway_y_from) * y;
    }
    if (on) {
        cMes.setFontSize(2, scope_font_w, scope_font_h);
        cMes.setCharSpace(2, scope_space_x);
        cMes.setLineSpace(2, scope_space_y);
        ID_UNIT* unit = IdSys.unitPtr(0xFE, (ID_CLASS)ID_SCOPE);
        s16 x = unit->pos.x;
        s16 y = unit->pos.y;
        x = (x + 320.0f) * 0.8f;
        y = (240.0f - y) * 0.8f;
        y -= cMes.getMes(2)->getHeight() / 2;
        cMes.MesSet(0xAB, x, y, 0x200A1, 2, 0, 4);
    }
}

void IdScope::save(void*)
{
    zoom = IdSys.unitPtr(0, (ID_CLASS)ID_SCOPE)->path_frame;
    number = IdSys.unitPtr(0x10, (ID_CLASS)ID_SCOPE)->scale_frame;
}

void IdScope::load(void*)
{
    IdSys.unitPtr(0, (ID_CLASS)ID_SCOPE)->path_frame = zoom;
    IdSys.unitPtr(0x10, (ID_CLASS)ID_SCOPE)->scale_frame = number;
    IdSys.unitPtr(0x11, (ID_CLASS)ID_SCOPE)->scale_frame = number;
    IdSys.unitPtr(0x12, (ID_CLASS)ID_SCOPE)->scale_frame = number;
    IdSys.unitPtr(0x13, (ID_CLASS)ID_SCOPE)->scale_frame = number;
}

void IdScope::quit(void*)
{
    IdTexRelease((TEX_OWNER)11);
    IdSys.kill(0xFF, (ID_CLASS)ID_SCOPE);
    cMes.Delete(2);
}

CameraBinocular::CameraBinocular(tagVec* p, tagVec* t, u32 tex, u32 file)
{
    tex_adr = tex;
    id_adr = file;
    if (p && t) {
        by_player = 0;
        pos = *p;
        target = *t;
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
    } else {
        cParts* hand[2];
        Vec center;
        Vec dir;

        by_player = 1;
        hand[0] = pPL->getPartsPtr(0x20);
        hand[1] = pPL->getPartsPtr(0x21);
        PSVECAdd(&hand[0]->world, &hand[1]->world, &center);
        PSVECScale(&center, &center, 0.5f);
        getAxis(dir, pPL->mat, 2);
        pos = center;
        PSVECAdd(&center, &dir, &target);
        getAxis(up, pPL->mat, 1);
        up.y = -up.y;
    }
    fovy = 45.0f;
    CameraSetOrientationUp(this);
    if (by_player) {
        Mtx inv;

        PSMTXInverse(pPL->mat, inv);
        PSMTXMultVec(inv, &pos, &eye);
        PSMTXMultVec(inv, &target, &look);
        PSMTXMultVecSR(inv, &up, &eye_up);
    }
    zoom = 0.0f;
    ang_x = 0.0f;
    ang_y = 0.0f;
    min_x = -PI / 3.0f;
    max_x = PI / 3.0f;
    min_y = -PI / 3.0f;
    max_y = PI / 3.0f;
    id.init(this, tex_adr, id_adr);
    focus.init(-1);
    IDSystem::m_wrap_mode = 1;
}

CameraBinocular::~CameraBinocular()
{
    id.quit(this);
    focus.quit();
    IDSystem::m_wrap_mode = 0;
    memset(this, 9, sizeof(CamCtrl.work));
}

void CameraBinocular::setRange(float a, float b, float c, float d)
{
    min_x = a;
    min_y = c;
    max_x = b;
    max_y = d;
}

void CameraBinocular::move()
{
    f32 old_zoom = zoom;

    if (by_player) {
        pos = eye;
        target = look;
        up = eye_up;
        CameraSetOrientationUp(this);
    }
    fovy = 45.0f;
    f32 y = Joy[0].substick_y;
    if (y != 0.0f) {
        zoom = y * 0.001f + zoom;
    }
    zoom = zoom < 0.0f ? 0.0f : (zoom > 1.0f ? 1.0f : zoom);
    if (zoom != 0.0f) {
        fovy = (binocular_fovy - fovy) * zoom + fovy;
    }
    f32 speed = zoom * -0.9f + 1.0f;
    if (Joy[0].stick_x || Joy[0].on & 3 || Joy[0].stick_y || Joy[0].on & 0xC) {
        if (binocular_hold < 7.0f) {
            binocular_hold += 1.0f;
        }
    } else {
        binocular_hold = 0.0f;
    }
    if (Joy[0].stick_x || Joy[0].on & 3) {
        Vec axis = { 0.0f, 1.0f, 0.0f };
        f32 rot = speed * Joy[0].stick_x * -0.05f * RAD(1.0f);

        if (Joy[0].on & 1) {
            rot += speed * binocular_turn_x * binocular_hold / 7.0f;
        }
        if (Joy[0].on & 2) {
            rot -= speed * binocular_turn_x * binocular_hold / 7.0f;
        }
        if (rot + ang_y < min_y) {
            rot = min_y - ang_y;
        } else if (rot + ang_y > max_y) {
            rot = max_y - ang_y;
        }
        CameraRotAxisPosRad(this, &axis, &pos, rot);
        ang_y += rot;
    }
    if (Joy[0].stick_y || Joy[0].on & 0xC) {
        f32 rot = speed * Joy[0].stick_y * -0.05f * RAD(1.0f);

        if (Joy[0].on & 8) {
            rot -= speed * binocular_turn_y * binocular_hold / 7.0f;
        }
        if (Joy[0].on & 4) {
            rot += speed * binocular_turn_y * binocular_hold / 7.0f;
        }
        if (pSys->option_flag & 0x80000000) {
            rot = -rot;
        }
        if (rot + ang_x > -1.0f * min_x) {
            rot = -1.0f * min_x - ang_x;
        } else if (rot + ang_x < -1.0f * max_x) {
            rot = -1.0f * max_x - ang_x;
        }
        CameraTargetRot(this, 'x', rot);
        ang_x += rot;
    }
    if (by_player) {
        eye = pos;
        look = target;
        eye_up = up;
        PSMTXMultVec(pPL->mat, &eye, &pos);
        PSMTXMultVec(pPL->mat, &look, &target);
        PSMTXMultVecSR(pPL->mat, &eye_up, &up);
    }
    CameraSetOrientationUp(this);
    id.move(this);
    if (old_zoom != zoom) {
        focus.move(1);
    } else {
        focus.move(0);
    }
}

void IdBinocular::init(void* p, u32 tex, u32 file)
{
    IdSys.kill(0xFF, (ID_CLASS)0x21);
    IdSys.kill(0xFF, (ID_CLASS)0x20);
    IdSys.kill(0xFF, (ID_CLASS)0x23);
    IdSys.kill(0xFF, (ID_CLASS)0x30);
    SPF_ON((STOP_FLAG)0x17);
    IdTexRelease((TEX_OWNER)4);
    IdTexDataLoad(tex, (TEX_OWNER)4);
    IdSys.set((_ID_FILE_HEADER*)file, 0xFF, (ID_CLASS)ID_BINOCULAR, 13, 5, 0);
    compass_left = IdSys.unitPtr(1, (ID_CLASS)ID_BINOCULAR)->pos;
    field_0x30 = IdSys.unitPtr(2, (ID_CLASS)ID_BINOCULAR)->pos;
    compass_right = IdSys.unitPtr(3, (ID_CLASS)ID_BINOCULAR)->pos;
    if (STA_CK(STATUS_FLAG_13)) {
        IdSys.unitPtr(0x30, (ID_CLASS)ID_BINOCULAR)->be_flag &= ~ID_BE_TRANS;
        IdSys.unitPtr(0x1B, (ID_CLASS)ID_BINOCULAR)->be_flag &= ~ID_BE_TRANS;
    }
    if (!STA_CK(STATUS_FLAG_13)) {
        setLanguageAnm(IdSys.unitPtr(0xD, (ID_CLASS)ID_BINOCULAR));
    }
    fovy = ((CameraBinocular*)p)->fovy;
    ID_UNIT* unit = IdSys.unitPtr(0x35, (ID_CLASS)ID_BINOCULAR);
    gauge_pos = unit->pos;
    gauge_height = unit->height;
    gauge_width = unit->width;
}

/* A letter of the compass that is on the picture now */
#define COMPASS(at, letter)                                                                     \
    {                                                                                           \
        f32 place = at;                                                                         \
        if (left <= place && place <= right) {                                                  \
            unit = IdSys.unitPtr(num + 1, (ID_CLASS)ID_BINOCULAR);                              \
            unit->be_flag |= ID_BE_TRANS;                                                       \
            unit->anm_flag |= 2;                                                              \
            unit->ptn_no = letter;                                                          \
            unit->pos.x = (place - left) * (compass_right.x - compass_left.x) + compass_left.x; \
            num++;                                                                              \
        }                                                                                       \
    }

static inline u32 fadeColor(u32 color, f32 rate)
{
    u8 a = (color >> 24) * rate;
    u8 b = ((color >> 16) & 0xFF) * rate;
    u8 g = ((color >> 8) & 0xFF) * rate;
    u8 r = (color & 0xFF) * rate;

    color = a << 24 | b << 16 | g << 8 | r;
    return color;
}

void IdBinocular::move(void* p)
{
    CameraBinocular* cam = (CameraBinocular*)p;
    ID_UNIT* unit;
    Vec dir;
    int i;

    getAxis(dir, cam->mtx, 2);
    f32 ang = (PI * 1.5f - Vu0Atan2f(-dir.x, -dir.z)) / PI;
    unit = IdSys.unitPtr(0, (ID_CLASS)ID_BINOCULAR);
    unit->u0 = ang;
    unit->u1 = ang + 1.0f;
    f32 left = ang - 0.5f;
    f32 right = ang + 0.5f;
    int num = 0;
    COMPASS(0.0f, 3);
    COMPASS(0.5f, 0);
    COMPASS(1.0f, 1);
    COMPASS(1.5f, 2);
    COMPASS(2.0f, 3);
    while (num < 3) {
        num++;
        unit = IdSys.unitPtr(num, (ID_CLASS)ID_BINOCULAR);
        unit->be_flag &= ~ID_BE_TRANS;
    }
    if (!STA_CK(STATUS_FLAG_13)) {
        unit = IdSys.unitPtr(0x36, (ID_CLASS)ID_BINOCULAR);
        s16 x = (unit->pos.x + 320.0f) * 0.8f;
        s16 y = (240.0f - unit->pos.y) * 0.8f;
        cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)1);
        Message* mes = cMes.getMes(1);
        y -= mes->getHeight() / 2;
        cMes.MesSet(1, x, y, 0x200A1, 1, 0, 4);
        f32 rate = IdSys.unitPtr(0x1B, (ID_CLASS)ID_BINOCULAR)->a / 255.0f;
        cMes.mes[1].color = fadeColor(mes->color, rate);
    }
    f32 power[2] = { 1.0f, 16.0f };
    f32 range[2] = { 45.0f, 3.0f };
    int now = (power[1] - power[0]) * (cam->fovy - range[0]) / (range[1] - range[0]) + power[0];
    int n = now * 10;
    u8 digit[4];
    for (i = 0; i < 4; i++) {
        digit[i] = n % 10;
        n /= 10;
    }
    for (i = 0; i < 4; i++) {
        unit = IdSys.unitPtr(i + 0x20, (ID_CLASS)ID_BINOCULAR);
        unit->anm_flag |= 2;
        unit->ptn_no = digit[i];
    }
    gauge_rate = 1.0f - ((f32)now - power[0]) / (power[1] - power[0]);
    unit = IdSys.unitPtr(0x35, (ID_CLASS)ID_BINOCULAR);
    unit->v0 = gauge_rate;
    unit->v1 = 1.0f;
    unit->pos = gauge_pos;
    unit->pos.y -= gauge_height * gauge_rate * gauge_move;
    unit->height = (1.0f - gauge_rate) * gauge_height * gauge_size;
    f32 top = (gauge_height * 0.5f * 0.5f + unit->pos.y) * 2.0f;
    for (i = 0; i < 4; i++) {
        unit = IdSys.unitPtr(i + 5, (ID_CLASS)ID_BINOCULAR);
        if (top < unit->now_pos.y) {
            unit->be_flag &= ~ID_BE_TRANS;
        } else {
            unit->be_flag |= ID_BE_TRANS;
        }
    }
    IdSys.unitPtr(0x1C, (ID_CLASS)ID_BINOCULAR)->be_flag &= ~ID_BE_TRANS;
    IdSys.unitPtr(0x1D, (ID_CLASS)ID_BINOCULAR)->be_flag &= ~ID_BE_TRANS;
    if (cam->fovy > fovy) {
        IdSys.unitPtr(0x1D, (ID_CLASS)ID_BINOCULAR)->be_flag |= ID_BE_TRANS;
    } else if (cam->fovy < fovy) {
        IdSys.unitPtr(0x1C, (ID_CLASS)ID_BINOCULAR)->be_flag |= ID_BE_TRANS;
    }
    fovy = cam->fovy;
}

void IdBinocular::quit(void*)
{
    ID_UNIT* unit = IdSys.unitPtr(0x35, (ID_CLASS)ID_BINOCULAR);

    unit->pos = gauge_pos;
    unit->height = gauge_height;
    unit->width = gauge_width;
    IdSys.kill(0xFF, (ID_CLASS)ID_BINOCULAR);
    SPF_OFF((STOP_FLAG)0x17);
    Cckpt.roomInit();
    if (STA_CK(STATUS_FLAG_13)) {
        Cckpt.lifeMeterDisp(false);
    }
    cMes.DeleteAll();
}

CameraPushObject::CameraPushObject()
{
}

CameraPushObject::~CameraPushObject()
{
    memset(this, 9, sizeof(CamCtrl.work));
}

void CameraPushObject::move()
{
    cEm* em = NULL;
    Mtx m;
    Mtx inv;
    Mtx rot;
    Vec local;
    Vec near_local;
    Vec x;
    Vec y;
    Vec z;
    Vec center;
    CAMERA_POINT point;

    m = pPL->mat;
    PSMTXInverse(m, inv);
    x.x = m[0][0];
    x.y = m[0][1];
    x.z = m[0][2];
    y.x = m[1][0];
    y.y = m[1][1];
    y.z = m[1][2];
    z.x = m[2][0];
    z.y = m[2][1];
    z.z = m[2][2];
    center.x = m[3][0];
    center.y = m[3][1];
    center.z = m[3][2];
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);

        if ((e->id == EM_ID_DOOR || e->id == 0x54 || e->id == EM_ID_WINDOW) && e->isAlive()) {
            PSMTXMultVec(inv, &e->pos, &local);
            if (local.z < 0.0f || PSVECMag(&local) >= 4000.0f) {
                continue;
            }
            if (em == NULL) {
                em = e;
                near_local = local;
            } else if (PSVECMag(&local) <= PSVECMag(&near_local)) {
                em = e;
                near_local = local;
            }
        }
    }
    PSMTXIdentity(rot);
    if (em) {
        Vec front;
        Vec axis = { 0.0f, 1.0f, 0.0f };

        if (em->id == EM_ID_DOOR) {
            front.x = ((cEmDoor*)em)->wk.mat[2][0];
            front.y = ((cEmDoor*)em)->wk.mat[2][1];
            front.z = ((cEmDoor*)em)->wk.mat[2][2];
        } else {
            front.x = em->mat[2][0];
            front.y = em->mat[2][1];
            front.z = em->mat[2][2];
        }
        f32 ang = VecAngle(front, z);
        if (ang > PI / 4.0f && ang < PI * 3.0f / 4.0f) {
            if (near_local.x > 0.0f) {
                MtxRotAxisPosRad(rot, axis, push_point.target, PI / 2.0f);
            } else {
                MtxRotAxisPosRad(rot, axis, push_point.target, -PI / 2.0f);
            }
        }
    }
    PSMTXMultVec(rot, &push_point.pos, &point.pos);
    PSMTXMultVec(rot, &push_point.target, &point.target);
    point.roll = push_point.roll;
    point.fovy = push_point.fovy;
    PSMTXMultVec(m, &point.pos, &point.pos);
    PSMTXMultVec(m, &point.target, &point.target);
    pos = point.pos;
    target = point.target;
    roll = point.roll;
    fovy = point.fovy;
    if (push_hit_check) {
        Vec hit;
        Vec normal;

        if (cameraHitCheck(&hit, &normal, target, pos)) {
            pos = hit;
        }
    }
}

CameraLookAt::CameraLookAt(CAMERA& cam)
{
    Vec hit;
    Vec normal;

    if (Rnd() & 1) {
        parts = pPL->getPartsPtr(1);
    } else {
        parts = pPL->getPartsPtr(2);
    }
    pos = cam.pos;
    target = cam.target;
    roll = cam.roll;
    fovy = cam.fovy;
    if (cameraHitCheck(&hit, &normal, target, pos)) {
        pos = hit;
    }
}

CameraLookAt::~CameraLookAt()
{
    memset(this, 9, sizeof(CamCtrl.work));
}

void CameraLookAt::move()
{
    Vec hit;
    Vec normal;

    target = parts->world;
    if (cameraHitCheck(&hit, &normal, target, pos)) {
        pos = hit;
    }
}

CameraLookDownEm::CameraLookDownEm(cEm* em, tagVec* p)
{
    parts = em->getPartsPtr(2);
    pos = *p;
    target = parts->world;
    roll = 0.0f;
    fovy = 45.0f;
}

CameraLookDownEm::~CameraLookDownEm()
{
    memset(this, 9, sizeof(CamCtrl.work));
}

void CameraLookDownEm::move()
{
}

CameraBattery::CameraBattery(Mtx m, int point, bool disp)
{
    base = m;
    no = point;
    on = disp;
    move();
    if (on) {
        IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->core_data, 41), 0xFF, (ID_CLASS)ID_BATTERY, 13, 5, 0);
    }
}

CameraBattery::~CameraBattery()
{
    if (on) {
        IdSys.kill(0xFF, (ID_CLASS)ID_BATTERY);
    }
    memset(this, 9, sizeof(CamCtrl.work));
}

void CameraBattery::move()
{
    CAMERA_POINT* point = &battery_point[no];

    PSMTXMultVec(base, &point->pos, &pos);
    PSMTXMultVec(base, &point->target, &target);
    roll = point->roll;
    fovy = point->fovy;
}

/* inline functions */
