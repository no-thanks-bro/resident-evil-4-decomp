#include "ps2gx.h"
#include "filter0c.h"
#include "global.h"
#include "ps2global.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"
#include "vu0packet.h"
#include "include_asm.h"

extern "C" {

void GXSetCullMode(u32)
{
}

void GXSetScissor(u32 left, u32 top, u32 width, u32 height)
{
    u32 right = left + width;
    u32 bottom = top + height;
    if (right >= 512) {
        right = 511;
    }
    if (bottom >= 448) {
        bottom = 447;
    }
    OTW otw;
    otw.Open();
    PutQuad(otw.vif1_ptr, 0x10000003, 0x10000000, 0x50000003);
    PutQuad(otw.vif1_ptr, 0x1000000000008002, 0xE);
    u64 scissor = (u64)left | ((u64)right << 16) | ((u64)top << 32) | ((u64)bottom << 48);
    PutQuad(otw.vif1_ptr, scissor, 0x40);
    PutQuad(otw.vif1_ptr, scissor, 0x41);
    otw.Close();
}

void EmGXPosition3f32(f32, f32, f32)
{
}

void EmGXColor4u8(u8, u8, u8, u8)
{
}

void EmGXPosition3s16(s16, s16, s16)
{
}

void EmGXTexCoord2s16(s16, s16)
{
}

void GXCopyDisp(void*, bool)
{
}

void GXSetCopyClear(_GXColor, u32)
{
}

u32 GXSetDispCopyYScale(f32 scale)
{
    return 1;
}

void GXSetDispCopySrc(u16, u16, u16, u16)
{
}

void GXSetDispCopyDst(u16, u16)
{
}

void GXSetLineWidth(u8, u32)
{
}

void GXSetNumTexGens(u8)
{
}

void GXClearVtxDesc()
{
}

void GXSetVtxDesc(u32, u32)
{
}

void GXSetVtxAttrFmt(u32, u32, u32, u32, u8)
{
}

void GXBegin(u32, u32, u16)
{
}

void GXEnd()
{
}

void GXSetTexCoordGen(u32, u32, u32, u32)
{
}

void GXGetProjectionv(f32*)
{
}

void GXGetViewportv(f32*)
{
}

void GXSetNumChans(u8 num)
{
    ps2gl.num_chans = num;
}

void GXSetChanMatColor(u32 id, _GXColor color)
{
    PS2CHAN* chan;

    if (id == 0) {
        chan = &ps2gl.chan[0];
        chan->mat.r = color.r;
        chan->mat.g = color.g;
        chan->mat.b = color.b;
    } else if (id == 2) {
        chan = &ps2gl.chan[0];
        chan->mat.a = color.a;
    } else if (id == 4) {
        chan = &ps2gl.chan[0];
        chan->mat.r = color.r;
        chan->mat.g = color.g;
        chan->mat.b = color.b;
        chan->mat.a = color.a;
    } else if (id == 1) {
        chan = &ps2gl.chan[1];
        chan->mat.r = color.r;
        chan->mat.g = color.g;
        chan->mat.b = color.b;
    } else if (id == 3) {
        chan = &ps2gl.chan[1];
        chan->mat.a = color.a;
    } else if (id == 5) {
        chan = &ps2gl.chan[1];
        chan->mat.r = color.r;
        chan->mat.g = color.g;
        chan->mat.b = color.b;
        chan->mat.a = color.a;
    }
}

void GXSetChanAmbColor(u32 id, _GXColor color)
{
    PS2CHAN* chan;

    if (id == 0) {
        chan = &ps2gl.chan[0];
        chan->amb.r = color.r;
        chan->amb.g = color.g;
        chan->amb.b = color.b;
    } else if (id == 2) {
        chan = &ps2gl.chan[0];
        chan->amb.a = color.a;
    } else if (id == 4) {
        chan = &ps2gl.chan[0];
        chan->amb.r = color.r;
        chan->amb.g = color.g;
        chan->amb.b = color.b;
        chan->amb.a = color.a;
    } else if (id == 1) {
        chan = &ps2gl.chan[1];
        chan->amb.r = color.r;
        chan->amb.g = color.g;
        chan->amb.b = color.b;
    } else if (id == 3) {
        chan = &ps2gl.chan[1];
        chan->amb.a = color.a;
    } else if (id == 5) {
        chan = &ps2gl.chan[1];
        chan->amb.r = color.r;
        chan->amb.g = color.g;
        chan->amb.b = color.b;
        chan->amb.a = color.a;
    } else {
        return;
    }
    if (chan->amb.a > 0x80) {
        chan->amb.a = 0x80;
    }
}

INCLUDE_ASM(GXSetChanCtrl);

void GXInitLightPos(_GXLightObj* light, f32 x, f32 y, f32 z)
{
    light->pos[0] = x;
    light->pos[1] = y;
    light->pos[2] = z;
}

void GXInitLightDir(_GXLightObj* light, f32 x, f32 y, f32 z)
{
    light->dir[0] = x;
    light->dir[1] = y;
    light->dir[2] = z;
}

void GXInitLightAttn(_GXLightObj* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2)
{
    light->a0 = a0;
    light->a1 = a1;
    light->a2 = a2;
    light->k0 = k0;
    light->k1 = k1;
    light->k2 = k2;
}

INCLUDE_ASM(GXInitLightSpot);

INCLUDE_ASM(GXInitLightDistAttn);

void GXInitLightColor(_GXLightObj* light, _GXColor color)
{
    light->color[0] = color.r;
    light->color[1] = color.g;
    light->color[2] = color.b;
}

INCLUDE_ASM(GXLoadLightObjImm);

void GXInitLightAttnK(_GXLightObj* light, f32 k0, f32 k1, f32 k2)
{
    light->k0 = k0;
    light->k1 = k1;
    light->k2 = k2;
}

void GXDrawDone()
{
}

void GXSetZMode(bool, u32, bool)
{
}

void GXSetBlendMode(u32, u32, u32, u32)
{
}

void GXSetFog(_GXFogType type, f32 start, f32 end, f32 near, f32 far, _GXColor color)
{
    PS2FogSet(type, start, end, near, far, color);
}

void GXSetColorUpdate(bool)
{
}

void GXSetTevOrder(u32, u32, u32, u32)
{
}

void GXSetTevOp(u32, u32)
{
}

void GXSetNumTevStages(u8)
{
}

void GXInitTexObj(_GXTexObj*, void*, u16, u16, u32, u32, u32, bool)
{
}

void GXLoadTexObj(_GXTexObj*, u32)
{
}

void GXInitTexObjLOD(_GXTexObj*, u32, u32, f32, f32, f32, bool, bool, u32)
{
}

void GXSetProjection(f32 (*mtx)[4], int type)
{
    if (type == 0) {
        ps2gl.proj[0][0] = -mtx[0][0];
        ps2gl.proj[0][1] = 0.0f;
        ps2gl.proj[0][2] = 0.0f;
        ps2gl.proj[0][3] = 0.0f;
        ps2gl.proj[1][0] = 0.0f;
        ps2gl.proj[1][1] = mtx[1][1];
        ps2gl.proj[1][2] = 0.0f;
        ps2gl.proj[1][3] = 0.0f;
        ps2gl.proj[2][0] = mtx[2][0];
        ps2gl.proj[2][1] = mtx[2][1];
        ps2gl.proj[2][2] = mtx[2][2];
        ps2gl.proj[2][3] = -1.0f;
        ps2gl.proj[3][0] = 0.0f;
        ps2gl.proj[3][1] = 0.0f;
        ps2gl.proj[3][2] = mtx[3][2];
        ps2gl.proj[3][3] = 0.0f;
    } else {
        ps2gl.proj[0][0] = -mtx[0][0];
        ps2gl.proj[0][1] = 0.0f;
        ps2gl.proj[0][2] = 0.0f;
        ps2gl.proj[0][3] = 0.0f;
        ps2gl.proj[1][0] = 0.0f;
        ps2gl.proj[1][1] = mtx[1][1];
        ps2gl.proj[1][2] = 0.0f;
        ps2gl.proj[1][3] = 0.0f;
        ps2gl.proj[2][0] = 0.0f;
        ps2gl.proj[2][1] = 0.0f;
        ps2gl.proj[2][2] = mtx[2][2];
        ps2gl.proj[2][3] = 0.0f;
        ps2gl.proj[3][0] = mtx[3][0];
        ps2gl.proj[3][1] = mtx[3][1];
        ps2gl.proj[3][2] = mtx[3][2];
        ps2gl.proj[3][3] = 1.0f;
    }
    PSMTXConcat(ps2gl.proj, pG->camera.view, ps2gl.view_proj);
}

void GXLoadTexMtxImm(f32 (*)[4], u32, u32)
{
}

void GXLoadPosMtxImm(f32 (*)[4], u32)
{
}

void GXSetCurrentMtx(u32)
{
}

void GXSetViewport(f32, f32, f32, f32, f32, f32)
{
}

void GXProject(f32 x, f32 y, f32 z, f32 (*mtx)[4], f32* proj, f32* viewport, f32* sx, f32* sy, f32* sz)
{
    Mtx m;
    Vec v;

    PSMTXConcat(pG->camera.view_proj, mtx, m);
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = 1.0f;
    PSMTXMultVec(m, &v, &v);
    PSVECScale(&v, &v, 1.0f / v.w);
    v.x = v.x - 2048.0f + 256.0f;
    v.y = -(v.y - 2048.0f) + 224.0f;
    *sx = v.x;
    *sy = v.y;
    *sz = v.z;
}

}
