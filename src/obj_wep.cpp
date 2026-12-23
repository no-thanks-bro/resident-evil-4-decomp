#include "obj_wep.h"
#include "new.h"
#include "atari.h"
#include "at_check.h"
#include "at_eff_info.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em.h"
#include "em_atck.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "global.h"
#include "item.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "player.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "vu0math.h"

#define LASER_MIN_LEN 500.0f

/* The mark of the laser grows with its distance from the camera. */
static f32 mark_len = 8000.0f;
static f32 mark_max = 3.0f;
static f32 mark_min = 0.8f;

static f32 line_len = 8000.0f;

static void LaserMarkSet(tagVec* start, tagVec* pos);

cObjWep::cObjWep()
{
    field_0x418 = 0;
    field_0x419 = 0;
    atari_info.off();
    light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
    motion.data = NULL;
    be_flag |= 0x2000000;
    field_0x3f4 = 0;
    field_0x3f0 = 0;
    field_0x410 = NULL;
    field_0x41c = 0;
    field_0x418 = 0x1C;
}

void cObjWep::move()
{
    switch (field_0x416) {
    case 1:
        moveReady();
        break;
    case 2:
        moveSet();
        break;
    case 3:
        moveFire();
        break;
    case 4:
        moveDown();
        break;
    case 5:
        moveReload();
        break;
    case 6:
        moveDrop();
        break;
    }
    moveAll();
    if (!ckFlag(4) || !ckFlag(8) || !ckFlag(0x10) ||
        (field_0x410 && (!field_0x410->isTrans() || DPF_CK(DISP_FLAG_01)))) {
        be_flag &= ~2;
    } else {
        be_flag |= 2;
    }
    if (field_0x410) {
        field_0x188 = field_0x410->field_0x188;
        field_0x18c = field_0x410->field_0x18c;
    }
    field_0x157 = 4;
    if (pG->room_no == 0x513 || pG->room_no == 0x321 || pG->room_no == 0x519) {
        field_0x155 = pPL->field_0x155;
    }
    if (motion.data) {
        MotionMove(this, NULL);
    } else {
        matUpdate();
    }
    if (field_0x418 & 1) {
        drawLaserSight(true, false, false);
    }
    field_0x418 &= ~2;
    if (ckFlag(1)) {
        field_0x418 |= 2;
    }
    field_0x418 &= ~1;
}

void cObjWep::setDisp(int no, bool on)
{
    if (on == true) {
        switch (no) {
        case 0:
            field_0x418 |= 4;
            break;
        case 1:
            field_0x418 |= 8;
            break;
        case 2:
            field_0x418 |= 0x10;
            break;
        }
    } else {
        switch (no) {
        case 0:
            field_0x418 &= ~4;
            break;
        case 1:
            field_0x418 &= ~8;
            break;
        case 2:
            field_0x418 &= ~0x10;
            break;
        }
    }
}

void cObjWep::parentSet(const cModel* model, u32 parts_no, tagVec* pos, tagVec* ang)
{
    field_0x410 = (cModel*)model;
    parts->parent = model->getPartsPtr(parts_no);
    parts->pos = *pos;
    parts->ang = *ang;
}

void cObjWep::parentRelease()
{
    pos = parts->parent->world;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    parts->parent = this;
    parts->pos.x = 0.0f;
    parts->pos.y = 0.0f;
    parts->pos.z = 0.0f;
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    field_0x410 = NULL;
}

void cObjWep::endReload(int cancel)
{
    resetMotion();
    if (cancel == 0) {
        ItemMgr.reload();
    }
}

void cObjWep::resetMotion()
{
    u32 data;

    if (ItemMgr.bulletNum() == 0 && field_0x3f4) {
        data = field_0x3f4;
    } else if (field_0x3f0) {
        data = field_0x3f0;
    } else {
        data = 0;
    }
    if (data) {
        motionSet(data, 0, 0, 1, 0);
        motionMove();
    }
    if (field_0x41c) {
        SndStop(field_0x41c, 0);
    }
    setMode(0);
    motion.field_0xd8 = 1.0f;
}

void cObjWep::trigger()
{
    ItemMgr.trigger();
}

int cObjWep::bulletNum()
{
    return ItemMgr.bulletNumCurrent() != 0;
}

int cObjWep::reloadable()
{
    return ItemMgr.reloadable();
}

/* line: with the line itself, not only the mark at its end; keep: from the places of the last call */
void cObjWep::drawLaserSight(bool line, bool keep, bool thick)
{
    static Vec start;
    static Vec target;
    static int hit;

    if (!keep) {
        u32 attr;
        int kind;
        f32 len;

        hit = 0;
        partsWorldCalc();
        getMarkerPos(start, target);
        kind = GetWepTargetPos(&start, &target, 0, pG->field_0x7ee2, &field_0x430, &attr);
        if (field_0x430 && field_0x430->checkStatus(EM_STATUS_A)) {
            hit = 1;
        }
        len = SquareDistance(&target, &start);
        switch (kind) {
        case 1: {
            f32 dist = SquareDistance(&start, &target);
            AtEffInfo* info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)EatGetEffectType(attr));
            if (info && (info->field_0x00 & 2) && dist < 20000.0f * 20000.0f) {
                hit = 1;
            }
            break;
        }
        case 2:
            if (line && len > LASER_MIN_LEN * LASER_MIN_LEN) {
                LaserMarkSet(&start, &target);
            }
            break;
        }
        if (len < LASER_MIN_LEN * LASER_MIN_LEN) {
            return;
        }
        Vec d;
        PSVECSubtract(&target, &start, &d);
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, LASER_MIN_LEN);
        PSVECAdd(&start, &d, &start);
    }
    if (line) {
        f32 width;
        if (pG->room_no == 0x22C || pG->room_no == 0x228 || thick == true) {
            width = 3.0f;
        } else {
            width = 1.0f;
        }
        EspDrawLaserLine(start, target, width);
        if (pG->room_no == 0x22C || pG->room_no == 0x228 || thick == true) {
            EspDrawLaserLine(start, target, width);
        }
    }
    if (hit) {
        STA_ON(STATUS_FLAG_40);
    }
    field_0x420 = target;
}

static void LaserMarkSet(tagVec* start, tagVec* pos)
{
    cEsp* esp;

    if (EspEstSetSelect(0, 0x50, 0, &esp, 1) == 1) {
        Vec d;
        PSVECSubtract(&pG->camera.pos, (Vec*)pos, &d);
        f32 dist = PSVECMag(&d);
        f32 scale;
        f32 max;
        if (STA_CK(STATUS_FLAG_66) || pG->room_no == 0x22C || pG->room_no == 0x228) {
            scale = dist * (1.0f / 3000.0f) + 1.0f;
            max = 6.0f;
        } else {
            scale = dist * (1.0f / mark_len) + mark_min;
            max = mark_max;
        }
        if (scale > max) {
            scale = max;
        }
        esp->pos = *pos;
        esp->width *= scale;
        esp->height *= scale;
        if (STA_CK(STATUS_FLAG_3F)) {
            esp->blend = 0;
        }
    }
}

/* Weapons with a scope: the camera gives the line. */
inline bool IsScope()
{
    switch (pG->field_0x7ee2) {
    default:
        return false;
    case 9:
    case 10:
    case 13:
        return true;
    case 14:
        return pG->field_0x7ee3 == 1;
    }
}

void cObjWep::getMarkerPos(tagVec& start, tagVec& target)
{
    /* where the laser leaves the weapon */
    struct MARKER {
        Vec pos;
    };
    static const MARKER marker[] = {
        { 500.0f, 0.0f, 0.0f },    /* 0x00 */
        { 262.0f, -24.0f, 32.0f },
        { 228.0f, -24.0f, 29.0f },
        { 156.0f, -6.0f, 90.0f },
        { 231.0f, -24.0f, 30.5f },
        { 378.5f, -1.7f, 61.7f },
        { 192.0f, -24.0f, 134.0f },
        { -116.0f, -21.0f, 32.0f },
        { -129.0f, -23.0f, 62.0f },    /* 0x08 */
        { 228.0f, -24.0f, 29.0f },
        { 228.0f, -24.0f, 29.0f },
        { 206.0f, -24.0f, 33.4f },
        { 4.0f, -24.0f, 85.0f },
        { 265.7f, 130.0f, 73.3f },
        { -97.0f, 7.0f, -18.0f },
        { 87.70001f, -23.1f, 72.6f },
        { 500.0f, 0.0f, 0.0f },    /* 0x10 */
        { 225.6f, -24.0f, 40.1f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },    /* 0x18 */
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { -400.0f, -6.2f, 163.7f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },    /* 0x20 */
        { -300.0f, -21.0f, 33.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },    /* 0x28 */
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { 500.0f, 0.0f, 0.0f },
        { -57.299988f, 0.0f, 46.8f },
        { 500.0f, 0.0f, 0.0f },
        { -12.0f, 28.0f, 134.0f },    /* 0x30 */
    };

    if (IsScope()) {
        CamCtrl.getTrajectory(&start, &target);
    } else {
        int no;
        if (pG->field_0x7ee2 == 0xE || pG->field_0x7ee2 == 0x2E) {
            no = 1;
        } else {
            no = 0;
        }
        cParts* p = getPartsPtr(no);
        Vec v;
        PSMTXMultVec(p->field_0x10, &marker[pG->field_0x7ee2].pos, (Vec*)&start);
        v.x = pG->field_0x7ee2 == 0x1C ? 50000.0f : -50000.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        PSMTXMultVecSR(p->field_0x10, &v, &v);
        PSVECAdd(&v, (Vec*)&start, (Vec*)&target);
    }
}

void cObjWep::interrupt()
{
    setDisp(1, true);
    setDisp(2, true);
    be_flag |= 2;
    if (field_0x416 == 5) {
        endReload(0);
    }
    atari_info.offOba();
    resetMotion();
    MotionBlendOff(this);
}

int cObjHand::keyKamae()
{
    if (STA_CK(STATUS_FLAG_68)) {
        return cObjWep::keyKamae();
    }
    return 0;
}

static void DrawLine3d(const tagVec* a, const tagVec* b, Mtx mtx, u32 color, u32 blend)
{
    if (blend == 0) {
        GXSetBlendMode(1, 1, 0, 0);
    } else {
        GXSetBlendMode(1, 1, 1, 0);
    }
    CameraCurrentProjection();
    GXSetCullMode(0);
    if ((color >> 24) == 0xFE) {
        GXSetZMode(false, 3, true);
    } else {
        GXSetZMode(true, 3, true);
    }
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);

    u8 red = color >> 16;
    u8 green = color >> 8;
    u8 blue = color;
    u8 alpha = 0xFF;
    Vec end = *b;
    Vec d;
    PSVECSubtract((Vec*)b, (Vec*)a, &d);
    f32 len = PSVECMag(&d);
    if (len > line_len) {
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, line_len);
        PSVECAdd((Vec*)a, &d, &end);
        len = line_len;
    }
    f32 rate = 1.0f - len / line_len;
    GXBegin(0xB0, 0, 2);
    EmGXPosition3f32(a->x, a->y, a->z);
    EmGXColor4u8(red, green, blue, alpha);
    EmGXPosition3f32(end.x, end.y, end.z);
    EmGXColor4u8((u8)(red * rate), (u8)(green * rate), (u8)(blue * rate), (u8)(alpha * rate));
    GXEnd();
}

void Draw_line3d_222(const tagVec& a, const tagVec& b, u32 color, u32 blend)
{
    DrawLine3d(&a, &b, pG->camera.view, color, blend);
}
