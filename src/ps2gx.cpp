/* The functions of the GameCube's graphics library that the game still calls. */
#include "ps2gx.h"
#include "filter0c.h"
#include "global.h"
#include "ps2global.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"
#include "vu0packet.h"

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

void EmGXPosition3f32(float, float, float)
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

u32 GXSetDispCopyYScale(float scale)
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

void GXGetProjectionv(float*)
{
}

void GXGetViewportv(float*)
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

static inline void lightSwitch(int& on, int value)
{
    on = value;
}

static inline void lightClear(u32 i)
{
    ps2gl.light[i].a0 = 0.0f;
    ps2gl.light[i].a1 = 0.0f;
    ps2gl.light[i].a2 = 0.0f;
    ps2gl.light[i].k2 = 0.0f;
    ps2gl.light[i].k1 = 0.0f;
    ps2gl.light[i].k0 = 1.0f;
    ps2gl.light[i].color[0] = 0.0f;
    ps2gl.light[i].color[1] = 0.0f;
    ps2gl.light[i].color[2] = 0.0f;
}

void GXSetChanCtrl(int id, u8 enable, u32 amb_src, u32 mat_src, u32 mask, u32 diff_fn, u32 attn_fn)
{
    if (id == GX_COLOR0 || id == GX_COLOR0A0) {
        if (enable == 1) {
            ps2gl.light_mask = mask;
            for (u32 i = 0; i < 8; i++) {
                if (mask & (1 << i)) {
                    lightSwitch(ps2gl.light[i].on, 1);
                } else {
                    lightSwitch(ps2gl.light[i].on, 0);
                    lightClear(i);
                }
            }
        } else {
            for (u32 i = 0; i < 8; i++) {
                lightSwitch(ps2gl.light[i].on, 0);
                lightClear(i);
            }
        }
    }
    switch (id) {
    case GX_COLOR0:
    case GX_COLOR0A0:
        ps2gl.chan[0].id = id;
        ps2gl.chan[0].amb_src = amb_src;
        ps2gl.chan[0].mat_src = mat_src;
        break;
    case GX_COLOR1:
    case GX_COLOR1A1:
        ps2gl.chan[1].id = id;
        ps2gl.chan[1].amb_src = amb_src;
        ps2gl.chan[1].mat_src = mat_src;
        break;
    case GX_ALPHA0:
    case GX_ALPHA1:
    case GX_COLOR_ZERO:
    case GX_ALPHA_BUMP:
    case GX_ALPHA_BUMPN:
    case GX_COLOR_NULL:
        break;
    }
}

void GXInitLightPos(_GXLightObj* light, float x, float y, float z)
{
    light->pos[0] = x;
    light->pos[1] = y;
    light->pos[2] = z;
}

void GXInitLightDir(_GXLightObj* light, float x, float y, float z)
{
    light->dir[0] = x;
    light->dir[1] = y;
    light->dir[2] = z;
}

void GXInitLightAttn(_GXLightObj* light, float a0, float a1, float a2, float k0, float k1, float k2)
{
    light->a0 = a0;
    light->a1 = a1;
    light->a2 = a2;
    light->k0 = k0;
    light->k1 = k1;
    light->k2 = k2;
}

/* FAKE: cr, a0, a1 and a2 hold constants and other values in between; only so they get the game's registers */
void GXInitLightSpot(_GXLightObj* light, float cutoff, int func)
{
    float a0, a1, a2;

    if (!(cutoff > 0.0f && cutoff <= 90.0f) || func == 0 || func > 6) {
        light->a0 = 1.0f;
        light->a1 = 0.0f;
        light->a2 = 0.0f;
        return;
    }
    float cr = Vu0Cosf(cutoff * 0.017453293f);
    a2 = a0 = a1 = 0.0f;
    switch (func) {
    case 0:
        break;
    case 1:
        a0 = cr * -1000.0f;
        a1 = 1000.0f;
        a2 = 0.0f;
        break;
    case 2: {
        float neg = -cr;
        a2 = 0.0f;
        cr = 1.0f - cr;
        a1 = 1.0f / cr;
        a0 = neg * a1;
        break;
    }
    case 3: {
        float neg = -cr;
        a0 = 0.0f;
        cr = 1.0f - cr;
        cr = 1.0f / cr;
        a1 = neg * cr;
        a2 = cr;
        break;
    }
    case 4: {
        a0 = 1.0f - cr;
        float t = cr - 2.0f;
        a0 *= a0;
        t *= cr;
        cr = 1.0f / a0;
        a0 = cr * t;
        a1 = cr + cr;
        a2 = -cr;
        break;
    }
    case 5: {
        a0 = -4.0f;
        a1 = 1.0f - cr;
        float t = cr + 1.0f;
        a1 *= a1;
        a2 = 4.0f;
        t *= a2;
        a1 = 1.0f / a1;
        a2 = a1 * a0;
        a1 = a1 * t;
        a0 = a2 * cr;
        break;
    }
    case 6: {
        a0 = cr + cr;
        a1 = 1.0f - cr;
        a1 *= a1;
        float t = cr * 4.0f;
        cr *= a0;
        a0 = 1.0f / a1;
        cr *= a0;
        a1 = t * a0;
        a2 = a0 * -2.0f;
        a0 = 1.0f - cr;
        break;
    }
    }
    light->a0 = a0;
    light->a1 = a1;
    light->a2 = a2;
}

/* FAKE: k1, k2 and the parameters hold constants and other values in between; only so they get the game's registers */
void GXInitLightDistAttn(_GXLightObj* light, float dist, float brightness, int func)
{
    float k0, k1, k2;

    if (!(brightness > 0.0f && brightness < 1.0f) || dist <= 0.0f || func == 0 || func > 3) {
        light->k0 = 1.0f;
        light->k1 = 0.0f;
        light->k2 = 0.0f;
        return;
    }
    k2 = k0 = k1 = 0.0f;
    switch (func) {
    case 0:
        break;
    case 1: {
        k0 = 1.0f;
        k1 = brightness * dist;
        float rest = 1.0f - brightness;
        k1 = rest / k1;
        break;
    }
    case 2: {
        k0 = 1.0f;
        k2 = brightness * dist;
        float square = dist * k2;
        brightness = 1.0f - brightness;
        k1 = 0.5f;
        dist = brightness * k1;
        k1 = dist / k2;
        k2 = dist / square;
        break;
    }
    case 3: {
        k0 = 1.0f;
        k1 = 0.0f;
        float square = brightness * dist * dist;
        brightness = 1.0f - brightness;
        k2 = brightness / square;
        break;
    }
    }
    light->k0 = k0;
    light->k1 = k1;
    light->k2 = k2;
}

void GXInitLightColor(_GXLightObj* light, _GXColor color)
{
    light->color[0] = color.r;
    light->color[1] = color.g;
    light->color[2] = color.b;
}

void GXLoadLightObjImm(_GXLightObj* light, u32 id)
{
    int i = 0;

    do {
        if ((1 << i) == id) {
            break;
        }
        if ((1 << i) == 0x100) {
            return;
        }
        i++;
    } while (1);
    PS2LIGHT* p = &ps2gl.light[i];
    p->pos[0] = light->pos[0];
    p->pos[1] = light->pos[1];
    p->pos[2] = light->pos[2];
    p->a0 = light->a0;
    if (PS2VIF1::current_type >= MPGTYPE_PARA1S && PS2VIF1::current_type <= MPGTYPE_SPECULAR_PARA2S) {
        p->color[0] = light->color[0] * p->a0;
        p->color[1] = light->color[1] * p->a0;
        p->color[2] = light->color[2] * p->a0;
    } else {
        p->color[0] = light->color[0];
        p->color[1] = light->color[1];
        p->color[2] = light->color[2];
    }
    p->dir[0] = light->dir[0];
    p->dir[1] = light->dir[1];
    p->dir[2] = light->dir[2];
    p->a1 = light->a1;
    p->k2 = light->k2;
    p->k1 = light->k1;
    p->k0 = light->k0;
    p->a2 = light->a2;
}

void GXInitLightAttnK(_GXLightObj* light, float k0, float k1, float k2)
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

void GXSetFog(_GXFogType type, float start, float end, float near, float far, _GXColor color)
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

void GXInitTexObjLOD(_GXTexObj*, u32, u32, float, float, float, bool, bool, u32)
{
}

void GXSetProjection(float (*mtx)[4], int type)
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

void GXLoadTexMtxImm(float (*)[4], u32, u32)
{
}

void GXLoadPosMtxImm(float (*)[4], u32)
{
}

void GXSetCurrentMtx(u32)
{
}

void GXSetViewport(float, float, float, float, float, float)
{
}

void GXProject(float x, float y, float z, float (*mtx)[4], float* proj, float* viewport, float* sx, float* sy, float* sz)
{
    Mtx m;
    Vec v;

    PSMTXConcat(pG->camera.proj, mtx, m);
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
