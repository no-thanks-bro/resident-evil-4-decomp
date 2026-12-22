//@ init__15IDAdaMissionEndPUi Ctrl12GetTexRenderEm2c__FP5cCtrl
#include "sample.h"
enum TEX_OWNER { TEX_OWNER_0 };
enum ID_CLASS { ID_CLASS_0 };
struct _ID_FILE_HEADER;
void IdTexRelease(TEX_OWNER);
void IdTexDataLoad(u32, TEX_OWNER);
class IDSystem { public: void roomInit(); void set(_ID_FILE_HEADER *, u8, ID_CLASS, u8, u8, u32); };
extern IDSystem IdSys;
class IDAdaMissionEnd { public: u32 *file; void init(u32 *); };
void IDAdaMissionEnd::init(u32 *p)
{
    file = p;
    IdTexRelease((TEX_OWNER)4);
    IdSys.roomInit();
    IdTexDataLoad(file[4] + (u32)file, (TEX_OWNER)7);
    IdSys.set((_ID_FILE_HEADER *)(file[5] + (u32)file), 0xff, (ID_CLASS)0x28, 0xd, 6, 0);
}
struct TexRenderMng { u8 pad[0x5a]; u16 id; };
class cModel; struct ESPSEQ_CONTROL;
struct cCtrl { u8 pad[12]; u8 id; u8 pad2[0x33]; TexRenderMng *tex; };
void GetTexRenderMgr(TexRenderMng **);
void EstSet(cModel *, u32, tagVec *, tagVec *, u32, u8, u16, u8, void *, ESPSEQ_CONTROL *);
struct C12 { u8 pad[0x2c]; TexRenderMng *tex; };
TexRenderMng *Ctrl12GetTexRenderEm2c(cCtrl *c)
{
    if (c == 0 || c->id != 0x12)
        return 0;
    C12 *w = (C12 *)((u8 *)c + 0x14);
    if (w->tex == 0) {
        GetTexRenderMgr(&w->tex);
        EstSet(0, 0xffffffff, 0, 0, 0x24, 0, w->tex->id | 0x801, 0, 0, 0);
    }
    return w->tex;
}
