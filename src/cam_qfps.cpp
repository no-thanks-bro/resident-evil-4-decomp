#include "cam_qfps.h"
#include "cam_ctrl.h"
#include "global.h"
#include "libc.h"
#include "main.h"
#include "math.h"
#include "new.h"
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

/* For each way of standing: the player looks up, straight on and down. The left side is not filled in. */
QFPS_OFFSET g_readyOfs[17][2][3] = {
    { {
        { { -527.0f, 600.0f, -680.0f }, { -250.0f, 1500.0f, -350.0f }, { -220.0f, 4080.0f, 1100.0f }, 0.0f, 45.0f },
        { { -470.0f, 1715.0f, -615.0f }, { -260.0f, 1630.0f, -125.0f }, { -200.0f, 1345.0f, 1525.0f }, 0.0f, 45.0f },
        { { -393.0f, 2058.0f, -5.0f }, { -200.0f, 1550.0f, 220.0f }, { -179.0f, 365.0f, 943.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -470.0f, 250.0f, -700.0f }, { -265.0f, 1280.0f, -350.0f }, { -385.0f, 3500.0f, 800.0f }, 0.0f, 45.0f },
        { { -560.0f, 1618.0f, -1140.0f }, { -260.0f, 1630.0f, -130.0f }, { -370.0f, 1338.0f, 1285.0f }, 0.0f, 45.0f },
        { { -563.0f, 2339.0f, -254.0f }, { -200.0f, 1550.0f, 220.0f }, { -205.0f, 381.0f, 1010.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -400.0f, 600.0f, -2600.0f }, { -265.0f, 1280.0f, -350.0f }, { 0.0f, 2770.0f, 1380.0f }, 0.0f, 45.0f },
        { { -400.0f, 2300.0f, -2760.0f }, { -260.0f, 1630.0f, -130.0f }, { 0.0f, 1210.0f, 1410.0f }, 0.0f, 45.0f },
        { { -400.0f, 2800.0f, -1300.0f }, { -200.0f, 1550.0f, 220.0f }, { 0.0f, 500.0f, 1500.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -527.0f, 867.0f, -681.0f }, { -350.0f, 1500.0f, -350.0f }, { -163.0f, 3200.0f, 800.0f }, 0.0f, 45.0f },
        { { -700.0f, 1800.0f, -1000.0f }, { -260.0f, 1630.0f, -130.0f }, { -65.0f, 1440.0f, 1480.0f }, 0.0f, 45.0f },
        { { -393.0f, 2058.0f, -5.0f }, { -200.0f, 1550.0f, 220.0f }, { -179.0f, 365.0f, 943.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -800.0f, 330.0f, -1185.0f }, { -265.0f, 1280.0f, -350.0f }, { -275.0f, 3290.0f, 1140.0f }, 0.0f, 45.0f },
        { { -635.0f, 1710.0f, -1455.0f }, { -260.0f, 1630.0f, -130.0f }, { -155.0f, 1510.0f, 1530.0f }, 0.0f, 45.0f },
        { { -648.0f, 2360.0f, -905.0f }, { -200.0f, 1550.0f, 220.0f }, { -189.0f, 495.0f, 1160.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -408.0f, 660.0f, -538.0f }, { -292.0f, 1171.0f, -257.0f }, { -187.0f, 3952.0f, 1323.0f }, 0.0f, 45.0f },
        { { -460.0f, 1500.0f, -900.0f }, { -216.0f, 1478.0f, -148.0f }, { -150.0f, 1380.0f, 1500.0f }, 0.0f, 45.0f },
        { { -231.0f, 2100.0f, -50.0f }, { -174.0f, 1456.0f, 197.0f }, { -392.0f, 322.0f, 867.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -408.0f, 660.0f, -538.0f }, { -292.0f, 1171.0f, -257.0f }, { -187.0f, 3952.0f, 1323.0f }, 0.0f, 45.0f },
        { { -460.0f, 1500.0f, -900.0f }, { -216.0f, 1478.0f, -148.0f }, { -150.0f, 1380.0f, 1500.0f }, 0.0f, 45.0f },
        { { -231.0f, 2100.0f, -50.0f }, { -174.0f, 1456.0f, 197.0f }, { -392.0f, 322.0f, 867.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -408.0f, 660.0f, -538.0f }, { -292.0f, 1171.0f, -257.0f }, { -187.0f, 3952.0f, 1323.0f }, 0.0f, 45.0f },
        { { -460.0f, 1500.0f, -900.0f }, { -216.0f, 1478.0f, -148.0f }, { -150.0f, 1380.0f, 1500.0f }, 0.0f, 45.0f },
        { { -231.0f, 2100.0f, -50.0f }, { -174.0f, 1456.0f, 197.0f }, { -392.0f, 322.0f, 867.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -408.0f, 660.0f, -838.0f }, { -292.0f, 1171.0f, -257.0f }, { -187.0f, 3952.0f, 1323.0f }, 0.0f, 45.0f },
        { { -460.0f, 1600.0f, -900.0f }, { -216.0f, 1478.0f, -148.0f }, { -150.0f, 1480.0f, 1500.0f }, 0.0f, 45.0f },
        { { -231.0f, 2100.0f, -50.0f }, { -174.0f, 1456.0f, 197.0f }, { -392.0f, 322.0f, 867.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -595.0f, 428.0f, -1021.0f }, { -26.0f, 1562.0f, -320.0f }, { -223.0f, 4065.0f, 1122.0f }, 0.0f, 45.0f },
        { { -630.0f, 1850.0f, -1018.0f }, { -260.0f, 1630.0f, -128.0f }, { -67.0f, 1340.0f, 1483.0f }, 0.0f, 45.0f },
        { { -547.0f, 2757.0f, -637.0f }, { -401.0f, 1557.0f, -320.0f }, { -184.0f, 370.0f, 966.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -353.0f, 1045.0f, -918.0f }, { -129.0f, 1425.0f, -312.0f }, { 264.0f, 2917.0f, 2420.0f }, 0.0f, 45.0f },
        { { -348.0f, 1590.0f, -1400.0f }, { -221.0f, 1612.0f, -320.0f }, { -13.0f, 1061.0f, 1514.0f }, 0.0f, 45.0f },
        { { -391.0f, 2467.0f, -732.0f }, { -80.0f, 1720.0f, -50.0f }, { -158.0f, 450.0f, 1065.0f }, 0.0f, 45.0f },
    } },
    { {
        { { 228.0f, 990.0f, -1000.0f }, { 136.0f, 1302.0f, -248.0f }, { 364.0f, 2027.0f, 2722.0f }, 0.0f, 50.0f },
        { { 240.0f, 1605.0f, -1152.0f }, { 166.0f, 1718.0f, -320.0f }, { 290.0f, 943.0f, 1458.0f }, 0.0f, 50.0f },
        { { 205.0f, 2443.0f, -632.0f }, { 235.0f, 1720.0f, -17.0f }, { 350.0f, 427.0f, 1175.0f }, 0.0f, 50.0f },
    } },
    { {
        { { -527.0f, 600.0f, -680.0f }, { -265.0f, 1280.0f, -350.0f }, { -220.0f, 4080.0f, 1100.0f }, 0.0f, 45.0f },
        { { -530.0f, 1765.0f, -590.0f }, { -260.0f, 1630.0f, -130.0f }, { -65.0f, 1340.0f, 1480.0f }, 0.0f, 45.0f },
        { { -393.0f, 2058.0f, -5.0f }, { -200.0f, 1550.0f, 220.0f }, { -179.0f, 365.0f, 943.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -527.0f, 600.0f, -680.0f }, { -265.0f, 1280.0f, -350.0f }, { -220.0f, 4080.0f, 1100.0f }, 0.0f, 45.0f },
        { { -530.0f, 1765.0f, -590.0f }, { -260.0f, 1630.0f, -130.0f }, { -65.0f, 1340.0f, 1480.0f }, 0.0f, 45.0f },
        { { -393.0f, 2058.0f, -5.0f }, { -200.0f, 1550.0f, 220.0f }, { -179.0f, 365.0f, 943.0f }, 0.0f, 45.0f },
    } },
    { {
        { { -527.0f, 600.0f, -680.0f }, { -265.0f, 1280.0f, -350.0f }, { -220.0f, 4080.0f, 1100.0f }, 0.0f, 45.0f },
        { { -530.0f, 1765.0f, -590.0f }, { -260.0f, 1630.0f, -130.0f }, { -65.0f, 1340.0f, 1480.0f }, 0.0f, 45.0f },
        { { -393.0f, 2058.0f, -5.0f }, { -200.0f, 1550.0f, 220.0f }, { -179.0f, 365.0f, 943.0f }, 0.0f, 45.0f },
    } },
};

QFPS_OFFSET g_transOfs[7][2][3] = {
    { {
        { { -500.0f, 885.0f, -1050.0f }, { -240.0f, 1550.0f, -150.0f }, { 0.0f, 2585.0f, 1390.0f }, 0.0f, 50.0f },
        { { -500.0f, 1765.0f, -1190.0f }, { -180.0f, 1700.0f, -110.0f }, { 0.0f, 1340.0f, 1480.0f }, 0.0f, 50.0f },
        { { -500.0f, 2420.0f, -680.0f }, { -200.0f, 1870.0f, -185.0f }, { 0.0f, 780.0f, 1250.0f }, 0.0f, 50.0f },
    } },
    { {
        { { -493.0f, 1270.0f, -1197.0f }, { -240.0f, 1550.0f, -150.0f }, { 15.0f, 2092.0f, 1467.0f }, 0.0f, 50.0f },
        { { -785.0f, 1690.0f, -2685.0f }, { -180.0f, 1700.0f, -110.0f }, { 0.0f, 1310.0f, 1530.0f }, 0.0f, 50.0f },
        { { -480.0f, 2123.0f, -975.0f }, { -200.0f, 1870.0f, -185.0f }, { 36.0f, 944.0f, 1426.0f }, 0.0f, 50.0f },
    } },
    { {
        { { -500.0f, 885.0f, -1050.0f }, { -240.0f, 1550.0f, -150.0f }, { 0.0f, 2585.0f, 1390.0f }, 0.0f, 50.0f },
        { { -565.0f, 1700.0f, -1300.0f }, { -180.0f, 1700.0f, -110.0f }, { -25.0f, 1242.0f, 1401.0f }, 0.0f, 50.0f },
        { { -500.0f, 2420.0f, -680.0f }, { -200.0f, 1870.0f, -185.0f }, { 0.0f, 780.0f, 1250.0f }, 0.0f, 50.0f },
    } },
    { {
        { { -500.0f, 885.0f, -1050.0f }, { -240.0f, 1550.0f, -150.0f }, { 0.0f, 2585.0f, 1390.0f }, 0.0f, 50.0f },
        { { -643.0f, 1215.0f, -1703.0f }, { -180.0f, 1700.0f, -110.0f }, { -46.0f, 1345.0f, 1482.0f }, 0.0f, 50.0f },
        { { -500.0f, 2420.0f, -680.0f }, { -200.0f, 1870.0f, -185.0f }, { 0.0f, 780.0f, 1250.0f }, 0.0f, 50.0f },
    } },
    { {
        { { -500.0f, 885.0f, -1050.0f }, { -240.0f, 1550.0f, -150.0f }, { 0.0f, 2585.0f, 1390.0f }, 0.0f, 50.0f },
        { { -624.0f, 1679.0f, -1588.0f }, { -180.0f, 1700.0f, -110.0f }, { -49.0f, 1340.0f, 1485.0f }, 0.0f, 50.0f },
        { { -500.0f, 2420.0f, -680.0f }, { -200.0f, 1870.0f, -185.0f }, { 0.0f, 780.0f, 1250.0f }, 0.0f, 50.0f },
    } },
};

static f32 up_back = 600.0f;      /* the player goes up: the camera so far behind him */
static f32 up_height = 400.0f;    /* and so much lower */
static f32 turn_right = PI / 3.0f;   /* how far the view turns */
static f32 turn_left = PI / 3.0f;
static f32 stick_max = 59.0f;
static f32 slope_ratio = 1.0f / 3.0f;  /* how much of the slope the camera follows, from frame to frame */
static f32 slope_smooth = 0.9f;
static f32 down_height = 800.0f;
static f32 side_rate = 1.0f;    /* how far to the sides a wall is looked for, 1.0 = the width of the view */
static f32 near_rate = 0.8f;
static f32 side_smooth = 0.6f;  /* how much of the last place stays, from frame to frame */

#define GetAxis(m, no, v)  \
    {                      \
        (v).x = (m)[no][0]; \
        (v).y = (m)[no][1]; \
        (v).z = (m)[no][2]; \
    }
#define GetTrans(m, v) GetAxis(m, 3, v)

/* A vector of length 0 stays one */
#define NORMALIZE(v)                                 \
    if ((v).x == 0.0f && (v).y == 0.0f && (v).z == 0.0f) { \
        (v).x = (v).y = (v).z = 0.0f;                \
    } else {                                         \
        PSVECNormalize(&(v), &(v));                  \
    }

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
            VecLinearCombination(old_ofs[i].pos, a, now_ofs[i].pos, b, ofs[i].pos);
            VecLinearCombination(old_ofs[i].target, a, now_ofs[i].target, b, ofs[i].target);
            VecLinearCombination(old_ofs[i].pivot, a, now_ofs[i].pivot, b, ofs[i].pivot);
            ofs[i].roll = a * old_ofs[i].roll + b * now_ofs[i].roll;
            ofs[i].fovy = a * old_ofs[i].fovy + b * now_ofs[i].fovy;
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
            ofs[i].pivot.y -= up_height * 0.5f;
            ofs[i].pivot.z += up_back;
        }
        break;
    }
    if (depression == 0.0f) {
        eye = ofs[1].pos;
        target = ofs[1].pivot;
        up = ofs[1].target;
        pos = eye;
    } else if (depression > 0.0f) {
        f32 a = depression;
        f32 b = 1.0f - a;

        VecLinearCombination(ofs[0].pos, a, ofs[1].pos, b, eye);
        VecLinearCombination(ofs[0].target, a, ofs[1].target, b, up);
        VecLinearCombination(ofs[0].pivot, a, ofs[1].pivot, b, target);
        pos = eye;
    } else if (depression < 0.0f) {
        f32 a = -depression;
        f32 b = 1.0f - a;

        VecLinearCombination(ofs[2].pos, a, ofs[1].pos, b, eye);
        VecLinearCombination(ofs[2].target, a, ofs[1].target, b, up);
        VecLinearCombination(ofs[2].pivot, a, ofs[1].pivot, b, target);
        pos = eye;
    }
    out->pos = pos;
    out->pivot = target;
    out->target = up;
    out->roll = ofs[1].roll;
    out->fovy = ofs[1].fovy;
    if (turn != 0.0f) {
        Mtx m;

        PSMTXRotRad(m, 'y', turn);
        PSMTXMultVecSR(m, &out->pos, &out->pos);
        PSMTXMultVecSR(m, &out->pivot, &out->pivot);
        PSMTXMultVecSR(m, &out->target, &out->target);
    }
}

/* Whether a wall stands between the player and the camera; it is looked for along the middle and both sides of
   the view, and the camera goes in front of the nearest one. */
void CameraQuasiFPS::hitCheck(Mtx m, QFPS_OFFSET* ofs, CAMERA_POINT* point)
{
    Vec normal;
    Vec from;
    Vec to;
    Mtx inv;
    Vec center_pos;
    Vec left_pos;
    Vec right_pos;
    Vec pos_side;
    Vec pivot_side;
    Vec diff;
    Vec move;
    Vec dir;
    Vec front;
    int center = 0;
    int left = 0;
    int right = 0;

    PSMTXMultVec(m, &ofs->pivot, &from);
    PSMTXMultVec(m, &ofs->pos, &to);
    f32 t = Vu0Sinf(ofs->fovy * PI / 360.0f) / Vu0Cosf(ofs->fovy * PI / 360.0f);
    f32 width = t * ZNEAR * (4.0f / 3.0f) * side_rate;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec d;

    PSVECSubtract(&ofs->pivot, &ofs->target, &d);
    PSVECCrossProduct(&d, &up, &pivot_side);
    NORMALIZE(pivot_side);
    PSVECScale(&pivot_side, &pivot_side, width);
    PSVECSubtract(&ofs->pos, &ofs->target, &d);
    PSVECCrossProduct(&d, &up, &pos_side);
    NORMALIZE(pos_side);
    PSVECScale(&pos_side, &pos_side, width);
    PSVECSubtract(&pivot_side, &pos_side, &diff);
    PSVECSubtract(&ofs->pivot, &ofs->pos, &dir);
    NORMALIZE(dir);
    PSVECScale(&dir, &front, ZNEAR);
    if (cameraHitCheck(&center_pos, &normal, from, to)) {
        PSMTXInverse(m, inv);
        PSMTXMultVec(inv, &center_pos, &center_pos);
        center = 1;
    }
    PSVECSubtract(&ofs->pivot, &pivot_side, &from);
    PSVECSubtract(&ofs->pos, &pos_side, &to);
    PSMTXMultVec(m, &from, &from);
    PSMTXMultVec(m, &to, &to);
    if (cameraHitCheck(&left_pos, &normal, from, to)) {
        PSVECScale(&diff, &move, PSVECDistance(&left_pos, &to) / PSVECDistance(&from, &to));
        PSVECAdd(&move, &pos_side, &move);
        PSMTXInverse(m, inv);
        PSMTXMultVec(inv, &left_pos, &left_pos);
        PSVECAdd(&left_pos, &move, &left_pos);
        PSVECAdd(&left_pos, &front, &left_pos);
        left = 1;
    }
    PSVECAdd(&ofs->pivot, &pivot_side, &from);
    PSVECAdd(&ofs->pos, &pos_side, &to);
    PSMTXMultVec(m, &from, &from);
    PSMTXMultVec(m, &to, &to);
    if (cameraHitCheck(&right_pos, &normal, from, to)) {
        PSVECScale(&diff, &move, PSVECDistance(&right_pos, &to) / PSVECDistance(&from, &to));
        PSVECAdd(&move, &pos_side, &move);
        PSMTXInverse(m, inv);
        PSMTXMultVec(inv, &right_pos, &right_pos);
        PSVECSubtract(&right_pos, &move, &right_pos);
        PSVECAdd(&right_pos, &front, &right_pos);
        right = 1;
    }
    point->pos = ofs->pos;
    point->target = ofs->target;
    point->roll = ofs->roll;
    point->fovy = ofs->fovy;
    if (center || left || right) {
        f32 min = PSVECDistance(&point->pos, &ofs->pivot);
        f32 dist;

        if (center) {
            dist = PSVECDistance(&center_pos, &ofs->pivot);
            if (dist < min) {
                point->pos = center_pos;
                min = dist;
            }
        }
        if (right) {
            dist = PSVECDistance(&right_pos, &ofs->pivot);
            if (dist < min) {
                point->pos = right_pos;
                min = dist;
            }
        }
        if (left) {
            dist = PSVECDistance(&left_pos, &ofs->pivot);
            if (dist < min) {
                point->pos = left_pos;
                min = dist;
            }
        }
    } else {
        left = 0;
        right = 0;
        to = ofs->pos;
        PSVECSubtract(&ofs->pos, &pos_side, &from);
        if (cameraHitCheck(&right_pos, &normal, to, from)) {
            left = 1;
        } else {
            PSVECAdd(&ofs->pos, &pos_side, &from);
            if (cameraHitCheck(&left_pos, &normal, to, from)) {
                right = 1;
            }
        }
        if (left || right) {
            PSVECAdd(&ofs->pos, &front, &point->pos);
        }
    }
}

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
                    ofs->pos = ((Vec*)data->field_0x24)[no];
                    ofs->target = ((Vec*)data->field_0x28)[no];
                    ofs->roll = ((f32*)data->field_0x2c)[no];
                    ofs->fovy = ((f32*)data->field_0x30)[no];
                }
            } else {
                QFPS_OFFSET* ofs = &g_transOfs[TRANS_AREA][i - 2][j];
                if (!(data->field_0x03 & 0x20)) {
                    ofs->pos = ((Vec*)data->field_0x24)[no];
                    ofs->target = ((Vec*)data->field_0x28)[no];
                    ofs->roll = ((f32*)data->field_0x2c)[no];
                    ofs->fovy = ((f32*)data->field_0x30)[no];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++, no++) {
            if (i < 2) {
                QFPS_OFFSET* ofs = &g_readyOfs[READY_AREA][i][j];
                if (data->field_0x03 & 0x30) {
                    ofs->pivot = ((Vec*)data->field_0x24)[no];
                }
            } else {
                QFPS_OFFSET* ofs = &g_transOfs[TRANS_AREA][i - 2][j];
                if (!(data->field_0x03 & 0x20)) {
                    ofs->pivot = ((Vec*)data->field_0x24)[no];
                }
            }
        }
    }
}

static void correctOffset(QFPS_OFFSET* ofs)
{
    Vec d;

    PSVECSubtract(&ofs->pivot, &ofs->pos, &d);
    f32 len = PSVECMag(&d);
    if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
        d.x = d.y = d.z = 0.0f;
    } else {
        PSVECNormalize(&d, &d);
    }
    f32 rate = (-near_rate * 400.0f - ofs->pos.z) / d.z;
    if (len < rate) {
        PSVECScale(&d, &d, rate);
        PSVECAdd(&ofs->pos, &d, &ofs->pivot);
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

void CameraQuasiFPS::move()
{
    static Vec smooth_pos;
    static Vec smooth_target;
    CAMERA cam;
    Mtx m;
    CAMERA_POINT point;
    QFPS_OFFSET ofs;
    CAMERA_POINT hit;

    checkCameraType();
    calcBaseMatrix(m);
    field_0x280 = checkFBLR();
    switch (field_0x280) {
    case 0:
        now_ofs = offset[0][0];
        old_ofs = g_readyOfs[READY_BLEND][0];
        break;
    case 1:
        now_ofs = offset[1][0];
        old_ofs = g_readyOfs[READY_BLEND][1];
        break;
    case 2:
        now_ofs = move_offset[0][0];
        old_ofs = g_transOfs[TRANS_BLEND][0];
        break;
    case 3:
        now_ofs = move_offset[1][0];
        old_ofs = g_transOfs[TRANS_BLEND][1];
        break;
    }
    calcDepressionRatio();
    calcOffset(&ofs);
    hitCheck(m, &ofs, &hit);
    point = hit;
    if (field_0x21e) {
        smooth_pos = point.pos;
        smooth_target = point.target;
    } else {
        point.pos.x = (1.0f - side_smooth) * point.pos.x;
        smooth_pos.x = smooth_pos.x * side_smooth + point.pos.x;
        smooth_pos.y = point.pos.y;
        smooth_pos.z = point.pos.z;
        point.target.x = (1.0f - side_smooth) * point.target.x;
        smooth_target.x = smooth_target.x * side_smooth + point.target.x;
        smooth_target.y = point.target.y;
        smooth_target.z = point.target.z;
    }
    PSMTXMultVec(m, &smooth_pos, &cam.pos);
    PSMTXMultVec(m, &smooth_target, &cam.target);
    cam.roll = 0.0f;
    cam.fovy = point.fovy;
    switch (PlGetStatus()) {
    case 2:
    case 4:
    case 8:
        CamSmth.field_0x144 = field_0x218;
        break;
    }
    if (field_0x21e) {
        CamSmth.field_0x140 |= 1;
    }
    camera.pos = cam.pos;
    camera.target = cam.target;
    camera.roll = cam.roll;
    camera.fovy = cam.fovy;
    field_0x21e = 0;
}
