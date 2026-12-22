#ifndef PS2GX_H
#define PS2GX_H

/* The functions of the GameCube's graphics library that the game calls. Most have nothing to do on the PS2. */

#include "types.h"
#include "gx.h"

extern "C" {
void GXSetCullMode(u32 mode);
void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
void EmGXPosition3f32(f32 x, f32 y, f32 z);
void EmGXColor4u8(u8 r, u8 g, u8 b, u8 a);
void EmGXPosition3s16(s16 x, s16 y, s16 z);
void EmGXTexCoord2s16(s16 s, s16 t);
void GXCopyDisp(void* dest, bool clear);
void GXSetCopyClear(_GXColor color, u32 z);
u32 GXSetDispCopyYScale(f32 scale);
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetDispCopyDst(u16 width, u16 height);
void GXSetLineWidth(u8 width, u32 offset);
void GXSetNumTexGens(u8 num);
void GXClearVtxDesc();
void GXSetVtxDesc(u32 attr, u32 type);
void GXSetVtxAttrFmt(u32 format, u32 attr, u32 count, u32 type, u8 frac);
void GXBegin(u32 type, u32 format, u16 num);
void GXEnd();
void GXSetTexCoordGen(u32 coord, u32 func, u32 src, u32 mtx);
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* p);
void GXSetNumChans(u8 num);
void GXSetChanMatColor(u32 id, _GXColor color);
void GXSetChanAmbColor(u32 id, _GXColor color);
void GXSetChanCtrl(int id, u8 enable, u32 amb_src, u32 mat_src, u32 mask, u32 diff_fn, u32 attn_fn);
void GXInitLightPos(_GXLightObj* light, f32 x, f32 y, f32 z);
void GXInitLightDir(_GXLightObj* light, f32 x, f32 y, f32 z);
void GXInitLightAttn(_GXLightObj* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void GXInitLightSpot(_GXLightObj* light, f32 cutoff, int func);
void GXInitLightDistAttn(_GXLightObj* light, f32 dist, f32 brightness, int func);
void GXInitLightColor(_GXLightObj* light, _GXColor color);
void GXLoadLightObjImm(_GXLightObj* light, u32 id);
void GXInitLightAttnK(_GXLightObj* light, f32 k0, f32 k1, f32 k2);
void GXDrawDone();
void GXSetZMode(bool enable, u32 func, bool update);
void GXSetBlendMode(u32 type, u32 src, u32 dst, u32 op);
void GXSetFog(_GXFogType type, f32 start, f32 end, f32 near, f32 far, _GXColor color);
void GXSetColorUpdate(bool enable);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevOp(u32 stage, u32 mode);
void GXSetNumTevStages(u8 num);
void GXInitTexObj(_GXTexObj* obj, void* image, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, bool mipmap);
void GXLoadTexObj(_GXTexObj* obj, u32 id);
void GXInitTexObjLOD(_GXTexObj* obj, u32 min, u32 mag, f32 min_lod, f32 max_lod, f32 bias, bool clamp, bool edge, u32 aniso);
void GXSetProjection(f32 (*mtx)[4], int type);
void GXLoadTexMtxImm(f32 (*mtx)[4], u32 id, u32 type);
void GXLoadPosMtxImm(f32 (*mtx)[4], u32 id);
void GXSetCurrentMtx(u32 id);
void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 near, f32 far);
void GXProject(f32 x, f32 y, f32 z, f32 (*mtx)[4], f32* proj, f32* viewport, f32* sx, f32* sy, f32* sz);
}

#endif
