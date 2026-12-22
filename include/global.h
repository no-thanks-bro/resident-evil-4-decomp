#ifndef GLOBAL_H
#define GLOBAL_H

#include "types.h"
#include "vec.h"
#include "camera.h"

enum SYSTEM_FLAG { SYSTEM_FLAG_0, SYSTEM_FLAG_01, SYSTEM_FLAG_0C = 0x0C, SYSTEM_FLAG_12 = 0x12, SYSTEM_FLAG_17 = 0x17 };
enum DISP_FLAG { DISP_FLAG_0, DISP_FLAG_13 = 0x13 };
enum STOP_FLAG { STOP_FLAG_0, STOP_FLAG_14 = 0x14, STOP_FLAG_17 = 0x17 };
enum STATUS_FLAG {
    STATUS_FLAG_0,
    STATUS_FLAG_03 = 0x03,
    STATUS_FLAG_08 = 0x08,
    STATUS_FLAG_0A = 0x0A,
    STATUS_FLAG_0B = 0x0B,
    STATUS_FLAG_11 = 0x11,
    STATUS_FLAG_22 = 0x22,
    STATUS_FLAG_23 = 0x23,
    STATUS_FLAG_2C = 0x2C,
    STATUS_FLAG_2E = 0x2E
};
enum DEBUG_FLAG { DEBUG_FLAG_0 };

/* The state of the game that all files share. */
struct GLOBAL_WORK {
    u8 field_0x00[0x18];     /* 0x00 */
    u8 r_no;                 /* 0x18: 3 = in a room */
    u8 field_0x19[3];        /* 0x19 */
    u32 field_0x1c;          /* 0x1C */
    u8 field_0x20[0x28];     /* 0x20 */
    u32* room_data;          /* 0x48: a file that holds the files of the room */
    u32* field_0x4c;         /* 0x4C: the data file of the weapon, begins with a table of offsets */
    u32* field_0x50;         /* 0x50: a data file, begins with a table of offsets */
    u8 field_0x54[4];        /* 0x54 */
    u32* field_0x58;         /* 0x58: a data file */
    u32 system_flag[1];      /* 0x5C */
    u32 disp_flag[2];        /* 0x60 */
    u32 debug_flag[3];       /* 0x68: at least this long */
    u8 field_0x74[0xC];      /* 0x74 */
    CAMERA camera;           /* 0x80 */
    u8 field_0x1c0[4];       /* 0x1C0 */
    u32 stop_flag[1];        /* 0x1C4 */
    u32 room_flag[4];        /* 0x1C8: at least this long */
    u8 field_0x1d8[0x7C58];  /* 0x1D8 */
    Vec sound_pos;           /* 0x7E30: where the enemies hear a sound from */
    u8 sound_kind;           /* 0x7E40 */
    u8 field_0x7e41[0x3F];   /* 0x7E41 */
    Vec field_0x7e80;        /* 0x7E80 */
    u8 field_0x7e90[0x10];   /* 0x7E90 */
    Vec pl_pos;              /* 0x7EA0 */
    u8 field_0x7eb0[8];      /* 0x7EB0 */
    union {
        u16 room_no;         /* 0x7EB8: the stage in the high byte */
        struct {
            u8 room;
            u8 stage;        /* 0x7EB9 */
        };
    };
    u8 field_0x7eba[0x18];   /* 0x7EBA */
    union {
        u16 room_no_old;     /* 0x7ED2 */
        struct {
            u8 room_old;
            u8 stage_old;    /* 0x7ED3 */
        };
    };
    u8 field_0x7ed4;         /* 0x7ED4 */
    s8 em_list_no;           /* 0x7ED5: the list of enemies in em_list */
    u8 field_0x7ed6[0xC];    /* 0x7ED6 */
    u8 field_0x7ee2;         /* 0x7EE2: the weapon */
    u8 field_0x7ee3;         /* 0x7EE3: 1 = the other model of the weapon */
    u8 field_0x7ee4[0x8];    /* 0x7EE4 */
    u8 field_0x7eec;         /* 0x7EEC: how fast the weapon reloads, 0 to 2 */
    u8 field_0x7eed[0x63];   /* 0x7EED */
    u32 status_flag[4];      /* 0x7F50: at least this long */
    u8 field_0x7f60[0x2A0];  /* 0x7F60 */
    u32 scenario_flag[2];    /* 0x8200: at least this long */
    u8 field_0x8208[0x13C];  /* 0x8208 */
    u8 em_list[0x2000];      /* 0x8344 */
    u8 field_0xa344[0x106C]; /* 0xA344 */
    s32 field_0xb3b0;        /* 0xB3B0 */
    u8 field_0xb3b4[0xC];    /* 0xB3B4 */
    /* size 0xB3C0 or less */
};

extern GLOBAL_WORK Global;
extern GLOBAL_WORK* pG;

/* Is it an address in the memory of the game at all? */
#define IsValidAdr(p) ((u32)(p) >= 0x100000 && (u32)(p) < 0x8000000)

/* A data file begins with a table of offsets. */
#define DataAdr(data, no) ((data)[no] + (u32)(data))
inline void SetDataAdr(u32& dst, u32 adr) { dst = adr; }

/* Flags are numbered from the highest bit of the first word. */
inline void Flg_on(u32* flg, u32 no) { flg[no >> 5] |= 0x80000000 >> (no & 31); }
inline void Flg_off(u32* flg, u32 no) { flg[no >> 5] &= ~(0x80000000 >> (no & 31)); }
inline u32 Flg_ck(const u32* flg, u32 no) { return flg[no >> 5] & (0x80000000 >> (no & 31)); }

inline void SYS_ON(SYSTEM_FLAG no) { Flg_on(pG->system_flag, no); }
inline void SYS_OFF(SYSTEM_FLAG no) { Flg_off(pG->system_flag, no); }
inline u32 SYS_CK(SYSTEM_FLAG no) { return Flg_ck(pG->system_flag, no); }
inline void DPF_ON(DISP_FLAG no) { Flg_on(pG->disp_flag, no); }
inline void DPF_OFF(DISP_FLAG no) { Flg_off(pG->disp_flag, no); }
inline u32 DPF_CK(DISP_FLAG no) { return Flg_ck(pG->disp_flag, no); }
inline void SPF_ON(STOP_FLAG no) { Flg_on(pG->stop_flag, no); }
inline void SPF_OFF(STOP_FLAG no) { Flg_off(pG->stop_flag, no); }
inline u32 SPF_CK(STOP_FLAG no) { return Flg_ck(pG->stop_flag, no); }
inline void RMF_ON(u32 no) { Flg_on(pG->room_flag, no); }
inline void RMF_OFF(u32 no) { Flg_off(pG->room_flag, no); }
inline u32 RMF_CK(u32 no) { return Flg_ck(pG->room_flag, no); }
inline void STA_ON(STATUS_FLAG no) { Flg_on(pG->status_flag, no); }
inline void STA_OFF(STATUS_FLAG no) { Flg_off(pG->status_flag, no); }
inline u32 STA_CK(STATUS_FLAG no) { return Flg_ck(pG->status_flag, no); }
inline void DBG_ON(DEBUG_FLAG no) { Flg_on(pG->debug_flag, no); }
inline void DBG_OFF(DEBUG_FLAG no) { Flg_off(pG->debug_flag, no); }
inline u32 DBG_CK(DEBUG_FLAG no) { return Flg_ck(pG->debug_flag, no); }

#endif
