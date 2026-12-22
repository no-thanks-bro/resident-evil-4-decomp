#ifndef PS2GX_H
#define PS2GX_H

#include "types.h"


extern "C" {
void GXSetCullMode();
void GXSetScissor();
void EmGXPosition3f32();
void EmGXColor4u8();
void EmGXPosition3s16();
void EmGXTexCoord2s16();
void GXCopyDisp();
void GXSetCopyClear();
void GXSetDispCopyYScale();
void GXSetDispCopySrc();
void GXSetDispCopyDst();
void GXSetLineWidth();
void GXSetNumTexGens();
void GXClearVtxDesc();
void GXSetVtxDesc();
void GXSetVtxAttrFmt();
void GXBegin();
void GXEnd();
void GXSetTexCoordGen();
void GXGetProjectionv();
void GXGetViewportv();
void GXSetNumChans();
void GXSetChanMatColor();
void GXSetChanAmbColor();
void GXSetChanCtrl();
void GXInitLightPos();
void GXInitLightDir();
void GXInitLightAttn();
void GXInitLightSpot();
void GXInitLightDistAttn();
void GXInitLightColor();
void GXLoadLightObjImm();
void GXInitLightAttnK();
void GXDrawDone();
void GXSetZMode();
void GXSetBlendMode();
void GXSetFog();
void GXSetColorUpdate();
void GXSetTevOrder();
void GXSetTevOp();
void GXSetNumTevStages();
void GXInitTexObj();
void GXLoadTexObj();
void GXInitTexObjLOD();
void GXSetProjection();
void GXLoadTexMtxImm();
void GXLoadPosMtxImm();
void GXSetCurrentMtx();
void GXSetViewport();
void GXProject();
}

#endif
