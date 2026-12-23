/* The screen with the map. */
#include "at_check.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "dvd.h"
#include "fade.h"
#include "fade_white.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "libc.h"
#include "light.h"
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
#include "atari.h"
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

/* A door on the map */
struct MAP_DOOR_INFO {
    s8 parts;                        /* 0x00: of the map, where it stands; negative = no model of the map */
    u8 ang;                          /* 0x01: in degrees */
    u8 flag_type;                    /* 0x02: 1 = scenario_flag, 2 = door_flag tells that it is open */
    u8 flag;                         /* 0x03 */
    u8 key;                          /* 0x04: the item that opens it */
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

/* The doors of every area; the first one of each is no door */
MAP_DOOR_INFO St0_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
};
MAP_DOOR_INFO St1_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 2, 0x18, 0xFF },
    { 1, 90, 0, 0x00, 0xFF },
    { 2, 105, 2, 0x0C, 0x8B },
    { 3, 90, 2, 0x0F, 0xFF },
    { 4, 64, 2, 0x02, 0x3B },
    { 5, 0, 0, 0x00, 0xFF },
    { 6, 124, 2, 0x1E, 0xFF },
    { 7, 110, 2, 0x03, 0x3C },
    { 8, 90, 2, 0x20, 0xFF },
    { 9, 164, 0, 0x00, 0xFF },
    { 10, 114, 2, 0x22, 0xFF },
    { 11, 90, 2, 0x04, 0xFF },
    { 12, 43, 2, 0x23, 0xFF },
    { 13, 100, 0, 0x00, 0xFF },
    { 14, 90, 2, 0x25, 0xFF },
    { 15, 90, 0, 0x00, 0xFF },
    { 16, 0, 0, 0x00, 0xFF },
    { 17, 0, 0, 0x00, 0xFF },
    { 18, 105, 2, 0x09, 0xA6 },
    { 19, 90, 2, 0x08, 0x3D },
    { 20, 0, 2, 0x0B, 0x8C },
    { 21, 90, 2, 0x2C, 0xFF },
    { 22, 90, 2, 0x2D, 0xFF },
    { 23, 110, 2, 0x27, 0xFF },
    { 24, 110, 2, 0x07, 0xFF },
    { 25, 139, 1, 0x27, 0xFF },
    { 26, 90, 2, 0x2E, 0xFF },
    { 27, 0, 2, 0x2F, 0xFF },
    { 28, 20, 2, 0x30, 0xFF },
    { 29, 0, 2, 0x31, 0xFF },
};
MAP_DOOR_INFO St2A_door_info[] = {
    { -1, 90, 0, 0x00, 0xFF },
    { 0, 0, 0, 0x00, 0xFF },
    { 1, 0, 0, 0x00, 0xFF },
    { 2, 0, 2, 0x42, 0xFF },
    { 3, 0, 0, 0x00, 0xFF },
    { 4, 0, 0, 0x00, 0xFF },
    { 5, 0, 2, 0x42, 0xFF },
    { 6, 90, 0, 0x00, 0xFF },
    { 7, 90, 2, 0x44, 0xFF },
    { 8, 90, 2, 0x41, 0xFF },
    { 9, 90, 0, 0x00, 0xFF },
    { 10, 0, 0, 0x00, 0xFF },
    { 11, 135, 2, 0x53, 0xFF },
    { 12, 0, 2, 0x36, 0xFF },
    { 13, 0, 0, 0x00, 0xFF },
    { 14, 90, 2, 0x0A, 0xFF },
    { 15, 90, 0, 0x00, 0xFF },
    { 16, 90, 2, 0x41, 0xFF },
    { 17, 90, 0, 0x00, 0xFF },
    { 18, 90, 2, 0x11, 0xFF },
    { 19, 0, 2, 0x0E, 0xA7 },
    { 20, 90, 0, 0x00, 0xFF },
    { 21, 0, 0, 0x00, 0xFF },
    { 22, 0, 0, 0x00, 0xFF },
    { 23, 90, 0, 0x00, 0xFF },
    { 24, 90, 0, 0x00, 0xFF },
    { 25, 0, 2, 0x3D, 0xFF },
    { 26, 90, 0, 0x00, 0xFF },
    { 27, 0, 1, 0x57, 0xFF },
    { 28, 90, 0, 0x00, 0xFF },
    { 29, 90, 2, 0x3C, 0xFF },
    { 30, 90, 0, 0x00, 0xFF },
    { 31, 90, 2, 0x3B, 0xFF },
    { 32, 0, 2, 0x32, 0xFF },
    { 33, 0, 2, 0x34, 0xFF },
    { 34, 0, 2, 0x43, 0xC3 },
    { 35, 90, 2, 0x4E, 0xFF },
    { 36, 90, 2, 0x35, 0xA3 },
    { 37, 90, 2, 0x40, 0xFF },
    { 38, 0, 2, 0x4F, 0xFF },
    { 39, 45, 2, 0x37, 0x7A },
    { 40, 90, 2, 0x3F, 0xFF },
    { 41, 90, 2, 0x3E, 0xFF },
    { 42, 0, 2, 0x3A, 0xFF },
    { 43, 90, 2, 0x4D, 0xFF },
    { 44, 0, 2, 0x39, 0xFF },
    { 45, 90, 2, 0x56, 0xFF },
    { 46, 0, 2, 0x4C, 0xFF },
    { 47, 90, 2, 0x38, 0xFF },
    { 48, 90, 2, 0x57, 0xFF },
    { 49, 90, 2, 0x54, 0xFF },
    { 50, 0, 2, 0x55, 0xFF },
};
MAP_DOOR_INFO St2B_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 90, 2, 0x45, 0xFF },
    { 1, 90, 2, 0x50, 0xFF },
    { 2, 0, 2, 0x46, 0xFF },
    { 3, 90, 2, 0x52, 0xFF },
    { 4, 90, 2, 0x47, 0x82 },
    { 5, 90, 0, 0x00, 0xFF },
    { 6, 90, 2, 0x4B, 0xFF },
    { 7, 67, 0, 0x00, 0xFF },
    { 8, 67, 2, 0x4A, 0xFF },
    { 9, 109, 2, 0x4B, 0xFF },
    { 10, 0, 2, 0x49, 0xFF },
    { 11, 144, 2, 0x58, 0xFF },
};
MAP_DOOR_INFO St2C_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 90, 2, 0x48, 0x7B },
    { 1, 0, 0, 0x00, 0xFF },
    { 2, 90, 2, 0x51, 0xFF },
    { 3, 90, 2, 0x59, 0xFF },
};
MAP_DOOR_INFO St3A_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 90, 2, 0x5A, 0xFF },
};
MAP_DOOR_INFO St3B_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 0, 0x00, 0xFF },
    { 1, 0, 0, 0x00, 0xFF },
    { 2, 90, 2, 0x14, 0xFF },
    { 3, 0, 0, 0x00, 0xFF },
    { 4, 90, 0, 0x00, 0xFF },
    { 5, 90, 2, 0x5B, 0xFF },
};
MAP_DOOR_INFO St3C_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 90, 0, 0x00, 0xFF },
    { 1, 90, 0, 0x00, 0xFF },
    { 2, 0, 0, 0x00, 0xFF },
    { 3, 0, 2, 0x12, 0x84 },
    { 4, 0, 2, 0x17, 0x92 },
    { 5, 90, 0, 0x00, 0xFF },
    { 6, 0, 0, 0x00, 0xFF },
    { 7, 90, 2, 0x61, 0xFF },
    { 8, 90, 2, 0x60, 0xFF },
    { 9, 90, 2, 0x13, 0x83 },
};
MAP_DOOR_INFO St3D_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 90, 2, 0x64, 0xFF },
    { 1, 90, 0, 0x00, 0xFF },
    { 2, 0, 2, 0x62, 0xFF },
    { 3, 90, 0, 0x00, 0xFF },
    { 4, 0, 2, 0x63, 0xFF },
};
MAP_DOOR_INFO St3E_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 45, 2, 0x6C, 0xFF },
    { 1, 0, 2, 0x6F, 0xFF },
    { 2, 0, 0, 0x00, 0xFF },
    { 3, 90, 0, 0x00, 0xFF },
    { 4, 90, 0, 0x00, 0xFF },
    { 5, 0, 2, 0x74, 0xFF },
    { 6, 90, 2, 0x6A, 0xFF },
    { 7, 90, 0, 0x00, 0xFF },
    { 8, 90, 0, 0x00, 0xFF },
    { 9, 90, 0, 0x00, 0xFF },
    { 10, 0, 0, 0x00, 0xFF },
    { 11, 0, 0, 0x00, 0xFF },
    { 11, 0, 0, 0x00, 0xFF },
    { 12, 90, 2, 0x65, 0xFF },
    { 13, 90, 2, 0x66, 0xFF },
    { 14, 90, 2, 0x67, 0xFF },
    { 15, 135, 0, 0x00, 0xFF },
    { 16, 51, 2, 0x69, 0xFF },
    { 17, 0, 2, 0x70, 0xFF },
    { 18, 90, 2, 0x75, 0xFF },
    { 19, 90, 2, 0x71, 0xFF },
    { 20, 21, 2, 0x6E, 0xFF },
    { 21, 83, 2, 0x6D, 0xFF },
    { 22, 0, 2, 0x6B, 0xFF },
    { 23, 90, 2, 0x79, 0xFF },
    { 24, 90, 2, 0x78, 0xFF },
    { 25, 0, 2, 0x7A, 0xFF },
    { 26, 90, 2, 0x7B, 0xFF },
};
MAP_DOOR_INFO St3F_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 0, 0x00, 0xFF },
    { 1, 135, 0, 0x00, 0xFF },
    { 2, 90, 0, 0x00, 0xFF },
    { 3, 90, 0, 0x00, 0xFF },
    { 4, 90, 2, 0x74, 0xFF },
    { 5, 0, 2, 0x7C, 0xFF },
};
MAP_DOOR_INFO St4G_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 2, 0x7D, 0xFF },
    { 1, 90, 0, 0x00, 0xFF },
    { 2, 90, 0, 0x00, 0xFF },
    { 3, 0, 0, 0x00, 0xFF },
    { 4, 0, 0, 0x00, 0xFF },
    { 5, 90, 0, 0x00, 0xFF },
    { 6, 0, 0, 0x00, 0xFF },
    { 7, 90, 2, 0x7E, 0xFF },
    { 8, 0, 2, 0x7F, 0xFF },
    { 9, 90, 2, 0x80, 0xFF },
};
MAP_DOOR_INFO St5A_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 1, 0x57, 0xFF },
    { 1, 64, 2, 0x81, 0x3B },
    { 2, 124, 1, 0x57, 0xFF },
    { 3, 110, 2, 0x82, 0x3C },
    { 4, 90, 1, 0x57, 0xFF },
    { 5, 114, 1, 0x57, 0xFF },
    { 6, 110, 1, 0x57, 0xFF },
};
MAP_DOOR_INFO St5B_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 0, 0x00, 0xFF },
    { 1, 90, 2, 0x83, 0x81 },
    { 2, 105, 1, 0x57, 0xFF },
    { 3, 90, 1, 0x57, 0xFF },
    { 4, 64, 1, 0x57, 0xFF },
    { 5, 124, 1, 0x57, 0xFF },
    { 6, 164, 0, 0x00, 0xFF },
    { 7, 114, 0, 0x00, 0xFF },
    { 8, 90, 1, 0x57, 0xFF },
    { 9, 43, 0, 0x00, 0xFF },
    { 10, 100, 1, 0x57, 0xFF },
    { 11, 90, 1, 0x57, 0xFF },
    { 12, 90, 0, 0x00, 0xFF },
    { 13, 0, 0, 0x00, 0xFF },
    { 14, 20, 0, 0x00, 0xFF },
    { 15, 0, 0, 0x00, 0xFF },
    { 16, 105, 0, 0x00, 0xFF },
};
MAP_DOOR_INFO St5C_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 0, 0x00, 0xFF },
    { 1, 0, 0, 0x00, 0xFF },
    { 2, 0, 0, 0x00, 0xFF },
    { 3, 90, 0, 0x00, 0xFF },
    { 4, 0, 1, 0x57, 0xFF },
    { 5, 135, 1, 0x57, 0xFF },
    { 6, 0, 1, 0x57, 0xFF },
    { 7, 90, 1, 0x57, 0xFF },
    { 8, 90, 2, 0x84, 0xFF },
    { 9, 0, 1, 0x57, 0xFF },
    { 10, 45, 0, 0x00, 0xFF },
    { 11, 0, 0, 0x00, 0xFF },
    { 12, 0, 1, 0x57, 0xFF },
};
MAP_DOOR_INFO St5D_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 0, 0x00, 0xFF },
    { 1, 90, 0, 0x00, 0xFF },
    { 2, 90, 0, 0x00, 0xFF },
    { 3, 90, 2, 0x97, 0xFF },
};
MAP_DOOR_INFO St5E_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 0, 0x00, 0xFF },
    { 1, 90, 0, 0x00, 0xFF },
};
MAP_DOOR_INFO St5F_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 0, 0x00, 0xFF },
    { 1, 0, 0, 0x00, 0xFF },
    { 2, 90, 0, 0x00, 0xFF },
};
MAP_DOOR_INFO St5G_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 1, 0x57, 0xFF },
    { 1, 21, 2, 0x95, 0xFF },
    { 2, 83, 2, 0x96, 0xFF },
    { 3, 45, 2, 0x98, 0xFF },
    { 4, 90, 0, 0x00, 0xFF },
    { 5, 90, 0, 0x00, 0xFF },
    { 6, 0, 0, 0x00, 0xFF },
    { 7, 0, 0, 0x00, 0xFF },
    { 8, 90, 0, 0x00, 0xFF },
};
MAP_DOOR_INFO St5H_door_info[] = {
    { -1, 0, 0, 0x00, 0xFF },
    { 0, 0, 1, 0x57, 0xFF },
    { 1, 90, 1, 0x57, 0xFF },
    { 2, 90, 0, 0x00, 0xFF },
    { 3, 0, 0, 0x00, 0xFF },
    { 4, 135, 0, 0x00, 0xFF },
    { 5, 90, 0, 0x00, 0xFF },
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
/* GUESS: nothing reads these bytes; known is only that two zero words stand here. */
static int unused_0 = 0;
static int unused_1 = 0;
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
            if (SubScreenWk.open_flag == SS_OPEN_MAP && SubScreenWk.attr && room == 0x304) {
                area = AREA_3C;
            }
            break;
        case 0x306:
            if (SubScreenWk.pl_mat[3][1] >= 2000.0f) {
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
    float w = fabsf(unit->width);
    float h = fabsf(unit->height);

    if (h <= w * 0.75f) {
        h = w * 0.75f;
    } else {
        w = h / 0.75f;
    }
    wk->map->id_x = unit->pos.x;
    wk->map->id_y = unit->pos.y;
    wk->map->id_w = w;
    wk->map->id_h = h;
    pos.x = unit->pos.x;
    pos.y = -unit->pos.y;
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

    IdSub.unitPtr(0x31, ID_MAP_WINDOW)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0x32, ID_MAP_WINDOW)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0x33, ID_MAP_WINDOW)->be_flag &= ~ID_BE_TRANS;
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
        IdSub.unitPtr(no, ID_MAP_WINDOW)->be_flag |= ID_BE_TRANS;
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
        unit->pos = scrn;
        unit->ang.z = ang * 180.0f / PI + 180.0f;
        unit->be_flag |= ID_BE_TRANS;
    } else {
        unit->be_flag &= ~ID_BE_TRANS;
    }
}

void markPlayerDisp(SUB_SCREEN* wk, bool on)
{
    ID_UNIT* unit;

    if (!on) {
        unit = IdSub.unitPtr(0, ID_MAP_MARK);
        unit->be_flag &= ~ID_BE_TRANS;
        unit = IdSub.unitPtr(1, ID_MAP_MARK);
        unit->be_flag &= ~ID_BE_TRANS;
    } else {
        unit = IdSub.unitPtr(0, ID_MAP_MARK);
        setPlayerMark(unit, wk->pl_map_mat);
        unit->be_flag |= ID_BE_TRANS;
        unit = IdSub.unitPtr(1, ID_MAP_MARK);
        if (pSUB && pSUB->id == 3) {
            setPlayerMark(unit, wk->map->sub_mat);
            unit->be_flag |= ID_BE_TRANS;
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
    model->be_flag &= ~BE_TRANS;
}

void markGoalInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->goal = new (map->model_work[0]) cModel;
    if (area_mark[map->area].goal) {
        map->goal->modelInit(DataAdr(wk->map_data2, 6), DataAdr(wk->map_data, 16));
    } else {
        map->goal->modelInit(DataAdr(wk->map_data, 15), DataAdr(wk->map_data, 16));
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
        unit->be_flag &= ~ID_BE_TRANS;
    } else {
        Vec pos;
        Vec scrn;

        unit->be_flag &= ~ID_BE_TRANS;
        if (getGoalPos(wk, &pos)) {
            if (mapPos2screenPos(&pos, &scrn)) {
                unit->pos = scrn;
                unit->be_flag |= ID_BE_TRANS;
            }
        }
    }
}

void markMerchantInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->merchant = new (map->model_work[1]) cModel;
    if (area_mark[map->area].merchant) {
        map->merchant->modelInit(DataAdr(wk->map_data2, 7), DataAdr(wk->map_data, 16));
    } else {
        map->merchant->modelInit(DataAdr(wk->map_data, 15), DataAdr(wk->map_data, 16));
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
            unit->be_flag &= ~ID_BE_TRANS;
        }
    } else {
        Vec pos[8];
        Vec scrn;

        for (int i = 0; i < 8; i++) {
            unit = IdSub.unitPtr(getMerchantUnitNo(i), ID_MAP_MARK);
            if (getMerchantPos(wk, i, &pos[i]) && mapPos2screenPos(&pos[i], &scrn)) {
                unit->pos = scrn;
                unit->be_flag |= ID_BE_TRANS;
            } else {
                unit->be_flag &= ~ID_BE_TRANS;
            }
        }
    }
}

void markTreasureInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->treasure = new (map->model_work[2]) cModel;
    if (area_mark[map->area].treasure) {
        map->treasure->modelInit(DataAdr(wk->map_data2, 8), DataAdr(wk->map_data, 16));
    } else {
        map->treasure->modelInit(DataAdr(wk->map_data, 15), DataAdr(wk->map_data, 16));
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
            unit->be_flag &= ~ID_BE_TRANS;
            unit_got->be_flag &= ~ID_BE_TRANS;
        }
    } else {
        for (i = 0; i < treasure_unit_num; i++) {
            Vec pos;
            Vec scrn;

            unit = IdNum.unitPtr(i, ID_MAP_TREASURE);
            unit_got = IdNum.unitPtr(i + 0x10, ID_MAP_TREASURE);
            if (i < map->treasure_num && (getTreasurePos(wk, i, &pos), mapPos2screenPos(&pos, &scrn))) {
                unit->pos = scrn;
                if (checkTreasure(i)) {
                    unit->be_flag |= ID_BE_TRANS;
                    unit_got->be_flag &= ~ID_BE_TRANS;
                } else {
                    unit->be_flag |= ID_BE_TRANS;
                    unit_got->be_flag |= ID_BE_TRANS;
                }
            } else {
                unit->be_flag &= ~ID_BE_TRANS;
                unit_got->be_flag &= ~ID_BE_TRANS;
            }
        }
    }
}

void markCoinInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->coin = new (map->model_work[3]) cModel;
    if (area_mark[map->area].coin) {
        map->coin->modelInit(DataAdr(wk->map_data2, 9), DataAdr(wk->map_data, 16));
    } else {
        map->coin->modelInit(DataAdr(wk->map_data, 15), DataAdr(wk->map_data, 16));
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
            unit->be_flag &= ~ID_BE_TRANS;
        }
        unit = IdSub.unitPtr(0xF, ID_MAP_WINDOW);
        unit->be_flag &= ~ID_BE_TRANS;
    } else {
        Vec pos;
        Vec scrn;
        int digit[2];
        int rest;
        int num;

        for (i = 0; i < coin_unit_num; i++) {
            unit = IdNum.unitPtr(i, ID_MAP_COIN);
            if (i < map->coin_num && (getCoinPos(wk, i, &pos), mapPos2screenPos(&pos, &scrn))) {
                unit->pos = scrn;
                if (checkCoin(wk->map_no, i)) {
                    unit->be_flag |= ID_BE_TRANS;
                } else {
                    unit->be_flag &= ~ID_BE_TRANS;
                }
            } else {
                unit->be_flag &= ~ID_BE_TRANS;
            }
        }
        unit = IdSub.unitPtr(0xF, ID_MAP_WINDOW);
        if (map->area == AREA_1) {
            unit->be_flag |= ID_BE_TRANS;
        } else {
            unit->be_flag &= ~ID_BE_TRANS;
        }
        rest = 0;
        for (int j = 0; j < map->coin_num; j++) {
            if (checkCoin(wk->map_no, j)) {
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
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
        }
        num = map->coin_num;
        for (int j = 0; j < 2; j++) {
            digit[j] = num % 10;
            num /= 10;
        }
        for (i = 0; i < 2; i++) {
            unit = IdSub.unitPtr(0x15 - i, ID_MAP_WINDOW);
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
        }
    }
}

void markSaveInit(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;

    map->save = new (map->model_work[4]) cModel;
    if (area_mark[map->area].save) {
        map->save->modelInit(DataAdr(wk->map_data2, 10), DataAdr(wk->map_data, 16));
    } else {
        map->save->modelInit(DataAdr(wk->map_data, 15), DataAdr(wk->map_data, 16));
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
            unit->be_flag &= ~ID_BE_TRANS;
        }
    } else {
        Vec pos;
        Vec scrn;

        for (i = 0; i < save_unit_num; i++) {
            unit = IdNum.unitPtr(i, ID_MAP_MARK);
            if (i < map->save_num && (getSavePos(wk, i, &pos), mapPos2screenPos(&pos, &scrn))) {
                unit->pos = scrn;
                unit->be_flag |= ID_BE_TRANS;
            } else {
                unit->be_flag &= ~ID_BE_TRANS;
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

/* A corner of a triangle */
#define SAT_CORNER(vtx, poly, no) \
    ((Vec){ (vtx)[(poly)->vertex[no]].x, (vtx)[(poly)->vertex[no]].y, (vtx)[(poly)->vertex[no]].z, 1.0f })

/* The floor models of a room and of its picture on the map have the same triangles. The place in the picture
   is found by the triangle that the player stands on. */
void mapPositionCheck(cSatHeader* room_file, cSatHeader* map_file, Mtx mat, Mtx map_mat, Mtx out, float ang, u32 floor, u32 wide)
{
    cSat room_sat;
    cSat map_sat;
    Vec pos;
    tagVec hit;
    Vec dir = { 0.0f, 0.0f, 1000.0f };
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec map_pos;
    Vec map_dir;
    int no = -1;
    SAT_POLY* poly;
    SAT_VEC* vtx;
    float s0;
    float t0;
    float s1;
    float t1;

    pos.x = mat[3][0];
    pos.y = mat[3][1];
    pos.z = mat[3][2];
    PSMTXMultVecSR(mat, &dir, &dir);
    map_sat.init(map_file->getSat(0), zero, zero);
    room_sat.init(room_file->getSat(0), zero, zero);

    {
        Vec from = pos;
        Vec to = pos;
        float height = 1e+08f;

        if (wide == 1) {
            from.y += 1000.0f;
            to.y -= 1000.0f;
        } else if (floor) {
            if (!STA_CK(STATUS_FLAG_51)) {
                from.y += check_line_up;
                to.y += check_line_down;
            } else {
                from.y += check_line_up;
                to.y -= 1000000.0f;
            }
        } else {
            if (!STA_CK(STATUS_FLAG_51)) {
                from.y += 100000.0f;
                to.y -= 100000.0f;
            } else {
                from.y += 100000.0f;
                to.y -= 1000000.0f;
            }
        }
        poly = room_sat.poly;
        for (int i = 0; i < room_sat.floor_num + room_sat.slope_num; i++, poly++) {
            Vec p;

            if (At_poly_line_ck(&room_sat, &p, poly->vertex, &from, &to, 0, 0)) {
                if (p.y <= height) {
                    no = i;
                    hit = p;
                    height = hit.y;
                }
            }
        }
    }

    {
        Vec edge0;
        Vec edge1;
        Vec p;
        Vec p1;

        poly = room_sat.poly;
        vtx = room_sat.vertex;
        poly += no;

        Vec v0 = SAT_CORNER(vtx, poly, 0);
        Vec v1 = SAT_CORNER(vtx, poly, 1);
        Vec v2 = SAT_CORNER(vtx, poly, 2);
        float s;
        float t;

        PSVECSubtract(&v1, &v0, &edge0);
        PSVECSubtract(&v2, &v0, &edge1);
        p1 = hit;
        PSVECSubtract(&p1, &v0, &p);
        VecLinearDecomposition(p, edge0, edge1, &s, &t);
        s0 = s;
        t0 = t;
        PSVECAdd(&hit, &dir, &p1);
        PSVECSubtract(&p1, &v0, &p);
        VecLinearDecomposition(p, edge0, edge1, &s, &t);
        s1 = s;
        t1 = t;
    }

    {
        Vec edge0;
        Vec edge1;

        poly = room_sat.poly;
        poly += no;
        vtx = map_sat.vertex;

        Vec v0 = SAT_CORNER(vtx, poly, 0);
        Vec v1 = SAT_CORNER(vtx, poly, 1);
        Vec v2 = SAT_CORNER(vtx, poly, 2);

        PSVECSubtract(&v1, &v0, &edge0);
        PSVECSubtract(&v2, &v0, &edge1);
        VecLinearCombination(edge0, s0, edge1, t0, map_pos);
        PSVECAdd(&map_pos, &v0, &map_pos);
        VecLinearCombination(edge0, s1, edge1, t1, map_dir);
        PSVECAdd(&map_dir, &v0, &map_dir);
    }

    {
        Mtx rot;
        Vec rot_ang;

        rot_ang.x = 0.0f;
        rot_ang.y = ang * PI / 180.0f;
        rot_ang.z = 0.0f;
        PSMTXIdentity(rot);
        RotMatrix(rot, rot_ang);
        PSMTXConcat(rot, mat, out);
        TransMatrix(out, map_pos);
        PSMTXConcat(map_mat, out, out);
    }
}

MAP_DISP_FLAG* searchMapDispFlag(u16 room, MAP_DISP_FLAG* tbl, int num)
{
    for (int i = 0; i < num; i++) {
        if (room == tbl[i].room) {
            return &tbl[i];
        }
    }
    return NULL;
}

#define DISP_TBL(name)                      \
    num = sizeof(name) / sizeof(name[0]);   \
    tbl = name;                             \
    break

/* How a room is shown now */
static int getRoomState(u16 room)
{
    MAP_DISP_FLAG st1[] = {
        { 0x100, 0x0, 0x1D, 0x1C },
        { 0x101, 0x0, 0x1D, 0x0 },
        { 0x102, 0x0, 0x1D, 0x0 },
        { 0x103, 0x0, 0x1D, 0x0 },
        { 0x104, 0x0, 0x1D, 0x1C },
        { 0x105, 0x0, 0x1D, 0x1C },
        { 0x106, 0x0, 0x1D, 0x1C },
        { 0x107, 0x0, 0x1D, 0x1C },
        { 0x108, 0x0, 0x1D, 0x0 },
        { 0x109, 0x0, 0x1D, 0xB },
        { 0x10A, 0x0, 0x1D, 0xB },
        { 0x10B, 0x0, 0x1D, 0xB },
        { 0x10C, 0x0, 0x1D, 0xB },
        { 0x10D, 0x0, 0x1D, 0xB },
        { 0x10E, 0x0, 0x1D, 0xB },
        { 0x10F, 0x0, 0x1D, 0x0 },
        { 0x117, 0x0, 0x1D, 0x0 },
        { 0x11C, 0x0, 0x1D, 0x0 },
        { 0x11D, 0x0, 0x1D, 0x0 },
        { 0x11E, 0x0, 0x1D, 0x0 },
        { 0x11F, 0x0, 0x1D, 0x0 },
        { 0x200, 0x0, 0x1D, 0x0 },
    };
    MAP_DISP_FLAG st2a[] = {
        { 0x200, 0x0, 0x28, 0x0 },
        { 0x201, 0x0, 0x28, 0x0 },
        { 0x202, 0x0, 0x28, 0x0 },
        { 0x203, 0x0, 0x28, 0x0 },
        { 0x204, 0x0, 0x28, 0x0 },
        { 0x205, 0x0, 0x28, 0x0 },
        { 0x206, 0x0, 0x28, 0x0 },
        { 0x207, 0x0, 0x28, 0x0 },
        { 0x208, 0x0, 0x28, 0x0 },
        { 0x209, 0x0, 0x28, 0x0 },
        { 0x20A, 0x0, 0x28, 0x0 },
        { 0x20B, 0x0, 0x28, 0x0 },
        { 0x20C, 0x0, 0x28, 0x0 },
        { 0x20D, 0x0, 0x28, 0x0 },
        { 0x20E, 0x0, 0x28, 0x0 },
        { 0x20F, 0x0, 0x28, 0x0 },
        { 0x210, 0x0, 0x28, 0x0 },
        { 0x211, 0x0, 0x28, 0x0 },
        { 0x212, 0x0, 0x28, 0x0 },
        { 0x213, 0x0, 0x28, 0x0 },
        { 0x214, 0x21, 0x28, 0x0 },
        { 0x215, 0x0, 0x28, 0x0 },
        { 0x216, 0x0, 0x28, 0x0 },
        { 0x217, 0x0, 0x28, 0x0 },
        { 0x218, 0x0, 0x28, 0x0 },
        { 0x219, 0x0, 0x28, 0x0 },
        { 0x222, 0x0, 0x28, 0x0 },
        { 0x814, 0x0, 0x21, 0x0 },
    };
    MAP_DISP_FLAG st2b[] = {
        { 0x21D, 0x0, 0x28, 0x0 },
        { 0x220, 0x0, 0x28, 0x0 },
        { 0x221, 0x0, 0x28, 0x0 },
        { 0x223, 0x0, 0x28, 0x0 },
        { 0x224, 0x0, 0x28, 0x0 },
        { 0x225, 0x0, 0x28, 0x0 },
        { 0x226, 0x0, 0x28, 0x0 },
        { 0x227, 0x0, 0x28, 0x0 },
        { 0x228, 0x0, 0x28, 0x0 },
        { 0x229, 0x0, 0x28, 0x0 },
        { 0x22A, 0x0, 0x28, 0x0 },
    };
    MAP_DISP_FLAG st2c[] = {
        { 0x21A, 0x0, 0x28, 0x0 },
        { 0x21B, 0x0, 0x28, 0x0 },
    };
    MAP_DISP_FLAG st3a[] = {
        { 0x300, 0x0, 0x2F, 0x0 },
    };
    MAP_DISP_FLAG st3b[] = {
        { 0x301, 0x0, 0x2F, 0x0 },
        { 0x303, 0x0, 0x2F, 0x0 },
        { 0x304, 0x0, 0x2F, 0x0 },
        { 0x305, 0x0, 0x2F, 0x0 },
        { 0x306, 0x0, 0x2F, 0x0 },
    };
    MAP_DISP_FLAG st3c[] = {
        { 0x306, 0x0, 0x2F, 0x0 },
        { 0x307, 0x0, 0x2F, 0x0 },
        { 0x308, 0x0, 0x2F, 0x0 },
        { 0x309, 0x0, 0x2F, 0x0 },
        { 0x30A, 0x0, 0x2F, 0x0 },
        { 0x30B, 0x0, 0x2F, 0x0 },
        { 0x30C, 0x0, 0x2F, 0x0 },
        { 0x30E, 0x0, 0x2F, 0x0 },
    };
    MAP_DISP_FLAG st3d[] = {
        { 0x310, 0x0, 0x2F, 0x0 },
        { 0x311, 0x0, 0x2F, 0x0 },
        { 0x312, 0x0, 0x2F, 0x0 },
        { 0x30D, 0x0, 0x2F, 0x0 },
        { 0x30F, 0x0, 0x2F, 0x0 },
        { 0x334, 0x0, 0x2F, 0x0 },
    };
    MAP_DISP_FLAG st3e[] = {
        { 0x315, 0x0, 0x2F, 0x0 },
        { 0x316, 0x0, 0x2F, 0x0 },
        { 0x317, 0x0, 0x2F, 0x0 },
        { 0x318, 0x0, 0x2F, 0x0 },
        { 0x31A, 0x0, 0x2F, 0x0 },
        { 0x31B, 0x0, 0x2F, 0x0 },
        { 0x31D, 0x0, 0x2F, 0x0 },
        { 0x31C, 0x0, 0x2F, 0x0 },
        { 0x320, 0x0, 0x2F, 0x0 },
        { 0x321, 0x0, 0x2F, 0x0 },
        { 0x325, 0x0, 0x2F, 0x0 },
        { 0x326, 0x0, 0x2F, 0x0 },
        { 0x327, 0x0, 0x2F, 0x0 },
    };
    MAP_DISP_FLAG st3f[] = {
        { 0x329, 0x0, 0x2F, 0x0 },
        { 0x330, 0x0, 0x2F, 0x0 },
        { 0x331, 0x0, 0x2F, 0x0 },
        { 0x332, 0x0, 0x2F, 0x0 },
        { 0x333, 0x0, 0x2F, 0x0 },
    };
    MAP_DISP_FLAG st4a[] = {
        { 0x400, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st4b[] = {
        { 0x402, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st4c[] = {
        { 0x403, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st4d[] = {
        { 0x404, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st4e[] = {
        { 0x405, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st4f[] = {
        { 0x406, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st4g[] = {
        { 0x40A, 0x0, 0x59, 0x0 },
        { 0x40B, 0x0, 0x59, 0x0 },
        { 0x40C, 0x0, 0x59, 0x0 },
        { 0x40D, 0x0, 0x59, 0x0 },
        { 0x40E, 0x0, 0x59, 0x0 },
        { 0x40F, 0x0, 0x59, 0x0 },
        { 0x410, 0x0, 0x59, 0x0 },
        { 0x411, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st5a[] = {
        { 0x500, 0x0, 0x59, 0x0 },
        { 0x501, 0x0, 0x59, 0x0 },
        { 0x502, 0x0, 0x59, 0x0 },
        { 0x503, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st5b[] = {
        { 0x504, 0x0, 0x59, 0x0 },
        { 0x505, 0x0, 0x59, 0x0 },
        { 0x506, 0x0, 0x59, 0x0 },
        { 0x507, 0x0, 0x59, 0x0 },
        { 0x508, 0x0, 0x59, 0x0 },
        { 0x509, 0x0, 0x59, 0x0 },
        { 0x50A, 0x0, 0x59, 0x0 },
        { 0x50B, 0x0, 0x59, 0x0 },
        { 0x520, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st5c[] = {
        { 0x50C, 0x0, 0x59, 0x0 },
        { 0x50D, 0x0, 0x59, 0x0 },
        { 0x50E, 0x0, 0x59, 0x0 },
        { 0x50F, 0x0, 0x59, 0x0 },
        { 0x510, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st5d[] = {
        { 0x512, 0x0, 0x59, 0x0 },
        { 0x514, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st5e[] = {
        { 0x513, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st5f[] = {
        { 0x515, 0x0, 0x59, 0x0 },
        { 0x516, 0x0, 0x59, 0x0 },
        { 0x517, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st5g[] = {
        { 0x518, 0x0, 0x59, 0x0 },
        { 0x519, 0x0, 0x59, 0x0 },
        { 0x51A, 0x0, 0x59, 0x0 },
        { 0x51B, 0x0, 0x59, 0x0 },
        { 0x51C, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG st5h[] = {
        { 0x51D, 0x0, 0x59, 0x0 },
        { 0x51E, 0x0, 0x59, 0x0 },
        { 0x51F, 0x0, 0x59, 0x0 },
    };
    MAP_DISP_FLAG* tbl = NULL;
    MAP_DISP_FLAG* flag;
    int num = 0;
    u32 no;
    int passed;

    switch (getAreaNo(room)) {
    case AREA_NONE:
    case AREA_1: DISP_TBL(st1);
    case AREA_2A: DISP_TBL(st2a);
    case AREA_2B: DISP_TBL(st2b);
    case AREA_2C: DISP_TBL(st2c);
    case AREA_3A: DISP_TBL(st3a);
    case AREA_3B: DISP_TBL(st3b);
    case AREA_3C: DISP_TBL(st3c);
    case AREA_3D: DISP_TBL(st3d);
    case AREA_3E: DISP_TBL(st3e);
    case AREA_3F: DISP_TBL(st3f);
    case AREA_4A: DISP_TBL(st4a);
    case AREA_4B: DISP_TBL(st4b);
    case AREA_4C: DISP_TBL(st4c);
    case AREA_4D: DISP_TBL(st4d);
    case AREA_4E: DISP_TBL(st4e);
    case AREA_4F: DISP_TBL(st4f);
    case AREA_4G: DISP_TBL(st4g);
    case AREA_5A: DISP_TBL(st5a);
    case AREA_5B: DISP_TBL(st5b);
    case AREA_5C: DISP_TBL(st5c);
    case AREA_5D: DISP_TBL(st5d);
    case AREA_5E: DISP_TBL(st5e);
    case AREA_5F: DISP_TBL(st5f);
    case AREA_5G: DISP_TBL(st5g);
    case AREA_5H: DISP_TBL(st5h);
    }
    flag = searchMapDispFlag(room, tbl, num);
    if (flag == NULL) {
        return ROOM_HIDDEN;
    }
    switch (room) {
    case 0x217:
        return room == SubScreenWk.room_no ? ROOM_NOW : ROOM_HIDDEN;
    case 0x227:
        if (SubScreenWk.room_no == 0x228) {
            return ROOM_HIDDEN;
        }
        break;
    case 0x228:
        if (SubScreenWk.room_no == 0x227) {
            return ROOM_HIDDEN;
        }
        break;
    case 0x30F:
        if (SubScreenWk.room_no == 0x334) {
            return ROOM_NOW;
        }
        break;
    case 0x334:
        if (SubScreenWk.room_no == 0x30F) {
            return ROOM_NOW;
        }
        break;
    case 0x509:
        if (SubScreenWk.room_no == 0x507) {
            if (SubScreenWk.pl_floor == 1) {
                return ROOM_NOW;
            }
            return !RoomData.checkPassed(0x509, 0) ? ROOM_NOT_PASSED : ROOM_PASSED;
        }
        break;
    case 0x507:
        break;
    }
    if (SCF_CK((SCENARIO_FLAG)flag->hide_flag)) {
        return ROOM_HIDDEN;
    }
    /* The village has two rooms with the same number in the map. */
    if (SubScreenWk.room_no == 0x214) {
        if (SCF_CK(SCENARIO_FLAG_21)) {
            if (room == 0x814) {
                return ROOM_NOW;
            }
        } else if (room == 0x214) {
            return ROOM_NOW;
        }
    } else if (room == SubScreenWk.room_no) {
        return ROOM_NOW;
    }
    if (room == 0x814) {
        no = SCF_CK(SCENARIO_FLAG_21) ? 0x214 : 0x814;
    } else {
        no = room;
    }
    passed = RoomData.checkPassed(no, 0);
    if (SCF_CK((SCENARIO_FLAG)flag->show_flag) || passed) {
        if (SCF_CK((SCENARIO_FLAG)flag->clear_flag)) {
            return ROOM_CLEARED;
        } else if (passed) {
            return ROOM_PASSED;
        } else {
            return ROOM_NOT_PASSED;
        }
    }
    return ROOM_HIDDEN;
}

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
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x101;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x102;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x103;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x104;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    p->room = 0x105;
    p->data = (u32*)DataAdr(wk->map_data2, 16);
    p++;
    p->room = 0x106;
    p->data = (u32*)DataAdr(wk->map_data2, 17);
    p++;
    p->room = 0x107;
    p->data = (u32*)DataAdr(wk->map_data2, 18);
    p++;
    p->room = 0x108;
    p->data = (u32*)DataAdr(wk->map_data2, 19);
    p++;
    p->room = 0x109;
    p->data = (u32*)DataAdr(wk->map_data2, 20);
    p++;
    p->room = 0x10A;
    p->data = (u32*)DataAdr(wk->map_data2, 21);
    p++;
    p->room = 0x10B;
    p->data = (u32*)DataAdr(wk->map_data2, 22);
    p++;
    p->room = 0x10C;
    p->data = (u32*)DataAdr(wk->map_data2, 23);
    p++;
    p->room = 0x10D;
    p->data = (u32*)DataAdr(wk->map_data2, 24);
    p->ang = -40.0f;
    p++;
    p->room = 0x10E;
    p->data = (u32*)DataAdr(wk->map_data2, 25);
    p++;
    p->room = 0x10F;
    p->data = (u32*)DataAdr(wk->map_data2, 26);
    p++;
    p->room = 0x117;
    p->data = (u32*)DataAdr(wk->map_data2, 27);
    p->ang = -70.0f;
    p++;
    p->room = 0x11C;
    p->data = (u32*)DataAdr(wk->map_data2, 28);
    p++;
    p->room = 0x11D;
    p->data = (u32*)DataAdr(wk->map_data2, 29);
    p++;
    p->room = 0x11E;
    p->data = (u32*)DataAdr(wk->map_data2, 30);
    p++;
    p->room = 0x11F;
    p->data = (u32*)DataAdr(wk->map_data2, 31);
    p++;
    p->room = 0x200;
    p->data = (u32*)DataAdr(wk->map_data2, 32);
    p++;
    return p - g_map_data;
}

int mapDataInit_St2A(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x200;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x201;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x202;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x203;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x204;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    p->room = 0x205;
    p->data = (u32*)DataAdr(wk->map_data2, 16);
    p++;
    p->room = 0x206;
    p->data = (u32*)DataAdr(wk->map_data2, 17);
    p++;
    p->room = 0x207;
    p->data = (u32*)DataAdr(wk->map_data2, 18);
    p++;
    p->room = 0x208;
    p->data = (u32*)DataAdr(wk->map_data2, 19);
    p++;
    p->room = 0x209;
    p->data = (u32*)DataAdr(wk->map_data2, 20);
    p++;
    p->room = 0x20A;
    p->data = (u32*)DataAdr(wk->map_data2, 21);
    p++;
    p->room = 0x20B;
    p->data = (u32*)DataAdr(wk->map_data2, 22);
    p++;
    p->room = 0x20C;
    p->data = (u32*)DataAdr(wk->map_data2, 23);
    p++;
    p->room = 0x20D;
    p->data = (u32*)DataAdr(wk->map_data2, 24);
    p++;
    p->room = 0x20E;
    p->data = (u32*)DataAdr(wk->map_data2, 25);
    p++;
    p->room = 0x20F;
    p->data = (u32*)DataAdr(wk->map_data2, 26);
    p++;
    p->room = 0x210;
    p->data = (u32*)DataAdr(wk->map_data2, 27);
    p++;
    p->room = 0x211;
    p->data = (u32*)DataAdr(wk->map_data2, 28);
    p++;
    p->room = 0x212;
    p->data = (u32*)DataAdr(wk->map_data2, 29);
    p++;
    p->room = 0x213;
    p->data = (u32*)DataAdr(wk->map_data2, 30);
    p++;
    p->room = 0x214;
    p->data = (u32*)DataAdr(wk->map_data2, 31);
    p++;
    p->room = 0x215;
    p->data = (u32*)DataAdr(wk->map_data2, 32);
    p++;
    p->room = 0x216;
    p->data = (u32*)DataAdr(wk->map_data2, 33);
    p++;
    p->room = 0x217;
    p->data = (u32*)DataAdr(wk->map_data2, 34);
    p++;
    p->room = 0x218;
    p->data = (u32*)DataAdr(wk->map_data2, 35);
    p++;
    p->room = 0x219;
    p->data = (u32*)DataAdr(wk->map_data2, 36);
    p++;
    p->room = 0x222;
    p->data = (u32*)DataAdr(wk->map_data2, 37);
    p->ang = -90.0f;
    p++;
    p->room = 0x814;
    p->data = (u32*)DataAdr(wk->map_data2, 38);
    p++;
    return p - g_map_data;
}

int mapDataInit_St2B(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x21D;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x220;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x221;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x223;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x224;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    p->room = 0x225;
    p->data = (u32*)DataAdr(wk->map_data2, 16);
    p++;
    p->room = 0x226;
    p->data = (u32*)DataAdr(wk->map_data2, 17);
    p->ang = -90.0f;
    p++;
    p->room = 0x227;
    p->data = (u32*)DataAdr(wk->map_data2, 18);
    p->ang = -90.0f;
    p++;
    p->room = 0x228;
    p->data = (u32*)DataAdr(wk->map_data2, 19);
    p->ang = -90.0f;
    p++;
    p->room = 0x229;
    p->data = (u32*)DataAdr(wk->map_data2, 20);
    p++;
    p->room = 0x22A;
    p->data = (u32*)DataAdr(wk->map_data2, 21);
    p->ang = -90.0f;
    p++;
    return p - g_map_data;
}

int mapDataInit_St2C(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x21A;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p->ang = -90.0f;
    p++;
    p->room = 0x21B;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p->ang = -90.0f;
    p++;
    return p - g_map_data;
}

int mapDataInit_St3A(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x300;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3B(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x301;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x303;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x304;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x305;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x306;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3C(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x306;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x307;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x308;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x309;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x30A;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    p->room = 0x30B;
    p->data = (u32*)DataAdr(wk->map_data2, 16);
    p++;
    p->room = 0x30C;
    p->data = (u32*)DataAdr(wk->map_data2, 17);
    p++;
    p->room = 0x30E;
    p->data = (u32*)DataAdr(wk->map_data2, 18);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3D(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x310;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x311;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x30D;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x30F;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    p->room = 0x312;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x334;
    p->data = (u32*)DataAdr(wk->map_data2, 16);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3E(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x315;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x316;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x317;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x318;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x31A;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    p->room = 0x31B;
    p->data = (u32*)DataAdr(wk->map_data2, 16);
    p++;
    p->room = 0x31D;
    p->data = (u32*)DataAdr(wk->map_data2, 17);
    p++;
    p->room = 0x31C;
    p->data = (u32*)DataAdr(wk->map_data2, 18);
    p++;
    p->room = 0x320;
    p->data = (u32*)DataAdr(wk->map_data2, 19);
    p++;
    p->room = 0x321;
    p->data = (u32*)DataAdr(wk->map_data2, 20);
    p++;
    p->room = 0x325;
    p->data = (u32*)DataAdr(wk->map_data2, 21);
    p++;
    p->room = 0x326;
    p->data = (u32*)DataAdr(wk->map_data2, 22);
    p++;
    p->room = 0x327;
    p->data = (u32*)DataAdr(wk->map_data2, 23);
    p++;
    return p - g_map_data;
}

int mapDataInit_St3F(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x329;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x330;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x331;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x332;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x333;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4A(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x400;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4B(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x402;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4C(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x403;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4D(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x404;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4E(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x405;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4F(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x406;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St4G(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x40A;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x40B;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x40C;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x40D;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x40E;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    p->room = 0x40F;
    p->data = (u32*)DataAdr(wk->map_data2, 16);
    p++;
    p->room = 0x410;
    p->data = (u32*)DataAdr(wk->map_data2, 17);
    p++;
    p->room = 0x411;
    p->data = (u32*)DataAdr(wk->map_data2, 18);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5A(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x500;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x501;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x502;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x503;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p->ang = -70.0f;
    p++;
    return p - g_map_data;
}

int mapDataInit_St5B(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x504;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x505;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x506;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x507;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x508;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    p->room = 0x509;
    p->data = (u32*)DataAdr(wk->map_data2, 16);
    p++;
    p->room = 0x50A;
    p->data = (u32*)DataAdr(wk->map_data2, 17);
    p++;
    p->room = 0x50B;
    p->data = (u32*)DataAdr(wk->map_data2, 18);
    p++;
    p->room = 0x520;
    p->data = (u32*)DataAdr(wk->map_data2, 19);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5C(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x50C;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x50D;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x50E;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x50F;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x510;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5D(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x512;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x514;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5E(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x513;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5F(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x515;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x516;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x517;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5G(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x518;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x519;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x51A;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    p->room = 0x51B;
    p->data = (u32*)DataAdr(wk->map_data2, 14);
    p++;
    p->room = 0x51C;
    p->data = (u32*)DataAdr(wk->map_data2, 15);
    p++;
    return p - g_map_data;
}

int mapDataInit_St5H(SUB_SCREEN* wk)
{
    MAP_DATA* p = g_map_data;

    p->room = 0x51D;
    p->data = (u32*)DataAdr(wk->map_data2, 11);
    p++;
    p->room = 0x51E;
    p->data = (u32*)DataAdr(wk->map_data2, 12);
    p++;
    p->room = 0x51F;
    p->data = (u32*)DataAdr(wk->map_data2, 13);
    p++;
    return p - g_map_data;
}

/* The rooms of the area, and which of them the player is in */
static void mapDataInit(SUB_SCREEN* wk)
{
    for (int i = 0; i < 48; i++) {
        memset(&g_map_data[i], 0, sizeof(MAP_DATA));
    }
    switch (wk->map->area) {
    case AREA_NONE:
    case AREA_1:
        g_data_num = mapDataInit_St1(wk);
        break;
    case AREA_2A:
        g_data_num = mapDataInit_St2A(wk);
        break;
    case AREA_2B:
        g_data_num = mapDataInit_St2B(wk);
        break;
    case AREA_2C:
        g_data_num = mapDataInit_St2C(wk);
        break;
    case AREA_3A:
        g_data_num = mapDataInit_St3A(wk);
        break;
    case AREA_3B:
        g_data_num = mapDataInit_St3B(wk);
        break;
    case AREA_3C:
        g_data_num = mapDataInit_St3C(wk);
        break;
    case AREA_3D:
        g_data_num = mapDataInit_St3D(wk);
        break;
    case AREA_3E:
        g_data_num = mapDataInit_St3E(wk);
        break;
    case AREA_3F:
        g_data_num = mapDataInit_St3F(wk);
        break;
    case AREA_4A:
        g_data_num = mapDataInit_St4A(wk);
        break;
    case AREA_4B:
        g_data_num = mapDataInit_St4B(wk);
        break;
    case AREA_4C:
        g_data_num = mapDataInit_St4C(wk);
        break;
    case AREA_4D:
        g_data_num = mapDataInit_St4D(wk);
        break;
    case AREA_4E:
        g_data_num = mapDataInit_St4E(wk);
        break;
    case AREA_4F:
        g_data_num = mapDataInit_St4F(wk);
        break;
    case AREA_4G:
        g_data_num = mapDataInit_St4G(wk);
        break;
    case AREA_5A:
        g_data_num = mapDataInit_St5A(wk);
        break;
    case AREA_5B:
        g_data_num = mapDataInit_St5B(wk);
        break;
    case AREA_5C:
        g_data_num = mapDataInit_St5C(wk);
        break;
    case AREA_5D:
        g_data_num = mapDataInit_St5D(wk);
        break;
    case AREA_5E:
        g_data_num = mapDataInit_St5E(wk);
        break;
    case AREA_5F:
        g_data_num = mapDataInit_St5F(wk);
        break;
    case AREA_5G:
        g_data_num = mapDataInit_St5G(wk);
        break;
    case AREA_5H:
        g_data_num = mapDataInit_St5H(wk);
        break;
    }
    wk->room_model_num = 0;
    wk->map->room_idx = -1;
    for (int i = 0; i < g_data_num; i++) {
        MAP_DATA* map = &g_map_data[i];

        wk->room_model_num += getMapModelNum(map);
        if (wk->room_no == map->room) {
            wk->map->room_idx = i;
        }
    }
}

/* The models of the screen come from managers of their own. */
static void mapManagerInit(SUB_SCREEN* wk)
{
    wk->model_flag |= 1;
    sscrnModInfoMgr.roomInit();
    sscrnModInfoMgr.arrayAlloc(0x80);
    sscrnPartsMgr.roomInit();
    sscrnPartsMgr.arrayAlloc(0x100);
    cModel::mm = &sscrnModInfoMgr;
    cModel::pm = &sscrnPartsMgr;
    MapMgr.roomInit();
    MapMgr.arrayAlloc(0x80);
}

/* The light that falls on a model of the map */
inline void SetMapLight(cModel* model)
{
    model->light_info.init2(0, 0, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 4);
    model->field_0x15d = 2;
    model->ot_kind = 3;
}

/* The nearest whole number */
inline int RoundFloat(float x)
{
    if (x > 0.0f) {
        return (int)(x + 0.5f);
    }
    return (int)(x - 0.5f);
}

/* Makes the models of the rooms and gives them their colors. */
static void mapModelInit(SUB_SCREEN* wk)
{
    ID_UNIT* color[11];
    cSatHeader* room_sat;
    cSatHeader* map_sat;
    cMap* model;
    u32 no;
    int i;
    int j;

    mapDataInit(wk);
    color[0] = IdSub.unitPtr(0, ID_MAP_COLOR);
    color[1] = IdSub.unitPtr(1, ID_MAP_COLOR);
    color[2] = IdSub.unitPtr(2, ID_MAP_COLOR);
    color[3] = IdSub.unitPtr(3, ID_MAP_COLOR);
    color[4] = IdSub.unitPtr(4, ID_MAP_COLOR);
    color[5] = IdSub.unitPtr(5, ID_MAP_COLOR);
    color[6] = IdSub.unitPtr(6, ID_MAP_COLOR);
    color[7] = IdSub.unitPtr(7, ID_MAP_COLOR);
    color[8] = IdSub.unitPtr(8, ID_MAP_COLOR);
    color[9] = IdSub.unitPtr(9, ID_MAP_COLOR);
    color[10] = IdSub.unitPtr(10, ID_MAP_COLOR);

    no = 0;
    for (i = 0; i < g_data_num; i++) {
        int num = getMapModelNum(&g_map_data[i]);

        for (j = 0; j < num; j++) {
            MapMgr.create(i, no);
            model = MapMgr.at(no);
            model->modelInit(getMapModel(&g_map_data[i], j), DataAdr(wk->map_data, 14));
            if (g_map_data[i].room == 0x10E) {
                model->sca.x = 10.0f;
                model->sca.y = 10.0f;
                model->sca.z = 10.0f;
                RotMatrix(model->mat, model->ang);
                TransMatrix(model->mat, model->pos);
                ScaleMatrix(model->mat, model->sca);
            }
            model->partsMatCalc();
            model->partsWorldCalc();
            model->be_flag |= BE_NO_OFFSET_MAT;
            SetMapLight(model);
            no++;
        }
    }

    if (wk->map->room_idx == -1) {
        PSMTXIdentity(wk->pl_map_mat);
    } else {
        u32 wide;

        map_sat = getMapSat(&g_map_data[wk->map->room_idx], 0);
        room_sat = getMapSat(&g_map_data[wk->map->room_idx], 1);
        switch (g_map_data[wk->map->room_idx].room) {
        case 0x107:
        case 0x10F:
        case 0x217:
        case 0x320:
        case 0x508:
        case 0x51C:
            wide = 1;
            break;
        default:
            wide = 0;
            break;
        }
        mapPositionCheck(room_sat, map_sat, wk->pl_mat,
            MapMgr.room(wk->map->room_idx, 0)->getPartsPtr(0)->mat, wk->pl_map_mat,
            g_map_data[wk->map->room_idx].ang, getMapModelNum(&g_map_data[wk->map->room_idx]) - 1, wide);
        if (pSUB && pSUB->id == 3) {
            mapPositionCheck(room_sat, map_sat, wk->sub_mat,
                MapMgr.room(wk->map->room_idx, 0)->getPartsPtr(0)->mat, wk->map->sub_mat,
                g_map_data[wk->map->room_idx].ang, getMapModelNum(&g_map_data[wk->map->room_idx]) - 1, wide);
        }
    }
    wk->pl_floor = RoundFloat(wk->pl_map_mat[3][1] / 100.0f);

    no = 0;
    for (i = 0; i < g_data_num; i++) {
        int num = getMapModelNum(&g_map_data[i]);

        for (j = 0; j < num; j++) {
            ID_UNIT* unit;
            cModelInfo* info;

            model = MapMgr.at(no);
            int state = getRoomState(g_map_data[i].room);
            if (state == ROOM_NOW && num >= 2) {
                /* A room with several floors: the others have paler colors. */
                cParts* parts = model->getPartsPtr(0);
                s8 floor = (int)(parts->mat[3][1] / 100.0f + 0.5f);

                if (floor == wk->pl_floor) {
                    state = 0;
                } else {
                    state = floor + 5;
                }
            }
            unit = color[state];
            info = model->model_info;
            if (info->be_flag & INFO_BE_SHAPE) {
                info->be_flag &= ~INFO_BE_SHAPE;
            }
            for (; info; info = info->next_info) {
                info->color.r = unit->r0;
                info->color.g = unit->g0;
                info->color.b = unit->b0;
                info->color.a = unit->a0;
            }
            if (state == ROOM_HIDDEN) {
                model->be_flag &= ~BE_TRANS;
            } else {
                model->be_flag |= BE_TRANS;
            }
            no++;
        }
    }
}

/* The part of the ground that the camera sees */
static void setGridRange()
{
    grid_z_max = Vu0Tanf(RAD(pG->camera.fovy * 0.5f)) * pG->camera.pos.y * grid_rate;
    grid_x_max = grid_z_max * (4.0f / 3.0f);
    grid_x_min = -grid_x_max;
    grid_z_min = -grid_z_max;
    grid_x_max += pG->camera.pos.x;
    grid_x_min += pG->camera.pos.x;
    grid_z_max += pG->camera.pos.z;
    grid_z_min += pG->camera.pos.z;
}

/* Cuts a line of the grid that goes along z; false = nothing of it is seen. */
static int clipGridZ(Vec* p0, Vec* p1)
{
    if (p1->x > grid_x_max || p1->x < grid_x_min) {
        return 0;
    }
    if (p1->z < p0->z) {
        Vec tmp = *p1;

        *p1 = *p0;
        *p0 = tmp;
    }
    if (p1->z > grid_z_max) {
        if (p0->z > grid_z_max) {
            return 0;
        }
        if (p0->z > grid_z_min) {
            p1->z = grid_z_max;
        } else {
            p1->z = grid_z_max;
            p0->z = grid_z_min;
        }
    } else if (p1->z > grid_z_min) {
        if (!(p0->z > grid_z_min)) {
            p0->z = grid_z_min;
        }
    } else {
        return 0;
    }
    return 1;
}

/* The same for a line along x */
static int clipGridX(Vec* p0, Vec* p1)
{
    if (p1->z > grid_z_max || p1->z < grid_z_min) {
        return 0;
    }
    if (p1->x < p0->x) {
        Vec tmp = *p1;

        *p1 = *p0;
        *p0 = tmp;
    }
    if (p1->x > grid_x_max) {
        if (p0->x > grid_x_max) {
            return 0;
        }
        if (p0->x > grid_x_min) {
            p1->x = grid_x_max;
        } else {
            p1->x = grid_x_max;
            p0->x = grid_x_min;
        }
    } else if (p1->x > grid_x_min) {
        if (!(p0->x > grid_x_min)) {
            p0->x = grid_x_min;
        }
    } else {
        return 0;
    }
    return 1;
}

static void getAreaRange(int area, float* x_min, float* z_min, float* x_max, float* z_max);

/* The grid under the map */
static void drawGrid(SUB_SCREEN* wk)
{
    Vec p0;
    Vec p1;
    float x_min;
    float z_min;
    float x_max;
    float z_max;
    int x_num;
    int z_num;
    int i;

    setGridRange();
    getAreaRange(wk->map->area, &x_min, &z_min, &x_max, &z_max);
    x_num = (int)((x_max - x_min) / 2000.0f + 0.5f);
    z_num = (int)((z_max - z_min) / 2000.0f + 0.5f);

    p0.x = x_min;
    p0.y = grid_height;
    p0.z = z_min;
    p1.x = x_min;
    p1.y = grid_height;
    p1.z = z_max;
    for (i = 0; i <= x_num; i++) {
        Vec line0 = p0;
        Vec line1 = p1;

        if (clipGridZ(&line0, &line1)) {
            ss_Draw_line3d(line0, line1, grid_color, grid_width, 2, 0, 4, 0);
        }
        p0.x += 2000.0f;
        p1.x += 2000.0f;
    }

    p0.x = x_min;
    p0.y = -10.0f;
    p0.z = z_min;
    p1.x = x_max;
    p1.y = -10.0f;
    p1.z = z_min;
    for (i = 0; i <= z_num; i++) {
        Vec line0 = p0;
        Vec line1 = p1;

        if (clipGridX(&line0, &line1)) {
            ss_Draw_line3d(line0, line1, grid_color, grid_width, 2, 0, 4, 0);
        }
        p0.z += 2000.0f;
        p1.z += 2000.0f;
    }
}

static void mapModelMove(SUB_SCREEN* wk)
{
    MapMgr.move();
    MapMgr.forEach((void (*)(cMap*))LightSetModel2);
}

/* The models of the doors come behind those of the rooms. */
static void doorModelInit(SUB_SCREEN* wk)
{
    u8 num = Door_info_tbl[wk->map->area].num;
    MAP_DOOR_INFO* info = Door_info_tbl[wk->map->area].info;
    s8 start = wk->room_model_num;

    for (int i = 0; i < num; i++) {
        u32 tex = DataAdr(wk->map_data, 13);
        cMap* model;

        MapMgr.create(info[i].parts, start + i);
        model = MapMgr.at(start + i);
        model->modelInit(info[i].parts == -1 ? DataAdr(wk->map_data2, 4) : DataAdr(wk->map_data, 12), tex);
        if (info[i].parts == -1) {
            model->partsMatCalc();
            model->partsWorldCalc();
            model->be_flag &= ~BE_TRANS;
        } else {
            Mtx rot;

            model->partsMatCalc();
            PSMTXRotRad(rot, 'y', info[i].ang * PI / 180.0f);
            PSMTXConcat(MapMgr.at(start)->getPartsPtr(info[i].parts)->mat, rot, model->mat);
            model->partsWorldCalc();
        }
        SetMapLight(model);
    }
}

/* Open doors, closed ones and those the player has a key for have different colors. */
static void doorColorMove(SUB_SCREEN* wk)
{
    s8 start = wk->room_model_num;
    u8 num = Door_info_tbl[wk->map->area].num;
    MAP_DOOR_INFO* info = Door_info_tbl[wk->map->area].info;
    ID_UNIT* color[3];

    color[0] = IdSub.unitPtr(0x10, ID_MAP_COLOR);
    color[1] = IdSub.unitPtr(0x11, ID_MAP_COLOR);
    color[2] = IdSub.unitPtr(0x12, ID_MAP_COLOR);
    for (int i = 0; i < num; i++, info++) {
        if (info->parts >= 0) {
            cMap* model = MapMgr.at(start + i);
            ID_UNIT* unit;
            cModelInfo* model_info;
            bool open;

            if (info->flag_type == 1) {
                open = SCF_CK((SCENARIO_FLAG)info->flag) != 0;
            } else if (info->flag_type == 2) {
                open = Flg_ck(pG->door_flag, info->flag) != 0;
            } else {
                open = true;
            }
            if (open) {
                unit = color[0];
            } else {
                unit = color[1];
                if (ItemMgr.num(info->key)) {
                    unit = color[2];
                }
            }
            for (model_info = model->model_info; model_info; model_info = model_info->next_info) {
                model_info->color.r = (int)unit->r;
                model_info->color.g = (int)unit->g;
                model_info->color.b = (int)unit->b;
                model_info->color.a = (int)unit->a;
            }
        }
    }
}

static void setEntirePoint(SUB_SCREEN* wk, CAMERA_POINT* point);
static float getCameraNear();
static float getCameraFar();

static void mapCameraInit(SUB_SCREEN* wk, CAMERA* cam)
{
    setEntirePoint(wk, &cam->point);
    cam->up.x = 0.0f;
    cam->up.y = 0.0f;
    cam->up.z = 1.0f;
    CameraSetOrientationUp(cam);
    cam->distance = PSVECDistance(&cam->pos, &cam->target);
    wk->field_0x32d = 0;
}

static void clampAreaRange(int area, Vec* pos);

/* The near map: the player moves the camera. */
static void mapCameraMove(SUB_SCREEN* wk)
{
    float dist = PSVECDistance(&pG->camera.pos, &pG->camera.target);
    float speed = scroll_speed * (dist / 5000.0f);
    float zoom = zoom_speed * (dist / 5000.0f);
    Vec add;

    memset(&add, 0, sizeof(add));
    if (Key.on & 0x0C000000) {
        if (Key.on & 0x08000000) {
            add.x = -speed;
        }
        if (Key.on & 0x04000000) {
            add.x = speed;
        }
    }
    if (Key.on & 0x03000000) {
        if (Key.on & 0x01000000) {
            add.z = -speed;
        }
        if (Key.on & 0x02000000) {
            add.z = speed;
        }
    }
    if (Key.on & 0x00C00000) {
        if (Key.on & 0x00400000) {
            add.y = zoom;
        }
        if (Key.on & 0x00800000) {
            add.y = -zoom;
        }
    } else {
        float stick = Joy[0].substick_y;

        if (stick != 0.0f) {
            add.y = zoom * zoom_stick_rate * stick;
        }
    }
    if (add.x != 0.0f || add.y != 0.0f || add.z != 0.0f) {
        PSVECAdd(&pG->camera.pos, &add, &pG->camera.pos);
        add.y = 0.0f;
        PSVECAdd(&pG->camera.target, &add, &pG->camera.target);
        if (pG->camera.pos.y <= getCameraNear()) {
            pG->camera.pos.y = getCameraNear();
        }
        if (pG->camera.pos.y >= getCameraFar()) {
            pG->camera.pos.y = getCameraFar();
        }
        clampAreaRange(wk->map->area, &pG->camera.pos);
        clampAreaRange(wk->map->area, &pG->camera.target);
        CameraSetOrientationUp(&pG->camera);
    }
}

static void getAreaRange(int area, float* x_min, float* z_min, float* x_max, float* z_max)
{
    now_range = area_range[area];
    *x_min = now_range[0] * 2000.0f;
    *x_max = now_range[2] * 2000.0f;
    *z_min = now_range[1] * 2000.0f;
    *z_max = now_range[3] * 2000.0f;
}

static void clampAreaRange(int area, Vec* pos)
{
    float x_min;
    float z_min;
    float x_max;
    float z_max;

    getAreaRange(area, &x_min, &z_min, &x_max, &z_max);
    pos->x = pos->x < x_min ? x_min : (pos->x > x_max ? x_max : pos->x);
    pos->z = pos->z < z_min ? z_min : (pos->z > z_max ? z_max : pos->z);
}

/* The camera is highest when it shows the whole map. */
static float getCameraFar()
{
    return area_camera[SubScreenWk.map->area].pos.y;
}

static void setEntirePoint(SUB_SCREEN* wk, CAMERA_POINT* point)
{
    *point = area_camera[wk->map->area];
    IdSub.unitPtr(1, ID_MAP_GUIDE)->be_flag |= ID_BE_TRANS;
    IdSub.unitPtr(1, ID_MAP_GUIDE)->stop_flag &= 0xF0;
    IdSub.unitPtr(0, ID_MAP_GUIDE)->stop_flag |= 0xF;
}

static float getCameraNear()
{
    float tan = Vu0Tanf(pG->camera.fovy * 0.5f * PI / 180.0f);

    return camera_near_size * 0.5f / tan;
}

/* The near map: the player and the goal are both in the picture. */
static void setFocusPoint(SUB_SCREEN* wk, CAMERA_POINT* point)
{
    Vec p0;
    Vec p1;
    Vec center;
    Vec size;
    float height;

    if ((wk->open_flag == SS_OPEN_MAP && wk->attr & SS_ATTR_EVENT) || DBG_CK(DEBUG_FLAG_63)) {
        switch (wk->map->area) {
        case AREA_4A:
        case AREA_4B:
        case AREA_4C:
        case AREA_4D:
            p0.x = wk->pl_map_mat[3][0];
            p0.y = wk->pl_map_mat[3][1];
            p0.z = wk->pl_map_mat[3][2];
            p1 = p0;
            p1.x -= focus_size_st4.x * 0.5f;
            p1.z += focus_size_st4.z * 0.5f;
            p0.x += focus_size_st4.x * 0.5f;
            p0.z -= focus_size_st4.z * 0.5f;
            break;
        default:
            p0.x = wk->pl_map_mat[3][0];
            p0.y = wk->pl_map_mat[3][1];
            p0.z = wk->pl_map_mat[3][2];
            getGoalPos(wk, &p1);
            break;
        }
    } else {
        p0.x = wk->pl_map_mat[3][0];
        p0.y = wk->pl_map_mat[3][1];
        p0.z = wk->pl_map_mat[3][2];
        p1 = p0;
        p1.x -= focus_size.x * 0.5f;
        p1.z += focus_size.z * 0.5f;
        p0.x += focus_size.x * 0.5f;
        p0.z -= focus_size.z * 0.5f;
    }
    PSVECAdd(&p0, &p1, &center);
    PSVECScale(&center, &center, 0.5f);
    PSVECSubtract(&p0, &p1, &size);
    size.x = ABSF(size.x);
    size.y = ABSF(size.y);
    size.z = ABSF(size.z);
    if (!(size.z / size.x >= 0.75f)) {
        size.z = size.x * 0.75f;
    }
    height = size.z / Vu0Tanf(pG->camera.fovy * 0.5f * PI / 180.0f);
    height *= focus_rate;
    if (height <= getCameraNear()) {
        height = getCameraNear() * focus_near_rate;
    }
    if (height >= getCameraFar()) {
        height = getCameraFar();
    }
    point->pos = center;
    point->target = point->pos;
    point->pos.y += height;
    IdSub.unitPtr(1, ID_MAP_GUIDE)->stop_flag |= 0xF;
    IdSub.unitPtr(0, ID_MAP_GUIDE)->stop_flag &= 0xF0;
    IdSub.unitPtr(0, ID_MAP_GUIDE)->be_flag |= ID_BE_TRANS;
}

/* The camera goes from one point to the other; true = it is there. */
static int zoomMove(SS_MAP_WORK* map, int time, int now)
{
    float rate = (float)now / (float)time;
    Vec up = { 0.0f, 0.0f, 1.0f };
    Vec to;
    Vec from;

    PSVECScale(&map->zoom_to.pos, &to, rate);
    PSVECScale(&map->zoom_from.pos, &from, 1.0f - rate);
    PSVECAdd(&to, &from, &pG->camera.pos);
    PSVECScale(&map->zoom_to.target, &to, rate);
    PSVECScale(&map->zoom_from.target, &from, 1.0f - rate);
    PSVECAdd(&to, &from, &pG->camera.target);
    pG->camera.up = up;
    CameraSetOrientationUp(&pG->camera);
    return rate >= 1.0f ? 1 : 0;
}

inline bool isEasy() { return pG->not_easy == 0; }

/* The name of the file with the models of an area */
static void getMapFilename(s8 area, char* name)
{
    switch (area) {
    case AREA_NONE:
    case AREA_1:
        sprintf(name, "SS/cmn/map_obj1.dat");
        break;
    case AREA_2A:
        sprintf(name, "SS/cmn/map_obj2a.dat");
        break;
    case AREA_2B:
        sprintf(name, "SS/cmn/map_obj2b.dat");
        break;
    case AREA_2C:
        sprintf(name, "SS/cmn/map_obj2c.dat");
        break;
    case AREA_3A:
        sprintf(name, "SS/cmn/map_obj3a.dat");
        break;
    case AREA_3B:
        sprintf(name, "SS/cmn/map_obj3b.dat");
        break;
    case AREA_3C:
        sprintf(name, "SS/cmn/map_obj3c.dat");
        break;
    case AREA_3D:
        sprintf(name, "SS/cmn/map_obj3d.dat");
        break;
    case AREA_3E:
        sprintf(name, "SS/cmn/map_obj3e.dat");
        break;
    case AREA_3F:
        sprintf(name, "SS/cmn/map_obj3f.dat");
        break;
    case AREA_4A:
        sprintf(name, "SS/cmn/map_obj4a.dat");
        break;
    case AREA_4B:
        sprintf(name, "SS/cmn/map_obj4b.dat");
        break;
    case AREA_4C:
        sprintf(name, "SS/cmn/map_obj4c.dat");
        break;
    case AREA_4D:
        sprintf(name, "SS/cmn/map_obj4d.dat");
        break;
    case AREA_4E:
        sprintf(name, "SS/cmn/map_obj4e.dat");
        break;
    case AREA_4F:
        sprintf(name, "SS/cmn/map_obj4f.dat");
        break;
    case AREA_4G:
        sprintf(name, "SS/cmn/map_obj4g.dat");
        break;
    case AREA_5A:
        sprintf(name, "SS/cmn/map_obj5a.dat");
        break;
    case AREA_5B:
        sprintf(name, "SS/cmn/map_obj5b.dat");
        break;
    case AREA_5C:
        sprintf(name, "SS/cmn/map_obj5c.dat");
        break;
    case AREA_5D:
        sprintf(name, "SS/cmn/map_obj5d.dat");
        break;
    case AREA_5E:
        sprintf(name, "SS/cmn/map_obj5e.dat");
        break;
    case AREA_5F:
        sprintf(name, "SS/cmn/map_obj5f.dat");
        break;
    case AREA_5G:
        sprintf(name, "SS/cmn/map_obj5g.dat");
        break;
    case AREA_5H:
        sprintf(name, "SS/cmn/map_obj5h.dat");
        break;
    }
    if (isEasy() && !SYS_CK(SYSTEM_FLAG_00) && !SYS_CK(SYSTEM_FLAG_01) && !SYS_CK(SYSTEM_FLAG_13)) {
        setEasyExt3(name + 3);
    }
}

/* The map itself is shown first; it goes near when the player has looked at it. */
class MapFocus : public SWidget {
public:
    MapFocus() : SWidget(1) {}
    virtual void move(SUB_SCREEN*);
};

/* The whole map */
class MapEntire : public SWidget {
public:
    MapEntire() : SWidget(2) {}
    virtual void move(SUB_SCREEN*);
};

/* The camera goes down. */
class MapZoomIn : public SWidget {
public:
    s8 time;                         /* 0x10 */

    MapZoomIn() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The camera goes up. */
class MapZoomOut : public SWidget {
public:
    s8 time;                         /* 0x10 */

    MapZoomOut() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The near map */
class MapRead : public SWidget {
public:
    MapRead() : SWidget(3) {}
    virtual void move(SUB_SCREEN*);
};

/* The menu that shows and hides the marks */
class MapModeSelect : public SWidget {
public:
    MapModeSelect() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

void SsMapInit::init(SUB_SCREEN* wk)
{
    if (wk->open_flag == SS_OPEN_MAP) {
        step = 2;
    } else {
        step = 0;
    }
    if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01) || SYS_CK(SYSTEM_FLAG_13)) {
        SCF_ON(SCENARIO_FLAG_59);
    }
}

void SsMapInit::move(SUB_SCREEN* wk)
{
    switch (step) {
    case 0:
        if (wk->exit_func(wk) != 1) {
            break;
        }
        if (wk->old_screen_no == 2) {
            wk->model_off = 1;
        }
        IdSubErase();
        IdNumErase();
        IdFreeBuffer();
        IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 12), 0xFF, ID_MAP_FADE, 8, 1, 0);
        init_wait = 0;
        step++;
        break;
    case 1:
        if (--init_wait < 0) {
            step++;
        }
        break;
    case 2:
        IdSys.dispSw(ID_LIFE_METER, false);
        IdSys.dispSw(ID_WEAPON, false);
        sscrnDataFilename(wk, "ss_map.dat");
        if (wk->open_flag == SS_OPEN_MAP) {
            map_read_id = DvdReadN((char*)wk, (u32)wk->read_buff, 0, 0, 0, 1, SOURCE_FILE, 0x12BD);
        } else {
            map_read_id = DvdReadN((char*)wk, (u32)wk->read_buff, 0, 0, 0, 0, SOURCE_FILE, 0x12C0);
        }
        if (map_read_id <= 0) {
            break;
        }
        sscrnModelFree(wk);
        mapManagerInit(wk);
        sscrnLightClear(wk);
        g_pPl = NULL;
        g_pWp = NULL;
        g_pl_flag = 0;
        g_wp_flag = 0;
        g_pBl = NULL;
        g_bl_flag = 0;
        IdAllocBuffer();
        wk->model_off = 0;
        step++;
    case 3: {
        u32 mram_size;
        u32 aram_size;

        if (Dvd.ReadCheck(map_read_id, &mram_size, &aram_size, NULL) != 1) {
            break;
        }
        wk->map_data = wk->read_buff;
        wk->map_data2 = (u32*)((u32)wk->read_buff + mram_size);
        step++;
    }
    case 4:
        if (wk->open_flag == SS_OPEN_MAP) {
            FadeIn(0, 5);
        }
        change(0, wk);
        break;
    }
}

static int checkMerchantMark();
static int checkTreasureMark();
static int checkCoinMark();

void SsMapMain::init(SUB_SCREEN* wk)
{
    if (Flg_ck(pG->item_flag, 0x1F)) {
        SCF_ON(SCENARIO_FLAG_A7);
    }
    if (Flg_ck(pG->item_flag, 0x20)) {
        SCF_ON(SCENARIO_FLAG_A8);
    }

    focus = new MapFocus;
    entire = new MapEntire;
    zoom_in = new MapZoomIn;
    zoom_out = new MapZoomOut;
    read = new MapRead;
    mode_select = new MapModeSelect;
    focus->setChild(0, zoom_in);
    entire->setChild(0, zoom_in);
    entire->setChild(1, mode_select);
    read->setChild(0, zoom_in);
    read->setChild(1, zoom_out);
    read->setChild(2, mode_select);
    zoom_in->setChild(0, read);
    zoom_in->setChild(1, zoom_out);
    zoom_out->setChild(0, entire);
    zoom_out->setChild(1, zoom_in);
    mode_select->setChild(0, entire);
    mode_select->setChild(1, read);
    now = focus;

    IdTexDataLoad(DataAdr(wk->map_data, 4), TEX_OWNER_SS);
    if (!IdSub.setCk(ID_MAP_FADE)) {
        IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 12), 0xFF, ID_MAP_FADE, 8, 1, 0);
    }
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->map_data, 5), 0xFF, ID_MAP_COLOR, 3, 2, 0);
    IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->map_data, 10), 0xFF, ID_MAP_COIN, 5, 6, 0);
    IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->map_data, 9), 0xFF, ID_MAP_TREASURE, 5, 6, 0);
    IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->map_data, 8), 0xFF, ID_MAP_MARK, 5, 6, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->map_data, 6), 0xFF, ID_MAP_MARK, 5, 5, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->map_data, 7), 0xFF, ID_MAP_WINDOW, 8, 2, 0);
    if (wk->room_no == 0x22C) {
        IdSub.unitPtr(0xFD, ID_MAP_WINDOW)->be_flag |= ID_BE_TRANS;
    } else {
        IdSub.unitPtr(0xFD, ID_MAP_WINDOW)->be_flag &= ~ID_BE_TRANS;
    }
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->map_data, 11), 0xFF, ID_MAP_GUIDE, 13, 8, 0);
    IdSub.unitPtr(0x10, ID_MAP_WINDOW)->stop_flag |= 0xF;
    IdSub.unitPtr(0x10, ID_MAP_WINDOW)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0, ID_MAP_WINDOW)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0, ID_MAP_WINDOW)->stop_flag |= 0xF;
    sscrnLightCreate(wk, DataAdr(wk->cmmn_data, 19));

    wk->map = (SS_MAP_WORK*)mem_alloc(sizeof(SS_MAP_WORK), NULL, 0, true, 13, 16);
    setMapWindow(wk);
    wk->map->area = getAreaNo(wk->room_no);
    mapCameraInit(wk, &pG->camera);
    g_Camera_bak = pG->camera;

    IdSub.unitPtr(1, ID_MAP_GUIDE)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0, ID_MAP_GUIDE)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(2, ID_MAP_GUIDE)->be_flag &= ~ID_BE_TRANS;
    if (!checkTreasureMark()) {
        IdSub.unitPtr(0x14, ID_MAP_GUIDE)->be_flag &= ~ID_BE_TRANS;
    }
    if (wk->map->area == AREA_1) {
        if (!checkMerchantMark()) {
            IdSub.unitPtr(0x12, ID_MAP_GUIDE)->be_flag &= ~ID_BE_TRANS;
        }
        if (!checkCoinMark()) {
            IdSub.unitPtr(0x13, ID_MAP_GUIDE)->be_flag &= ~ID_BE_TRANS;
        }
    } else if (SYS_CK(SYSTEM_FLAG_13)) {
        IdSub.unitPtr(0x13, ID_MAP_GUIDE)->be_flag &= ~ID_BE_TRANS;
    }
    sscrnMainMenuInit(wk, false);
    markGoalDisp(wk, false);
    markPlayerDisp(wk, false);
    markMerchantDisp(wk, false);
    markTreasureDisp(wk, false);
    markCoinDisp(wk, false);
    markSaveDisp(wk, false);
    state = 2;
    step = 0;
    SndCall(0, 0x1E, NULL, 0, 0, NULL);
}

/* In the scene that shows the map there is no player in one room. */
static int checkPlayerMark()
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (wk->open_flag == SS_OPEN_MAP && wk->attr & SS_ATTR_EVENT) {
        return wk->room_no != 0x304;
    }
    return 1;
}

static int checkGoalMark()
{
    s8 area = SubScreenWk.map->area;

    return area_mark[area].goal;
}

static int checkMerchantMark()
{
    s8 area = SubScreenWk.map->area;

    if (area == AREA_1) {
        return SCF_CK(SCENARIO_FLAG_31) != 0;
    }
    return area_mark[area].merchant;
}

/* The treasures are shown when the player has bought the map of them. */
static int checkTreasureMark()
{
    int area = SubScreenWk.map->area;

    switch (area) {
    case AREA_1:
        if (ItemMgr.search(ITEM_TREASURE_MAP_VILLAGE, 0)) {
            return area_mark[area].treasure;
        }
        return 0;
    case AREA_2A:
    case AREA_2B:
    case AREA_2C:
        if (ItemMgr.search(ITEM_TREASURE_MAP_CASTLE, 0)) {
            return area_mark[area].treasure;
        }
        return 0;
    case AREA_3A:
    case AREA_3B:
    case AREA_3C:
    case AREA_3D:
    case AREA_3E:
    case AREA_3F:
        if (ItemMgr.search(ITEM_TREASURE_MAP_ISLAND, 0)) {
            return area_mark[area].treasure;
        }
        return 0;
    case AREA_5A:
        if (ItemMgr.search(ITEM_TREASURE_MAP_MISSION_1)) {
            return area_mark[area].treasure;
        }
        return 0;
    case AREA_5B:
        if (ItemMgr.search(ITEM_TREASURE_MAP_MISSION_2)) {
            return area_mark[area].treasure;
        }
        return 0;
    case AREA_5C:
        if (ItemMgr.search(ITEM_TREASURE_MAP_MISSION_3)) {
            return area_mark[area].treasure;
        }
        return 0;
    case AREA_5D:
    case AREA_5E:
    case AREA_5F:
        if (ItemMgr.search(ITEM_TREASURE_MAP_MISSION_4)) {
            return area_mark[area].treasure;
        }
        return 0;
    case AREA_5G:
    case AREA_5H:
        if (ItemMgr.search(ITEM_TREASURE_MAP_MISSION_5)) {
            return area_mark[area].treasure;
        }
        return 0;
    default:
        return area_mark[area].treasure;
    }
    return area_mark[area].treasure;
}

/* The medallions are shown when the player has the note about them. */
static int checkCoinMark()
{
    s8 area = SubScreenWk.map->area;

    if (area == AREA_1) {
        if (ItemMgr.num(ITEM_FILE_BLUE_MEDALLIONS) || SCF_CK(SCENARIO_FLAG_29)) {
            return 1;
        }
        return 0;
    }
    return area_mark[area].coin;
}

static int checkSaveMark()
{
    s8 area = SubScreenWk.map->area;

    return area_mark[area].save;
}

/* Did the player hide these marks in the menu? */
static int isMarkHidden(SUB_SCREEN* wk, s8 no);

void SsMapMain::move(SUB_SCREEN* wk)
{
    pG->camera = g_Camera_bak;

    switch (state) {
    case 0:
        if (now == read) {
            if (wk->open_flag == SS_OPEN_MAP) {
                if (Key.trg & 0x40200000) {
                    wk->exit_flag |= 4;
                    change(4, wk);
                    break;
                }
            } else {
                if (Key.trg & 0x100000) {
                    wk->exit_flag |= 4;
                    change(4, wk);
                    break;
                }
                if (Key.trg & 0x40000000) {
                    state = 1;
                    wk->exit_flag |= 4;
                    sscrnMainMenuInit(wk, true);
                    SndCall(0, 0xA, NULL, 0, 0, NULL);
                    break;
                }
            }
        }
        {
            Widget<SUB_SCREEN>* widget = now;

            widget->move(wk);
            now = widget->next;
        }
        break;
    case 1:
        if (sscrnMainMenu(wk)) {
            switch (wk->screen_no) {
            case 1:
                change(0, wk);
                break;
            case 0:
                change(1, wk);
                break;
            case 3:
                change(3, wk);
                break;
            case 2:
                sscrnMainMenuInit(wk, false);
                state = 0;
                break;
            case 4:
                change(4, wk);
                break;
            }
        }
        break;
    case 2:
        if (step >= 3) {
            state = 0;
        }
        break;
    }

    switch (step) {
    case 0: {
        char name[0x40];

        dispAreaName(wk);
        getMapFilename(wk->map->area, name);
        read_id = DvdReadN(name, (u32)wk->map_data2, 0, 0, 0, 0, SOURCE_FILE, 0x14A2);
        if (read_id <= 0) {
            break;
        }
        step++;
    }
    case 1:
        if (Dvd.ReadCheck(read_id, NULL, NULL, NULL) != 1) {
            break;
        }
        step++;
    case 2:
        if ((IdSub.unitPtr(1, ID_MAP_WINDOW)->end_flag & 1) == 0) {
            break;
        }
        mapModelInit(wk);
        doorModelInit(wk);
        markGoalInit(wk);
        markMerchantInit(wk);
        markTreasureInit(wk);
        markCoinInit(wk);
        markSaveInit(wk);
        step++;
        SndCall(0, 0x1B, NULL, 0, 0, NULL);
    case 3:
        mapModelMove(wk);
        doorColorMove(wk);
        drawGrid(wk);
        if (checkPlayerMark()) {
            markPlayerDisp(wk, true);
        } else {
            markPlayerDisp(wk, false);
        }
        if (checkGoalMark()) {
            markGoalDisp(wk, true);
        } else {
            markGoalDisp(wk, false);
        }
        if (!isMarkHidden(wk, 0)) {
            if (checkSaveMark()) {
                markSaveDisp(wk, true);
            } else {
                markSaveDisp(wk, false);
            }
        } else {
            markSaveDisp(wk, false);
        }
        if (!isMarkHidden(wk, 1)) {
            if (checkMerchantMark()) {
                markMerchantDisp(wk, true);
            } else {
                markMerchantDisp(wk, false);
            }
        } else {
            markMerchantDisp(wk, false);
        }
        if (!isMarkHidden(wk, 2)) {
            if (checkTreasureMark()) {
                markTreasureDisp(wk, true);
            } else {
                markTreasureDisp(wk, false);
            }
        } else {
            markTreasureDisp(wk, false);
        }
        if (!isMarkHidden(wk, 3)) {
            if (checkCoinMark()) {
                markCoinDisp(wk, true);
            } else {
                markCoinDisp(wk, false);
            }
        } else {
            markCoinDisp(wk, false);
        }
        break;
    }

    g_Camera_bak = pG->camera;
    setWindowCamera(wk);
}

static void mapFadeStart(SUB_SCREEN* wk);
static int mapFadeCheck(SUB_SCREEN* wk);

void SsMapMain::quit(SUB_SCREEN* wk)
{
    delete focus;
    delete entire;
    delete zoom_in;
    delete zoom_out;
    delete read;
    delete mode_select;
    markGoalQuit(wk);
    markMerchantQuit(wk);
    markTreasureQuit(wk);
    markCoinQuit(wk);
    markSaveQuit(wk);
    Mem_free(wk->map);
    wk->exit_flag |= 4;
    mapFadeStart(wk);
    wk->exit_func = mapFadeCheck;
}

/* The map goes out. */
static void mapFadeStart(SUB_SCREEN* wk)
{
    ID_UNIT* unit = IdSub.unitPtr(0, ID_MAP_WINDOW);

    unit->be_flag |= ID_BE_TRANS;
    unit->stop_flag &= 0xF0;
    IdSub.setTime(unit, 0);
    IdSub.unitPtr(3, ID_MAP_GUIDE)->stop_flag |= 0xF;
}

/* 1 = the map is out; the models and the marks go when it is dark. */
static int mapFadeCheck(SUB_SCREEN* wk)
{
    ID_UNIT* unit = IdSub.unitPtr(0, ID_MAP_WINDOW);

    pG->camera = g_Camera_bak;
    if (unit->path_frame == 15) {
        sscrnModelFree(wk);
        IdSub.unitPtr(1, ID_MAP_WINDOW)->be_flag &= ~ID_BE_TRANS;
        IdSub.kill(0xFF, ID_MAP_COLOR);
        IdSub.kill(0xFF, ID_MAP_MARK);
        IdNumErase();
    }
    if (unit->end_flag & 1) {
        return 1;
    }
    g_Camera_bak = pG->camera;
    setWindowCamera(wk);
    return 0;
}

void MapFocus::move(SUB_SCREEN* wk)
{
    wk->map->zoom_from = pG->camera.point;
    setFocusPoint(wk, &wk->map->zoom_to);
    change(0, wk);
}

void MapEntire::move(SUB_SCREEN* wk)
{
    if (Key.trg & 0xC0000000) {
        wk->map->zoom_from = pG->camera.point;
        setFocusPoint(wk, &wk->map->zoom_to);
        change(0, wk);
    } else if (Key.trg & 0x8000000000UL) {
        wk->map->mode_from = 0;
        change(1, wk);
    }
}

void MapZoomIn::init(SUB_SCREEN* wk)
{
    time = 0;
    SndCall(0, 4, NULL, 0, 0, NULL);
}

void MapZoomIn::move(SUB_SCREEN* wk)
{
    if (Key.trg & 0x80000000) {
        wk->map->zoom_from = pG->camera.point;
        setEntirePoint(wk, &wk->map->zoom_to);
        change(1, wk);
    } else if (zoomMove(wk->map, 10, time++)) {
        change(0, wk);
    }
}

void MapZoomOut::init(SUB_SCREEN* wk)
{
    time = 0;
    SndCall(0, 5, NULL, 0, 0, NULL);
}

void MapZoomOut::move(SUB_SCREEN* wk)
{
    if (Key.trg & 0x40000000) {
        wk->map->zoom_from = pG->camera.point;
        setFocusPoint(wk, &wk->map->zoom_to);
        change(1, wk);
    } else if (zoomMove(wk->map, 10, time++)) {
        change(0, wk);
    }
}

void MapRead::move(SUB_SCREEN* wk)
{
    if (Key.trg & 0x80000000) {
        wk->map->zoom_from = pG->camera.point;
        setEntirePoint(wk, &wk->map->zoom_to);
        change(1, wk);
    } else if (Key.trg & 0x8000000000UL) {
        wk->map->mode_from = 1;
        change(2, wk);
    } else {
        mapCameraMove(wk);
    }
}

void MapModeSelect::init(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;
    ID_UNIT* unit;

    IdSub.unitPtr(0x10, ID_MAP_WINDOW)->be_flag |= ID_BE_TRANS;
    IdSub.unitPtr(0x10, ID_MAP_WINDOW)->stop_flag &= 0xF0;
    map->mode = 0;
    unit = IdSub.unitPtr(0x20, ID_MAP_WINDOW);
    unit->pos = IdSub.unitPtr(0x60, ID_MAP_WINDOW)->pos;
    unit->path_frame = unit->scale_frame = unit->color_frame = unit->ang_frame = 0;

    /* The lines that can be chosen are not dark. */
    if (SCF_CK(SCENARIO_FLAG_31)) {
        unit = IdSub.unitPtr(0x61, ID_MAP_WINDOW);
        unit->be_flag &= ~ID_BE_TRANS;
    }
    if (wk->room_no != 0x22C
        && ((wk->map_no == 1 && ItemMgr.num(ITEM_TREASURE_MAP_VILLAGE, ITEM_CHAR_TYPE_0))
            || (wk->map_no == 2 && ItemMgr.num(ITEM_TREASURE_MAP_CASTLE, ITEM_CHAR_TYPE_0))
            || (wk->map_no == 3 && ItemMgr.num(ITEM_TREASURE_MAP_ISLAND, ITEM_CHAR_TYPE_0))
            || (wk->map->area == AREA_5A && ItemMgr.num(ITEM_TREASURE_MAP_MISSION_1))
            || (wk->map->area == AREA_5B && ItemMgr.num(ITEM_TREASURE_MAP_MISSION_2))
            || (wk->map->area == AREA_5C && ItemMgr.num(ITEM_TREASURE_MAP_MISSION_3))
            || (wk->map->area == AREA_5D && ItemMgr.num(ITEM_TREASURE_MAP_MISSION_4))
            || (wk->map->area == AREA_5E && ItemMgr.num(ITEM_TREASURE_MAP_MISSION_4))
            || (wk->map->area == AREA_5F && ItemMgr.num(ITEM_TREASURE_MAP_MISSION_4))
            || (wk->map->area == AREA_5G && ItemMgr.num(ITEM_TREASURE_MAP_MISSION_5))
            || (wk->map->area == AREA_5H && ItemMgr.num(ITEM_TREASURE_MAP_MISSION_5)))) {
        unit = IdSub.unitPtr(0x62, ID_MAP_WINDOW);
        unit->be_flag &= ~ID_BE_TRANS;
    }
    if (ItemMgr.num(ITEM_FILE_BLUE_MEDALLIONS) || SCF_CK(SCENARIO_FLAG_29)) {
        unit = IdSub.unitPtr(0x63, ID_MAP_WINDOW);
        unit->be_flag &= ~ID_BE_TRANS;
    }
    IdSub.unitPtr(2, ID_MAP_GUIDE)->be_flag |= ID_BE_TRANS;
    IdSub.unitPtr(2, ID_MAP_GUIDE)->stop_flag &= 0xF0;
    IdSub.unitPtr(1, ID_MAP_GUIDE)->stop_flag |= 0xF;
    IdSub.unitPtr(0, ID_MAP_GUIDE)->stop_flag |= 0xF;
    SndCall(0, 9, NULL, 0, 0, NULL);
}

static int isMarkHidden(SUB_SCREEN* wk, s8 no)
{
    int bit = 1 << no;

    if (wk->save.mark_hidden & bit) {
        return 1;
    }
    return 0;
}

static void changeMarkHidden(SUB_SCREEN* wk, s8 no)
{
    int bit = 1 << no;
    u8 hidden = wk->save.mark_hidden;

    if (hidden & bit) {
        wk->save.mark_hidden = hidden & ~bit;
    } else {
        wk->save.mark_hidden |= 1 << no;
    }
}

void MapModeSelect::move(SUB_SCREEN* wk)
{
    SS_MAP_WORK* map = wk->map;
    ID_UNIT* unit;

    if (Key.trg & 0x8040000000UL) {
        switch (map->mode_from) {
        case 0:
            IdSub.unitPtr(2, ID_MAP_GUIDE)->stop_flag |= 0xF;
            IdSub.unitPtr(1, ID_MAP_GUIDE)->be_flag |= ID_BE_TRANS;
            IdSub.unitPtr(1, ID_MAP_GUIDE)->stop_flag &= 0xF0;
            change(0, wk);
            return;
        case 1:
            IdSub.unitPtr(2, ID_MAP_GUIDE)->stop_flag |= 0xF;
            IdSub.unitPtr(0, ID_MAP_GUIDE)->be_flag |= ID_BE_TRANS;
            IdSub.unitPtr(0, ID_MAP_GUIDE)->stop_flag &= 0xF0;
            change(1, wk);
            return;
        }
    }
    if (Key.trg & 0x80000000) {
        switch (map->mode) {
        case 1:
            if (!SCF_CK(SCENARIO_FLAG_31)) {
                return;
            }
            break;
        case 3:
            if (!ItemMgr.num(ITEM_FILE_BLUE_MEDALLIONS) && !SCF_CK(SCENARIO_FLAG_29)) {
                return;
            }
            break;
        case 2:
            switch (wk->map->area) {
            case AREA_1:
                if (!ItemMgr.search(ITEM_TREASURE_MAP_VILLAGE, 0)) {
                    return;
                }
                break;
            case AREA_2A:
            case AREA_2B:
            case AREA_2C:
                if (!ItemMgr.search(ITEM_TREASURE_MAP_CASTLE, 0)) {
                    return;
                }
                break;
            case AREA_3A:
            case AREA_3B:
            case AREA_3C:
            case AREA_3D:
            case AREA_3E:
            case AREA_3F:
                if (!ItemMgr.search(ITEM_TREASURE_MAP_ISLAND, 0)) {
                    return;
                }
                break;
            case AREA_5A:
                if (!ItemMgr.search(ITEM_TREASURE_MAP_MISSION_1)) {
                    return;
                }
                break;
            case AREA_5B:
                if (!ItemMgr.search(ITEM_TREASURE_MAP_MISSION_2)) {
                    return;
                }
                break;
            case AREA_5C:
                if (!ItemMgr.search(ITEM_TREASURE_MAP_MISSION_3)) {
                    return;
                }
                break;
            case AREA_5D:
            case AREA_5E:
            case AREA_5F:
                if (!ItemMgr.search(ITEM_TREASURE_MAP_MISSION_4)) {
                    return;
                }
                break;
            case AREA_5G:
            case AREA_5H:
                if (!ItemMgr.search(ITEM_TREASURE_MAP_MISSION_5)) {
                    return;
                }
                break;
            default:
                return;
            }
            break;
        }
        changeMarkHidden(wk, map->mode);
        SndCall(0, 0x1D, NULL, 0, 0, NULL);
    } else {
        s8 old;

        for (int i = 0; i < 4; i++) {
            unit = IdSub.unitPtr(i + 0x50, ID_MAP_WINDOW);
            if (isMarkHidden(wk, i)) {
                unit->be_flag &= ~ID_BE_TRANS;
            } else {
                unit->be_flag |= ID_BE_TRANS;
            }
        }
        old = map->mode;
        if (Key.rep & 0x01000000) {
            map->mode--;
        }
        if (Key.rep & 0x02000000) {
            map->mode++;
        }
        map->mode = map->mode < 0 ? 3 : (map->mode > 3 ? 0 : map->mode);
        if (old != map->mode) {
            unit = IdSub.unitPtr(0x20, ID_MAP_WINDOW);
            unit->pos = IdSub.unitPtr(map->mode + 0x60, ID_MAP_WINDOW)->pos;
            unit->path_frame = unit->scale_frame = unit->color_frame = unit->ang_frame = 0;
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
    }
}

void MapModeSelect::quit(SUB_SCREEN* wk)
{
    IdSub.unitPtr(0x10, ID_MAP_WINDOW)->stop_flag |= 0xF;
    SndCall(0, 5, NULL, 0, 0, NULL);
}
