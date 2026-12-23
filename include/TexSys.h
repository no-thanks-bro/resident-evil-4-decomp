#ifndef TEXSYS_H
#define TEXSYS_H

#include "types.h"

struct TEXHeader;
struct TEXPalette;

/* Who loaded a texture: TexRelease() frees all of one owner. */
enum TEX_OWNER {
    TEX_OWNER_0,                     /* the texture is not in use */
    TEX_OWNER_COCKPIT = 4,
    TEX_OWNER_6 = 6,                 /* 6, 7: screens that fill the picture: title, card, result ... */
    TEX_OWNER_7,
    TEX_OWNER_SS_COMMON,             /* what all sub screens need */
    TEX_OWNER_SS,                    /* the sub screen that is shown */
    TEX_OWNER_OPTION,
    TEX_OWNER_SCOPE
};

/* Head of the pictures of an animation. */
struct cAnm {
    u16 width;        /* 0x00: of a picture */
    u16 height;       /* 0x02 */
    s16 ofs_x;        /* 0x04: its middle, 0 = the middle of the picture */
    s16 ofs_y;        /* 0x06 */
    u16 num;          /* 0x08: pictures */
    u8 field_0x0a;    /* 0x0A */
    u8 loop;          /* 0x0B: 0 = ends, 1 = from the start again, 2 = stays at the last one */
};

/* The textures of one number */
struct TEX_WORK {
    TEXHeader** obj;  /* 0x00: one for each picture, in the table of cTexSys */
    u16 num;          /* 0x04 */
    TEXPalette* tpl;  /* 0x08 */
    cAnm* anm;        /* 0x0C */
    TEX_OWNER owner;  /* 0x10: 0 = not in use */
    u8 field_0x14[0x4C];
};

class cTexSys {
public:
    TEX_WORK work[256];
    TEXHeader** obj;    /* 0x6000 */
    u8* obj_flag;       /* 0x6004: one bit for each, 1 = in use */
    char* name;         /* 0x6008 */
    u16 field_0x600c;   /* 0x600C */
    u16 obj_num;        /* 0x600E */
    u8 field_0x6010[0x10];

    void Init(char*, u32);
    void Clear();
    int GetTexObjFlag(u32);
    void set_tex_obj_flag(u32, bool);
    TEXHeader** create(u32);
    int TexRegist(u32, u32, u8, TEX_OWNER, bool, bool);
    int GetTexObj(u8, u8, TEXHeader***);
    int GetAnmAddr(u8, cAnm**);
    TEX_WORK* GetTexWk(u8, bool);
    int TexRelease(TEX_OWNER);
};

#endif
