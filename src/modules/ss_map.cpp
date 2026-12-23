#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "dvd.h"
#include "fade.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "include_asm.h"
#include "item.h"
#include "libc.h"
#include "main.h"
#include "map_obj.h"
#include "math.h"
#include "model.h"
#include "option.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "ss_lib.h"
#include "ss_main.h"
#include "ss_map.h"
#include "sscrn.h"
#include "stage.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ss_map.cpp"

/* The classes of the pictures on this screen */
#define ID_MAP_WINDOW ((ID_CLASS)0x10)
#define ID_MAP_FADE ((ID_CLASS)0x11)
#define ID_MAP_MARK ((ID_CLASS)0x14)
#define ID_MAP_TREASURE ((ID_CLASS)0x15)
#define ID_MAP_COIN ((ID_CLASS)0x16)
#define ID_MAP_COLOR ((ID_CLASS)0x19)
#define ID_MAP_GUIDE ((ID_CLASS)0x1D)

/* The areas; each has a map of its own. */
enum MAP_AREA {
    AREA_NONE,
    AREA_1,
    AREA_2A, AREA_2B, AREA_2C,
    AREA_3A, AREA_3B, AREA_3C, AREA_3D, AREA_3E, AREA_3F,
    AREA_4A, AREA_4B, AREA_4C, AREA_4D, AREA_4E, AREA_4F, AREA_4G,
    AREA_5A, AREA_5B, AREA_5C, AREA_5D, AREA_5E, AREA_5F, AREA_5G, AREA_5H,
    AREA_NUM
};

/* What a room looks like on the map */
enum MAP_ROOM_STATE {
    ROOM_NOW,                        /* the player is in it */
    ROOM_PASSED,
    ROOM_NOT_PASSED,
    ROOM_CLEARED,
    ROOM_HIDDEN
};

/* The memory of the map screen */
struct SS_MAP_WORK {
    u8 model_work[5][sizeof(cModel)]; /* 0x0000 */
    cModel* goal;                    /* 0x1360: each part of a model is the place of one mark */
    cModel* merchant;                /* 0x1364 */
    cModel* treasure;                /* 0x1368 */
    cModel* coin;                    /* 0x136C */
    cModel* save;                    /* 0x1370 */
    s8 treasure_num;                 /* 0x1374 */
    s8 coin_num;                     /* 0x1375 */
    s8 save_num;                     /* 0x1376 */
    u8 field_0x1377[0x9];            /* 0x1377 */
    CAMERA_POINT zoom_from;          /* 0x1380 */
    CAMERA_POINT zoom_to;            /* 0x13B0 */
    s8 area;                         /* 0x13E0 */
    s8 room_idx;                     /* 0x13E1: of g_map_data, where the player is, -1 = not on the map */
    s8 mode;                         /* 0x13E2: the line of the menu */
    s8 mode_from;                    /* 0x13E3: the menu was opened, 0 = from the whole map, 1 = from the near one */
    float win_x;                     /* 0x13E4: the window of the map on the screen */
    float win_y;                     /* 0x13E8 */
    float win_w;                     /* 0x13EC */
    float win_h;                     /* 0x13F0 */
    float id_x;                      /* 0x13F4: the same for the pictures */
    float id_y;                      /* 0x13F8 */
    float id_w;                      /* 0x13FC */
    float id_h;                      /* 0x1400 */
    u8 field_0x1404[0xC];            /* 0x1404 */
    Mtx sub_mat;                     /* 0x1410: where the partner stands on the map */
};

/* The doors of an area */
struct MAP_DOOR_TBL {
    MAP_DOOR_INFO* info;             /* 0x00 */
    u8 num;                          /* 0x04 */
};

/* A flag and the part of the model that stands for it */
struct MAP_FLAG_PARTS {
    u32 flag;                        /* 0x00 */
    int parts;                       /* 0x04 */
};

/* Which marks an area has */
struct MAP_MARK_TBL {
    int goal;                        /* 0x00 */
    int merchant;                    /* 0x04 */
    int treasure;                    /* 0x08 */
    int coin;                        /* 0x0C */
    int save;                        /* 0x10 */
};

MAP_DOOR_TBL Door_info_tbl[AREA_NUM] = {
    { NULL, 0 },
    { St1_door_info, 31 },
    { St2A_door_info, 52 },
    { St2B_door_info, 13 },
    { St2C_door_info, 5 },
    { St3A_door_info, 2 },
    { St3B_door_info, 7 },
    { St3C_door_info, 11 },
    { St3D_door_info, 6 },
    { St3E_door_info, 29 },
    { St3F_door_info, 7 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { St4G_door_info, 11 },
    { St5A_door_info, 8 },
    { St5B_door_info, 18 },
    { St5C_door_info, 14 },
    { St5D_door_info, 5 },
    { St5E_door_info, 3 },
    { St5F_door_info, 4 },
    { St5G_door_info, 10 },
    { St5H_door_info, 7 },
};

static u8 treasure_unit_num = 14;
static u8 coin_unit_num = 15;
static u8 save_unit_num = 12;
static float check_line_up = 1500.0f;
static float check_line_down = -1500.0f;
static float grid_rate = 1.1f;
static u32 grid_color = 0x65402060;
static int grid_width = 6;
static float grid_height = 0.0f;
static float scroll_speed = 20.0f;
static float zoom_speed = 300.0f;
static float zoom_stick_rate = -0.015f;

/* From where to where the camera can go in each area, in blocks of the grid: x, z, x, z */
static s8 area_range[AREA_NUM][4] = {
    { 0, 0, 0, 0 },
    { -15, -12, 36, 18 },
    { -6, -21, 6, 14 },
    { -11, -5, 12, 5 },
    { -6, -12, 6, 12 },
    { -6, -2, -1, 3 },
    { -5, -4, 0, 2 },
    { -3, -2, 3, 2 },
    { -4, -7, 6, 4 },
    { -15, -8, 8, 8 },
    { -3, -7, 3, -1 },
    { -2, -2, 2, 2 },
    { -1, -4, 2, 0 },
    { 1, -2, 5, 3 },
    { -2, -4, 2, 0 },
    { -6, -2, -1, 3 },
    { -5, -4, -2, 0 },
    { -3, -2, 3, 2 },
    { -3, -2, 9, 6 },
    { -13, -12, 17, 8 },
    { -5, -10, 3, -2 },
    { -4, -5, 4, 1 },
    { -4, -2, 3, 1 },
    { -15, 4, -9, 8 },
    { 1, -8, 7, 0 },
    { -1, -7, 3, -1 },
};

static Vec test_camera_pos = { -13205.0f, 35000.0f, 1150.0f };
static Vec test_camera_target = { -13205.0f, 0.0f, 1150.0f };
static float test_camera_fovy = 55.0f;
static float camera_near_size = 3000.0f;
static float focus_rate = 1.25f;
static Vec focus_size_st4 = { 320.0f, 0.0f, 240.0f };
static Vec focus_size = { 9600.0f, 0.0f, 6400.0f };
static float focus_near_rate = 2.0f;
static int init_wait = 0;
int g_pl_flag = 0;
int g_wp_flag = 0;
int g_bl_flag = 0;

static float scrn_w;
static float scrn_h;
static s8* now_range;
static int map_read_id;
MAP_DATA g_map_data[48];
int g_data_num;
CAMERA g_Camera_bak;
static float grid_x_max;
static float grid_x_min;
static float grid_z_max;
static float grid_z_min;
cModel* g_pPl;
cModel* g_pWp;
cModel* g_pBl;

/* Where the camera shows the whole of an area */
static const CAMERA_POINT area_camera[AREA_NUM] = {
    { { 0.0f, 100000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 10.0f },
    { { 27650.0f, 602550.0f, 6990.0f }, { 27650.0f, 0.0f, 6990.0f }, 0.0f, 10.0f },
    { { -425.0f, 671040.0f, -6590.0f }, { -425.0f, 0.0f, -6590.0f }, 0.0f, 10.0f },
    { { -425.0f, 226620.0f, -270.0f }, { -425.0f, 0.0f, -270.0f }, 0.0f, 10.0f },
    { { 3725.0f, 468300.0f, -395.0f }, { 3725.0f, 0.0f, -395.0f }, 0.0f, 10.0f },
    { { -7765.0f, 78390.0f, 600.0f }, { -7765.0f, 0.0f, 600.0f }, 0.0f, 10.0f },
    { { -5040.0f, 98010.0f, -2050.0f }, { -5040.0f, 0.0f, -2050.0f }, 0.0f, 10.0f },
    { { -890.0f, 79380.0f, -470.0f }, { -890.0f, 0.0f, -470.0f }, 0.0f, 10.0f },
    { { -610.0f, 187440.0f, -2680.0f }, { -610.0f, 0.0f, -2680.0f }, 0.0f, 10.0f },
    { { -8030.0f, 308370.0f, 105.0f }, { -8030.0f, 0.0f, 105.0f }, 0.0f, 10.0f },
    { { 565.0f, 93810.0f, -8300.0f }, { 565.0f, 0.0f, -8300.0f }, 0.0f, 10.0f },
    { { -280.0f, 57870.0f, 605.0f }, { -280.0f, 0.0f, 605.0f }, 0.0f, 10.0f },
    { { 0.0f, 53460.0f, -4065.0f }, { 0.0f, 0.0f, -4065.0f }, 0.0f, 10.0f },
    { { 5550.0f, 62160.0f, 1180.0f }, { 5550.0f, 0.0f, 1180.0f }, 0.0f, 10.0f },
    { { 0.0f, 53460.0f, -4065.0f }, { 0.0f, 0.0f, -4065.0f }, 0.0f, 10.0f },
    { { -7765.0f, 78390.0f, 600.0f }, { -7765.0f, 0.0f, 600.0f }, 0.0f, 10.0f },
    { { -6505.0f, 63780.0f, -3770.0f }, { -6505.0f, 0.0f, -3770.0f }, 0.0f, 10.0f },
    { { -55.0f, 80430.0f, -540.0f }, { -55.0f, 0.0f, -540.0f }, 0.0f, 10.0f },
    { { 6500.0f, 180000.0f, 3500.0f }, { 6500.0f, 0.0f, 3500.0f }, 0.0f, 10.0f },
    { { 2500.0f, 400000.0f, -4500.0f }, { 2500.0f, 0.0f, -4500.0f }, 0.0f, 10.0f },
    { { -2800.0f, 170000.0f, -12500.0f }, { -2800.0f, 0.0f, -12500.0f }, 0.0f, 10.0f },
    { { 0.0f, 125000.0f, -4300.0f }, { 0.0f, 0.0f, -4300.0f }, 0.0f, 10.0f },
    { { -1000.0f, 82000.0f, -1200.0f }, { -1000.0f, 0.0f, -1200.0f }, 0.0f, 10.0f },
    { { -24000.0f, 82000.0f, 12000.0f }, { -24000.0f, 0.0f, 12000.0f }, 0.0f, 10.0f },
    { { 7500.0f, 160000.0f, -8300.0f }, { 7500.0f, 0.0f, -8300.0f }, 0.0f, 10.0f },
    { { 1700.0f, 115000.0f, -8500.0f }, { 1700.0f, 0.0f, -8500.0f }, 0.0f, 10.0f },
};
static const MAP_MARK_TBL area_mark[AREA_NUM] = {
    { 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1 },
    { 1, 0, 1, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1 },
    { 1, 1, 0, 0, 1 },
    { 1, 1, 0, 0, 1 },
    { 1, 1, 1, 1, 1 },
    { 1, 1, 0, 0, 1 },
    { 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 1, 0, 1, 0, 0 },
    { 1, 1, 1, 0, 1 },
    { 1, 1, 1, 0, 1 },
    { 1, 1, 1, 0, 1 },
    { 1, 1, 1, 0, 0 },
    { 1, 1, 0, 0, 1 },
    { 1, 0, 1, 0, 1 },
    { 1, 1, 1, 0, 1 },
    { 1, 0, 0, 0, 0 },
};

/* Which part of the story the player is in, by its stage */
static int getMapStage()
{
    if (pG->stage == 5) {
        return 5;
    }
    if (pG->stage == 4) {
        return 4;
    }
    if (SCF_CK(SCENARIO_FLAG_2F)) {
        return 3;
    }
    if (SCF_CK(SCENARIO_FLAG_28)) {
        return 2;
    }
    if (SCF_CK(SCENARIO_FLAG_1D)) {
        return 1;
    }
    return 0;
}

/* The area that shows this room */
int getAreaNo(u32 room)
{
    int area;

    switch (getMapStage()) {
    case 0:
        area = AREA_NONE;
        break;
    case 1:
        area = AREA_1;
        break;
    case 2:
        switch (room) {
        case 0x200 ... 0x219:
        case 0x222:
        case 0x814:
            area = AREA_2A;
            break;
        case 0x21D:
        case 0x220:
        case 0x221:
        case 0x223 ... 0x22A:
            area = AREA_2B;
            break;
        case 0x21A:
        case 0x21B:
            area = AREA_2C;
            break;
        default:
            area = AREA_NONE;
            break;
        }
        break;
    case 3:
        switch (room) {
        case 0x300:
            area = AREA_3A;
            break;
        case 0x301:
        case 0x303:
        case 0x304:
        case 0x305:
            area = AREA_3B;
            if (SubScreenWk.field_0x2c == 2 && SubScreenWk.field_0x30 && room == 0x304) {
                area = AREA_3C;
            }
            break;
        case 0x306:
            if (SubScreenWk.field_0x1a0[3][1] >= 2000.0f) {
                area = AREA_3C;
            } else {
                area = AREA_3B;
            }
            break;
        case 0x307 ... 0x30C:
        case 0x30E:
            area = AREA_3C;
            break;
        case 0x30D:
        case 0x30F ... 0x312:
        case 0x334:
            area = AREA_3D;
            break;
        case 0x315 ... 0x318:
        case 0x31A ... 0x31D:
        case 0x320:
        case 0x321:
        case 0x325 ... 0x327:
            area = AREA_3E;
            break;
        case 0x329:
        case 0x330 ... 0x333:
            area = AREA_3F;
            break;
        default:
            area = AREA_NONE;
            break;
        }
        break;
    case 4:
        switch (room) {
        case 0x400:
            area = AREA_4A;
            break;
        case 0x402:
            area = AREA_4B;
            break;
        case 0x403:
            area = AREA_4C;
            break;
        case 0x404:
            area = AREA_4D;
            break;
        case 0x405:
            area = AREA_4E;
            break;
        case 0x406:
            area = AREA_4F;
            break;
        default:
            area = AREA_4G;
            break;
        }
        break;
    case 5:
        switch (room) {
        case 0x500 ... 0x503:
            area = AREA_5A;
            break;
        case 0x504 ... 0x50B:
        case 0x520:
            area = AREA_5B;
            break;
        case 0x50C ... 0x510:
            area = AREA_5C;
            break;
        case 0x512:
        case 0x514:
            area = AREA_5D;
            break;
        case 0x513:
            area = AREA_5E;
            break;
        case 0x515 ... 0x517:
            area = AREA_5F;
            break;
        case 0x518 ... 0x51C:
            area = AREA_5G;
            break;
        case 0x51D ... 0x51F:
            area = AREA_5H;
            break;
        default:
            area = AREA_NONE;
            break;
        }
        break;
    default:
        area = AREA_NONE;
        break;
    }
    return area;
}

/* The window of the map has the place and the size of its picture. */
static void setMapWindow(SUB_SCREEN* wk)
{
    ID_UNIT* unit = IdSub.unitPtr(0xFE, ID_MAP_WINDOW);
    Vec pos;
    float w = fabsf(unit->field_0x120);
    float h = fabsf(unit->field_0x124);

    if (h <= w * 0.75f) {
        h = w * 0.75f;
    } else {
        w = h / 0.75f;
    }
    wk->map->id_x = unit->field_0xc0.x;
    wk->map->id_y = unit->field_0xc0.y;
    wk->map->id_w = w;
    wk->map->id_h = h;
    pos.x = unit->field_0xc0.x;
    pos.y = -unit->field_0xc0.y;
    wk->map->win_x = pos.x - w * 0.5f + 320.0f;
    wk->map->win_y = (pos.y - h * 0.5f + 240.0f) * 448.0f / 480.0f;
    wk->map->win_w = w;
    wk->map->win_h = h * 448.0f / 480.0f;
}

/* The camera is moved so that its middle lies in the middle of the window. */
static void setWindowCamera(SUB_SCREEN* wk)
{
    float dist = PSVECDistance(&pG->camera.pos, &pG->camera.target);

    dist *= 640.0f / wk->map->id_w;
    CameraCamposDistance(&pG->camera, dist);

    float mid_x = wk->map->win_w * 0.5f + wk->map->win_x;
    float x = (640.0f - mid_x * 2.0f) / 640.0f * dist * Vu0Tanf(RAD(pG->camera.fovy) * 0.5f) * 640.0f / 448.0f;
    pG->camera.pos.x += x;
    pG->camera.target.x += x;

    float mid_y = wk->map->win_h * 0.5f + wk->map->win_y;
    float y = (448.0f - mid_y * 2.0f) / 448.0f * dist * Vu0Tanf(RAD(pG->camera.fovy) * 0.5f);
    pG->camera.pos.y += y;
    pG->camera.target.y += y;
}

/* The name of the area under the map */
static void dispAreaName(SUB_SCREEN* wk)
{
    u8 no;

    IdSub.unitPtr(0x31, ID_MAP_WINDOW)->field_0x00 &= ~8;
    IdSub.unitPtr(0x32, ID_MAP_WINDOW)->field_0x00 &= ~8;
    IdSub.unitPtr(0x33, ID_MAP_WINDOW)->field_0x00 &= ~8;
    switch (wk->map->area) {
    case AREA_1:
    case AREA_4A:
    case AREA_5A:
    case AREA_5B:
        no = 0x31;
        break;
    case AREA_2A:
    case AREA_2B:
    case AREA_2C:
    case AREA_4B:
    case AREA_5C:
        no = 0x32;
        break;
    case AREA_3A:
    case AREA_3B:
    case AREA_3C:
    case AREA_3D:
    case AREA_3E:
    case AREA_3F:
    case AREA_4C:
    case AREA_4D:
    case AREA_4E:
    case AREA_4F:
    case AREA_4G:
    case AREA_5D:
    case AREA_5E:
    case AREA_5F:
    case AREA_5G:
    case AREA_5H:
        no = 0x33;
        break;
    default:
        no = 0xFF;
        break;
    }
    if (no != 0xFF) {
        IdSub.unitPtr(no, ID_MAP_WINDOW)->field_0x00 |= 8;
    }
}

/* Puts the arrow of a person to his place on the map. */
static void setPlayerMark(ID_UNIT* unit, Mtx mat)
{
    Vec pos;
    Vec scrn;
    Vec dir;
    float ang;

    pos.x = mat[3][0];
    pos.y = mat[3][1];
    pos.z = mat[3][2];
    dir.x = mat[2][0];
    dir.y = mat[2][1];
    dir.z = mat[2][2];
    ang = Vu0Atan2f(dir.x, dir.z);
    if (mapPos2screenPos(&pos, &scrn)) {
        unit->field_0xc0 = scrn;
        unit->field_0x150.z = ang * 180.0f / PI + 180.0f;
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
}

void markPlayerDisp(SUB_SCREEN* wk, bool on)
{
    ID_UNIT* unit;

    if (!on) {
        unit = IdSub.unitPtr(0, ID_MAP_MARK);
        unit->field_0x00 &= ~8;
        unit = IdSub.unitPtr(1, ID_MAP_MARK);
        unit->field_0x00 &= ~8;
    } else {
        unit = IdSub.unitPtr(0, ID_MAP_MARK);
        setPlayerMark(unit, wk->field_0x2e0);
        unit->field_0x00 |= 8;
        unit = IdSub.unitPtr(1, ID_MAP_MARK);
        if (pSUB && pSUB->id == 3) {
            setPlayerMark(unit, wk->map->sub_mat);
            unit->field_0x00 |= 8;
        }
    }
}

/* The matrices of a model of the marks; it is not drawn itself. */
inline void SetMarkModel(cModel* model)
{
    model->cCoord::matUpdate();
    if (model->parts) {
        model->partsMatCalc();
        model->partsWorldCalc();
    }
    model->be_flag &= ~2;
}

void markGoalInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->goal = new (map->model_work[0]) cModel;
    if (area_mark[map->area].goal) {
        map->goal->modelInit(DataAdr(wk->field_0x268, 6), DataAdr(wk->field_0x264, 16));
    } else {
        map->goal->modelInit(DataAdr(wk->field_0x264, 15), DataAdr(wk->field_0x264, 16));
    }
    SetMarkModel(map->goal);
}

void markGoalQuit(SUB_SCREEN* wk)
{
    delete wk->map->goal;
}

#define GOAL_TBL(name)                      \
    tbl = name;                             \
    num = sizeof(name) / sizeof(name[0]);   \
    break

/* The place where the story goes on: the last flag that is set tells it. */
static int getGoalPos(SUB_SCREEN* wk, Vec* pos)
{
    u32 none[] = { 0 };
    u32 st1[] = { 0, 0x11, 0x12, 0x13, 0x14, 0x15, 0x2C, 0xA7, 0xA8, 0x17, 0xB, 0x2E };
    u32 st2a[] = { 0x28, 0xF, 0x2D, 0x44, 0x23, 0x45 };
    u32 st2b[] = { 0x46, 0x47, 0x48 };
    u32 st3a[] = { 0, 0x49 };
    u32 st3b[] = { 0, 0x4A, 0x4B };
    u32 st3c[] = { 0, 0x4C, 0x4D, 0x4E };
    u32 st3d[] = { 0 };
    u32 st3e[] = { 0, 0xB8, 0x4F, 0x50, 0x51, 0x52, 0x53 };
    u32 st3f[] = { 0, 0x54, 0x55 };
    u32 st4e[] = { 0 };
    u32 st4f[] = { 0 };
    u32 st4g[] = { 0 };
    u32 st5a[] = { 0, 0xBB, 0xBC, 0xBD };
    u32 st5b[] = { 0, 0xC1, 0xBE, 0xBF, 0xC2, 0xC0 };
    u32 st5c[] = { 0, 0xC7, 0xC8, 0xC9 };
    u32 st5d[] = { 0 };
    u32 st5e[] = { 0, 0xC3, 0xC4, 0xC5, 0xC6 };
    u32 st5f[] = { 0 };
    u32 st5g[] = { 0 };
    u32 st5h[] = { 0 };
    SS_MAP_WORK* map = wk->map;
    u32* tbl;
    int num;
    int no;

    switch (map->area) {
    case AREA_1: GOAL_TBL(st1);
    case AREA_2A: GOAL_TBL(st2a);
    case AREA_2B: GOAL_TBL(st2b);
    case AREA_3A: GOAL_TBL(st3a);
    case AREA_3B: GOAL_TBL(st3b);
    case AREA_3C: GOAL_TBL(st3c);
    case AREA_3D: GOAL_TBL(st3d);
    case AREA_3E: GOAL_TBL(st3e);
    case AREA_3F: GOAL_TBL(st3f);
    case AREA_4E: GOAL_TBL(st4e);
    case AREA_4F: GOAL_TBL(st4f);
    case AREA_4G: GOAL_TBL(st4g);
    case AREA_5A: GOAL_TBL(st5a);
    case AREA_5B: GOAL_TBL(st5b);
    case AREA_5C: GOAL_TBL(st5c);
    case AREA_5D: GOAL_TBL(st5d);
    case AREA_5E: GOAL_TBL(st5e);
    case AREA_5F: GOAL_TBL(st5f);
    case AREA_5G: GOAL_TBL(st5g);
    case AREA_5H: GOAL_TBL(st5h);
    default: GOAL_TBL(none);
    }
    no = 0;
    for (int i = 1; i < num; i++) {
        if (SCF_CK((SCENARIO_FLAG)tbl[i])) {
            no = i;
        }
    }
    *pos = map->goal->getPartsPtr(no)->pos;
    return 1;
}

void markGoalDisp(SUB_SCREEN* wk, bool on)
{
    ID_UNIT* unit = IdSub.unitPtr(3, ID_MAP_MARK);

    if (!on) {
        unit->field_0x00 &= ~8;
    } else {
        Vec pos;
        Vec scrn;

        unit->field_0x00 &= ~8;
        if (getGoalPos(wk, &pos)) {
            if (mapPos2screenPos(&pos, &scrn)) {
                unit->field_0xc0 = scrn;
                unit->field_0x00 |= 8;
            }
        }
    }
}

void markMerchantInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->merchant = new (map->model_work[1]) cModel;
    if (area_mark[map->area].merchant) {
        map->merchant->modelInit(DataAdr(wk->field_0x268, 7), DataAdr(wk->field_0x264, 16));
    } else {
        map->merchant->modelInit(DataAdr(wk->field_0x264, 15), DataAdr(wk->field_0x264, 16));
    }
    SetMarkModel(map->merchant);
}

void markMerchantQuit(SUB_SCREEN* wk)
{
    delete wk->map->merchant;
}

/* The place of a merchant; false = he is not there now. */
static int getMerchantPos(SUB_SCREEN* wk, int no, Vec* pos)
{
    /* In the first area the merchants go to other places with the story. */
    MAP_FLAG_PARTS st1_0[] = { { 0x31, 0 } };
    MAP_FLAG_PARTS st1_1[] = { { 0x31, 5 }, { 0xB, 1 }, { 0x19, 2 } };
    MAP_FLAG_PARTS st1_2[] = { { 0x31, 6 }, { 0x1C, 4 }, { 0xB, 3 } };
    MAP_FLAG_PARTS st1_3[] = { { 0xB, 7 } };
    SS_MAP_WORK* map = wk->map;

    if (map->area == AREA_1) {
        MAP_FLAG_PARTS* tbl;
        int num;
        int idx;

        switch (no) {
        case 0:
            num = 1;
            tbl = st1_0;
            break;
        case 1:
            num = 3;
            tbl = st1_1;
            break;
        case 2:
            num = 3;
            tbl = st1_2;
            break;
        case 3:
            num = 1;
            tbl = st1_3;
            break;
        default:
            num = 0;
            tbl = NULL;
            break;
        }
        idx = -1;
        for (int i = 0; i < num; i++) {
            if (SCF_CK((SCENARIO_FLAG)tbl[i].flag)) {
                idx = i;
            }
        }
        if (idx != -1) {
            *pos = map->merchant->getPartsPtr(tbl[idx].parts)->pos;
            return 1;
        }
        return 0;
    }
    if (map->area == AREA_2A) {
        if (SCF_CK(SCENARIO_FLAG_58)) {
            if (no == 2) {
                return 0;
            }
        } else if (no == 7) {
            return 0;
        }
    }
    if (no < map->merchant->parts_num) {
        *pos = map->merchant->getPartsPtr(no)->pos;
        return 1;
    }
    return 0;
}

/* The number of the picture of a merchant */
static int getMerchantUnitNo(u32 no)
{
    int unit_no = 2;

    switch (no) {
    case 0:
        unit_no = 2;
        break;
    case 1:
        unit_no = 5;
        break;
    case 2:
        unit_no = 6;
        break;
    case 3:
        unit_no = 7;
        break;
    case 4:
        unit_no = 8;
        break;
    case 5:
        unit_no = 9;
        break;
    case 6:
        unit_no = 10;
        break;
    case 7:
        unit_no = 11;
        break;
    }
    return unit_no;
}

void markMerchantDisp(SUB_SCREEN* wk, bool on)
{
    ID_UNIT* unit;

    if (!on) {
        for (int i = 0; i < 8; i++) {
            unit = IdSub.unitPtr(getMerchantUnitNo(i), ID_MAP_MARK);
            unit->field_0x00 &= ~8;
        }
    } else {
        Vec pos[8];
        Vec scrn;

        for (int i = 0; i < 8; i++) {
            unit = IdSub.unitPtr(getMerchantUnitNo(i), ID_MAP_MARK);
            if (getMerchantPos(wk, i, &pos[i]) && mapPos2screenPos(&pos[i], &scrn)) {
                unit->field_0xc0 = scrn;
                unit->field_0x00 |= 8;
            } else {
                unit->field_0x00 &= ~8;
            }
        }
    }
}

void markTreasureInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->treasure = new (map->model_work[2]) cModel;
    if (area_mark[map->area].treasure) {
        map->treasure->modelInit(DataAdr(wk->field_0x268, 8), DataAdr(wk->field_0x264, 16));
    } else {
        map->treasure->modelInit(DataAdr(wk->field_0x264, 15), DataAdr(wk->field_0x264, 16));
    }
    {
        cModel* model = map->treasure;

        SetMarkModel(model);
        map->treasure_num = model->parts_num;
    }
}

void markTreasureQuit(SUB_SCREEN* wk)
{
    delete wk->map->treasure;
}

static int getTreasurePos(SUB_SCREEN* wk, int no, Vec* pos)
{
    *pos = wk->map->treasure->getPartsPtr(no)->pos;
    return 1;
}

/* Is the treasure still there? The numbers are those of the item flags. */
static int checkTreasure(int no)
{
    u8 st1[] = { 0x0E, 0x06, 0x07, 0x05, 0x01, 0x0D, 0x10, 0x04, 0x08, 0x0F, 0x15, 0x16, 0x17, 0x18 };
    u8 st2a[] = { 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x5F };
    u8 st2b[] = { 0x31, 0x32, 0x33 };
    u8 st2c[] = { 0x34 };
    u8 st3b[] = { 0x35, 0x36, 0x37 };
    u8 st3e[] = { 0x38, 0x39, 0x3A, 0x3B };
    u8 st4a[] = { 0x3C, 0x3D, 0x3E, 0x3F, 0x40 };
    u8 st4b[] = { 0x41, 0x42, 0x43, 0x44, 0x45, 0x46 };
    u8 st4c[] = { 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52 };
    u8 st4d[] = { 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E };
    u8 st4g[] = { 0x1D, 0x1C, 0x21, 0x23, 0x1B };
    u8 st5a[] = { 0x7B, 0x7C, 0x7D, 0x7E };
    u8 st5b[] = { 0x80, 0x81, 0x82, 0x83, 0x84, 0x7B, 0x96 };
    u8 st5c[] = { 0x85, 0x87, 0x86 };
    u8 st5d[] = { 0x8A, 0x8B };
    u8 st5f[] = { 0x8C, 0x8D };
    u8 st5g[] = { 0x8F, 0x90, 0x91, 0x92 };

    switch (SubScreenWk.map->area) {
    case AREA_1:
        return !Flg_ck(pG->item_flag, st1[no]);
    case AREA_2A:
        return !Flg_ck(pG->item_flag, st2a[no]);
    case AREA_2B:
        return !Flg_ck(pG->item_flag, st2b[no]);
    case AREA_2C:
        return !Flg_ck(pG->item_flag, st2c[no]);
    case AREA_3B:
        return !Flg_ck(pG->item_flag, st3b[no]);
    case AREA_3E:
        return !Flg_ck(pG->item_flag, st3e[no]);
    case AREA_4A:
        return !Flg_ck(pG->item_flag, st4a[no]);
    case AREA_4B:
        return !Flg_ck(pG->item_flag, st4b[no]);
    case AREA_4C:
        return !Flg_ck(pG->item_flag, st4c[no]);
    case AREA_4D:
        return !Flg_ck(pG->item_flag, st4d[no]);
    case AREA_4G:
        return !Flg_ck(pG->item_flag, st4g[no]);
    case AREA_5A:
        return !Flg_ck(pG->item_flag, st5a[no]);
    case AREA_5B:
        return !Flg_ck(pG->item_flag, st5b[no]);
    case AREA_5C:
        return !Flg_ck(pG->item_flag, st5c[no]);
    case AREA_5D:
        return !Flg_ck(pG->item_flag, st5d[no]);
    case AREA_5F:
        return !Flg_ck(pG->item_flag, st5f[no]);
    case AREA_5G:
        return !Flg_ck(pG->item_flag, st5g[no]);
    }
    return 0;
}

void markTreasureDisp(SUB_SCREEN* wk, bool on)
{
    SS_MAP_WORK* map = wk->map;
    ID_UNIT* unit;
    ID_UNIT* unit_got;
    int i;

    if (!on) {
        for (i = 0; i < treasure_unit_num; i++) {
            unit = IdNum.unitPtr(i, ID_MAP_TREASURE);
            unit_got = IdNum.unitPtr(i + 0x10, ID_MAP_TREASURE);
            unit->field_0x00 &= ~8;
            unit_got->field_0x00 &= ~8;
        }
    } else {
        for (i = 0; i < treasure_unit_num; i++) {
            Vec pos;
            Vec scrn;

            unit = IdNum.unitPtr(i, ID_MAP_TREASURE);
            unit_got = IdNum.unitPtr(i + 0x10, ID_MAP_TREASURE);
            if (i < map->treasure_num && (getTreasurePos(wk, i, &pos), mapPos2screenPos(&pos, &scrn))) {
                unit->field_0xc0 = scrn;
                if (checkTreasure(i)) {
                    unit->field_0x00 |= 8;
                    unit_got->field_0x00 &= ~8;
                } else {
                    unit->field_0x00 |= 8;
                    unit_got->field_0x00 |= 8;
                }
            } else {
                unit->field_0x00 &= ~8;
                unit_got->field_0x00 &= ~8;
            }
        }
    }
}

void markCoinInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->coin = new (map->model_work[3]) cModel;
    if (area_mark[map->area].coin) {
        map->coin->modelInit(DataAdr(wk->field_0x268, 9), DataAdr(wk->field_0x264, 16));
    } else {
        map->coin->modelInit(DataAdr(wk->field_0x264, 15), DataAdr(wk->field_0x264, 16));
    }
    {
        cModel* model = map->coin;

        SetMarkModel(model);
        map->coin_num = model->parts_num;
    }
}

void markCoinQuit(SUB_SCREEN* wk)
{
    delete wk->map->coin;
}

static int getCoinPos(SUB_SCREEN* wk, int no, Vec* pos)
{
    *pos = wk->map->coin->getPartsPtr(no)->pos;
    return 1;
}

/* Does the medallion still hang there? */
static int checkCoin(int stage, int no)
{
    if (SubScreenWk.map->area == AREA_1) {
        return checkSubMissionTarget(stage, no);
    }
    return 1;
}

void markCoinDisp(SUB_SCREEN* wk, bool on)
{
    SS_MAP_WORK* map = wk->map;
    ID_UNIT* unit;
    int i;

    if (!on) {
        for (i = 0; i < coin_unit_num; i++) {
            unit = IdNum.unitPtr(i, ID_MAP_COIN);
            unit->field_0x00 &= ~8;
        }
        unit = IdSub.unitPtr(0xF, ID_MAP_WINDOW);
        unit->field_0x00 &= ~8;
    } else {
        Vec pos;
        Vec scrn;
        int digit[2];
        int rest;
        int num;

        for (i = 0; i < coin_unit_num; i++) {
            unit = IdNum.unitPtr(i, ID_MAP_COIN);
            if (i < map->coin_num && (getCoinPos(wk, i, &pos), mapPos2screenPos(&pos, &scrn))) {
                unit->field_0xc0 = scrn;
                if (checkCoin(wk->field_0x220, i)) {
                    unit->field_0x00 |= 8;
                } else {
                    unit->field_0x00 &= ~8;
                }
            } else {
                unit->field_0x00 &= ~8;
            }
        }
        unit = IdSub.unitPtr(0xF, ID_MAP_WINDOW);
        if (map->area == AREA_1) {
            unit->field_0x00 |= 8;
        } else {
            unit->field_0x00 &= ~8;
        }
        rest = 0;
        for (int j = 0; j < map->coin_num; j++) {
            if (checkCoin(wk->field_0x220, j)) {
                rest++;
            }
        }
        num = map->coin_num - rest;
        for (int j = 0; j < 2; j++) {
            digit[j] = num % 10;
            num /= 10;
        }
        for (i = 0; i < 2; i++) {
            unit = IdSub.unitPtr(0x12 - i, ID_MAP_WINDOW);
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = digit[i];
        }
        num = map->coin_num;
        for (int j = 0; j < 2; j++) {
            digit[j] = num % 10;
            num /= 10;
        }
        for (i = 0; i < 2; i++) {
            unit = IdSub.unitPtr(0x15 - i, ID_MAP_WINDOW);
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = digit[i];
        }
    }
}

void markSaveInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->save = new (map->model_work[4]) cModel;
    if (area_mark[map->area].save) {
        map->save->modelInit(DataAdr(wk->field_0x268, 10), DataAdr(wk->field_0x264, 16));
    } else {
        map->save->modelInit(DataAdr(wk->field_0x264, 15), DataAdr(wk->field_0x264, 16));
    }
    {
        cModel* model = map->save;

        SetMarkModel(model);
        map->save_num = model->parts_num;
    }
}

void markSaveQuit(SUB_SCREEN* wk)
{
    delete wk->map->save;
}

static int getSavePos(SUB_SCREEN* wk, int no, Vec* pos)
{
    *pos = wk->map->save->getPartsPtr(no)->pos;
    return 1;
}

void markSaveDisp(SUB_SCREEN* wk, bool on)
{
    SS_MAP_WORK* map = wk->map;
    ID_UNIT* unit;
    int i;

    if (!on) {
        for (i = 0; i < save_unit_num; i++) {
            unit = IdNum.unitPtr(i, ID_MAP_MARK);
            unit->field_0x00 &= ~8;
        }
    } else {
        Vec pos;
        Vec scrn;

        for (i = 0; i < save_unit_num; i++) {
            unit = IdNum.unitPtr(i, ID_MAP_MARK);
            if (i < map->save_num && (getSavePos(wk, i, &pos), mapPos2screenPos(&pos, &scrn))) {
                unit->field_0xc0 = scrn;
                unit->field_0x00 |= 8;
            } else {
                unit->field_0x00 &= ~8;
            }
        }
    }
}

/* Where a place of the map lies on the screen; false = outside of the picture. */
int mapPos2screenPos(Vec* pos, Vec* scrn)
{
    SUB_SCREEN* wk = &SubScreenWk;
    Mtx inv;
    float x;
    float y;

    PSMTXInverse(pG->camera.mtx, inv);
    PSMTXMultVec(inv, pos, scrn);
    if (scrn->z > -ABSF(ZNEAR)) {
        return 0;
    }
    float ang = RAD(pG->camera.fovy * 0.5f);
    y = ABSF(scrn->z) * Vu0Tanf(ang);
    x = y * (4.0f / 3.0f);
    scrn_w = wk->map->id_w;
    scrn_h = wk->map->id_h;
    scrn->x = scrn_w * 0.5f / x * scrn->x;
    scrn->y = scrn_h * 0.5f / y * scrn->y;
    scrn->z = scrn->z * 0.0f;
    scrn->x = -wk->map->id_x + scrn->x;
    scrn->y = -wk->map->id_y * 0.5f + scrn->y;
    scrn->x = -scrn->x;
    scrn->y = -scrn->y;
    scrn->z = -scrn->z;
    if (scrn->x > 352.0f) {
        return 0;
    }
    if (scrn->x < -352.0f) {
        return 0;
    }
    if (scrn->y > 281.6f) {
        return 0;
    }
    if (scrn->y < -281.6f) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM(mapPositionCheck__FP10cSatHeaderT0PA3_fN22fUiUi);

MAP_DISP_FLAG* searchMapDispFlag(u16 room, MAP_DISP_FLAG* tbl, int num)
{
    for (int i = 0; i < num; i++) {
        if (room == tbl[i].room) {
            return &tbl[i];
        }
    }
    return NULL;
}

INCLUDE_ASM(func_00010998);

/* The file of a room begins with the number of its offsets, two of them are the hit models. */
static int getMapModelNum(MAP_DATA* map)
{
    return map->data[0] - 2;
}

static u32 getMapModel(MAP_DATA* map, int no)
{
    u32* data = map->data;

    return DataAdr(data, no + 4);
}

static cSatHeader* getMapSat(MAP_DATA* map, int no)
{
    return (cSatHeader*)((u32)map->data + (map->data + getMapModelNum(map))[no + 4]);
}

int mapDataInit_St1(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x100;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x101;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x102;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x103;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x104;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    p->room = 0x105;
    p->data = (u32*)DataAdr(wk->field_0x268, 16);
    p++;
    p->room = 0x106;
    p->data = (u32*)DataAdr(wk->field_0x268, 17);
    p++;
    p->room = 0x107;
    p->data = (u32*)DataAdr(wk->field_0x268, 18);
    p++;
    p->room = 0x108;
    p->data = (u32*)DataAdr(wk->field_0x268, 19);
    p++;
    p->room = 0x109;
    p->data = (u32*)DataAdr(wk->field_0x268, 20);
    p++;
    p->room = 0x10A;
    p->data = (u32*)DataAdr(wk->field_0x268, 21);
    p++;
    p->room = 0x10B;
    p->data = (u32*)DataAdr(wk->field_0x268, 22);
    p++;
    p->room = 0x10C;
    p->data = (u32*)DataAdr(wk->field_0x268, 23);
    p++;
    p->room = 0x10D;
    p->data = (u32*)DataAdr(wk->field_0x268, 24);
    p->ang = -40.0f;
    p++;
    p->room = 0x10E;
    p->data = (u32*)DataAdr(wk->field_0x268, 25);
    p++;
    p->room = 0x10F;
    p->data = (u32*)DataAdr(wk->field_0x268, 26);
    p++;
    p->room = 0x117;
    p->data = (u32*)DataAdr(wk->field_0x268, 27);
    p->ang = -70.0f;
    p++;
    p->room = 0x11C;
    p->data = (u32*)DataAdr(wk->field_0x268, 28);
    p++;
    p->room = 0x11D;
    p->data = (u32*)DataAdr(wk->field_0x268, 29);
    p++;
    p->room = 0x11E;
    p->data = (u32*)DataAdr(wk->field_0x268, 30);
    p++;
    p->room = 0x11F;
    p->data = (u32*)DataAdr(wk->field_0x268, 31);
    p++;
    p->room = 0x200;
    p->data = (u32*)DataAdr(wk->field_0x268, 32);
    p++;
    return p - g_map_data;
}

int mapDataInit_St2A(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x200;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x201;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x202;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x203;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x204;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    p->room = 0x205;
    p->data = (u32*)DataAdr(wk->field_0x268, 16);
    p++;
    p->room = 0x206;
    p->data = (u32*)DataAdr(wk->field_0x268, 17);
    p++;
    p->room = 0x207;
    p->data = (u32*)DataAdr(wk->field_0x268, 18);
    p++;
    p->room = 0x208;
    p->data = (u32*)DataAdr(wk->field_0x268, 19);
    p++;
    p->room = 0x209;
    p->data = (u32*)DataAdr(wk->field_0x268, 20);
    p++;
    p->room = 0x20A;
    p->data = (u32*)DataAdr(wk->field_0x268, 21);
    p++;
    p->room = 0x20B;
    p->data = (u32*)DataAdr(wk->field_0x268, 22);
    p++;
    p->room = 0x20C;
    p->data = (u32*)DataAdr(wk->field_0x268, 23);
    p++;
    p->room = 0x20D;
    p->data = (u32*)DataAdr(wk->field_0x268, 24);
    p++;
    p->room = 0x20E;
    p->data = (u32*)DataAdr(wk->field_0x268, 25);
    p++;
    p->room = 0x20F;
    p->data = (u32*)DataAdr(wk->field_0x268, 26);
    p++;
    p->room = 0x210;
    p->data = (u32*)DataAdr(wk->field_0x268, 27);
    p++;
    p->room = 0x211;
    p->data = (u32*)DataAdr(wk->field_0x268, 28);
    p++;
    p->room = 0x212;
    p->data = (u32*)DataAdr(wk->field_0x268, 29);
    p++;
    p->room = 0x213;
    p->data = (u32*)DataAdr(wk->field_0x268, 30);
    p++;
    p->room = 0x214;
    p->data = (u32*)DataAdr(wk->field_0x268, 31);
    p++;
    p->room = 0x215;
    p->data = (u32*)DataAdr(wk->field_0x268, 32);
    p++;
    p->room = 0x216;
    p->data = (u32*)DataAdr(wk->field_0x268, 33);
    p++;
    p->room = 0x217;
    p->data = (u32*)DataAdr(wk->field_0x268, 34);
    p++;
    p->room = 0x218;
    p->data = (u32*)DataAdr(wk->field_0x268, 35);
    p++;
    p->room = 0x219;
    p->data = (u32*)DataAdr(wk->field_0x268, 36);
    p++;
    p->room = 0x222;
    p->data = (u32*)DataAdr(wk->field_0x268, 37);
    p->ang = -90.0f;
    p++;
    p->room = 0x814;
    p->data = (u32*)DataAdr(wk->field_0x268, 38);
    p++;
    return p - g_map_data;
}

int mapDataInit_St2B(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x21D;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x220;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x221;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x223;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x224;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    p->room = 0x225;
    p->data = (u32*)DataAdr(wk->field_0x268, 16);
    p++;
    p->room = 0x226;
    p->data = (u32*)DataAdr(wk->field_0x268, 17);
    p->ang = -90.0f;
    p++;
    p->room = 0x227;
    p->data = (u32*)DataAdr(wk->field_0x268, 18);
    p->ang = -90.0f;
    p++;
    p->room = 0x228;
    p->data = (u32*)DataAdr(wk->field_0x268, 19);
    p->ang = -90.0f;
    p++;
    p->room = 0x229;
    p->data = (u32*)DataAdr(wk->field_0x268, 20);
    p++;
    p->room = 0x22A;
    p->data = (u32*)DataAdr(wk->field_0x268, 21);
    p->ang = -90.0f;
    p++;
    return p - g_map_data;
}

int mapDataInit_St2C(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x21A;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p->ang = -90.0f;
    p++;
    p->room = 0x21B;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p->ang = -90.0f;
    p++;
    return p - g_map_data;
}

int mapDataInit_St3A(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x300;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3B(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x301;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x303;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x304;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x305;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x306;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3C(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x306;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x307;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x308;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x309;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x30A;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    p->room = 0x30B;
    p->data = (u32*)DataAdr(wk->field_0x268, 16);
    p++;
    p->room = 0x30C;
    p->data = (u32*)DataAdr(wk->field_0x268, 17);
    p++;
    p->room = 0x30E;
    p->data = (u32*)DataAdr(wk->field_0x268, 18);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3D(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x310;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x311;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x30D;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x30F;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    p->room = 0x312;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x334;
    p->data = (u32*)DataAdr(wk->field_0x268, 16);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3E(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x315;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x316;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x317;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x318;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x31A;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    p->room = 0x31B;
    p->data = (u32*)DataAdr(wk->field_0x268, 16);
    p++;
    p->room = 0x31D;
    p->data = (u32*)DataAdr(wk->field_0x268, 17);
    p++;
    p->room = 0x31C;
    p->data = (u32*)DataAdr(wk->field_0x268, 18);
    p++;
    p->room = 0x320;
    p->data = (u32*)DataAdr(wk->field_0x268, 19);
    p++;
    p->room = 0x321;
    p->data = (u32*)DataAdr(wk->field_0x268, 20);
    p++;
    p->room = 0x325;
    p->data = (u32*)DataAdr(wk->field_0x268, 21);
    p++;
    p->room = 0x326;
    p->data = (u32*)DataAdr(wk->field_0x268, 22);
    p++;
    p->room = 0x327;
    p->data = (u32*)DataAdr(wk->field_0x268, 23);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3F(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x329;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x330;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x331;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x332;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x333;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4A(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x400;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4B(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x402;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4C(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x403;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4D(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x404;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4E(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x405;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4F(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x406;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4G(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x40A;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x40B;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x40C;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x40D;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x40E;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    p->room = 0x40F;
    p->data = (u32*)DataAdr(wk->field_0x268, 16);
    p++;
    p->room = 0x410;
    p->data = (u32*)DataAdr(wk->field_0x268, 17);
    p++;
    p->room = 0x411;
    p->data = (u32*)DataAdr(wk->field_0x268, 18);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5A(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x500;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x501;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x502;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x503;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p->ang = -70.0f;
    p++;
    return p - g_map_data;
}

int mapDataInit_St5B(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x504;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x505;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x506;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x507;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x508;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    p->room = 0x509;
    p->data = (u32*)DataAdr(wk->field_0x268, 16);
    p++;
    p->room = 0x50A;
    p->data = (u32*)DataAdr(wk->field_0x268, 17);
    p++;
    p->room = 0x50B;
    p->data = (u32*)DataAdr(wk->field_0x268, 18);
    p++;
    p->room = 0x520;
    p->data = (u32*)DataAdr(wk->field_0x268, 19);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5C(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x50C;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x50D;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x50E;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x50F;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x510;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5D(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x512;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x514;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5E(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x513;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5F(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x515;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x516;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x517;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5G(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x518;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x519;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x51A;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    p->room = 0x51B;
    p->data = (u32*)DataAdr(wk->field_0x268, 14);
    p++;
    p->room = 0x51C;
    p->data = (u32*)DataAdr(wk->field_0x268, 15);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5H(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x51D;
    p->data = (u32*)DataAdr(wk->field_0x268, 11);
    p++;
    p->room = 0x51E;
    p->data = (u32*)DataAdr(wk->field_0x268, 12);
    p++;
    p->room = 0x51F;
    p->data = (u32*)DataAdr(wk->field_0x268, 13);
    p++;
    return p - g_map_data;
}


INCLUDE_ASM(func_00012DE0);

INCLUDE_ASM(func_00013090);

INCLUDE_ASM(func_00013120);

INCLUDE_ASM(func_000137D0);

INCLUDE_ASM(func_000138A8);

INCLUDE_ASM(func_00013A08);

INCLUDE_ASM(func_00013B68);

INCLUDE_ASM(func_00013DA8);

INCLUDE_ASM(func_00013E10);

INCLUDE_ASM(func_00014060);

INCLUDE_ASM(func_00014250);

INCLUDE_ASM(func_000142D8);

INCLUDE_ASM(func_00014590);

INCLUDE_ASM(func_00014628);

INCLUDE_ASM(func_000146D0);

INCLUDE_ASM(func_000146F8);

INCLUDE_ASM(func_000147A0);

INCLUDE_ASM(func_00014818);

INCLUDE_ASM(func_00014B78);

INCLUDE_ASM(func_00014C98);

INCLUDE_ASM(init__9SsMapInitP10SUB_SCREEN);

INCLUDE_ASM(move__9SsMapInitP10SUB_SCREEN);

INCLUDE_ASM(init__9SsMapMainP10SUB_SCREEN);

INCLUDE_ASM(func_00015C50);

INCLUDE_ASM(func_00015C90);

INCLUDE_ASM(func_00015CB8);

INCLUDE_ASM(func_00015D08);

INCLUDE_ASM(func_00015E10);

INCLUDE_ASM(func_00015E98);

INCLUDE_ASM(move__9SsMapMainP10SUB_SCREEN);

INCLUDE_ASM(quit__9SsMapMainP10SUB_SCREEN);

INCLUDE_ASM(func_000165F0);

INCLUDE_ASM(func_00016668);

INCLUDE_ASM(move__8MapFocusP10SUB_SCREEN);

INCLUDE_ASM(move__9MapEntireP10SUB_SCREEN);

INCLUDE_ASM(init__9MapZoomInP10SUB_SCREEN);

INCLUDE_ASM(move__9MapZoomInP10SUB_SCREEN);

INCLUDE_ASM(init__10MapZoomOutP10SUB_SCREEN);

INCLUDE_ASM(move__10MapZoomOutP10SUB_SCREEN);

INCLUDE_ASM(move__7MapReadP10SUB_SCREEN);

INCLUDE_ASM(init__13MapModeSelectP10SUB_SCREEN);

INCLUDE_ASM(func_00017168);

INCLUDE_ASM(func_00017188);

INCLUDE_ASM(move__13MapModeSelectP10SUB_SCREEN);

INCLUDE_ASM(quit__13MapModeSelectP10SUB_SCREEN);




INCLUDE_ASM(func_000176E8);
INCLUDE_ASM(func_000177D8);
INCLUDE_ASM(func_000177F8);
INCLUDE_ASM(func_000178C8);

INCLUDE_ASM(func_000178E0);

INCLUDE_ASM(func_00017928);

INCLUDE_ASM(func_000179B0);

INCLUDE_ASM(func_000179C8);

INCLUDE_ASM(func_00017A10);

INCLUDE_ASM(func_00017A98);

INCLUDE_ASM(func_00017AB0);

INCLUDE_ASM(func_00017AF8);

INCLUDE_ASM(func_00017B80);

/* inline functions */
INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(func_00017CE8);

INCLUDE_ASM(func_00017D10);

INCLUDE_ASM(func_00017D50);

/* inline functions */
INCLUDE_ASM(_$_4cSat);

INCLUDE_ASM(__tf4cSat);

INCLUDE_ASM(_$_9SsMapInit);

INCLUDE_ASM(__tf9SsMapInit);

INCLUDE_ASM(__9SsMapInit);

INCLUDE_ASM(_$_9SsMapMain);

INCLUDE_ASM(__tf9SsMapMain);

INCLUDE_ASM(__9SsMapMain);

INCLUDE_ASM(_$_8MapFocus);

INCLUDE_ASM(__tf8MapFocus);

INCLUDE_ASM(__8MapFocus);

INCLUDE_ASM(_$_9MapEntire);

INCLUDE_ASM(__tf9MapEntire);

INCLUDE_ASM(__9MapEntire);

INCLUDE_ASM(_$_9MapZoomIn);

INCLUDE_ASM(__tf9MapZoomIn);

INCLUDE_ASM(__9MapZoomIn);

INCLUDE_ASM(_$_10MapZoomOut);

INCLUDE_ASM(__tf10MapZoomOut);

INCLUDE_ASM(__10MapZoomOut);

INCLUDE_ASM(_$_7MapRead);

INCLUDE_ASM(__tf7MapRead);

INCLUDE_ASM(__7MapRead);

INCLUDE_ASM(_$_13MapModeSelect);

INCLUDE_ASM(__tf13MapModeSelect);

INCLUDE_ASM(__13MapModeSelect);

INCLUDE_ASM(func_00018878);

INCLUDE_ASM(func_00018880);

/* inline functions */
INCLUDE_ASM(quit__t6Widget1Z10SUB_SCREENP10SUB_SCREEN);

INCLUDE_ASM(__dl__5cUnitPvUi);

INCLUDE_ASM(__tf9SsCapInit);
