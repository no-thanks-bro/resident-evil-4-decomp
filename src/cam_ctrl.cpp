#include "cam_ctrl.h"
#include "angle.h"
#include "at_check.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_app.h"
#include "em.h"
#include "espgen42.h"
#include "global.h"
#include "libc.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "math.h"
#include "new.h"
#include "pad.h"
#include "pl_npc.h"
#include "player.h"
#include "ps2mtx.h"
#include "quake.h"
#include "vu0math.h"

/* The partner in the way of the camera: from how near, and how large he counts */
float sub_near = 1.1f;
float sub_size = 1.33f;
float sub_size_down = 0.75f;
float sub_height = 200.0f;

float water_rate = 2.0f;         /* so far above the water the camera stays */
Vec aim_ofs = { 0.0f, 1000.0f, 0.0f };
int aim_unused = 1;            /* GUESS: nothing reads these bytes */

/* For each player: the head, from the bone, and its size */
Vec head_ofs[6] = {
    { 0.0f, 85.0f, 30.0f }, { 0.0f, 65.0f, 10.0f }, { 0.0f, 80.0f, 10.0f },
    { 0.0f, 90.0f, 30.0f }, { 0.0f, 80.0f, 20.0f }, { 0.0f, 85.0f, 25.0f }
};
float head_size[6] = { 115.0f, 120.0f, 115.0f, 125.0f, 120.0f, 120.0f };
float head_near = 2.0f;
float head_side = 1.5f;

Vec rail_pos = { 0.0f, 1800.0f, -1200.0f };
Vec rail_target = { 0.0f, 1550.0f, 0.0f };
int center_target = 1;         /* the camera turns around the point that divides the line of sight like this */
int center_pos = 2;
float rail_end_rate = 0.95f;

/* The camera behind the player, and what it looks at */
Vec free_pos = { 0.0f, 1800.0f, -1200.0f };
Vec free_target = { 0.0f, 1550.0f, 0.0f };

/* How much of the last place stays; the first one is not used */
static const float smooth_tbl[] = { 0.0f, 0.9f, 0.85f, 0.92f, 0.8f, 0.92f, 0.9f, 0.9f, 0.9f, 0.9f };

CameraControl CamCtrl;
_CAM_B_SPLINE CamBSpline;
CameraSmooth CamSmth;
u8 CameraMotionBuffer[0x440];

static int isInQuad(Vec* pos, CUT_AREA* area);
static int isInPolygon(Vec* pos, CUT_AREA* area);
void calcSpline(_CAM_B_SPLINE* spline, CAMERA* cam, int);
static int keepOffHead(Mtx m, Vec* pos);

#define LimitAngle(ang)      \
    while ((ang) >= PI) {    \
        (ang) -= PI_X_2;     \
    }                        \
    while ((ang) < -PI) {    \
        (ang) += PI_X_2;     \
    }

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

CameraControl::CameraControl()
{
}

/* A value and its bytes, for a file whose numbers lie on any address */
union FLOAT_BYTES {
    float f;
    u8 b[4];
};

union SHORT_BYTES {
    u16 s;
    u8 b[4];
};

/* The bytes of a value behind p */
#define PUT_BYTES(p, value)             \
    for (n = 0; n < 4; n++) {           \
        *p++ = (value).b[n];            \
    }

/* The camera as a motion file, for CameraMotion */
int CameraControl::HermiteExport(_CAMERA_DATA* data, u8* p)
{
    u8* buf = p;
    SHORT_BYTES type;
    int i;
    int j;
    int k;
    int n;

    *(u16*)p = (data->num - 1) * 30;
    p += 2;
    *p++ = 4;
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
        case 1:
            type.s = 4;
            p[0] = type.b[0];
            p[1] = type.b[1];
            break;
        case 2:
        case 3:
            type.s = 2;
            p[0] = type.b[0];
            p[1] = type.b[1];
            break;
        }
        p += 2;
    }
    for (i = 0; i < 4; i++) {
        *p++ = i;
    }
    *p++ = 0;
    *(u32*)p = 0;
    p += 4;
    u32* key = (u32*)p;
    for (i = 0; i < 4; i++) {
        *(u32*)p = 0;
        p += 4;
    }
    u16* time;
    for (i = 0; i < 4; i++) {
        key[i] = p - buf;
        for (j = 0; j < 3; j++) {
            float now;
            float next;
            float prev;

            next = prev = now = 0.0f;
            *(u16*)p = data->num;
            p += 2;
            time = (u16*)p;
            for (k = 0; k < data->num; k++) {
                if (data->time == NULL) {
                    *(u16*)p = k * 30;
                } else {
                    *(u16*)p = data->time[k];
                }
                p += 2;
            }
            for (k = 0; k < data->num; k++) {
                int k0 = k - 1;
                int k1 = k + 1;

                if (k1 > data->num - 1) {
                    k1 = data->num - 1;
                }
                if (k0 < 0) {
                    k0 = 0;
                }

                switch (i) {
                case 0:
                    now = ((float*)&data->pos[k])[j];
                    prev = ((float*)&data->pos[k0])[j];
                    next = ((float*)&data->pos[k1])[j];
                    break;
                case 1:
                    now = ((float*)&data->target[k])[j];
                    prev = ((float*)&data->target[k0])[j];
                    next = ((float*)&data->target[k1])[j];
                    break;
                case 2:
                    now = data->roll[k];
                    prev = data->roll[k0];
                    next = data->roll[k1];
                    break;
                case 3:
                    now = data->fovy[k];
                    prev = data->fovy[k0];
                    next = data->fovy[k1];
                    now *= PI / 180.0f;
                    prev *= PI / 180.0f;
                    next *= PI / 180.0f;
                    break;
                }
                FLOAT_BYTES value = { now };
                PUT_BYTES(p, value);
                float t0 = time[k] - time[k0];
                float t1 = time[k1] - time[k];
                float speed;
                if (k == 0) {
                    speed = (next - now) / t1;
                } else if (data->num - 1 == k) {
                    speed = (now - prev) / t0;
                } else {
                    float speed0 = (now - prev) / t0;
                    float speed1 = (next - now) / t1;
                    speed = (t1 * speed0 + t0 * speed1) / (t0 + t1);
                }
                value.f = speed * t0;
                PUT_BYTES(p, value);
                PUT_BYTES(p, value);
            }
        }
        int rest = (p - buf) % 4;
        if (rest) {
            rest = 4 - rest;
            for (j = 0; j < rest; j++) {
                *p++ = 0;
            }
        }
    }
    *(u16*)buf = time[data->num - 1];
    return p - buf;
}

/* Back from a special camera to those of the room. */
void CameraControl::Comeback(u32)
{
    file = pG->room_camera;
    flag &= ~CAM_FLAG_AREA_OFF;
    flag |= CAM_FLAG_RESET;
    state &= ~CAM_STATE_CUT;
    state |= CAM_STATE_COMEBACK;
    if (flag & CAM_FLAG_MOTION) {
        flag &= ~CAM_FLAG_MOTION;
    }
    Check();
}

void CameraControl::Disable()
{
    flag |= CAM_FLAG_AREA_OFF;
    mode = CAM_MODE_WAIT;
}

void CameraControl::AreaCheckOnOff(int on)
{
    switch (on) {
    case 0:
        flag |= CAM_FLAG_AREA_OFF;
        break;
    case 1:
        flag &= ~CAM_FLAG_AREA_OFF;
        flag |= CAM_FLAG_RESET;
        break;
    }
}

int CameraControl::CurrentAreaNo()
{
    return area_no;
}

int CameraControl::CurrentCameraNo()
{
    return camera_no;
}

CAM_LERP* CameraControl::LerpDataSearch(s8 old_area, s8 old_sub, s8 area, s8 sub)
{
    CAM_FILE* f = file;
    _CUT_INFO* cuts = (_CUT_INFO*)(f + 1);
    CUT_AREA* areas = (CUT_AREA*)(cuts + f->area_num);
    _CAMERA_DATA* data = (_CAMERA_DATA*)(areas + f->area_num);
    CAM_LERP* lerp = (CAM_LERP*)(data + f->data_num);

    for (int i = 0; i < f->lerp_num; i++, lerp++) {
        if (old_area == lerp->old_area_no && old_sub == lerp->old_sub_no && area == lerp->area_no && sub == lerp->sub_no) {
            return lerp;
        }
    }
    return NULL;
}

/* The offsets of the file become addresses; older kinds of files get the values that they do not have. */
CAM_FILE* CameraControl::calcAddr(u8* data)
{
    CAM_FILE* f = (CAM_FILE*)data;
    int i;

    if (cameraDataVersion((char*)f) >= 2) {
        bool is_b402 = strncmp((char*)f, "B402", 4) == 0;
        _CUT_INFO* info = (_CUT_INFO*)(f + 1);
        for (i = 0; i < f->area_num; i++, info++) {
            if ((u32)info->area > (u32)f) {
                return (CAM_FILE*)data;
            }
            info->area = (CUT_AREA*)((u32)f + (u32)info->area);
            if (info->data) {
                info->data = (_CAMERA_DATA*)((u32)f + (u32)info->data);
            }
        }
        CUT_AREA* area = (CUT_AREA*)info;
        for (i = 0; i < f->area_num; i++, area++) {
            area->point = (CAM_VEC*)((u32)f + (u32)area->point);
            if (is_b402) {
                area->attr = CUT_ATTR_NORMAL | CUT_ATTR_BATTLE;
            }
            if (area->attr & CUT_ATTR_START) {
                area->attr |= CUT_ATTR_FIRST;
            }
            if (cameraDataVersion((char*)f) < 4) {
                area->player = 1;
                area->field_0x09 = 0xFF;
            }
        }
        _CAMERA_DATA* cam = (_CAMERA_DATA*)area;
        for (i = 0; i < f->data_num; i++, cam++) {
            cam->pos = (Vec*)((u32)f + (u32)cam->pos);
            cam->target = (Vec*)((u32)f + (u32)cam->target);
            cam->roll = (float*)((u32)f + (u32)cam->roll);
            cam->fovy = (float*)((u32)f + (u32)cam->fovy);
            cam->time = (u16*)((u32)f + (u32)cam->time);
        }
    }
    return (CAM_FILE*)data;
}

void CameraControl::RoomDataRead(u8* data)
{
    pG->room_camera = calcAddr(data);
    file = pG->room_camera;
}

void CameraControl::CoreDataRead(u8* data)
{
    pG->core_camera = calcAddr(data);
}

static inline float distanceXZ(Vec b, Vec a)
{
    b.y = 0.0f;
    a.y = 0.0f;
    return PSVECDistance(&a, &b);
}

/* The first thing in the way of the camera; the partner (id 3) counts too. */
int cameraHitCheck(tagVec* hit, tagVec* normal, tagVec from, tagVec to)
{
    int ret = 0;
    Vec em_pos;
    Vec obj_pos;
    Vec sat_pos;
    Vec em_normal;
    Vec obj_normal;
    Vec sat_normal;
    int em = EmHitCheck(&em_pos, &em_normal, &from, &to, 1);
    int obj = ObjHitCheck(&obj_pos, &obj_normal, &from, &to, 1);
    int sat = SatMgr.hitCheck(from, to, &sat_pos, &sat_normal, 0x8000, 0x1C2810);

    if (em | obj | sat) {
        float min = 0.0f;
        float dist;
        int first = 1;

        if (em) {
            min = PSVECDistance(&from, &em_pos);
            *hit = em_pos;
            *normal = em_normal;
            first = 0;
        }
        if (obj) {
            dist = PSVECDistance(&from, &obj_pos);
            if (first || dist < min) {
                min = dist;
                *hit = obj_pos;
                *normal = obj_normal;
                first = 0;
            }
        }
        if (sat) {
            dist = PSVECDistance(&from, &sat_pos);
            if (first || dist < min) {
                *hit = sat_pos;
                *normal = sat_normal;
            }
        }
        ret = 1;
    }
    if (pSUB && pSUB->id == 3) {
        Vec end;
        Vec sub_hit;
        Vec sub_normal;
        cAtariInfo info;
        cAtariInfo* at;
        cCoord* parts;

        info = pSUB->atari_info;
        at = &info;
        if (at->parts_no) {
            parts = pSUB->getPartsPtr(at->parts_no - 1);
        } else {
            parts = pSUB;
        }
        if (parts) {
            Vec bottom;

            at->ofs.y -= 1000.0f;
            at->h += 1000.0f;
            PSMTXMultVec(parts->mat, &at->ofs, &bottom);
            float r = at->r * sub_near;
            if (ret) {
                end = *hit;
            } else {
                end = to;
            }
            int near = 0;
            if (bottom.y <= end.y && end.y <= bottom.y + at->h) {
                float dist = distanceXZ(bottom, end);
                if (dist <= r) {
                    near = 1;
                }
            }
            if (near == 1) {
                if (STA_CK(STATUS_FLAG_52)) {
                    at->r *= sub_size_down;
                } else {
                    at->r *= sub_size;
                }
                if (ObaLineHitChk(pSUB, &info, from, end, sub_hit, sub_normal)) {
                    if (!STA_CK(STATUS_FLAG_52)) {
                        sub_hit.y += sub_height;
                    }
                    *hit = sub_hit;
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

void CameraSetCutData(CAMERA* cam, _CAMERA_DATA* data)
{
    cam->pos = data->pos[0];
    cam->target = data->target[0];
    cam->roll = data->roll[0];
    cam->fovy = data->fovy[0];
    CameraSetOrientationRoll(cam);
}

void CameraControl::AreaOnOff(s8 area, s8 sub, s8 on)
{
    CAM_FILE* f = file;
    _CUT_INFO* info = (_CUT_INFO*)(f + 1);

    for (s8 i = 0; i < f->area_num; info++, i++) {
        if (area == info->area->area_no && sub == info->area->sub_no) {
            info->area->on = on;
            break;
        }
    }
}

void CameraControl::SetAreaAttr(s8 area, s8 sub, u8 attr)
{
    CAM_FILE* f = file;
    _CUT_INFO* info = (_CUT_INFO*)(f + 1);

    for (s8 i = 0; i < f->area_num; info++, i++) {
        if (area == info->area->area_no && sub == info->area->sub_no) {
            info->area->attr |= attr;
            break;
        }
    }
}

void CameraControl::UnsetAreaAttr(s8 area, s8 sub, u8 attr)
{
    CAM_FILE* f = file;
    _CUT_INFO* info = (_CUT_INFO*)(f + 1);

    for (s8 i = 0; i < f->area_num; info++, i++) {
        if (area == info->area->area_no && sub == info->area->sub_no) {
            info->area->attr &= ~attr;
            break;
        }
    }
}

/* A camera by its number, whatever area the player is in. */
void CameraControl::CutCall(s8 no)
{
    CAM_FILE* f = file;
    _CUT_INFO* info = (_CUT_INFO*)(f + 1);
    int found = 0;

    for (s8 i = 0; i < f->area_num; info++, i++) {
        if (no == info->data->camera_no) {
            found = 1;
            break;
        }
    }
    if (found) {
        clearAttachCamera();
        interpolation.cnt = 0;
        switchCamera(info);
        flag |= CAM_FLAG_AREA_OFF;
        state |= CAM_STATE_CUT;
    }
}

/* The areas for the first camera of the room are used up. */
static inline void startAreaOff(CAM_FILE* f)
{
    _CUT_INFO* info = (_CUT_INFO*)(f + 1);

    for (int i = 0; i < f->area_num; i++, info++) {
        if (info->area->attr & CUT_ATTR_START) {
            info->area->on = 0;
        }
    }
}

void CameraControl::switchCamera(_CUT_INFO* info)
{
    CUT_AREA* area = info->area;
    _CAMERA_DATA* data = info->data;
    CameraMotion* motion;
    CameraQuasiFPS* cam;

    if (area_no != -1) {
        CAM_LERP* lerp = LerpDataSearch(area_no, sub_no, area->area_no, area->sub_no);
        if (lerp && lerp->type == 1) {
            interpolation.set(lerp->frame, point);
        }
    } else if (old_mode != CAM_MODE_ATTACH) {
        interpolation.cnt = 0;
    }
    if (flag & CAM_FLAG_START) {
        if (!(info->area->attr & CUT_ATTR_START)) {
            startAreaOff(file);
        }
        flag &= ~CAM_FLAG_START;
    }
    if (cut) {
        if (cut->area->attr & CUT_ATTR_ONCE) {
            cut->area->on = 0;
        } else if (cut->area->attr & CUT_ATTR_START) {
            startAreaOff(file);
        }
    }
    area_no = area->area_no;
    sub_no = area->sub_no;
    camera_no = data->camera_no;
    cut = info;
    if (area_no != -1) {
        if (flag & CAM_FLAG_RESET) {
            if (!(flag & CAM_FLAG_NO_LIGHT)) {
                LightMgr.update(area_no, -1);
            }
        } else if (!(area->attr & CUT_ATTR_NO_LIGHT)) {
            LightMgr.update(area_no, -1);
        }
    }
    state |= CAM_STATE_SWITCH;
    switch (data->type) {
    case 0:
        mode = CAM_MODE_FIX;
        step = 0;
        break;
    case 1:
        mode = CAM_MODE_PAN;
        step = 0;
        break;
    case 2:
        mode = CAM_MODE_TRACK;
        step = 0;
        break;
    case 3:
        mode = CAM_MODE_RAIL_PAN;
        step = 0;
        break;
    case 4:
        mode = CAM_MODE_RAIL_BEHIND;
        step = 0;
        break;
    case 5:
        mode = CAM_MODE_FREE;
        step = 0;
        break;
    case 6:
        HermiteExport(data, CameraMotionBuffer);
        delete now_camera;
        motion = new (work) CameraMotion(CameraMotionBuffer, 0, 0, 0.0f);
        now_camera = motion;
        motion->base = NULL;
        mode = CAM_MODE_MOTION;
        break;
    case 7:
        HermiteExport(data, CameraMotionBuffer);
        delete now_camera;
        now_camera = new (work) CameraMotion(CameraMotionBuffer, 0, 0, 0.0f);
        mode = CAM_MODE_UP_CUT;
        break;
    case 8:
        cam = &qfps;
        cam->keepOffset();
        cam->setAreaData(cut->data);
        cam->bindAreaCamera(cut);
        if (old_mode == CAM_MODE_QFPS && !(flag & CAM_FLAG_RESET)) {
            qfps.setBlendCount(10);
        } else {
            qfps.init();
            step = 0;
        }
        mode = CAM_MODE_QFPS;
        break;
    }
    flag &= ~CAM_FLAG_RESET;
}

static int isAreaOn(CUT_AREA* area, u8 attr, u8 player)
{
    if ((area->on & 1) && (area->attr & attr) && (area->player & player)) {
        return 1;
    }
    return 0;
}

static int isInArea(Vec* pos, CUT_AREA* area, float ang)
{
    if (area->attr & CUT_ATTR_OFF) {
        return 0;
    }
    if (area->attr & CUT_ATTR_DIR) {
        LimitAngle(ang);
        ang -= area->dir;
        LimitAngle(ang);
        if (ang > PI * 3.0f / 4.0f || ang < -PI * 3.0f / 4.0f) {
            return 0;
        }
    }
    if (area->point_num <= 4) {
        return isInQuad(pos, area);
    }
    return isInPolygon(pos, area);
}

/* A point of the file as a vector */
#define TO_VEC(p) ((Vec){ (p).x, (p).y, (p).z, 1.0f })

/* On the inner side of all four edges */
static int isInQuad(Vec* pos, CUT_AREA* area)
{
    Vec e1;
    Vec e2;
    Vec d;
    Vec c1;
    Vec c2;
    float y = pos->y + 100.0f;

    if (y < area->bottom) {
        return 0;
    }
    if (y >= area->bottom + area->height) {
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        int no = (i * 2 + 1) % area->point_num;
        Vec p0 = TO_VEC(area->point[no]);
        Vec p1 = TO_VEC(area->point[(no - 1 + area->point_num) % area->point_num]);
        Vec p2 = TO_VEC(area->point[(no + 1) % area->point_num]);

        PSVECSubtract(pos, &p0, &d);
        PSVECSubtract(&p1, &p0, &e1);
        PSVECSubtract(&p2, &p0, &e2);
        PSVECCrossProduct(&e1, &d, &c1);
        PSVECCrossProduct(&e2, &d, &c2);
        if (c1.y > 0.0f || c2.y < 0.0f) {
            return 0;
        }
    }
    return 1;
}

/* Counts the edges on one side of the place; an odd number means inside. */
static int isInPolygon(Vec* pos, CUT_AREA* area)
{
    CAM_VEC* p[2];
    float y = pos->y + 100.0f;

    if (y < area->bottom) {
        return 0;
    }
    if (y >= area->bottom + area->height) {
        return 0;
    }
    float a = 1.0f;
    float c = pos->x - a * pos->z;
    int cnt = 0;
    for (int i = 0; i < area->point_num; i++) {
        float x;
        float z;
        float x0;
        float x1;
        float z0;
        float z1;
        int x_rev;
        int z_rev;

        p[0] = &area->point[i];
        p[1] = &area->point[(i + 1) % area->point_num];
        float dz = p[1]->z - p[0]->z;
        float dx = p[1]->x - p[0]->x;
        if (dz != 0.0f) {
            float b = dx / dz;
            float d = p[0]->x - b * p[0]->z;
            if (a == b) {
                continue;
            }
            x = (a * d - c * b) / (a - b);
            z = (d - c) / (a - b);
        } else {
            z = p[0]->z;
            x = a * z + c;
        }
        if (dx > 0.0f) {
            x0 = p[0]->x;
            x1 = p[1]->x;
            x_rev = 0;
        } else {
            x0 = p[1]->x;
            x1 = p[0]->x;
            x_rev = 1;
        }
        if (dz > 0.0f) {
            z0 = p[0]->z;
            z1 = p[1]->z;
            z_rev = 0;
        } else {
            z0 = p[1]->z;
            z1 = p[0]->z;
            z_rev = 1;
        }
        if (pos->x <= x) {
            if (x_rev == 0 ? (x0 <= x && x < x1) : (x0 < x && x <= x1)) {
                if (z_rev == 0 ? (z0 <= z && z < z1) : (z0 < z && z <= z1)) {
                    cnt++;
                }
            }
        }
    }
    return cnt & 1;
}

static inline bool isEasy() { return pG->not_easy == 0; }

/* Looks for the area the player is in and takes its camera. */
void CameraControl::areaHitCheck()
{
    s8 old_area = area_no;
    u8 player = 1;
    CAM_FILE* f;
    _CUT_INFO* info;
    CUT_AREA* area;
    _CAMERA_DATA* data;
    s8 i;

    if (file) {
        if (flag & CAM_FLAG_NO_AREA) {
            if (flag & CAM_FLAG_RESET) {
                mode = CAM_MODE_QFPS;
                qfps.init();
                flag &= ~CAM_FLAG_RESET;
            }
            return;
        }
        f = file;
        if (cameraDataVersion((char*)f) < 2) {
            sub_no = area_no = camera_no = -1;
            mode = CAM_MODE_QFPS;
            if (old_area != -1 || (flag & CAM_FLAG_RESET)) {
                qfps.init();
                flag &= ~CAM_FLAG_RESET;
            }
            cut = NULL;
            return;
        }
    } else {
        sub_no = area_no = camera_no = -1;
        mode = CAM_MODE_QFPS;
        if (old_area != -1 || (flag & CAM_FLAG_RESET)) {
            qfps.init();
            flag &= ~CAM_FLAG_RESET;
        }
        cut = NULL;
        return;
    }
    if (SubCharGetStatus() & 0x20000000) {
        player = 2;
    } else {
        switch (pG->pl_type) {
        case 1:
            if (isJapanese()) {
                if (isEasy()) {
                    player = 1;
                } else {
                    player = 4;
                }
                break;
            }
        case 0:
            player = 1;
            break;
        case 2:
            if (pG->stage == 5) {
                player = 1;
            } else {
                player = 8;
            }
            break;
        case 3:
            player = 0x20;
            break;
        case 5:
            player = 0x10;
            break;
        case 4:
            player = 0x40;
            break;
        }
    }
    info = (_CUT_INFO*)(f + 1);
    for (i = 0; i < f->area_num; i++, info++) {
        data = info->data;
        area = info->area;
        if (isAreaOn(area, CUT_ATTR_FIRST, player) && isInArea(&pPL->pos, area, pPL->ang.y)) {
            if ((flag & CAM_FLAG_RESET) || data->camera_no != camera_no) {
                switchCamera(info);
            }
            return;
        }
    }
    u8 old_battle = battle;
    if (battle_wait > 0) {
        battle_wait--;
    }
    if (battle_wait == 0 && EmMgr.isBattle()) {
        battle = CUT_ATTR_BATTLE;
    } else {
        battle = CUT_ATTR_NORMAL;
    }
    if (flag & CAM_FLAG_BATTLE) {
        battle = CUT_ATTR_BATTLE;
    }
    if (old_battle != battle) {
        flag |= CAM_FLAG_RESET;
    }
    if (area_no != -1 && !(flag & CAM_FLAG_RESET)) {
        area = cut->area;
        if (isAreaOn(area, battle, player) && isInArea(&pPL->pos, area, pPL->ang.y)) {
            return;
        }
    }
    info = (_CUT_INFO*)(f + 1);
    for (i = 0; i < f->area_num; i++, info++) {
        area = info->area;
        data = info->data;
        if (isAreaOn(area, battle, player) && isInArea(&pPL->pos, area, pPL->ang.y)) {
            if ((flag & CAM_FLAG_RESET) || data->camera_no != camera_no) {
                switchCamera(info);
            }
            return;
        }
    }
    area_no = -1;
    sub_no = -1;
    camera_no = -1;
    cut = NULL;
    if (flag & CAM_FLAG_RESET) {
        flag &= ~CAM_FLAG_RESET;
        qfps.bindDefaultCamera();
        qfps.init();
        mode = CAM_MODE_QFPS;
        step = 0;
        LightMgr.update(0, -1);
    } else if (old_area != area_no) {
        CameraQuasiFPS* cam = &qfps;

        mode = CAM_MODE_QFPS;
        if (old_mode == CAM_MODE_QFPS) {
            cam->keepOffset();
            cam->setBlendCount(10);
        }
        cam->bindDefaultCamera();
        LightMgr.update(0, -1);
    }
}

void CameraControl::roomInit()
{
    STA_ON(STATUS_FLAG_17);
    if (!file) { be_flag = 0; } else {
        CAM_FILE* f = file;
        flag = CAM_FLAG_RESET;
        s8 version = cameraDataVersion(f->id);
        switch (version) {
        case 2:
        case 3:
        case 4:
            be_flag |= CAM_BE_ALIVE;
            break;
        case -1:
        case 0:
        case 1:
            be_flag |= CAM_BE_ALIVE;
            flag |= CAM_FLAG_NO_AREA;
            break;
        default:
            be_flag = 0;
            break;
        }
    }
    cut = NULL;
    mode = CAM_MODE_QFPS;
    be_flag &= ~CAM_BE_STOP;
    state &= ~CAM_STATE_CUT;
    state &= ~CAM_STATE_COMEBACK;
    qfps.offsetCorrection();
    qfps.bindDefaultCamera();
    qfps.setFloorRatio(1.0f / 3.0f);
    qfps.init();
    area_no = -1;
    sub_no = -1;
    camera_no = -1;
    fovy = 60.0f;
    field_0x8c4 = 600.0f;
    back_max = 400.0f;
    turn_max = PI / 4.0f;
    pitch_max = PI / 8.0f;
    key_cnt_max = 15;
    stick_rate = 0.001f;
    smooth_rate = 0.75f;
    clearAttachCamera();
    flag |= CAM_FLAG_START;
    if (SYS_CK(SYSTEM_FLAG_0A)) {
        mode = CAM_MODE_WAIT;
        flag |= CAM_FLAG_AREA_OFF;
    }
    extra = NULL;
    now_camera = NULL;
    interpolation.cnt = 0;
    Check();
    Move();
    CameraMove();
    QuakeInit();
    memset(work, 9, sizeof(work));
}

void CameraControl::Check()
{
    if (STA_CK(STATUS_FLAG_0D) || !(be_flag & CAM_BE_ALIVE) || (be_flag & CAM_BE_STOP)) {
        return;
    }
    state &= ~CAM_STATE_SWITCH;
    old_mode = mode;
    if (!(flag & CAM_FLAG_AREA_OFF)) {
        areaHitCheck();
    }
    checkAttachCamera();
    if (old_mode == CAM_MODE_ATTACH) {
        switch (mode) {
        case CAM_MODE_QFPS:
        case CAM_MODE_LOOK_AT:
        case CAM_MODE_ATTACH:
            break;
        default:
            interpolation.set(0, point);
            break;
        }
    }
    if ((state & CAM_STATE_COMEBACK) || STA_CK(STATUS_FLAG_13) || extra || (state & CAM_STATE_CUT)) {
        return;
    }
    if (pPL->motion.attach_camera && pPL->motion.attach_camera->type) {
        return;
    }
    Vec d;
    PSVECSubtract(&pPL->getPartsPtr(1)->world, &pPL->pos, &d);
    if (mode != CAM_MODE_LOOK_AT) {
        if (d.y <= 500.0f) {
            interpolation.set(3, camera.point);
            mode = CAM_MODE_LOOK_AT;
            delete now_camera;
            now_camera = new (work) CameraLookAt(camera);
        }
    } else if (d.y > 500.0f) {
        interpolation.set(30, camera.point);
        flag = CAM_FLAG_RESET;
    }
}

void CameraControl::Move()
{
    if (STA_CK(STATUS_FLAG_0D) || !(be_flag & CAM_BE_ALIVE)) {
        return;
    }
    state &= ~CAM_STATE_1;
    if (cut) {
        CalcAim(cut->data);
    }
    switch (mode) {
    case CAM_MODE_WAIT:
        r0_Wait();
        break;
    case CAM_MODE_FIX:
        r0_Fix();
        break;
    case CAM_MODE_PAN:
        r0_Pan();
        break;
    case CAM_MODE_TRACK:
        r0_Track();
        break;
    case CAM_MODE_RAIL_PAN:
        r0_RailPan();
        break;
    case CAM_MODE_MOTION:
        CamSmth.rate = 0.0f;
        now_camera->move();
        point = now_camera->point;
        if (((CameraMotion*)now_camera)->is_end == 1) {
            delete now_camera;
            mode = CAM_MODE_WAIT;
        }
        break;
    case CAM_MODE_RAIL_BEHIND:
        r0_RailBehind();
        break;
    case CAM_MODE_FREE:
        r0_Free();
        break;
    case CAM_MODE_DEBUG:
        r0_Debug();
        break;
    case CAM_MODE_UP_CUT:
        r0_UpCut();
        break;
    case CAM_MODE_QFPS:
        qfps.move();
        point = qfps.camera.point;
        break;
    case CAM_MODE_BINOCULAR:
    case CAM_MODE_LOOK_DOWN:
    case CAM_MODE_SCOPE:
    case CAM_MODE_ATTACH:
    case CAM_MODE_BATTERY:
        CamSmth.rate = 0.0f;
    case CAM_MODE_LOOK_AT:
    case CAM_MODE_PUSH:
        now_camera->move();
        point = now_camera->point;
        break;
    default:
        r0_Debug();
        break;
    }
    if (!STA_CK(STATUS_FLAG_13)) {
        float height;

        if (GetWaterHeight(point.pos, &height)) {
            float t = Vu0Sinf(point.fovy * PI / 360.0f) / Vu0Cosf(point.fovy * PI / 360.0f);
            float low = t * ZNEAR * (4.0f / 3.0f) * water_rate + height;
            if (point.pos.y < low) {
                point.pos.y = low;
            }
        }
    }
    interpolation.move(point);
    if (interpolation.cnt) {
        CamSmth.offFlag(1);
    }
    CamSmth.move(interpolation.point);
    camera.point = CamSmth.getPoint();
    CameraSetOrientationRoll(&camera);
    if (state & CAM_STATE_CUT) {
        pG->camera = CamCtrl.camera;
    }
}

/* The point that the camera of a cut follows: a place by the player. */
void CameraControl::CalcAim(_CAMERA_DATA* data)
{
    switch (mode) {
    case CAM_MODE_WAIT:
    case CAM_MODE_FIX:
    case CAM_MODE_MOTION:
    case CAM_MODE_UP_CUT:
        break;
    default:
        if (data->flag & 1) {
            Vec ofs;

            ofs.x = data->ofs_x;
            ofs.y = data->ofs_y;
            ofs.z = data->ofs_z;
            PSVECAdd(&pPL->pos, &ofs, &aim);
        } else {
            PSVECAdd(&pPL->pos, &aim_ofs, &aim);
        }
        break;
    }
}

float CameraControl::getCameraPitch()
{
    return 0.0f;
}

void CameraInterpolation::set(int count, CAMERA_POINT& from)
{
    cnt = count;
    point = from;
}

void CameraInterpolation::move(CAMERA_POINT& to)
{
    if (cnt) {
        float a = 1.0f / (float)cnt;
        float b = 1.0f - a;
        CAMERA_POINT old = to;

        PSVECScale(&point.pos, &point.pos, b);
        PSVECScale(&point.target, &point.target, b);
        point.roll *= b;
        point.fovy *= b;
        PSVECScale(&to.pos, &to.pos, a);
        PSVECScale(&to.target, &to.target, a);
        to.roll *= a;
        to.fovy *= a;
        PSVECAdd(&to.pos, &point.pos, &point.pos);
        PSVECAdd(&to.target, &point.target, &point.target);
        point.roll += to.roll;
        point.fovy += to.fovy;
        cnt--;
    } else {
        cnt = 0;
        point = to;
    }
}

/* Is the camera too near to the head of the player? Then it goes to the side. */
static int keepOffHead(Mtx m, Vec* pos)
{
    Vec p;
    Vec head;
    Mtx inv;
    Vec head_l;
    Vec pos_l;

    PSMTXMultVec(pPL->getPartsPtr(4)->mat, &head_ofs[pG->pl_type], &head);
    p = *pos;
    if (PSVECDistance(&p, &head) < head_near * head_size[pG->pl_type]) {
        PSMTXInverse(m, inv);
        PSMTXMultVec(inv, &head, &head_l);
        PSMTXMultVec(inv, pos, &pos_l);
        pos_l.x = head_l.x - head_side * head_size[pG->pl_type];
        PSMTXMultVec(m, &pos_l, pos);
        return 1;
    }
    return 0;
}

void CameraSmooth::init(CAMERA_POINT& to)
{
    point = to;
    is_near = 0;
    old = point;
}

void CameraSmooth::move(CAMERA_POINT& to)
{
    if (flag & 1) {
        flag &= ~1;
        init(to);
        is_near = 0;
    } else {
        Vec v;

        if (is_near) {
            point = old;
        }
        PSVECAdd(&point.pos, &pG->camera_move, &point.pos);
        PSVECAdd(&point.target, &pG->camera_move, &point.target);
        PSVECScale(&point.pos, &point.pos, rate);
        PSVECScale(&to.pos, &v, 1.0f - rate);
        PSVECAdd(&point.pos, &v, &point.pos);
        PSVECScale(&point.target, &point.target, rate);
        PSVECScale(&to.target, &v, 1.0f - rate);
        PSVECAdd(&point.target, &v, &point.target);
        point.roll *= rate;
        point.roll = (1.0f - rate) * to.roll + point.roll;
        point.fovy *= rate;
        point.fovy = (1.0f - rate) * to.fovy + point.fovy;
        is_near = 0;
    }
    old = point;
    if (CamCtrl.mode == CAM_MODE_QFPS && !DBG_CK(DEBUG_FLAG_1F)) {
        Mtx m;

        m = CamCtrl.qfps.player_mtx;
        if (keepOffHead(m, &point.pos)) {
            is_near = 1;
        }
    }
}

void CameraControl::r0_Wait()
{
}

void CameraControl::r0_Debug()
{
}

void CameraControl::r0_Fix()
{
    CAMERA cam;

    CameraSetCutData(&cam, cut->data);
    point = cam.point;
    CamSmth.flag |= 1;
    mode = CAM_MODE_WAIT;
}

void CameraControl::r0_Pan()
{
    _CAMERA_DATA* data = cut->data;
    CAMERA_POINT p;

    switch (step) {
    case 0:
        p.pos = data->pos[0];
        p.roll = data->roll[0];
        p.fovy = data->fovy[0];
        p.target = aim;
        point = p;
        CamSmth.start(smooth_tbl[1]);
        step++;
    case 1:
        p.pos = camera.pos;
        p.roll = camera.roll;
        p.fovy = camera.fovy;
        p.target = aim;
        point = p;
        break;
    }
}

void CameraControl::r0_Track()
{
    _CAM_B_SPLINE* spline = &CamBSpline;
    _CAMERA_DATA* data = cut->data;
    CAMERA cam;

    switch (step) {
    case 0:
        Parametrize(data, spline);
        searchRail(spline, data, &aim, 0);
        calcSpline(spline, &cam, 0);
        point = cam.point;
        CamSmth.start(smooth_tbl[2]);
        step++;
        break;
    case 1:
        searchRail(spline, data, &aim, 0);
        calcSpline(spline, &cam, 0);
        point = cam.point;
        break;
    }
}

void CameraControl::r0_RailPan()
{
    _CAM_B_SPLINE* spline = &CamBSpline;
    _CAMERA_DATA* data = cut->data;
    CAMERA cam;

    switch (step) {
    case 0:
        Parametrize(data, spline);
        searchRail(spline, data, &aim, 0);
        calcSpline(spline, &cam, 0);
        cam.target = aim;
        point = cam.point;
        CamSmth.start(smooth_tbl[2]);
        step++;
        break;
    case 1:
        searchRail(spline, data, &aim, 0);
        calcSpline(spline, &cam, 0);
        cam.target = aim;
        point = cam.point;
        break;
    }
}

void CameraControl::r0_UpCut()
{
}

/* The point that divides the line from a to b in the ratio m : n */
static inline void VecInternalDivision(const Vec& a, const Vec& b, float m, float n, Vec& out)
{
    float rate = 1.0f / (n + m);

    VecLinearCombination(a, n * rate, b, m * rate, out);
}

/* The camera goes along the rail behind the player; the right stick turns it a little. */
void CameraControl::r0_RailBehind()
{
    static CAMERA end_cam;
    static float back;               /* how far the player has walked against the camera */
    static Vec old_pos;
    static int from_end;           /* the player has not left the end of the rail yet */
    static int at_end;
    static int key_cnt;
    static int key_dir;
    static Vec turn_ang;
    _CAMERA_DATA* data = cut->data;
    _CAM_B_SPLINE* spline = &CamBSpline;
    CAMERA* now = &camera;
    CAMERA cam;
    Mtx m;
    Mtx inv;
    Vec x_axis = { 1.0f, 0.0f, 0.0f };
    Vec y_axis = { 0.0f, 1.0f, 0.0f };
    Vec z_axis = { 0.0f, 0.0f, 1.0f };
    Vec dir;
    Vec v;
    Vec move;
    Vec rail;
    Vec rail0;
    Vec rail1;
    Vec pos;
    Vec target;
    Vec hit;
    Vec center;
    Vec ang;
    int start = 0;
    int moved;
    int end;
    float t;
    JOY* joy = &Joy[0];

    switch (step) {
    case 0:
        Parametrize(data, spline);
        if (data->flag & 1) {
            pos_ofs.x = data->ofs_x;
            pos_ofs.y = data->ofs_y;
            pos_ofs.z = data->ofs_z;
            target_ofs.x = data->field_0x14;
            target_ofs.y = data->target_ofs_y;
            target_ofs.z = data->target_ofs_z;
        } else {
            pos_ofs = rail_pos;
            target_ofs = rail_target;
        }
        old_pos = pPL->pos;
        memset(&end_cam, 0, sizeof(end_cam));
        sub_step = 0;
        step++;
        from_end = 1;
        at_end = 0;
        start = 1;
        turn_ang.x = turn_ang.y = turn_ang.z = 0.0f;
        key_dir = 0xFF;
        key_cnt = 0;
    case 1:
        if (key_cnt == 0) {
            if (joy->trg & 0xF00000) {
                if (joy->trg & 0x800000) {
                    if (key_dir == 2) {
                        key_dir = 0;
                    } else {
                        key_dir = 1;
                    }
                }
                if (joy->trg & 0x400000) {
                    if (key_dir == 1) {
                        key_dir = 0;
                    } else {
                        key_dir = 2;
                    }
                }
                if (joy->trg & 0x100000) {
                    if (key_dir == 4) {
                        key_dir = 0;
                    } else {
                        key_dir = 3;
                    }
                }
                if (joy->trg & 0x200000) {
                    if (key_dir == 3) {
                        key_dir = 0;
                    } else {
                        key_dir = 4;
                    }
                }
                key_cnt++;
            }
            if (joy->trg & 0x200) {
                turn_ang.x = turn_ang.y = turn_ang.z = 0.0f;
                key_dir = 0;
            }
        } else if (joy->on & 0xF00000) {
            turn_ang.y -= joy->substick_x * stick_rate;
            turn_ang.x -= joy->substick_y * stick_rate;
            turn_ang.y = CLAMP(turn_ang.y, -turn_max, turn_max);
            turn_ang.x = CLAMP(turn_ang.x, -pitch_max, pitch_max);
            key_cnt++;
        } else {
            if (key_cnt < key_cnt_max) {
                turn_ang.x = 0.0f;
                turn_ang.y = 0.0f;
                switch (key_dir) {
                case 0:
                    break;
                case 1:
                    turn_ang.x = -pitch_max;
                    break;
                case 2:
                    turn_ang.x = pitch_max;
                    break;
                case 3:
                    turn_ang.y = turn_max;
                    break;
                case 4:
                    turn_ang.y = -turn_max;
                    break;
                }
            }
            key_cnt = 0;
        }
        moved = 0;
        if (PSVECDistance(&old_pos, &pPL->pos) > 50.0f) {
            moved = 1;
        }
        searchRail(spline, data, &aim, 0);
        end = 0;
        if (data->flag & 4) {
            if (spline->t == 0.0f || data->num - 1 == spline->t) {
                cam = end_cam;
                end = 1;
            }
        }
        if (at_end) {
            if (end == 0) {
                at_end = 0;
            }
        } else {
            if (end == 1) {
                at_end = 1;
            }
            if (data->flag & 8) {
                if (from_end == 1) {
                    at_end = 0;
                    if (end == 0) {
                        from_end = 0;
                    }
                }
            }
        }
        t = spline->t;
        calcSpline(spline, &cam, 0);
        rail = cam.target;
        spline->t = t - 0.1f;
        if (spline->t < 0.0f) {
            spline->t = 0.0f;
        }
        calcSpline(spline, &cam, 0);
        rail0 = cam.target;
        spline->t = t + 0.1f;
        if (spline->t > data->num - 1) {
            spline->t = data->num - 1;
        }
        calcSpline(spline, &cam, 0);
        rail1 = cam.target;
        PSVECSubtract(&rail0, &rail1, &dir);
        dir.y = 0.0f;
        switch (sub_step) {
        case 0:
            if (from_end == 1 && at_end == 1) {
                PSVECSubtract(&pPL->pos, &rail, &v);
                if (PSVECDotProduct(&v, &dir) < 0.0f) {
                    PSVECScale(&dir, &dir, -1.0f);
                }
            } else {
                PSMTXRotRad(m, 'y', pPL->ang.y);
                PSMTXMultVecSR(m, &z_axis, &v);
                if (PSVECDotProduct(&v, &dir) < 0.0f) {
                    PSVECScale(&dir, &dir, -1.0f);
                }
                start = 1;
            }
            sub_step++;
            break;
        case 1:
            PSVECSubtract(&pPL->pos, &now->pos, &v);
            if (PSVECDotProduct(&v, &dir) < 0.0f) {
                PSVECScale(&dir, &dir, -1.0f);
            }
            break;
        }
        NORMALIZE(dir);
        PSVECCrossProduct(&y_axis, &dir, &x_axis);
        SetMatrix(m, x_axis, y_axis, dir, rail);
        if (at_end) {
            center = rail;
            center.y = EatMgr.getFloor(&center, NULL, 600.0f, 100000.0f, 0);
        } else {
            center = pPL->pos;
        }
        PSMTXMultVecSR(m, &pos_ofs, &cam.pos);
        PSVECAdd(&cam.pos, &center, &cam.pos);
        PSMTXMultVecSR(m, &target_ofs, &cam.target);
        PSVECAdd(&cam.target, &center, &cam.target);
        if (!(data->flag & 1)) {
            cam.roll = 0.0f;
            cam.fovy = fovy;
        } else {
            cam.roll = 0.0f;
        }
        PSMTXInverse(m, inv);
        PSMTXMultVec(inv, &cam.pos, &pos);
        if (moved) {
            PSMTXMultVec(inv, &cam.target, &target);
            target.x = pos.x;
            PSMTXMultVec(m, &target, &cam.target);
        }
        if (pSys->option_flag & 0x80000000) {
            PSVECScale(&turn_ang, &ang, -1.0f);
        } else {
            ang = turn_ang;
        }
        VecInternalDivision(cam.target, cam.pos, center_target, center_pos, center);
        PSVECSubtract(&cam.target, &cam.pos, &dir);
        dir.y = 0.0f;
        PSVECCrossProduct(&y_axis, &dir, &x_axis);
        MtxRotAxisPosRad(m, x_axis, center, ang.x);
        PSMTXMultVec(m, &cam.target, &cam.target);
        PSMTXMultVec(m, &cam.pos, &cam.pos);
        MtxRotAxisPosRad(m, y_axis, center, ang.y);
        PSMTXMultVec(m, &cam.target, &cam.target);
        PSMTXMultVec(m, &cam.pos, &cam.pos);
        PSMTXRotRad(m, 'y', pPL->ang.y);
        PSMTXMultVecSR(m, &z_axis, &v);
        if (PSVECDotProduct(&v, &dir) < 0.0f) {
            PSVECSubtract(&old_pos, &pPL->pos, &move);
            old_pos = pPL->pos;
            PSMTXMultVecSR(inv, &move, &move);
            back += move.z;
            if (back > back_max || back < -back_max) {
                if (at_end == 0) {
                    sub_step = 0;
                }
            }
        } else {
            back = 0.0f;
        }
        if (SatMgr.hitCheck(cam.target, cam.pos, &hit, NULL, 0x8000, 0)) {
            cam.pos = hit;
        }
        if (at_end) {
            CamSmth.rate = rail_end_rate;
            cam.target = pPL->pos;
            cam.target.y += 1550.0f;
        } else {
            CamSmth.rate = smooth_rate;
        }
        point = cam.point;
        CamSmth.flag |= 1;
        if (start == 1) {
            CamSmth.start(smooth_rate);
        }
        break;
    }
    old_pos = pPL->pos;
}

#define BLEND(to, from, rate)                     \
    PSVECScale(&(to), &(to), rate);               \
    PSVECScale(&(from), &v, 1.0f - (rate));       \
    PSVECAdd(&(to), &v, &(to));

/* The right stick turns the camera around the player; a button brings it behind him. */
void CameraControl::r0_Free()
{
    static Vec ang;
    static Mtx mtx;
    JOY* joy = &Joy[0];
    CAMERA cam;
    Mtx m;
    Vec hit;
    Vec normal;
    Vec v;
    Vec v1;
    Vec v2;

    switch (step) {
    case 0:
        PSMTXIdentity(mtx);
        mtx[3][0] = pPL->mat[3][0];
        mtx[3][1] = pPL->mat[3][1];
        mtx[3][2] = pPL->mat[3][2];
        ang.x = 0.0f;
        ang.y = pPL->ang.y;
        ang.z = 0.0f;
        {
            Vec x_axis = { 1.0f, 0.0f, 0.0f };
            Vec y_axis = { 0.0f, 1.0f, 0.0f };
            Vec center;
            Vec a;

            if (pSys->option_flag & 0x80000000) {
                PSVECScale(&ang, &a, -1.0f);
            } else {
                a = ang;
            }
            center = free_target;
            MtxRotAxisPosRad(m, x_axis, center, a.x);
            PSMTXMultVec(m, &free_pos, &pos_ofs);
            PSMTXMultVec(m, &free_target, &target_ofs);
            MtxRotAxisPosRad(m, y_axis, center, a.y);
            PSMTXMultVec(m, &pos_ofs, &pos_ofs);
            PSMTXMultVec(m, &target_ofs, &target_ofs);
        }
        PSMTXMultVec(mtx, &pos_ofs, &cam.pos);
        PSMTXMultVec(mtx, &target_ofs, &cam.target);
        cam.roll = 0.0f;
        cam.fovy = fovy;
        point = cam.point;
        CamSmth.flag |= 1;
        step++;
        sub_step = 0;
    case 1:
        ang.y -= joy->substick_x * 0.00125f;
        ang.x -= joy->substick_y * 0.00125f;
        ang.x = CLAMP(ang.x, -PI / 4.0f, PI * 0.35f);
        ang.y = ang.y < -PI ? PI : (ang.y > PI ? -PI : ang.y);
        mtx[3][0] = pPL->mat[3][0];
        mtx[3][1] = pPL->mat[3][1];
        mtx[3][2] = pPL->mat[3][2];
        {
            Vec x_axis = { 1.0f, 0.0f, 0.0f };
            Vec y_axis = { 0.0f, 1.0f, 0.0f };
            Vec center;
            Vec a;

            if (pSys->option_flag & 0x80000000) {
                PSVECScale(&ang, &a, -1.0f);
            } else {
                a = ang;
            }
            center = free_target;
            MtxRotAxisPosRad(m, x_axis, center, a.x);
            PSMTXMultVec(m, &free_pos, &pos_ofs);
            PSMTXMultVec(m, &free_target, &target_ofs);
            MtxRotAxisPosRad(m, y_axis, center, a.y);
            PSMTXMultVec(m, &pos_ofs, &pos_ofs);
            PSMTXMultVec(m, &target_ofs, &target_ofs);
        }
        switch (sub_step) {
        case 0:
            if (joy->trg & 0x200) {
                sub_step++;
            } else if (joy->on & 0x200) {
                sub_step++;
            } else if (joy->on & 0x20) {
                sub_step++;
            }
            break;
        case 1:
            Vec d;

            d.x = 0.0f - ang.x;
            d.y = pPL->ang.y - ang.y;
            d.z = 0.0f;
            VecRadLimit(&d.x);
            ang.y = d.y * 0.1f + ang.y;
            ang.x = d.x * 0.1f + ang.x;
            if (joy->on & 0x200) {
                break;
            }
            if (joy->on & 0x20) {
                break;
            }
            if (PSVECMag(&d) < 0.05f) {
                sub_step--;
            } else if (joy->substick_x || joy->substick_y) {
                sub_step--;
            } else if (joy->stick_x || joy->stick_y) {
                sub_step--;
            }
            break;
        }
        PSMTXMultVec(mtx, &pos_ofs, &cam.pos);
        PSMTXMultVec(mtx, &target_ofs, &cam.target);
        cam.roll = 0.0f;
        cam.fovy = fovy;
        BLEND(cam.pos, point.pos, 0.8f);
        BLEND(cam.target, point.target, 0.8f);
        if (cameraHitCheck(&hit, &normal, cam.target, cam.pos)) {
            cam.pos = hit;
        }
        point = cam.point;
        break;
    }
}

void CamCtrlShoulderSetSearchFrame(int frame)
{
    CamCtrl.qfps.look_time = frame;
    CamCtrl.qfps.look_cnt = 0;
}

void CamCtrlShoulderSetAim(tagVec& pos)
{
    CamCtrl.qfps.look_pos = pos;
}

void CameraControl::resetCameraAngle()
{
    CameraQuasiFPS* cam = &CamCtrl.qfps;

    cam->depression = 0.0f;
    cam->turn = 0.0f;
}

/* How far the player has to turn to look where the camera does */
float CameraControl::getCameraDirection()
{
    float ang = CamCtrl.qfps.turn;

    CamCtrl.qfps.turn = 0.0f;
    return ang;
}

/* A curve through the points of the data: solves for the points that a B-spline needs. */
void Parametrize(_CAMERA_DATA* data, _CAM_B_SPLINE* spline)
{
    int i;

    spline->num = data->num;
    if (spline->num < 2) {
        return;
    }
    float* mtx = (float*)mem_alloc(sizeof(float) * spline->num * spline->num, NULL, 0, true, 13, 16);
    float* inv = (float*)mem_alloc(sizeof(float) * spline->num * spline->num, NULL, 0, true, 13, 16);
    float* pos_x = (float*)mem_alloc(sizeof(float) * spline->num, NULL, 0, true, 13, 16);
    float* pos_y = (float*)mem_alloc(sizeof(float) * spline->num, NULL, 0, true, 13, 16);
    float* pos_z = (float*)mem_alloc(sizeof(float) * spline->num, NULL, 0, true, 13, 16);
    float* target_x = (float*)mem_alloc(sizeof(float) * spline->num, NULL, 0, true, 13, 16);
    float* target_y = (float*)mem_alloc(sizeof(float) * spline->num, NULL, 0, true, 13, 16);
    float* target_z = (float*)mem_alloc(sizeof(float) * spline->num, NULL, 0, true, 13, 16);
    float* roll = (float*)mem_alloc(sizeof(float) * spline->num, NULL, 0, true, 13, 16);
    float* fovy = (float*)mem_alloc(sizeof(float) * spline->num, NULL, 0, true, 13, 16);

    spline->order = 2;
    if (spline->num - 1 < 2) {
        spline->order = spline->num - 1;
    }
    for (i = 0; i < spline->num; i++) {
        pos_x[i] = data->pos[i].x;
        pos_y[i] = data->pos[i].y;
        pos_z[i] = data->pos[i].z;
        target_x[i] = data->target[i].x;
        target_y[i] = data->target[i].y;
        target_z[i] = data->target[i].z;
        roll[i] = data->roll[i];
        fovy[i] = data->fovy[i];
    }
    for (i = 0; i < spline->num; i++) {
        de_Boor_Cox(spline->num, NULL, i, spline->order, &mtx[i * spline->num]);
    }
    MtxNNInverse(spline->num, mtx, inv);
    MtxNNMultVecSR(spline->num, spline->num, inv, pos_x, spline->pos_x);
    MtxNNMultVecSR(spline->num, spline->num, inv, pos_y, spline->pos_y);
    MtxNNMultVecSR(spline->num, spline->num, inv, pos_z, spline->pos_z);
    MtxNNMultVecSR(spline->num, spline->num, inv, target_x, spline->target_x);
    MtxNNMultVecSR(spline->num, spline->num, inv, target_y, spline->target_y);
    MtxNNMultVecSR(spline->num, spline->num, inv, target_z, spline->target_z);
    MtxNNMultVecSR(spline->num, spline->num, inv, roll, spline->roll);
    MtxNNMultVecSR(spline->num, spline->num, inv, fovy, spline->fovy);
    Mem_free(mtx);
    Mem_free(inv);
    Mem_free(pos_x);
    Mem_free(pos_y);
    Mem_free(pos_z);
    Mem_free(target_x);
    Mem_free(target_y);
    Mem_free(target_z);
    Mem_free(roll);
    Mem_free(fovy);
}

/* The camera at the place t of the rail */
void calcSpline(_CAM_B_SPLINE* spline, CAMERA* cam, int)
{
    memset(cam, 0, sizeof(CAMERA));
    de_Boor_Cox(spline->num, NULL, spline->t, spline->order, spline->basis);
    for (int i = 0; i < spline->num; i++) {
        cam->target.x += spline->basis[i] * spline->target_x[i];
        cam->target.y += spline->basis[i] * spline->target_y[i];
        cam->target.z += spline->basis[i] * spline->target_z[i];
        cam->pos.x += spline->basis[i] * spline->pos_x[i];
        cam->pos.y += spline->basis[i] * spline->pos_y[i];
        cam->pos.z += spline->basis[i] * spline->pos_z[i];
        cam->roll += spline->basis[i] * spline->roll[i];
        cam->fovy += spline->basis[i] * spline->fovy[i];
    }
}

/* The place on the rail that is nearest to aim: between two points, or one of the points itself */
void searchRail(_CAM_B_SPLINE* spline, _CAMERA_DATA* data, tagVec* aim, u32)
{
    float min = 1.0e10f;
    int found = 0;
    int i;

    for (i = 0; i < data->num - 1; i++) {
        Vec dir;
        Vec v;
        Vec* t = data->target;
        Vec p1;
        p1.x = t[i + 1].x;
        p1.y = t[i + 1].y;
        p1.z = t[i + 1].z;
        p1.w = 1.0f;
        Vec p0;
        p0.x = t[i].x;
        p0.y = t[i].y;
        p0.z = t[i].z;
        p0.w = 1.0f;

        PSVECSubtract(&p1, &p0, &dir);
        dir.y = 0.0f;
        PSVECSubtract(aim, &p0, &v);
        v.y = 0.0f;
        float t0 = PSVECDotProduct(&dir, &v) / PSVECMag(&dir);
        PSVECSubtract(aim, &p1, &v);
        v.y = 0.0f;
        float t1 = PSVECDotProduct(&dir, &v) / PSVECMag(&dir);
        if (t0 * t1 < 0.0f) {
            dir.y = t[i + 1].y - t[i].y;
            PSVECScale(&dir, &v, t0 / PSVECMag(&dir));
            PSVECAdd(&v, &p0, &v);
            float dist = PSVECDistance(aim, &v);
            if (dist < min) {
                min = dist;
                spline->t = i + t0 / PSVECMag(&dir);
                spline->no = i;
                found = 1;
            }
        }
    }
    if (found) {
        int no = 0;
        float point_min = 1.0e10f;

        for (i = 0; i < data->num; i++) {
            Vec d;
            Vec* t = data->target;
            Vec p;
            p.x = t[i].x;
            p.y = t[i].y;
            p.z = t[i].z;
            p.w = 1.0f;

            PSVECSubtract(aim, &p, &d);
            float dist = PSVECMag(&d);
            if (dist < point_min) {
                point_min = dist;
                no = i;
            }
        }
        if (point_min < min) {
            spline->t = no;
            spline->no = no;
        }
    } else {
        float point_min = 1.0e10f;

        for (i = 0; i < data->num; i++) {
            Vec d;
            Vec* t = data->target;
            Vec p;
            p.x = t[i].x;
            p.y = t[i].y;
            p.z = t[i].z;
            p.w = 1.0f;

            PSVECSubtract(aim, &p, &d);
            float dist = PSVECMag(&d);
            if (dist < point_min) {
                point_min = dist;
                spline->t = i;
                spline->no = i;
            }
        }
    }
}

void CameraControl::startPushObject()
{
    now_camera = new (work) CameraPushObject;
    mode = CAM_MODE_PUSH;
    AreaCheckOnOff(0);
}

void CameraControl::endPushObject()
{
    delete now_camera;
    Comeback(0);
}

void CameraControl::StartLookDownEm(cEm* em)
{
    cParts* parts[2];
    Vec v;

    parts[0] = pPL->getPartsPtr(0x20);
    parts[1] = pPL->getPartsPtr(0x21);
    PSVECAdd(&parts[0]->world, &parts[1]->world, &v);
    PSVECScale(&v, &v, 0.5f);
    now_camera = new (work) CameraLookDownEm(em, &v);
    mode = CAM_MODE_LOOK_DOWN;
    AreaCheckOnOff(0);
    STA_OFF(STATUS_FLAG_06);
}

void CameraControl::EndLookDownEm()
{
    delete now_camera;
    Comeback(0);
    STA_ON(STATUS_FLAG_06);
}

void CameraControl::startScope(tagVec* pos, tagVec* target)
{
    if (STA_CK(STATUS_FLAG_19)) {
        return;
    }
    STA_ON(STATUS_FLAG_19);
    STA_ON(STATUS_FLAG_10);
    now_camera = new (work) CameraScope(pos, target);
    mode = CAM_MODE_SCOPE;
    DPF_ON(DISP_FLAG_01);
    AreaCheckOnOff(0);
}

void CameraControl::endScope()
{
    if (!STA_CK(STATUS_FLAG_19)) {
        return;
    }
    STA_OFF(STATUS_FLAG_19);
    STA_OFF(STATUS_FLAG_10);
    DPF_OFF(DISP_FLAG_01);
    delete now_camera;
    Comeback(0);
}

/* The line of the shot through the scope */
void CameraControl::getTrajectory(tagVec* pos, tagVec* target)
{
    if (STA_CK(STATUS_FLAG_19)) {
        cCamera* cam = now_camera;

        *pos = cam->pos;
        *target = cam->target;
    }
}

void CameraControl::saveScopeParam()
{
    ((CameraScope*)now_camera)->getParam(scope_param[0], scope_param[1]);
    ((CameraScope*)now_camera)->id.save(NULL);
}

void CameraControl::loadScopeParam()
{
    ((CameraScope*)now_camera)->setParam(scope_param[0], scope_param[1]);
    ((CameraScope*)now_camera)->id.load(NULL);
}

void CameraControl::SetBinocularRange(float a, float b, float c, float d)
{
    ((CameraBinocular*)now_camera)->setRange(a, b, c, d);
}

void CameraControl::HoldBinocular(u32 id0, u32 id1, tagVec* pos, tagVec* target)
{
    STA_ON(STATUS_FLAG_15);
    STA_ON(STATUS_FLAG_10);
    now_camera = new (work) CameraBinocular(pos, target, id0, id1);
    mode = CAM_MODE_BINOCULAR;
    DPF_ON(DISP_FLAG_01);
    AreaCheckOnOff(0);
}

void CameraControl::LowerBinocular()
{
    STA_OFF(STATUS_FLAG_15);
    STA_OFF(STATUS_FLAG_10);
    DPF_OFF(DISP_FLAG_01);
    delete now_camera;
    Comeback(0);
}

void CameraControl::GetBinocularIDAddr(u32& id0, u32& id1)
{
    id0 = ((CameraBinocular*)now_camera)->tex_adr;
    id1 = ((CameraBinocular*)now_camera)->id_adr;
}

void CameraControl::MotionSet(u32 data, float frame, int count)
{
    flag |= CAM_FLAG_MOTION | CAM_FLAG_AREA_OFF;
    STA_ON(STATUS_FLAG_43);
    CameraMotion* motion = new (work) CameraMotion((void*)data, 0, 0, frame);
    now_camera = motion;
    motion->base = NULL;
    mode = CAM_MODE_MOTION;
    interpolation.set(count, pG->camera.point);
}

bool CameraControl::IsMotionSet()
{
    return ckFlag(CAM_FLAG_MOTION);
}

bool CameraControl::IsMotionEnd()
{
    if (mode != CAM_MODE_MOTION) {
        return true;
    }
    return ((CameraMotion*)now_camera)->is_end == 1;
}

void CameraControl::setMotionBaseMatPtr(Mtx* m)
{
    ((CameraMotion*)now_camera)->base = m;
}

void CameraControl::clearAttachCamera()
{
    attach_num = 0;
    now_model = NULL;
    for (int i = 0; i < ATTACH_MAX; i++) {
        attach_model[i] = NULL;
        attach_camera[i] = NULL;
    }
}

void CameraControl::registAttachCamera(ATTACH_CAMERA* cam, cModel* model)
{
    for (int i = 0; i < ATTACH_MAX; i++) {
        if (model == attach_model[i]) {
            attach_camera[i] = cam;
            return;
        }
    }
    for (int j = 0; j < ATTACH_MAX; j++) {
        if (attach_model[j] == NULL) {
            attach_num++;
            attach_model[j] = model;
            attach_camera[j] = cam;
            return;
        }
    }
}

void CameraControl::deleteAttachCamera(ATTACH_CAMERA* cam, cModel* model)
{
    for (int i = 0; i < ATTACH_MAX; i++) {
        if (model == attach_model[i] && cam == attach_camera[i]) {
            attach_num--;
            attach_model[i] = NULL;
            attach_camera[i] = NULL;
            return;
        }
    }
}

/* The model itself when it has a camera; NULL asks for any. */
cModel* CameraControl::getAttachModel(cModel* model)
{
    int i;

    if (model == NULL) {
    for (i = 0; i < ATTACH_MAX; i++) {
        if (attach_model[i]) {
            return attach_model[i];
        }
    }
    } else {
    for (i = 0; i < ATTACH_MAX; i++) {
        if (model == attach_model[i]) {
            return model;
        }
    }
    }
    return NULL;
}

ATTACH_CAMERA* CameraControl::getAttachCamera(cModel* model)
{
    int i;

    if (model == NULL) {
    for (i = 0; i < ATTACH_MAX; i++) {
        if (attach_model[i]) {
            return attach_camera[i];
        }
    }
    } else {
    for (i = 0; i < ATTACH_MAX; i++) {
        if (model == attach_model[i]) {
            return attach_camera[i];
        }
    }
    }
    return NULL;
}

/* Takes the camera that the motion of a model moves, as long as there is one. */
void CameraControl::checkAttachCamera()
{
    static int attach_frame;
    cModel* models[ATTACH_MAX];
    cModel* model = NULL;

    memset(models, 0, sizeof(models));
    if (STA_CK(STATUS_FLAG_19) || (state & CAM_STATE_CUT)) {
        return;
    }
    switch (attach_num) {
    case 0:
        break;
    case 1:
        model = getAttachModel(NULL);
        break;
    default:
        for (int i = 0; i < 2; i++) {
            model = getAttachModel(models[i]);
            if (model) {
                break;
            }
        }
        break;
    }
    if (model) {
        ATTACH_CAMERA* cam = getAttachCamera(model);

        if (now_model != model) {
            flag |= CAM_FLAG_AREA_OFF;
            interpolation.set(cam->hokan_time, pG->camera.point);
            mode = CAM_MODE_ATTACH;
            delete now_camera;
            now_camera = new (work) CameraAttachedToMotion(model);
            now_camera->pos = pG->camera.pos;
            now_camera->target = pG->camera.target;
            now_camera->roll = pG->camera.roll;
            now_camera->fovy = pG->camera.fovy;
        }
        attach_frame = cam->hokan_time;
    } else if (now_model) {
        flag = CAM_FLAG_RESET;
        interpolation.set(attach_frame, pG->camera.point);
    }
    now_model = model;
}

void CameraControl::startBattery(Mtx m, int no, bool on)
{
    now_camera = new (work) CameraBattery(m, no, on);
    mode = CAM_MODE_BATTERY;
    AreaCheckOnOff(0);
}

void CameraControl::endBattery()
{
    delete now_camera;
    Comeback(0);
}

int cameraDataVersion(char* id)
{
    if (strncmp(id, "B404", 4) == 0) {
        return 4;
    }
    if (strncmp(id, "B403", 4) == 0) {
        return 3;
    }
    if (strncmp(id, "B402", 4) == 0) {
        return 2;
    }
    if (strncmp(id, "B401", 4) == 0) {
        return 1;
    }
    if (strncmp(id, "B400", 4) == 0) {
        return 0;
    }
    if (strncmp(id, "EMPT", 4) == 0) {
        return -1;
    }
    return -1;
}
