#ifndef TEXSYS_H
#define TEXSYS_H

#include "types.h"

struct TEXHeader;

enum TEX_OWNER { TEX_OWNER_0 };

struct cAnm {
};

class cTexSys {
public:
    void Init(char*, u32);
    void Clear();
    int GetTexObjFlag(u32);
    void set_tex_obj_flag(u32, bool);
    int create(u32);
    int TexRegist(u32, u32, u8, TEX_OWNER, bool, bool);
    int GetTexObj(u8, u8, TEXHeader***);
    int GetAnmAddr(u8, cAnm**);
    int GetTexWk(u8, bool);
    int TexRelease(TEX_OWNER);
};

#endif
