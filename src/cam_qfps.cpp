#include "cam_qfps.h"
#include "include_asm.h"
#include "cam_ctrl.h"
#include "global.h"
#include "libc.h"
#include "math.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "vu0math.h"

/* Behind the places for each way of standing: those of the area, and those for the way from one to the other */
enum { READY_NUM = 15, READY_AREA = 15, READY_BLEND, TRANS_NUM = 5, TRANS_AREA = 5, TRANS_BLEND };

/* The start of an area where the camera changes */
struct CUT_AREA {
    u8 field_0x00[8];
    u8 player; /* 0x08: for whom, one bit each; 0x2 = Ashley */
};

extern QFPS_OFFSET g_readyOfs[17][2][3];
extern QFPS_OFFSET g_transOfs[7][2][3];
extern f32 up_back;      /* the player goes up: the camera so far behind him */
extern f32 up_height;    /* and so much lower */
extern f32 turn_right;   /* how far the view turns */
extern f32 turn_left;
extern f32 stick_max;
extern f32 slope_ratio;  /* how much of the slope the camera follows, from frame to frame */
extern f32 slope_smooth;
extern f32 down_height;
extern f32 near_rate;

#define GetAxis(m, no, v)  \
    {                      \
        (v).x = (m)[no][0]; \
        (v).y = (m)[no][1]; \
        (v).z = (m)[no][2]; \
    }
#define GetTrans(m, v) GetAxis(m, 3, v)

inline void SetMatrix(Mtx m, Vec& x, Vec& y, Vec& z, Vec& pos)
{
    m[0][0] = x.x;
    m[0][1] = x.y;
    m[0][2] = x.z;
    m[0][3] = 0.0f;
    m[1][0] = y.x;
    m[1][1] = y.y;
    m[1][2] = y.z;
    m[1][3] = 0.0f;
    m[2][0] = z.x;
    m[2][1] = z.y;
    m[2][2] = z.z;
    m[2][3] = 0.0f;
    m[3][0] = pos.x;
    m[3][1] = pos.y;
    m[3][2] = pos.z;
    m[3][3] = 1.0f;
}

void CameraQuasiFPS::LRinfo(void* info)
{
    field_0x1a4 = (s32)info;
}

int CameraQuasiFPS::LRcheck()
{
    return 0;
}

/* The right stick turns the view, or the weapon the player aims with does. */
void CameraQuasiFPS::calcDepressionRatio()
{
    cPlayer* pl = pPL;

    if (pl->isKamae()) {
        depression = pl->field_0x958->getPitch();
        turn = 0.0f;
        return;
    }
    if ((f32)Key.substick_x != 0.0f || (f32)Key.substick_y != 0.0f) {
        if (pSys->field_0x00 & 0x80000000) {
            depression = -((f32)Key.substick_y / stick_max);
        } else {
            depression = (f32)Key.substick_y / stick_max;
        }
        depression = depression < -1.0f ? -1.0f : (depression > 1.0f ? 1.0f : depression);
        f32 x = -(f32)Key.substick_x / stick_max;
        if (x < 0.0f) {
            turn = turn_right * x;
        } else {
            turn = turn_left * x;
        }
    } else {
        depression *= 0.9f;
        turn *= 0.9f;
    }
}

void CameraQuasiFPS::setPlayerLocation(Mtx m, tagVec* normal)
{
    PSMTXCopy(m, player_mtx);
    field_0x210 = normal;
}

/* The matrix the places of the camera are measured from: that of the player, on a slope inclined with him. */
void CameraQuasiFPS::calcBaseMatrix(Mtx m)
{
    cPlayer* pl = pPL;
    Vec x;
    Vec y;
    Vec z;
    Vec pos;

    look_cnt++;
    if (look_cnt > look_time) {
        look_cnt = look_time;
        flag |= 1;
    } else {
        GetTrans(player_mtx, x);
        PSVECSubtract(&look_pos, &x, &y);
        z.x = 0.0f;
        z.y = Vu0Atan2f(y.x, y.z);
        z.z = 0.0f;
        RotMatrix(m, z);
        TransMatrix(m, x);
    }
    if (flag & 1) {
        PSMTXCopy(player_mtx, m);
    }
    if (field_0x1b0.x != 0.0f || field_0x1b0.y != 0.0f || field_0x1b0.z != 0.0f) {
        PSMTXMultVec(m, &field_0x1b0, &x);
        TransMatrix(m, x);
        memset(&field_0x1b0, 0, sizeof(Vec));
    }
    if (field_0x1c0.x != 0.0f || field_0x1c0.y != 0.0f || field_0x1c0.z != 0.0f) {
        GetAxis(m, 1, y);
        GetTrans(m, pos);
        PSVECCrossProduct(&y, &field_0x1c0, &x);
        if (x.x == 0.0f && x.y == 0.0f && x.z == 0.0f) {
            x.x = x.y = x.z = 0.0f;
        } else {
            PSVECNormalize(&x, &x);
        }
        PSVECCrossProduct(&x, &y, &z);
        SetMatrix(m, x, y, z, pos);
        memset(&field_0x1c0, 0, sizeof(Vec));
    }
    if (!pl->isKamae() && field_0x210 && !STA_CK(STATUS_FLAG_0D)) {
        Vec normal;
        Vec up = { 0.0f, 1.0f, 0.0f };

        normal = *field_0x210;
        slope_ratio = slope_smooth * slope_ratio + (1.0f - slope_smooth) * floor_ratio;
        VecInternalDivisionAngle(up, slope_ratio, normal, 1.0f - slope_ratio, y);
        GetAxis(m, 0, x);
        GetTrans(m, pos);
        PSVECCrossProduct(&x, &y, &z);
        PSVECCrossProduct(&y, &z, &x);
        switch (PlGetStatus()) {
        case 0x4000:
            pos.y -= down_height;
            break;
        case 0x8000: {
            Vec v;
            f32 back = up_back;
            f32 height = up_height;

            PSVECScale(&z, &v, back);
            PSVECSubtract(&pos, &v, &pos);
            pos.y -= height;
            break;
        }
        }
        SetMatrix(m, x, y, z, pos);
    }
}

/* 0, 1: the player aims; 2, 3: he does not; the odd ones are the left side. */
int CameraQuasiFPS::checkFBLR()
{
    cPlayer* pl = pPL;
    int no;

    if (STA_CK(STATUS_FLAG_68)) {
        return 0;
    }
    if (!pl->isKamae()) {
        no = LRcheck() ? 3 : 2;
    } else {
        no = LRcheck() ? 1 : 0;
    }
    return no;
}

void CameraQuasiFPS::setBlendCount(int count)
{
    flag |= 4;
    field_0x264 = field_0x268 = count;
}

void CameraQuasiFPS::setFloorRatio(f32 ratio)
{
    floor_ratio = ratio;
}

void CameraQuasiFPS::checkCameraType()
{
    if (SubCharGetStatus() & 0x20000000) {
        player_type = 1;
    } else {
        switch (pG->field_0x7eea) {
        case 1:
            player_type = 2;
            break;
        case 2:
            player_type = 3;
            break;
        case 4:
            player_type = 4;
            break;
        case 5:
            player_type = 5;
            break;
        case 0:
        case 3:
        default:
            player_type = 0;
            break;
        }
    }
    move_offset = move_tbl[player_type];
    switch (player_type) {
    case 0:
    case 2:
        switch (PlGetWeaponNo()) {
        case 8:
        case 11:
            switch (pG->field_0x7ee3) {
            case 0:
            case 1:
                offset_type = 1;
                break;
            default:
                offset_type = 0;
                break;
            }
            break;
        default:
            offset_type = 0;
            break;
        case 19:
        case 22:
        case 23:
        case 25:
        case 31:
        case 32:
            offset_type = 2;
            break;
        case 14:
        case 15:
        case 46:
            offset_type = 3;
            break;
        case 13:
        case 16:
            offset_type = 1;
            break;
        }
        break;
    case 1:
        offset_type = 4;
        break;
    case 3:
        switch (PlGetWeaponNo()) {
        default:
            offset_type = 5;
            break;
        case 11:
            switch (pG->field_0x7ee3) {
            case 0:
            case 1:
                offset_type = 6;
                break;
            default:
                offset_type = 5;
                break;
            }
            break;
        case 19:
        case 22:
        case 23:
            offset_type = 7;
            break;
        case 48:
            offset_type = 8;
            break;
        }
        break;
    case 4:
        if (STA_CK(STATUS_FLAG_68)) {
            offset_type = 11;
        } else if (PlGetWeaponNo() == 16) {
            offset_type = 10;
        } else {
            offset_type = 9;
        }
        break;
    case 5:
        PlGetWeaponNo();
        offset_type = 13;
        break;
    }
    offset = offset_tbl[offset_type];
}

void CameraQuasiFPS::calcOffset(QFPS_OFFSET* out)
{
    Vec eye;
    Vec target;
    Vec pos;
    Vec up;
    QFPS_OFFSET ofs[3];

    if (!(flag & 8)) {
        if (--field_0x268 > 0) {
            field_0x260 = (f32)field_0x268 / (f32)field_0x264;
        } else {
            flag &= ~4;
            field_0x260 = 0.0f;
        }
    }
    if (flag & 4) {
        f32 a = field_0x260;
        f32 b = 1.0f - a;

        for (int i = 0; i < 3; i++) {
            VecLinearCombination(old_ofs[i].field_0x00, a, now_ofs[i].field_0x00, b, ofs[i].field_0x00);
            VecLinearCombination(old_ofs[i].field_0x20, a, now_ofs[i].field_0x20, b, ofs[i].field_0x20);
            VecLinearCombination(old_ofs[i].field_0x10, a, now_ofs[i].field_0x10, b, ofs[i].field_0x10);
            ofs[i].field_0x30 = a * old_ofs[i].field_0x30 + b * now_ofs[i].field_0x30;
            ofs[i].field_0x34 = a * old_ofs[i].field_0x34 + b * now_ofs[i].field_0x34;
        }
    } else {
        for (int i = 0; i < 3; i++) {
            ofs[i] = now_ofs[i];
        }
    }
    switch (PlGetStatus()) {
    case 0x4000:
        break;
    case 0x8000:
        for (int i = 0; i < 3; i++) {
            ofs[i].field_0x10.y -= up_height * 0.5f;
            ofs[i].field_0x10.z += up_back;
        }
        break;
    }
    if (depression == 0.0f) {
        eye = ofs[1].field_0x00;
        target = ofs[1].field_0x10;
        up = ofs[1].field_0x20;
        pos = eye;
    } else if (depression > 0.0f) {
        f32 a = depression;
        f32 b = 1.0f - a;

        VecLinearCombination(ofs[0].field_0x00, a, ofs[1].field_0x00, b, eye);
        VecLinearCombination(ofs[0].field_0x20, a, ofs[1].field_0x20, b, up);
        VecLinearCombination(ofs[0].field_0x10, a, ofs[1].field_0x10, b, target);
        pos = eye;
    } else if (depression < 0.0f) {
        f32 a = -depression;
        f32 b = 1.0f - a;

        VecLinearCombination(ofs[2].field_0x00, a, ofs[1].field_0x00, b, eye);
        VecLinearCombination(ofs[2].field_0x20, a, ofs[1].field_0x20, b, up);
        VecLinearCombination(ofs[2].field_0x10, a, ofs[1].field_0x10, b, target);
        pos = eye;
    }
    out->field_0x00 = pos;
    out->field_0x10 = target;
    out->field_0x20 = up;
    out->field_0x30 = ofs[1].field_0x30;
    out->field_0x34 = ofs[1].field_0x34;
    if (turn != 0.0f) {
        Mtx m;

        PSMTXRotRad(m, 'y', turn);
        PSMTXMultVecSR(m, &out->field_0x00, &out->field_0x00);
        PSMTXMultVecSR(m, &out->field_0x10, &out->field_0x10);
        PSMTXMultVecSR(m, &out->field_0x20, &out->field_0x20);
    }
}

INCLUDE_ASM(hitCheck__14CameraQuasiFPSPA3_fP11QFPS_OFFSETP12CAMERA_POINT);

void CameraQuasiFPS::setBlendData(QFPS_OFFSET (*ready)[2][3], QFPS_OFFSET (*trans)[2][3])
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            g_readyOfs[READY_BLEND][i][j] = (*ready)[i][j];
            g_transOfs[TRANS_BLEND][i][j] = (*trans)[i][j];
        }
    }
}

/* The places of the camera that the room has for this area; the others stay the usual ones. */
void CameraQuasiFPS::setAreaData(_CAMERA_DATA* data)
{
    int no = 0;
    int i;
    int j;

    if (data == NULL) {
        return;
    }
    g_readyOfs[READY_AREA] = g_readyOfs[0];
    g_transOfs[TRANS_AREA] = g_transOfs[0];
    floor_ratio = data->field_0x14;
    if (data->field_0x20 == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++, no++) {
            if (i < 2) {
                QFPS_OFFSET* ofs = &g_readyOfs[READY_AREA][i][j];
                if (data->field_0x03 & 0x30) {
                    ofs->field_0x00 = ((Vec*)data->field_0x24)[no];
                    ofs->field_0x20 = ((Vec*)data->field_0x28)[no];
                    ofs->field_0x30 = ((f32*)data->field_0x2c)[no];
                    ofs->field_0x34 = ((f32*)data->field_0x30)[no];
                }
            } else {
                QFPS_OFFSET* ofs = &g_transOfs[TRANS_AREA][i - 2][j];
                if (!(data->field_0x03 & 0x20)) {
                    ofs->field_0x00 = ((Vec*)data->field_0x24)[no];
                    ofs->field_0x20 = ((Vec*)data->field_0x28)[no];
                    ofs->field_0x30 = ((f32*)data->field_0x2c)[no];
                    ofs->field_0x34 = ((f32*)data->field_0x30)[no];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++, no++) {
            if (i < 2) {
                QFPS_OFFSET* ofs = &g_readyOfs[READY_AREA][i][j];
                if (data->field_0x03 & 0x30) {
                    ofs->field_0x10 = ((Vec*)data->field_0x24)[no];
                }
            } else {
                QFPS_OFFSET* ofs = &g_transOfs[TRANS_AREA][i - 2][j];
                if (!(data->field_0x03 & 0x20)) {
                    ofs->field_0x10 = ((Vec*)data->field_0x24)[no];
                }
            }
        }
    }
}

static void correctOffset(QFPS_OFFSET* ofs)
{
    Vec d;

    PSVECSubtract(&ofs->field_0x10, &ofs->field_0x00, &d);
    f32 len = PSVECMag(&d);
    if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
        d.x = d.y = d.z = 0.0f;
    } else {
        PSVECNormalize(&d, &d);
    }
    f32 rate = (-near_rate * 400.0f - ofs->field_0x00.z) / d.z;
    if (len < rate) {
        PSVECScale(&d, &d, rate);
        PSVECAdd(&ofs->field_0x00, &d, &ofs->field_0x10);
    }
}

static void correctOffsets(QFPS_OFFSET (*ofs)[3])
{
    for (int i = 0; i < 3; i++) {
        correctOffset(&(*ofs)[i]);
    }
}

void CameraQuasiFPS::offsetCorrection()
{
    int i;

    for (i = 0; i < READY_NUM; i++) {
        correctOffsets(g_readyOfs[i]);
    }
    for (i = 0; i < TRANS_NUM; i++) {
        correctOffsets(g_transOfs[i]);
    }
}

void CameraQuasiFPS::bindDefaultCamera()
{
    offset_tbl[0] = &g_readyOfs[0];
    offset_tbl[1] = &g_readyOfs[1];
    offset_tbl[2] = &g_readyOfs[2];
    offset_tbl[3] = &g_readyOfs[3];
    offset_tbl[4] = &g_readyOfs[4];
    offset_tbl[5] = &g_readyOfs[5];
    offset_tbl[6] = &g_readyOfs[6];
    offset_tbl[7] = &g_readyOfs[7];
    offset_tbl[8] = &g_readyOfs[8];
    offset_tbl[9] = &g_readyOfs[9];
    offset_tbl[10] = &g_readyOfs[10];
    offset_tbl[11] = &g_readyOfs[11];
    offset_tbl[12] = &g_readyOfs[12];
    offset_tbl[13] = &g_readyOfs[13];
    offset_tbl[14] = &g_readyOfs[14];
    move_tbl[0] = &g_transOfs[0];
    move_tbl[2] = &g_transOfs[0];
    move_tbl[1] = &g_transOfs[1];
    move_tbl[3] = &g_transOfs[2];
    move_tbl[4] = &g_transOfs[3];
    move_tbl[5] = &g_transOfs[4];
}

/* Takes the places of the area for those of the usual ones that it is meant for. */
void CameraQuasiFPS::bindAreaCamera(_CUT_INFO* info)
{
    if (info == NULL || (info->field_0x0c && info->field_0x0c->field_0x20 == 0)) {
        return;
    }
    _CAMERA_DATA* data = info->field_0x0c;
    CUT_AREA* area = (CUT_AREA*)info->field_0x08;

    if (data->field_0x03 & 0x30) {
        correctOffsets(g_readyOfs[READY_AREA]);
        if (area->player & 0x5D) {
            offset_tbl[0] = &g_readyOfs[READY_AREA];
            offset_tbl[1] = &g_readyOfs[READY_AREA];
            offset_tbl[2] = &g_readyOfs[READY_AREA];
            offset_tbl[3] = &g_readyOfs[READY_AREA];
            offset_tbl[5] = &g_readyOfs[READY_AREA];
            offset_tbl[6] = &g_readyOfs[READY_AREA];
            offset_tbl[7] = &g_readyOfs[READY_AREA];
            offset_tbl[8] = &g_readyOfs[READY_AREA];
            offset_tbl[9] = &g_readyOfs[READY_AREA];
            offset_tbl[10] = &g_readyOfs[READY_AREA];
            offset_tbl[11] = &g_readyOfs[READY_AREA];
            offset_tbl[12] = &g_readyOfs[READY_AREA];
            offset_tbl[13] = &g_readyOfs[READY_AREA];
            offset_tbl[14] = &g_readyOfs[READY_AREA];
        } else {
            offset_tbl[0] = &g_readyOfs[0];
            offset_tbl[1] = &g_readyOfs[1];
            offset_tbl[2] = &g_readyOfs[2];
            offset_tbl[3] = &g_readyOfs[3];
            offset_tbl[5] = &g_readyOfs[5];
            offset_tbl[6] = &g_readyOfs[6];
            offset_tbl[7] = &g_readyOfs[7];
            offset_tbl[8] = &g_readyOfs[8];
            offset_tbl[9] = &g_readyOfs[9];
            offset_tbl[10] = &g_readyOfs[10];
            offset_tbl[11] = &g_readyOfs[11];
            offset_tbl[12] = &g_readyOfs[12];
            offset_tbl[13] = &g_readyOfs[13];
            offset_tbl[14] = &g_readyOfs[14];
        }
        offset_tbl[4] = area->player & 0x2 ? &g_readyOfs[READY_AREA] : &g_readyOfs[4];
    }
    if (!(data->field_0x03 & 0x20)) {
        correctOffsets(g_transOfs[TRANS_AREA]);
        if (area->player & 0x5D) {
            move_tbl[0] = &g_transOfs[TRANS_AREA];
            move_tbl[2] = &g_transOfs[TRANS_AREA];
            move_tbl[3] = &g_transOfs[TRANS_AREA];
            move_tbl[4] = &g_transOfs[TRANS_AREA];
            move_tbl[5] = &g_transOfs[TRANS_AREA];
        } else {
            move_tbl[0] = &g_transOfs[0];
            move_tbl[2] = &g_transOfs[0];
            move_tbl[3] = &g_transOfs[2];
            move_tbl[4] = &g_transOfs[3];
            move_tbl[5] = &g_transOfs[4];
        }
        move_tbl[1] = area->player & 0x2 ? &g_transOfs[TRANS_AREA] : &g_transOfs[1];
    }
}

void CameraQuasiFPS::init()
{
    field_0x218 = 0.8f;
    CamSmth.field_0x144 = 0.8f;
    depression = 0.0f;
    turn = 0.0f;
    field_0x214 = 0;
    field_0x21e = 1;
    look_cnt = 0;
    look_time = 0;
    field_0x280 = 2;
    flag &= ~7;
    if (pPL) {
        setPlayerLocation(pPL->field_0x10, pPL->field_0x150);
    }
    checkCameraType();
    setBlendCount(0);
}

INCLUDE_ASM(move__14CameraQuasiFPS);
