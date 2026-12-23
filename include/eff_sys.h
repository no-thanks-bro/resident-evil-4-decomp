#ifndef EFF_SYS_H
#define EFF_SYS_H

#include "types.h"
#include "area.h"
#include "gx.h"
#include "global.h"
#include "vec.h"

struct tagPATH_HEADER;
class cSmd;
struct cEspSeqHead;
struct TEXPalette;
struct TEXHeader;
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

/* The textures of one number */
struct ESP_TEX {
    TEXHeader** obj;  /* 0x00: one for each picture, in cEspSystem::tex_obj */
    u16 num;          /* 0x04 */
    u8 field_0x06[0x4A];
    TEXPalette* tpl;  /* 0x50 */
    cAnm* anm;        /* 0x54 */
    u32 file;         /* 0x58: ESP_FILE_NONE = not in use */
    u8 field_0x5c[4];
};

/* A model that is used as an effect */
struct ESP_EFM {
    void* adr;        /* 0x00: the model */
    void* tpl;        /* 0x04 */
    u32* motion;      /* 0x08: begins with the number of motions and a table of offsets */
    u32* field_0x0c;  /* 0x0C */
    u32 file;         /* 0x10 */
};

#define ESP_FILE_NUM 215
#define ESP_FILE_NONE 0xD6
#define ESP_TEX_OBJ_NUM 500

class cEspSystem {
public:
    ESP_TEX tex[256];                /* 0x0000 */
    ESP_EFM efm[256];                /* 0x6000 */
    ESP_FILE est_data[215];          /* 0x7400: effects by their number */
    ESP_FILE est_file[215];          /* 0x7E14: tables of effects */
    ESP_FILE path_file[215];         /* 0x8828 */
    u8 file_cnt[216];                /* 0x923C: how often each file was loaded */
    SST_AREA_DATA* sst_area;         /* 0x9314 */
    TEXHeader* tex_obj[ESP_TEX_OBJ_NUM]; /* 0x9318 */
    u8 tex_obj_flag[68];             /* 0x9AE8: one bit for each, 1 = in use */
    u32 esp_use_num;                 /* 0x9B2C: how many are in use */
    u8* esp_array;                   /* 0x9B30 */
    u8 field_0x9b34[0x4];            /* 0x9B34 */
    u32 esp_num;                     /* 0x9B38 */
    u8 field_0x9b3c[0x4];            /* 0x9B3C */
    cEsp* dmy_esp;                   /* 0x9B40: given out when none is free */
    u8 field_0x9b44;                 /* 0x9B44 ? */
    u8 tool_state;                   /* 0x9B45 */
    u8 field_0x9b46;                 /* 0x9B46 */
    u8 field_0x9b47[0x1];            /* 0x9B47 */
    u32 area_state;                  /* 0x9B48: one bit for each area, 1 = its effects are shown */
    ESP_LIGHT_ENV light_env;         /* 0x9B4C */
    u8 field_0x9b70[0x4];            /* 0x9B70 */
    s32 no_final_col;                /* 0x9B74: final_col is white */
    _GXColor final_col;              /* 0x9B78 */
    float camera_pan;                /* 0x9B7C: of camera_dir, in degrees */
    float camera_pan2;               /* 0x9B80: up and down */
    u32 sst_disp_flag;               /* 0x9B84 */
    u32 sst_add_area_flag;           /* 0x9B88 */
    u8 core_kind_flag[32];           /* 0x9B8C: one bit for each kind, 1 = in use */
    u8 field_0x9bac[4];              /* 0x9BAC */
    Vec camera_dir;                  /* 0x9BB0: where it looks */
    void (*tool_on_func[8])();       /* 0x9BC0 */
    void (*tool_off_func[8])();      /* 0x9BE0 */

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
TEXHeader** EspPullTexObj(u32);
int EspDataLoad(u32, u32, ESP_DATALOAD_FLG);
int EffAreaDataLoad(u32);
int EspDataRelease(u32, int, int);
ESP_TEX* EspGetTexWk(u8, int);
u16 EspTexSet(u8, u32, cEsp*);
int EspTexSetShimmer(u8, u32, cEsp*, int (*)[4], tagVec*, int);
TEXHeader** EspGetTexObj(u8, u32);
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
u64 create_screen_tex(cEsp*, TEXHeader*, int (*)[4], tagVec*);
u64 create_screen_tex_sci(cEsp*, TEXHeader*, int (*)[4], tagVec*, int);

/* Are the effects those of the Japanese version? */
inline bool isEffJpn() { return pSys->field_0x09 == 0; }

#endif
