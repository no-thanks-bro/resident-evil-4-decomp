#ifndef TEXRENDER_H
#define TEXRENDER_H

#include "types.h"

class TexRenderMng;

enum RTX_REPTYPE { RTX_REPTYPE_0 };

class TexRenderMng {
public:
    TexRenderMng();

    void Init();
    void Assign();
};

void PreTexRender();
int GetTexRenderMgrAddr(u32);
void TexRenderMgrInit();
void TexRenderMgrRoomInit();
int GetTexRenderMgr(TexRenderMng**);
void TexRenderInit(TexRenderMng**, u32, RTX_REPTYPE);

#endif
