#ifndef EFF_SYS_H
#define EFF_SYS_H

#include "types.h"
#include "area.h"
#include "global.h"
#include "vec.h"

struct tagPATH_HEADER;
class cSmd;
struct cEspSeqHead;
struct TEXPalette;
class PS2TEX;
struct TEXHeader;
struct _GXColor;
struct cAnm;
class cCoord;
class cEsp;
class cLight;
class cModel;
struct tagVec;

enum ESP_DATALOAD_FLG { ESP_DATALOAD_FLG_0, ESP_DATALOAD_FLG_1 };

struct ESP_LIGHT_ENV {
    cLight* field_0x00[8];           /* 0x00 ? */
    u8 field_0x20;                   /* 0x20 ? */
    u8 field_0x21[0x3];              /* 0x21 */
    /* size 0x24 or more */
};

/* A file of the effects that is loaded */
struct ESP_FILE {
    void* adr;       /* 0x00: begins with a table of offsets */
    void* sub;       /* 0x04: est_file: SST_TABLE */
    u32 tex_no;      /* 0x08: 0xD6 = not loaded */
};

/* The effects of a file that belong to an area of the room */
struct SST_TABLE {
    u32 num;
    struct {
        u16 no;
        u16 area;
        u32 field_0x04;
    } line[1];
};

/* An area of the room in which effects are shown */
struct SST_AREA {
    u8 field_0x00[2];
    u8 no;               /* 0x02: SST_TABLE::area */
    AREA_HIT_DATA hit;   /* 0x04 */
    u32 flag;            /* 0x34: 0x1 = inside a house */
    u8 field_0x38[0x60];
};

struct SST_AREA_DATA {
    u32 num;
    u8 field_0x04[0xC];
    SST_AREA area[1];    /* 0x10 */
};

class cEspSystem {
public:
    s32 field_0x00;                  /* 0x00 */
    cSmd* field_0x04;                /* 0x04 ? */
    void* field_0x08;                /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C ? */
    s32 field_0x10;                  /* 0x10 */
    u8 field_0x14[0x3c];             /* 0x14 */
    PS2TEX* field_0x50;              /* 0x50 ? */
    TEXPalette* field_0x54;          /* 0x54 ? */
    s32 field_0x58;                  /* 0x58 */
    u8 field_0x5c[0x5c];             /* 0x5C */
    u8 field_0xb8[254][0x60];        /* 0xB8 ?: int first in each */
    u8 field_0x5ff8[0x18];           /* 0x5FF8 */
    s32 field_0x6010;                /* 0x6010 */
    u8 field_0x6014[0x10];           /* 0x6014 */
    u8 field_0x6024[254][0x14];      /* 0x6024 ?: int first in each */
    u8 field_0x73fc[0x4];            /* 0x73FC */
    ESP_FILE field_0x7400[215];      /* 0x7400 */
    ESP_FILE est_file[215];          /* 0x7E14: tables of effects */
    ESP_FILE field_0x8828[215];      /* 0x8828 */
    u8 field_0x923c[216];            /* 0x923C */
    SST_AREA_DATA* sst_area;         /* 0x9314 */
    u8 field_0x9318[0x7d0];          /* 0x9318 */
    u8 field_0x9ae8[68];             /* 0x9AE8 */
    u32 esp_use_num;                 /* 0x9B2C: how many are in use */
    u8* esp_array;                   /* 0x9B30 */
    u8 field_0x9b34[0x4];            /* 0x9B34 */
    u32 esp_num;                     /* 0x9B38 */
    u8 field_0x9b3c[0x4];            /* 0x9B3C */
    cEsp* dmy_esp;                   /* 0x9B40: given out when none is free */
    u8 field_0x9b44;                 /* 0x9B44 ? */
    u8 field_0x9b45;                 /* 0x9B45 */
    u8 field_0x9b46;                 /* 0x9B46 */
    u8 field_0x9b47[0x1];            /* 0x9B47 */
    s32 field_0x9b48;                /* 0x9B48 */
    ESP_LIGHT_ENV light_env;         /* 0x9B4C */
    u8 field_0x9b70[0x4];            /* 0x9B70 */
    s32 field_0x9b74;                /* 0x9B74 */
    u8 field_0x9b78;                 /* 0x9B78 ? */
    u8 field_0x9b79;                 /* 0x9B79 */
    u8 field_0x9b7a;                 /* 0x9B7A */
    u8 field_0x9b7b;                 /* 0x9B7B */
    float camera_pan;                /* 0x9B7C: of camera_dir, in degrees */
    float camera_pan2;               /* 0x9B80: up and down */
    u32 sst_disp_flag;               /* 0x9B84 */
    u32 sst_add_area_flag;           /* 0x9B88 */
    u8 field_0x9b8c[36];             /* 0x9B8C */
    Vec camera_dir;                  /* 0x9BB0: where it looks */
    s32 field_0x9bc0[8];             /* 0x9BC0 */
    s32 field_0x9be0;                /* 0x9BE0 */
    /* size 0x9BF0 or more */

    int GetTexObjFlag(u32);
    void SetTexObjFlag(u32, int);
};

extern cEsp g_DmyEsp;
extern cCoord g_EffParentWorld;
extern cCoord* pEffParentWorld; /* the parent of an effect without a model */
extern cEspSystem* g_pEspSys;
extern cModel* EspEvModList[0x80]; /* the models of an event */

void EspInit();
void EspRoomInit();
int EspPullTexObj(u32);
int EspDataLoad(u32, u32, ESP_DATALOAD_FLG);
int EffAreaDataLoad(u32);
int EspDataRelease(u32, int, int);
int EspGetTexWk(u8, int);
u16 EspTexSet(u8, u32, cEsp*);
int EspTexSetShimmer(u8, u32, cEsp*, int (*)[4], tagVec*, int);
int EspGetTexObj(u8, u32);
int EspGetTplAddr(u8, u32*);
int EspGetAnmAddr(u8, cAnm**);
int EspChkTexId(u8);
cEspSeqHead* EspGetEstAddr(u32, u8, int);
tagPATH_HEADER* EspGetPathAddr(u32, u8);
int EspGetEfmAddr(u8, u32*, u32*);
int EspGetEfmTplAddr(u8, u32*);
int EspGetEfmMotAddr(u8, u32, u32*);
int EspPullCoreKind();
int EspPushCoreKind(u8);
int EspGenGetMoveLoop();
void EspGenSetMoveLoop(u32);
void EspGenLoopMove();
int EffIsSetFinalCol();
void EffGetFinalCol(_GXColor&);
void EffSetFinalCol(u8, u8, u8, u8);
int EffGetAreaState(u32);
void EffSetAreaState(u32, int);
int EffGetToolState();
void EffClearToolState();
void EffSetToolStateCallBack(u8, void (*)(), void (*)());
void EffCallToolStateCallBack();
void RoomEfmRegist(cModel*, u8);
int create_screen_tex(cEsp*, TEXHeader*, int (*)[4], tagVec*);
int create_screen_tex_sci(cEsp*, TEXHeader*, int (*)[4], tagVec*, int);

/* Are the effects those of the Japanese version? */
inline bool isEffJpn() { return pSys->field_0x09 == 0; }

#endif
