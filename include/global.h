#ifndef GLOBAL_H
#define GLOBAL_H

#include "types.h"
#include "vec.h"
#include "camera.h"
#include "em_set.h"

struct ROUTE_DATA;
struct CAM_FILE;

enum SYSTEM_FLAG {
    SYSTEM_FLAG_00, SYSTEM_FLAG_01, SYSTEM_FLAG_02, SYSTEM_FLAG_03,
    SYSTEM_FLAG_04, SYSTEM_FLAG_05, SYSTEM_FLAG_06, SYSTEM_FLAG_07,
    SYSTEM_FLAG_08, SYSTEM_FLAG_09, SYSTEM_FLAG_0A, SYSTEM_FLAG_0B,
    SYSTEM_FLAG_0C, SYSTEM_FLAG_0D, SYSTEM_FLAG_0E, SYSTEM_FLAG_0F,
    SYSTEM_FLAG_10, SYSTEM_FLAG_11, SYSTEM_FLAG_12, SYSTEM_FLAG_13,
    SYSTEM_FLAG_14, SYSTEM_FLAG_15, SYSTEM_FLAG_16, SYSTEM_FLAG_17,
    SYSTEM_FLAG_18, SYSTEM_FLAG_19, SYSTEM_FLAG_1A, SYSTEM_FLAG_1B,
    SYSTEM_FLAG_1C, SYSTEM_FLAG_1D, SYSTEM_FLAG_1E, SYSTEM_FLAG_1F
};
enum DISP_FLAG {
    DISP_FLAG_00, DISP_FLAG_01, DISP_FLAG_02, DISP_FLAG_03,
    DISP_FLAG_04, DISP_FLAG_05, DISP_FLAG_06, DISP_FLAG_07,
    DISP_FLAG_08, DISP_FLAG_09, DISP_FLAG_0A, DISP_FLAG_0B,
    DISP_FLAG_0C, DISP_FLAG_0D, DISP_FLAG_0E, DISP_FLAG_0F,
    DISP_FLAG_10, DISP_FLAG_11, DISP_FLAG_12, DISP_FLAG_13,
    DISP_FLAG_14, DISP_FLAG_15, DISP_FLAG_16, DISP_FLAG_17,
    DISP_FLAG_18, DISP_FLAG_19, DISP_FLAG_1A, DISP_FLAG_1B,
    DISP_FLAG_1C, DISP_FLAG_1D, DISP_FLAG_1E, DISP_FLAG_1F
};
enum STOP_FLAG {
    STOP_FLAG_00, STOP_FLAG_01, STOP_FLAG_02, STOP_FLAG_03,
    STOP_FLAG_04, STOP_FLAG_05, STOP_FLAG_06, STOP_FLAG_07,
    STOP_FLAG_08, STOP_FLAG_09, STOP_FLAG_0A, STOP_FLAG_0B,
    STOP_FLAG_0C, STOP_FLAG_0D, STOP_FLAG_0E, STOP_FLAG_0F,
    STOP_FLAG_10, STOP_FLAG_11, STOP_FLAG_12, STOP_FLAG_13,
    STOP_FLAG_14, STOP_FLAG_15, STOP_FLAG_16, STOP_FLAG_17,
    STOP_FLAG_18, STOP_FLAG_19, STOP_FLAG_1A, STOP_FLAG_1B,
    STOP_FLAG_1C, STOP_FLAG_1D, STOP_FLAG_1E, STOP_FLAG_1F
};
enum STATUS_FLAG {
    STATUS_FLAG_00, STATUS_FLAG_01, STATUS_FLAG_02, STATUS_FLAG_03,
    STATUS_FLAG_04, STATUS_FLAG_05, STATUS_FLAG_06, STATUS_FLAG_07,
    STATUS_FLAG_08, STATUS_FLAG_09, STATUS_FLAG_0A, STATUS_FLAG_0B,
    STATUS_FLAG_0C, STATUS_FLAG_0D, STATUS_FLAG_0E, STATUS_FLAG_0F,
    STATUS_FLAG_10, STATUS_FLAG_11, STATUS_FLAG_12, STATUS_FLAG_13,
    STATUS_FLAG_14, STATUS_FLAG_15, STATUS_FLAG_16, STATUS_FLAG_17,
    STATUS_FLAG_18, STATUS_FLAG_19, STATUS_FLAG_1A, STATUS_FLAG_1B,
    STATUS_FLAG_1C, STATUS_FLAG_1D, STATUS_FLAG_1E, STATUS_FLAG_1F,
    STATUS_FLAG_20, STATUS_FLAG_21, STATUS_FLAG_22, STATUS_FLAG_23,
    STATUS_FLAG_24, STATUS_FLAG_25, STATUS_FLAG_26, STATUS_FLAG_27,
    STATUS_FLAG_28, STATUS_FLAG_29, STATUS_FLAG_2A, STATUS_FLAG_2B,
    STATUS_FLAG_2C, STATUS_FLAG_2D, STATUS_FLAG_2E, STATUS_FLAG_2F,
    STATUS_FLAG_30, STATUS_FLAG_31, STATUS_FLAG_32, STATUS_FLAG_33,
    STATUS_FLAG_34, STATUS_FLAG_35, STATUS_FLAG_36, STATUS_FLAG_37,
    STATUS_FLAG_38, STATUS_FLAG_39, STATUS_FLAG_3A, STATUS_FLAG_3B,
    STATUS_FLAG_3C, STATUS_FLAG_3D, STATUS_FLAG_3E, STATUS_FLAG_3F,
    STATUS_FLAG_40, STATUS_FLAG_41, STATUS_FLAG_42, STATUS_FLAG_43,
    STATUS_FLAG_44, STATUS_FLAG_45, STATUS_FLAG_46, STATUS_FLAG_47,
    STATUS_FLAG_48, STATUS_FLAG_49, STATUS_FLAG_4A, STATUS_FLAG_4B,
    STATUS_FLAG_4C, STATUS_FLAG_4D, STATUS_FLAG_4E, STATUS_FLAG_4F,
    STATUS_FLAG_50, STATUS_FLAG_51, STATUS_FLAG_52, STATUS_FLAG_53,
    STATUS_FLAG_54, STATUS_FLAG_55, STATUS_FLAG_56, STATUS_FLAG_57,
    STATUS_FLAG_58, STATUS_FLAG_59, STATUS_FLAG_5A, STATUS_FLAG_5B,
    STATUS_FLAG_5C, STATUS_FLAG_5D, STATUS_FLAG_5E, STATUS_FLAG_5F,
    STATUS_FLAG_60, STATUS_FLAG_61, STATUS_FLAG_62, STATUS_FLAG_63,
    STATUS_FLAG_64, STATUS_FLAG_65, STATUS_FLAG_66, STATUS_FLAG_67,
    STATUS_FLAG_68, STATUS_FLAG_69, STATUS_FLAG_6A, STATUS_FLAG_6B,
    STATUS_FLAG_6C, STATUS_FLAG_6D, STATUS_FLAG_6E, STATUS_FLAG_6F,
    STATUS_FLAG_70, STATUS_FLAG_71, STATUS_FLAG_72, STATUS_FLAG_73,
    STATUS_FLAG_74, STATUS_FLAG_75, STATUS_FLAG_76, STATUS_FLAG_77,
    STATUS_FLAG_78, STATUS_FLAG_79, STATUS_FLAG_7A, STATUS_FLAG_7B,
    STATUS_FLAG_7C, STATUS_FLAG_7D, STATUS_FLAG_7E, STATUS_FLAG_7F
};
enum DEBUG_FLAG {
    DEBUG_FLAG_00, DEBUG_FLAG_01, DEBUG_FLAG_02, DEBUG_FLAG_03,
    DEBUG_FLAG_04, DEBUG_FLAG_05, DEBUG_FLAG_06, DEBUG_FLAG_07,
    DEBUG_FLAG_08, DEBUG_FLAG_09, DEBUG_FLAG_0A, DEBUG_FLAG_0B,
    DEBUG_FLAG_0C, DEBUG_FLAG_0D, DEBUG_FLAG_0E, DEBUG_FLAG_0F,
    DEBUG_FLAG_10, DEBUG_FLAG_11, DEBUG_FLAG_12, DEBUG_FLAG_13,
    DEBUG_FLAG_14, DEBUG_FLAG_15, DEBUG_FLAG_16, DEBUG_FLAG_17,
    DEBUG_FLAG_18, DEBUG_FLAG_19, DEBUG_FLAG_1A, DEBUG_FLAG_1B,
    DEBUG_FLAG_1C, DEBUG_FLAG_1D, DEBUG_FLAG_1E, DEBUG_FLAG_1F,
    DEBUG_FLAG_20, DEBUG_FLAG_21, DEBUG_FLAG_22, DEBUG_FLAG_23,
    DEBUG_FLAG_24, DEBUG_FLAG_25, DEBUG_FLAG_26, DEBUG_FLAG_27,
    DEBUG_FLAG_28, DEBUG_FLAG_29, DEBUG_FLAG_2A, DEBUG_FLAG_2B,
    DEBUG_FLAG_2C, DEBUG_FLAG_2D, DEBUG_FLAG_2E, DEBUG_FLAG_2F,
    DEBUG_FLAG_30, DEBUG_FLAG_31, DEBUG_FLAG_32, DEBUG_FLAG_33,
    DEBUG_FLAG_34, DEBUG_FLAG_35, DEBUG_FLAG_36, DEBUG_FLAG_37,
    DEBUG_FLAG_38, DEBUG_FLAG_39, DEBUG_FLAG_3A, DEBUG_FLAG_3B,
    DEBUG_FLAG_3C, DEBUG_FLAG_3D, DEBUG_FLAG_3E, DEBUG_FLAG_3F,
    DEBUG_FLAG_40, DEBUG_FLAG_41, DEBUG_FLAG_42, DEBUG_FLAG_43,
    DEBUG_FLAG_44, DEBUG_FLAG_45, DEBUG_FLAG_46, DEBUG_FLAG_47,
    DEBUG_FLAG_48, DEBUG_FLAG_49, DEBUG_FLAG_4A, DEBUG_FLAG_4B,
    DEBUG_FLAG_4C, DEBUG_FLAG_4D, DEBUG_FLAG_4E, DEBUG_FLAG_4F,
    DEBUG_FLAG_50, DEBUG_FLAG_51, DEBUG_FLAG_52, DEBUG_FLAG_53,
    DEBUG_FLAG_54, DEBUG_FLAG_55, DEBUG_FLAG_56, DEBUG_FLAG_57,
    DEBUG_FLAG_58, DEBUG_FLAG_59, DEBUG_FLAG_5A, DEBUG_FLAG_5B,
    DEBUG_FLAG_5C, DEBUG_FLAG_5D, DEBUG_FLAG_5E, DEBUG_FLAG_5F,
    DEBUG_FLAG_60, DEBUG_FLAG_61, DEBUG_FLAG_62, DEBUG_FLAG_63,
    DEBUG_FLAG_64, DEBUG_FLAG_65, DEBUG_FLAG_66, DEBUG_FLAG_67,
    DEBUG_FLAG_68, DEBUG_FLAG_69, DEBUG_FLAG_6A, DEBUG_FLAG_6B,
    DEBUG_FLAG_6C, DEBUG_FLAG_6D, DEBUG_FLAG_6E, DEBUG_FLAG_6F,
    DEBUG_FLAG_70, DEBUG_FLAG_71, DEBUG_FLAG_72, DEBUG_FLAG_73,
    DEBUG_FLAG_74, DEBUG_FLAG_75, DEBUG_FLAG_76, DEBUG_FLAG_77,
    DEBUG_FLAG_78, DEBUG_FLAG_79, DEBUG_FLAG_7A, DEBUG_FLAG_7B,
    DEBUG_FLAG_7C, DEBUG_FLAG_7D, DEBUG_FLAG_7E, DEBUG_FLAG_7F
};
enum SCENARIO_FLAG {
    SCENARIO_FLAG_00, SCENARIO_FLAG_01, SCENARIO_FLAG_02, SCENARIO_FLAG_03,
    SCENARIO_FLAG_04, SCENARIO_FLAG_05, SCENARIO_FLAG_06, SCENARIO_FLAG_07,
    SCENARIO_FLAG_08, SCENARIO_FLAG_09, SCENARIO_FLAG_0A, SCENARIO_FLAG_0B,
    SCENARIO_FLAG_0C, SCENARIO_FLAG_0D, SCENARIO_FLAG_0E, SCENARIO_FLAG_0F,
    SCENARIO_FLAG_10, SCENARIO_FLAG_11, SCENARIO_FLAG_12, SCENARIO_FLAG_13,
    SCENARIO_FLAG_14, SCENARIO_FLAG_15, SCENARIO_FLAG_16, SCENARIO_FLAG_17,
    SCENARIO_FLAG_18, SCENARIO_FLAG_19, SCENARIO_FLAG_1A, SCENARIO_FLAG_1B,
    SCENARIO_FLAG_1C, SCENARIO_FLAG_1D, SCENARIO_FLAG_1E, SCENARIO_FLAG_1F,
    SCENARIO_FLAG_20, SCENARIO_FLAG_21, SCENARIO_FLAG_22, SCENARIO_FLAG_23,
    SCENARIO_FLAG_24, SCENARIO_FLAG_25, SCENARIO_FLAG_26, SCENARIO_FLAG_27,
    SCENARIO_FLAG_28, SCENARIO_FLAG_29, SCENARIO_FLAG_2A, SCENARIO_FLAG_2B,
    SCENARIO_FLAG_2C, SCENARIO_FLAG_2D, SCENARIO_FLAG_2E, SCENARIO_FLAG_2F,
    SCENARIO_FLAG_30, SCENARIO_FLAG_31, SCENARIO_FLAG_32, SCENARIO_FLAG_33,
    SCENARIO_FLAG_34, SCENARIO_FLAG_35, SCENARIO_FLAG_36, SCENARIO_FLAG_37,
    SCENARIO_FLAG_38, SCENARIO_FLAG_39, SCENARIO_FLAG_3A, SCENARIO_FLAG_3B,
    SCENARIO_FLAG_3C, SCENARIO_FLAG_3D, SCENARIO_FLAG_3E, SCENARIO_FLAG_3F,
    SCENARIO_FLAG_40, SCENARIO_FLAG_41, SCENARIO_FLAG_42, SCENARIO_FLAG_43,
    SCENARIO_FLAG_44, SCENARIO_FLAG_45, SCENARIO_FLAG_46, SCENARIO_FLAG_47,
    SCENARIO_FLAG_48, SCENARIO_FLAG_49, SCENARIO_FLAG_4A, SCENARIO_FLAG_4B,
    SCENARIO_FLAG_4C, SCENARIO_FLAG_4D, SCENARIO_FLAG_4E, SCENARIO_FLAG_4F,
    SCENARIO_FLAG_50, SCENARIO_FLAG_51, SCENARIO_FLAG_52, SCENARIO_FLAG_53,
    SCENARIO_FLAG_54, SCENARIO_FLAG_55, SCENARIO_FLAG_56, SCENARIO_FLAG_57,
    SCENARIO_FLAG_58, SCENARIO_FLAG_59, SCENARIO_FLAG_5A, SCENARIO_FLAG_5B,
    SCENARIO_FLAG_5C, SCENARIO_FLAG_5D, SCENARIO_FLAG_5E, SCENARIO_FLAG_5F,
    SCENARIO_FLAG_60, SCENARIO_FLAG_61, SCENARIO_FLAG_62, SCENARIO_FLAG_63,
    SCENARIO_FLAG_64, SCENARIO_FLAG_65, SCENARIO_FLAG_66, SCENARIO_FLAG_67,
    SCENARIO_FLAG_68, SCENARIO_FLAG_69, SCENARIO_FLAG_6A, SCENARIO_FLAG_6B,
    SCENARIO_FLAG_6C, SCENARIO_FLAG_6D, SCENARIO_FLAG_6E, SCENARIO_FLAG_6F,
    SCENARIO_FLAG_70, SCENARIO_FLAG_71, SCENARIO_FLAG_72, SCENARIO_FLAG_73,
    SCENARIO_FLAG_74, SCENARIO_FLAG_75, SCENARIO_FLAG_76, SCENARIO_FLAG_77,
    SCENARIO_FLAG_78, SCENARIO_FLAG_79, SCENARIO_FLAG_7A, SCENARIO_FLAG_7B,
    SCENARIO_FLAG_7C, SCENARIO_FLAG_7D, SCENARIO_FLAG_7E, SCENARIO_FLAG_7F,
    SCENARIO_FLAG_80, SCENARIO_FLAG_81, SCENARIO_FLAG_82, SCENARIO_FLAG_83,
    SCENARIO_FLAG_84, SCENARIO_FLAG_85, SCENARIO_FLAG_86, SCENARIO_FLAG_87,
    SCENARIO_FLAG_88, SCENARIO_FLAG_89, SCENARIO_FLAG_8A, SCENARIO_FLAG_8B,
    SCENARIO_FLAG_8C, SCENARIO_FLAG_8D, SCENARIO_FLAG_8E, SCENARIO_FLAG_8F,
    SCENARIO_FLAG_90, SCENARIO_FLAG_91, SCENARIO_FLAG_92, SCENARIO_FLAG_93,
    SCENARIO_FLAG_94, SCENARIO_FLAG_95, SCENARIO_FLAG_96, SCENARIO_FLAG_97,
    SCENARIO_FLAG_98, SCENARIO_FLAG_99, SCENARIO_FLAG_9A, SCENARIO_FLAG_9B,
    SCENARIO_FLAG_9C, SCENARIO_FLAG_9D, SCENARIO_FLAG_9E, SCENARIO_FLAG_9F,
    SCENARIO_FLAG_A0, SCENARIO_FLAG_A1, SCENARIO_FLAG_A2, SCENARIO_FLAG_A3,
    SCENARIO_FLAG_A4, SCENARIO_FLAG_A5, SCENARIO_FLAG_A6, SCENARIO_FLAG_A7,
    SCENARIO_FLAG_A8, SCENARIO_FLAG_A9, SCENARIO_FLAG_AA, SCENARIO_FLAG_AB,
    SCENARIO_FLAG_AC, SCENARIO_FLAG_AD, SCENARIO_FLAG_AE, SCENARIO_FLAG_AF,
    SCENARIO_FLAG_B0, SCENARIO_FLAG_B1, SCENARIO_FLAG_B2, SCENARIO_FLAG_B3,
    SCENARIO_FLAG_B4, SCENARIO_FLAG_B5, SCENARIO_FLAG_B6, SCENARIO_FLAG_B7,
    SCENARIO_FLAG_B8, SCENARIO_FLAG_B9, SCENARIO_FLAG_BA, SCENARIO_FLAG_BB,
    SCENARIO_FLAG_BC, SCENARIO_FLAG_BD, SCENARIO_FLAG_BE, SCENARIO_FLAG_BF,
    SCENARIO_FLAG_C0, SCENARIO_FLAG_C1, SCENARIO_FLAG_C2, SCENARIO_FLAG_C3,
    SCENARIO_FLAG_C4, SCENARIO_FLAG_C5, SCENARIO_FLAG_C6, SCENARIO_FLAG_C7,
    SCENARIO_FLAG_C8, SCENARIO_FLAG_C9, SCENARIO_FLAG_CA, SCENARIO_FLAG_CB,
    SCENARIO_FLAG_CC, SCENARIO_FLAG_CD, SCENARIO_FLAG_CE, SCENARIO_FLAG_CF,
    SCENARIO_FLAG_D0, SCENARIO_FLAG_D1, SCENARIO_FLAG_D2, SCENARIO_FLAG_D3,
    SCENARIO_FLAG_D4, SCENARIO_FLAG_D5, SCENARIO_FLAG_D6, SCENARIO_FLAG_D7,
    SCENARIO_FLAG_D8, SCENARIO_FLAG_D9, SCENARIO_FLAG_DA, SCENARIO_FLAG_DB,
    SCENARIO_FLAG_DC, SCENARIO_FLAG_DD, SCENARIO_FLAG_DE, SCENARIO_FLAG_DF,
    SCENARIO_FLAG_E0, SCENARIO_FLAG_E1, SCENARIO_FLAG_E2, SCENARIO_FLAG_E3,
    SCENARIO_FLAG_E4, SCENARIO_FLAG_E5, SCENARIO_FLAG_E6, SCENARIO_FLAG_E7,
    SCENARIO_FLAG_E8, SCENARIO_FLAG_E9, SCENARIO_FLAG_EA, SCENARIO_FLAG_EB,
    SCENARIO_FLAG_EC, SCENARIO_FLAG_ED, SCENARIO_FLAG_EE, SCENARIO_FLAG_EF,
    SCENARIO_FLAG_F0, SCENARIO_FLAG_F1, SCENARIO_FLAG_F2, SCENARIO_FLAG_F3,
    SCENARIO_FLAG_F4, SCENARIO_FLAG_F5, SCENARIO_FLAG_F6, SCENARIO_FLAG_F7,
    SCENARIO_FLAG_F8, SCENARIO_FLAG_F9, SCENARIO_FLAG_FA, SCENARIO_FLAG_FB,
    SCENARIO_FLAG_FC, SCENARIO_FLAG_FD, SCENARIO_FLAG_FE, SCENARIO_FLAG_FF
};

/* An item that lies in a room because of the scenario or an enemy. */
struct SAVE_ITEM {
    u8 field_0x00;           /* 0x00 */
    u8 field_0x01;           /* 0x01 */
    s8 field_0x02;           /* 0x02 */
    u8 field_0x03;           /* 0x03 */
    u16 field_0x04;          /* 0x04 */
    u16 field_0x06;          /* 0x06 */
    u16 field_0x08;          /* 0x08 */
    s16 field_0x0a;          /* 0x0A */
    s16 field_0x0c;          /* 0x0C */
    s16 field_0x0e;          /* 0x0E */
};

/* What is kept for all saved games. */
struct SYSTEM_SAVE {
    u32 field_0x00;          /* 0x00: flags */
    u32 field_0x04[1];       /* 0x04: flags */
    u8 field_0x08;           /* 0x08: the language */
    u8 field_0x09;           /* 0x09 */
    u8 field_0x0a;           /* 0x0A */
    u8 field_0x0b;           /* 0x0B */
    u8 field_0x0c;           /* 0x0C: how the sound is put out */
    u8 field_0x0d[3];        /* 0x0D */
    u32 merc_point[4];       /* 0x10: of each stage; bits 28 to 31 are something else */
    u32 merc_flag[2];        /* 0x20: 3 bits for each player and stage */
    u32 field_0x28;          /* 0x28 */
    u8 field_0x2c[0xC];      /* 0x2C */
};

/* A point of the file "EMI". */
struct EMI_POINT {
    Vec pos;                 /* 0x00 */
    float ang;               /* 0x10 */
    u8 type;                 /* 0x14: 1 = for the enemies, 5 = a way out, 12 = a place to hide, 15 = the border of an area */
    u8 kind;                 /* 0x15: 3 = they walk from one to the other; depends on the type */
    u8 field_0x16;           /* 0x16 */
    u8 field_0x17;           /* 0x17 */
    u8 field_0x18[0x28];     /* 0x18 */
};

struct EMI_DATA {
    s32 num;                 /* 0x00 */
    u8 field_0x04[0xC];      /* 0x04 */
    EMI_POINT point[1];      /* 0x10 */
};

/* The state of the game that all files share. */
struct GLOBAL_WORK {
    u32 field_0x00;          /* 0x00 */
    s8 field_0x04;           /* 0x04 */
    u8 field_0x05;           /* 0x05 */
    u8 field_0x06[2];        /* 0x06 */
    u32 field_0x08;          /* 0x08: the state of the memory card functions */
    u32 field_0x0c;          /* 0x0C */
    u32 field_0x10;          /* 0x10 */
    u32 field_0x14;          /* 0x14 */
    u8 r_no;                 /* 0x18: 3 = in a room */
    u8 field_0x19;           /* 0x19: the steps below r_no */
    u8 field_0x1a;           /* 0x1A */
    u8 field_0x1b;           /* 0x1B */
    u32 field_0x1c;          /* 0x1C */
    union {
        u16 next_room_no;    /* 0x20: the room behind the door, the stage in the high byte */
        struct {
            u8 next_room;
            u8 next_stage;
        };
    };
    u8 field_0x22;           /* 0x22 */
    u8 field_0x23[0xD];      /* 0x23 */
    Vec next_pos;            /* 0x30: where the player starts in that room */
    float next_ang;          /* 0x40 */
    u32 field_0x44;          /* 0x44 */
    u32* room_data;          /* 0x48: a file that holds the files of the room */
    u32* field_0x4c;         /* 0x4C: the data file of the weapon */
    u32* field_0x50;         /* 0x50: a data file, begins with a table of offsets */
    u32* field_0x54;         /* 0x54: a data file, set by OptionDataRead */
    u32* field_0x58;         /* 0x58: a data file, begins with a table of offsets */
    u32 system_flag[1];      /* 0x5C */
    u32 disp_flag[1];        /* 0x60 */
    u32 start_time;          /* 0x64: in seconds, when game_time was counted last */
    u32 debug_flag[4];       /* 0x68 */
    float field_0x78;        /* 0x78 */
    u8 field_0x7c[4];        /* 0x7C */
    CAMERA camera;           /* 0x80 */
    u8 field_0x1c0[4];       /* 0x1C0: from here to 0x7E74 cleared for each room */
    u32 stop_flag[1];        /* 0x1C4 */
    u32 room_flag[2];        /* 0x1C8 */
    u32 field_0x1d0[2];      /* 0x1D0: cleared by SceAtWorkLoopInit */
    u8 field_0x1d8[0x7C28];  /* 0x1D8 */
    u32 field_0x7e00;        /* 0x7E00: used by primInit and primFree */
    u32 field_0x7e04;        /* 0x7E04 */
    u32* field_0x7e08;       /* 0x7E08: the file "MDT" of the room */
    CAM_FILE* core_camera;   /* 0x7E0C: camera data */
    CAM_FILE* room_camera;   /* 0x7E10: camera data of the room */
    ROUTE_DATA* route;       /* 0x7E14: the ways the enemies can go */
    EMI_DATA* emi;           /* 0x7E18: the file "EMI" of the room */
    u32* field_0x7e1c;       /* 0x7E1C: the file "OSD" of the room */
    u8 field_0x7e20[0x10];   /* 0x7E20 */
    Vec sound_pos;           /* 0x7E30: where the enemies hear a sound from */
    u8 sound_kind;           /* 0x7E40 */
    u8 field_0x7e41[0x2F];   /* 0x7E41 */
    u32 field_0x7e70;        /* 0x7E70 */
    u8 field_0x7e74[0xC];    /* 0x7E74 */
    Vec field_0x7e80;        /* 0x7E80 */
    u8 field_0x7e90;         /* 0x7E90: the weapon whose data is loaded, 0xFF = none */
    u8 field_0x7e91;         /* 0x7E91 */
    u16 field_0x7e92;        /* 0x7E92 */
    u8 field_0x7e94[0xC];    /* 0x7E94 */
    Vec pl_pos;              /* 0x7EA0 */
    u8 field_0x7eb0[4];      /* 0x7EB0: from here to the end is what a saved game holds */
    u32 game_time;           /* 0x7EB4: in seconds */
    union {
        u16 room_no;         /* 0x7EB8: the stage in the high byte */
        struct {
            u8 room;
            u8 stage;
        };
    };
    u16 field_0x7eba;        /* 0x7EBA */
    u16 field_0x7ebc;        /* 0x7EBC */
    u8 field_0x7ebe;         /* 0x7EBE */
    u8 field_0x7ebf;         /* 0x7EBF: the chapter */
    s32 point;               /* 0x7EC0: GameAddPoint: how well the player does */
    u8 rank;                 /* 0x7EC4: from point, 0 to 10 */
    u8 field_0x7ec5;         /* 0x7EC5: the difficulty */
    u16 field_0x7ec6;        /* 0x7EC6 */
    u8 field_0x7ec8;         /* 0x7EC8 */
    u8 field_0x7ec9;         /* 0x7EC9: copy of SYSTEM_SAVE::field_0x08 */
    u8 field_0x7eca[2];      /* 0x7ECA */
    s32 money;               /* 0x7ECC */
    u8 field_0x7ed0;         /* 0x7ED0 */
    u8 field_0x7ed1;         /* 0x7ED1 */
    union {
        u16 room_no_old;     /* 0x7ED2 */
        struct {
            u8 room_old;
            u8 stage_old;
        };
    };
    u8 field_0x7ed4;         /* 0x7ED4 */
    s8 em_list_no;           /* 0x7ED5: the list of enemies in em_list */
    s16 pl_life;             /* 0x7ED6 */
    s16 pl_life_max;         /* 0x7ED8 */
    s16 sub_life;            /* 0x7EDA */
    s16 sub_life_max;        /* 0x7EDC */
    u8 field_0x7ede[4];      /* 0x7EDE */
    u8 field_0x7ee2;         /* 0x7EE2: the weapon */
    u8 field_0x7ee3;         /* 0x7EE3: 1 = the other model of the weapon */
    u8 field_0x7ee4;         /* 0x7EE4 */
    u8 field_0x7ee5;         /* 0x7EE5: set by cItemMgr::arm, as the next two */
    u8 field_0x7ee6;         /* 0x7EE6 */
    u8 field_0x7ee7;         /* 0x7EE7 */
    u8 field_0x7ee8[2];      /* 0x7EE8 */
    u8 field_0x7eea;         /* 0x7EEA: who the player is, 0 = Leon, 1 = Ashley */
    u8 field_0x7eeb;         /* 0x7EEB: the costume */
    u8 field_0x7eec;         /* 0x7EEC: how fast the weapon reloads, 0 to 2 */
    u8 field_0x7eed;         /* 0x7EED */
    u8 field_0x7eee[2];      /* 0x7EEE */
    u16 field_0x7ef0;        /* 0x7EF0 */
    u8 field_0x7ef2[0xE];    /* 0x7EF2 */
    Vec start_pos;           /* 0x7F00: where the player started in this room */
    float start_ang;         /* 0x7F10 */
    u8 field_0x7f14[0x3C];   /* 0x7F14 */
    u32 status_flag[4];      /* 0x7F50 */
    u32 em_die_flag[19][8];  /* 0x7F60: for each list of enemies: who is dead */
    u32 item_flag[8];        /* 0x81C0 */
    u32 item_find_flag[8];   /* 0x81E0 */
    u32 scenario_flag[8];    /* 0x8200 */
    u32 door_flag[8];        /* 0x8220 */
    u32 field_0x8240[1];     /* 0x8240: flags */
    u32 free_work[64];       /* 0x8244: SetFree, GetFree */
    EM_LIST em_list[256];    /* 0x8344 */
    SAVE_ITEM save_item[256];/* 0xA344 */
    u8 field_0xb344[4];      /* 0xB344: up to 0xB388: work of the radio */
    u8 field_0xb348;         /* 0xB348 */
    u8 field_0xb349[3];      /* 0xB349 */
    u32 field_0xb34c[3];     /* 0xB34C: flags, by OpeMdtNo */
    u32 field_0xb358[1];     /* 0xB358: flags */
    u32 ope_mdt_no;          /* 0xB35C: OpeSetMdtNo, OpeGetMdtNo */
    u8 field_0xb360[0x28];   /* 0xB360 */
    s32 other_money;         /* 0xB388: the money of the player who is not there */
    s16 field_0xb38c[4];     /* 0xB38C */
    u16 continue_cnt;        /* 0xB394: the counts of the chapter, ..._all: of the game */
    u16 continue_cnt_all;    /* 0xB396 */
    u32 kill_cnt;            /* 0xB398 */
    u32 kill_cnt_all;        /* 0xB39C */
    u32 hit_cnt;             /* 0xB3A0 */
    u32 hit_cnt_all;         /* 0xB3A4 */
    u32 shot_cnt;            /* 0xB3A8 */
    u32 shot_cnt_all;        /* 0xB3AC */
    s32 field_0xb3b0;        /* 0xB3B0 */
    u8 field_0xb3b4[4];      /* 0xB3B4 */
    s8 field_0xb3b8;         /* 0xB3B8 */
    s8 field_0xb3b9;         /* 0xB3B9 */
    u8 field_0xb3ba[6];      /* 0xB3BA */
};

extern GLOBAL_WORK Global;
extern GLOBAL_WORK* pG;
extern SYSTEM_SAVE SystemSave;
extern SYSTEM_SAVE* pSys;


/* Is it an address in the memory of the game at all? */
#define IsValidAdr(p) ((u32)(p) >= 0x100000 && (u32)(p) < 0x8000000)

/* A data file begins with a table of offsets. */
#define DataAdr(data, no) ((data)[no] + (u32)(data))
inline void SetDataAdr(u32& dst, u32 adr) { dst = adr; }

/* FAKE: some function in this place has a switch, which one is not known. Without optimisation it decides how the
   functions behind it end: those of flag.h, SYS_ON to DBG_CK, and _prolog to _unresolved of em40_set to em4f_set. */
inline void GlobalSwitch(int no) { switch (no) { case 0: break; } }

#include "flag.h"

inline bool isJapanese() { return pSys->field_0x08 == 0; }
inline bool isEnglishUS() { return pSys->field_0x08 == 1; }
inline bool isEnglishUK() { return pSys->field_0x08 == 2; }
inline bool isGerman() { return pSys->field_0x08 == 3; }
inline bool isFrench() { return pSys->field_0x08 == 4; }
inline bool isSpanish() { return pSys->field_0x08 == 5; }
inline bool isItalian() { return pSys->field_0x08 == 6; }
inline bool isEnglish2() { return pSys->field_0x08 == 7; }
inline bool isEurope()
{
    if (isEnglishUK() || isGerman() || isFrench() || isSpanish() || isItalian()) {
        return true;
    }
    return false;
}
inline void SYS_ON(SYSTEM_FLAG no) { Flg_on(pG->system_flag, no); }
inline void SYS_OFF(SYSTEM_FLAG no) { Flg_off(pG->system_flag, no); }
inline u32 SYS_CK(SYSTEM_FLAG no) { return Flg_ck(pG->system_flag, no); }
inline void DPF_ON(DISP_FLAG no) { Flg_on(pG->disp_flag, no); }
inline void DPF_OFF(DISP_FLAG no) { Flg_off(pG->disp_flag, no); }
inline u32 DPF_CK(DISP_FLAG no) { return Flg_ck(pG->disp_flag, no); }
inline void SPF_ON(STOP_FLAG no) { Flg_on(pG->stop_flag, no); }
inline void SPF_OFF(STOP_FLAG no) { Flg_off(pG->stop_flag, no); }
inline u32 SPF_CK(STOP_FLAG no) { return Flg_ck(pG->stop_flag, no); }
inline void SCF_ON(SCENARIO_FLAG no) { Flg_on(pG->scenario_flag, no); }
inline void SCF_OFF(SCENARIO_FLAG no) { Flg_off(pG->scenario_flag, no); }
inline u32 SCF_CK(SCENARIO_FLAG no) { return Flg_ck(pG->scenario_flag, no); }
inline void STA_ON(STATUS_FLAG no) { Flg_on(pG->status_flag, no); }
inline void STA_OFF(STATUS_FLAG no) { Flg_off(pG->status_flag, no); }
inline u32 STA_CK(STATUS_FLAG no) { return Flg_ck(pG->status_flag, no); }
inline void DBG_ON(DEBUG_FLAG no) { Flg_on(pG->debug_flag, no); }
inline void DBG_OFF(DEBUG_FLAG no) { Flg_off(pG->debug_flag, no); }
inline u32 DBG_CK(DEBUG_FLAG no) { return Flg_ck(pG->debug_flag, no); }

/* Is the enemy of this line of the list dead? */
inline u32 CkEmDie(u32 no)
{
    if (pG->em_list_no >= 0) {
        return Flg_ck(pG->em_die_flag[pG->em_list_no], no);
    }
    return 0;
}

/* This enemy does not come again. */
inline void SetEmDie(u32 no)
{
    if (pG->em_list_no >= 0) {
        Flg_on(pG->em_die_flag[pG->em_list_no], no);
    }
}

/* This enemy can come again. */
inline void ClearEmDie(u32 no)
{
    if (pG->em_list_no >= 0) {
        Flg_off(pG->em_die_flag[pG->em_list_no], no);
    }
}

#endif
