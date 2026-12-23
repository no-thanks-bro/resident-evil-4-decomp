#include "cam_ctrl.h"
#include "angle.h"
#include "at_check.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_app.h"
#include "em.h"
#include "espgen42.h"
#include "global.h"
#include "include_asm.h"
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

extern Vec aim_ofs;
extern const f32 smooth_tbl[9];

CameraControl CamCtrl;

int isInQuad(Vec* pos, CUT_AREA* area);
static int isInPolygon(Vec* pos, CUT_AREA* area);
void calcSpline(_CAM_B_SPLINE* spline, CAMERA* cam, int);
int keepOffHead(Mtx m, Vec* pos);

#define LimitAngle(ang)      \
    while ((ang) >= PI) {    \
        (ang) -= PI_X_2;     \
    }                        \
    while ((ang) < -PI) {    \
        (ang) += PI_X_2;     \
    }

CameraControl::CameraControl()
{
}

INCLUDE_ASM(HermiteExport__13CameraControlP12_CAMERA_DATAPUc);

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

INCLUDE_ASM(calcAddr__13CameraControlPUc);

void CameraControl::RoomDataRead(u8* data)
{
    pG->room_camera = calcAddr(data);
    file = pG->room_camera;
}

void CameraControl::CoreDataRead(u8* data)
{
    pG->core_camera = calcAddr(data);
}

INCLUDE_ASM(cameraHitCheck__FP6tagVecT0G6tagVecT2);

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

int isAreaOn(CUT_AREA* area, u8 attr, u8 player)
{
    if ((area->on & 1) && (area->attr & attr) && (area->player & player)) {
        return 1;
    }
    return 0;
}

int isInArea(Vec* pos, CUT_AREA* area, f32 ang)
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

INCLUDE_ASM(isInQuad__FP6tagVecP8CUT_AREA);

/* Counts the edges on one side of the place; an odd number means inside. */
static int isInPolygon(Vec* pos, CUT_AREA* area)
{
    CAM_VEC* p[2];
    f32 y = pos->y + 100.0f;

    if (y < area->bottom) {
        return 0;
    }
    if (y >= area->bottom + area->height) {
        return 0;
    }
    f32 a = 1.0f;
    f32 c = pos->x - a * pos->z;
    int cnt = 0;
    for (int i = 0; i < area->point_num; i++) {
        f32 x;
        f32 z;
        f32 x0;
        f32 x1;
        f32 z0;
        f32 z1;
        int x_rev;
        int z_rev;

        p[0] = &area->point[i];
        p[1] = &area->point[(i + 1) % area->point_num];
        f32 dz = p[1]->z - p[0]->z;
        f32 dx = p[1]->x - p[0]->x;
        if (dz != 0.0f) {
            f32 b = dx / dz;
            f32 d = p[0]->x - b * p[0]->z;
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

INCLUDE_ASM(areaHitCheck__13CameraControl);

INCLUDE_ASM(roomInit__13CameraControl);

void CameraControl::Check()
{
    if (STA_CK(STATUS_FLAG_0D) || !(field_0x28 & 1) || (field_0x28 & 4)) {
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
    if (pPL->motion.field_0xe4 && pPL->motion.field_0xe4->type) {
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

INCLUDE_ASM(Move__13CameraControl);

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
        if (data->field_0x03 & 1) {
            Vec ofs;

            ofs.x = data->field_0x04;
            ofs.y = data->field_0x08;
            ofs.z = data->field_0x0c;
            PSVECAdd(&pPL->pos, &ofs, &aim);
        } else {
            PSVECAdd(&pPL->pos, &aim_ofs, &aim);
        }
        break;
    }
}

f32 CameraControl::getCameraPitch()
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
        f32 a = 1.0f / (f32)cnt;
        f32 b = 1.0f - a;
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

INCLUDE_ASM(keepOffHead__FPA3_fP6tagVec);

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
        PSVECAdd(&point.pos, &pG->field_0x7e80, &point.pos);
        PSVECAdd(&point.target, &pG->field_0x7e80, &point.target);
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
        CamSmth.start(smooth_tbl[0]);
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
        CamSmth.start(smooth_tbl[1]);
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
        CamSmth.start(smooth_tbl[1]);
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

INCLUDE_ASM(r0_RailBehind__13CameraControl);

INCLUDE_ASM(r0_Free__13CameraControl);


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
f32 CameraControl::getCameraDirection()
{
    f32 ang = CamCtrl.qfps.turn;

    CamCtrl.qfps.turn = 0.0f;
    return ang;
}

INCLUDE_ASM(Parametrize__FP12_CAMERA_DATAP13_CAM_B_SPLINE);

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

INCLUDE_ASM(searchRail__FP13_CAM_B_SPLINEP12_CAMERA_DATAP6tagVecUi);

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
    ((CameraScope*)now_camera)->field_0x1d0.save(NULL);
}

void CameraControl::loadScopeParam()
{
    ((CameraScope*)now_camera)->setParam(scope_param[0], scope_param[1]);
    ((CameraScope*)now_camera)->field_0x1d0.load(NULL);
}

void CameraControl::SetBinocularRange(f32 a, f32 b, f32 c, f32 d)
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
    id0 = ((CameraBinocular*)now_camera)->field_0x250;
    id1 = ((CameraBinocular*)now_camera)->field_0x254;
}

void CameraControl::MotionSet(u32 data, f32 frame, int count)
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

INCLUDE_ASM(getAttachModel__13CameraControlP6cModel);

INCLUDE_ASM(getAttachCamera__13CameraControlP6cModel);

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
            interpolation.set(cam->field_0xc4, pG->camera.point);
            mode = CAM_MODE_ATTACH;
            delete now_camera;
            now_camera = new (work) CameraAttachedToMotion(model);
            now_camera->pos = pG->camera.pos;
            now_camera->target = pG->camera.target;
            now_camera->roll = pG->camera.roll;
            now_camera->fovy = pG->camera.fovy;
        }
        attach_frame = cam->field_0xc4;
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
