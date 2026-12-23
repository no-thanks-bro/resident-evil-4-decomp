#include "esp_sub.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_array.h"
#include "espgen.h"
#include "global.h"
#include "include_asm.h"
#include "libc.h"
#include "libgraph.h"
#include "main_sub.h"
#include "math.h"
#include "model.h"
#include "ps2global.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "TexSys.h"
#include "vu0esp.h"
#include "vu0math.h"

/* The special parents: the effect stands in front of the camera. */
#define IS_SCREEN_PARTS(no) ((no) >= 0xF8 && (no) <= 0xFD)

/* How the corners of an effect are brought to the screen: cEsp::field_0x13 */
enum { ESP_POS_2D, ESP_POS_3D, ESP_POS_SCREEN };

/* A corner of a polygon that is cut at the edges of the screen */
struct SCISSOR_POINT {
    Vec clip;       /* 0x00: -w to w is on the screen */
    Vec view;       /* 0x10 */
    Vec st;         /* 0x20: the place in the picture */
};

/* A square with sides of 1 and its places in the picture */
static Vec poly_pos[4] = { { 0.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 1.0f, 1.0f } };
static ST4 poly_st = { { { 0.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f } } };

void EspTransType(cEsp* esp, u8 no, u8 type);
void EspTransDivided(cEsp* esp);
void EspTransScr(cEsp* esp);
void EspTransCommon(cEsp* esp);

#define MIN(a, b) ((u32)(a) < (u32)(b) ? (a) : (b))

inline void LimitColor(_GXColor& color, u8 max)
{
    if (color.r > max) {
        color.r = max;
    }
    if (color.g > max) {
        color.g = max;
    }
    if (color.b > max) {
        color.b = max;
    }
}

INCLUDE_ASM(EspCommonTrans__FP4cEsp);

INCLUDE_ASM(EspTransType__FP4cEspUcUc);

void cEsp::move()
{
}

INCLUDE_ASM(CommonMove__4cEsp);

/* The colour of the next frame: it comes, stays and goes. */
int cEsp::ColorUpdate()
{
    if (fade_in_time < time) {
        if (time >= fade_in_time + keep_time) {
            r *= r_rate;
            g *= g_rate;
            b *= b_rate;
            a *= a_rate;
            if (r > 255.0f) {
                r = 255.0f;
            }
            if (g > 255.0f) {
                g = 255.0f;
            }
            if (b > 255.0f) {
                b = 255.0f;
            }
            if (a > 255.0f) {
                a = 255.0f;
            }
            if (a < 4.0f) {
                PushEsp(this);
                return 0;
            }
        }
    } else if (fade_in_time != 0) {
        float rate = (float)time / (float)fade_in_time;

        if (blend == 3) {
            r = start_color.r * rate;
            g = start_color.g * rate;
            b = start_color.b * rate;
        }
        a = start_color.a * rate;
    }
    return 1;
}

int cEsp::SetFreeWork(cEspSeqTbl*, u32*)
{
    return 1;
}

/* The next picture; 0 when the last one is over. */
int cEsp::AnmMove()
{
    cAnm* anm;
    u8 step = 1;

    if (type == 0) {
        if (!EspGetAnmAddr(tex_id, &anm)) {
            return 0;
        }
        anm_count += anm_speed;
        while (step < (anm_count >> 5)) {
            anm_no++;
            anm_count -= step << 5;
            if (anm_no >= anm->num) {
                switch (anm->loop & 3) {
                case 0:
                    return 0;
                case 1:
                    anm_no = 0;
                    break;
                case 2:
                    anm_no = anm->num - 1;
                    break;
                }
            }
        }
    }
    if (flag & 0x4000) {
        if (!EspGetAnmAddr(mask_tex_id, &anm)) {
            return 0;
        }
        mask_count += anm_speed;
        while (step < (mask_count >> 5)) {
            mask_no++;
            mask_count -= step << 5;
            if (mask_no >= anm->num) {
                switch (anm->loop & 3) {
                case 0:
                    return 0;
                case 1:
                    mask_no = 0;
                    break;
                case 2:
                    mask_no = anm->num - 1;
                    break;
                }
            }
        }
    }
    return 1;
}

/* The colour to draw with; 0 when nothing can be seen. */
int cEsp::ColorSet(_GXColor& color)
{
    if (flag2 & 1) {
        color.r = (int)(r * a * (1.0f / 255.0f));
        color.g = (int)(g * a * (1.0f / 255.0f));
        color.b = (int)(b * a * (1.0f / 255.0f));
        color.a = 0xFF;
    } else {
        color.r = (int)r;
        color.g = (int)g;
        color.b = (int)b;
        color.a = (int)a;
    }
    if (!(flag2 & 4) && EffIsSetFinalCol()) {
        _GXColor final;

        EffGetFinalCol(final);
        color.r = (u32)(color.r * final.r) >> 8;
        color.g = (u32)(color.g * final.g) >> 8;
        color.b = (u32)(color.b * final.b) >> 8;
        color.a = (u32)(color.a * final.a) >> 8;
    }
    if (fade_start != 0) {
        cEspSystem* sys = g_pEspSys;
        Vec world, dir, to;
        float len;

        if (parent != pEffParentWorld) {
            PSMTXMultVec(parent->field_0x10, &pos, &world);
        } else {
            world = pos;
        }
        dir = sys->camera_dir;
        PSVECSubtract(&world, &pG->camera.pos, &to);
        len = PSVECDotProduct(&dir, &to);
        if (len < fade_start * 10.0f) {
            float rate = 1.0f - (fade_start * 10.0f - len) / ((fade_start - fade_end) * 10.0f);

            if (rate < 0.0f) {
                rate = 0.0f;
            }
            if (flag2 & 1) {
                color.r = (int)(color.r * rate);
                color.g = (int)(color.g * rate);
                color.b = (int)(color.b * rate);
            } else {
                color.a = (int)(color.a * rate);
            }
        }
    }
    if ((blend == 2 || blend == 3) && color.a >= 2) {
        color.r >>= 4;
        color.g >>= 4;
        color.b >>= 4;
        color.a >>= 1;
    } else {
        color.r >>= 1;
        color.g >>= 1;
        color.b >>= 1;
        color.a >>= 1;
    }
    if (color.a == 0x7F) {
        if (!((!STA_CK(STATUS_FLAG_38) && (flag & 0x8000)) || (STA_CK(STATUS_FLAG_38) && (flag & 0x800000)))) {
            color.a = 0x80;
        }
    }
    if (flag & 0x80) {
        color.r = MIN(color.r * 2, 0xFF);
        color.g = MIN(color.g * 2, 0xFF);
        color.b = MIN(color.b * 2, 0xFF);
    }
    if (flag & 0x20000) {
        color.a = MIN(color.a * 4, 0xFF);
    }
    if (STA_CK(STATUS_FLAG_25) && STA_CK(STATUS_FLAG_55)) {
        if (g_pEspSys->field_0x9b46 && id == 0) {
            if (color.r > 0x20) {
                color.r = 0x20;
            }
            if (color.g > 0x20) {
                color.g = 0x20;
            }
            if (color.b > 0x20) {
                color.b = 0x20;
            }
        }
        if (core.field_0x00 & 0x200) {
            u8 max;

            switch (pG->room_no) {
            case 0x11F:
                max = 14;
                break;
            case 0x210:
            case 0x316:
                max = 60;
                break;
            case 0x222:
                max = 20;
                break;
            default:
                max = 32;
                break;
            }
            LimitColor(color, max);
        } else if (core.field_0x00 & 0x100) {
            u8 max;

            switch (pG->room_no) {
            case 0x210:
            case 0x311:
                max = 18;
                break;
            case 0x222:
                max = 30;
                break;
            case 0x224:
                max = 9;
                break;
            default:
                max = 32;
                break;
            }
            LimitColor(color, max);
        }
    }
    return color.a != 0;
}

/* From the space of its parent to that of the parent's parent. */
void cEsp::ApplyMatrix(float ((*m)[4])[4])
{
    PSMTXMultVec(*m, &pos, &pos);
    PSMTXMultVecSR(*m, &speed, &speed);
    PSMTXMultVecSR(*m, &accel, &accel);
    if (flag & 1) {
        Mtx rot;

        low_RotMatrix(rot, ang);
        PSMTXConcat(*m, rot, rot);
        Matrix2AxisAngle(rot, ang);
    }
}

cEsp::cEsp()
{
}

cEsp::~cEsp()
{
}

void cEsp::Destruct()
{
}

INCLUDE_ASM(EspEstSetSelect__FUiUcUiPP4cEspi);

INCLUDE_ASM(EspSeqSet__FP10cEspSeqTblP11cEffectCorePUiP6cModelPA3_A3_fUifPP4cEspP14ESPSEQ_CONTROLP6tagVec);

/* The point at u, v (0 to 1) of the surface between four corners. */
void EspGetSurfacePos(Vec* a, Vec* b, Vec* c, Vec* d, float u, float v, Vec* pos)
{
    Vec ab, dc, across;

    PSVECSubtract(b, a, &ab);
    PSVECSubtract(c, d, &dc);
    PSVECScale(&ab, &ab, u);
    PSVECScale(&dc, &dc, u);
    PSVECAdd(&ab, a, &ab);
    PSVECAdd(&dc, d, &dc);
    PSVECSubtract(&dc, &ab, &across);
    PSVECScale(&across, &across, v);
    PSVECAdd(&across, &ab, pos);
}

INCLUDE_ASM(EspTransDivided__FP4cEsp);

/* A square on the screen, with the depth of its place in the room. */
void EspTransScr(cEsp* esp)
{
    _GXColor color;

    if (!esp->ColorSet(color)) {
        return;
    }

    ST4 st = poly_st;
    int scr[4][4];
    Vec pos;
    u16 tex = EspTexSet(esp->tex_id, esp->anm_no, esp);

    EspCalcVertexScr(scr, poly_pos, &esp->mat, 4, false);
    PSMTXMultVec(esp->mat, &poly_pos[3], &pos);
    PSMTXMultVec(ps2gl.proj, &pos, &pos);
    pos.z = pos.z / pos.w;
    scr[0][2] = scr[1][2] = scr[2][2] = scr[3][2] = (u32)pos.z << 4;
    esp->otw.Open();
    EspTrans2D(esp, scr, st.v, color, tex);
    esp->otw.Close();
}

void EspTransCommon(cEsp* esp)
{
    _GXColor color;

    if (!esp->ColorSet(color)) {
        return;
    }

    ST4 st = poly_st;
    u16 tex = EspTexSet(esp->tex_id, esp->anm_no, esp);

    esp->otw.Open();
    if (EspTransPoly(esp, poly_pos, st.v, color, tex)) {
        esp->otw.Close();
    }
}

u64 GetBlendMode(u8 blend)
{
    static u64 tbl[] = {
        SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80),
        SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80),
        SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80),
        SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80),
        SCE_GS_SET_ALPHA(0, 2, 0, 0, 0x80),
        SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80),
    };

    if (STA_CK(STATUS_FLAG_25) && g_pEspSys->field_0x9b46 && STA_CK(STATUS_FLAG_55)) {
        int normal = 0;

        if (blend != normal) {
            blend = normal;
        }
    }
    return tbl[blend];
}

/* Draws a square; 0 when it is not on the screen. */
int EspTransPoly(cEsp* esp, tagVec* poly, tagVec* st, _GXColor color, u16 tex)
{
    int scr[4][4];

    if (esp->field_0x13 == ESP_POS_SCREEN) {
        bool wide = true;

        if (esp->flag2 & 0x100) {
            wide = false;
        }
        if (EspCalcVertexScr(scr, poly, &esp->mat, 4, wide) == 1) {
            EspTrans2D(esp, scr, st, color, tex);
            return 1;
        }
    } else if (esp->field_0x13 != ESP_POS_2D) {
        ST4 cut = *(ST4*)st;

        if (EspCalcVertex3D(scr, poly, st, &esp->mat, 4) == 1) {
            EspTrans3D(esp, scr, st, color, tex);
            return 1;
        }
        if (!(esp->flag & 0x10000)) {
            int num = EspCalcVertexScissor(poly, cut.v, &esp->mat, 4);

            if (num >= 3) {
                EspTransFan(esp, num, color, tex);
                return 1;
            }
        }
    } else {
        if (EspCalcVertex2D(scr, poly, &esp->mat, 4) == 1) {
            EspTrans2D(esp, scr, st, color, tex);
            return 1;
        }
    }
    return 0;
}

/* Many points with one matrix, or only a copy. */
int EspCalcViewPos(tagVec* src, tagVec* dst, float ((*m)[4])[4], int num)
{
    if (m) {
        LoadPointMatrix(*m);
        for (int i = 0; i < num; i++) {
            MultPoint(&src[i], &dst[i]);
        }
    } else {
        memcpy(dst, src, num * sizeof(Vec));
    }
}

INCLUDE_ASM(EspCalcVertex3D__FPA3_iP6tagVecT1PA3_A3_fi);

INCLUDE_ASM(EspCalcVertex2D__FPA3_iP6tagVecPA3_A3_fi);

INCLUDE_ASM(EspCalcVertexScr__FPA3_iP6tagVecPA3_A3_fib);

INCLUDE_ASM(EspTrans3D__FP4cEspPA3_iP6tagVecG8_GXColorUs);

INCLUDE_ASM(EspTrans2D__FP4cEspPA3_iP6tagVecG8_GXColorUs);

INCLUDE_ASM(func_001F2588);

INCLUDE_ASM(EspCalcVertexSimmer__FP4cEspP6tagVecG6tagVecPA3_A3_ffG8_GXColori);

INCLUDE_ASM(Esp08_CalcVertexSimmer__FP4cEspP6tagVecG6tagVecPA3_A3_ffG8_GXColorRi);

INCLUDE_ASM(Esp18_CalcVertexSimmer__FP4cEspP6tagVecT1PA3_A3_f);

INCLUDE_ASM(func_001F36E0);

INCLUDE_ASM(EspTransMesh__FP4cEspiiG8_GXColorUs);

/* The inverse of a matrix whose axes stand at right angles; they may have any length. */
void EspMTXInverse(float ((*src)[4])[4], float ((*inv)[4])[4])
{
    Mtx m;

    PSMTXIdentity(m);
    asm("lqc2 vf8, 0x00(%0)\n"
        "lqc2 vf9, 0x10(%0)\n"
        "lqc2 vf10, 0x20(%0)\n"
        "lqc2 vf11, 0x30(%0)\n"
        "vmul.xyz vf1, vf8, vf8\n"
        "vaddy.x vf1, vf1, vf1y\n"
        "vaddz.x vf1, vf1, vf1z\n"
        "vrsqrt Q, vf0w, vf1x\n"
        "lqc2 vf4, 0x00(%2)\n"
        "lqc2 vf5, 0x10(%2)\n"
        "lqc2 vf6, 0x20(%2)\n"
        "lqc2 vf7, 0x30(%2)\n"
        "vmul.xyz vf2, vf9, vf9\n"
        "vaddy.x vf2, vf2, vf2y\n"
        "vaddz.x vf2, vf2, vf2z\n"
        "vmul.xyz vf3, vf10, vf10\n"
        "vaddy.x vf3, vf3, vf3y\n"
        "vaddz.x vf3, vf3, vf3z\n"
        "vsub.xyz vf21, vf0, vf11\n"
        "vwaitq\n"
        "vaddq.x vf20, vf0, Q\n"
        "vnop\n"
        "vnop\n"
        "vrsqrt Q, vf0w, vf2x\n"
        "vmulx.x vf4, vf20, vf8x\n"
        "vmuly.x vf5, vf20, vf8y\n"
        "vmulz.x vf6, vf20, vf8z\n"
        "vwaitq\n"
        "vaddq.y vf20, vf0, Q\n"
        "vnop\n"
        "vnop\n"
        "vrsqrt Q, vf0w, vf3x\n"
        "vmulx.y vf4, vf20, vf9x\n"
        "vmuly.y vf5, vf20, vf9y\n"
        "vmulz.y vf6, vf20, vf9z\n"
        "vwaitq\n"
        "vaddq.z vf20, vf0, Q\n"
        "vmulx.z vf4, vf20, vf10x\n"
        "vmuly.z vf5, vf20, vf10y\n"
        "vmulz.z vf6, vf20, vf10z\n"
        "vmulax.xyz ACC, vf4, vf21x\n"
        "vmadday.xyz ACC, vf5, vf21y\n"
        "vmaddz.xyz vf7, vf6, vf21z\n"
        "vmul.xyz vf4, vf4, vf20\n"
        "vmul.xyz vf5, vf5, vf20\n"
        "vmul.xyz vf6, vf6, vf20\n"
        "vmul.xyz vf7, vf7, vf20\n"
        "sqc2 vf4, 0x00(%1)\n"
        "sqc2 vf5, 0x10(%1)\n"
        "sqc2 vf6, 0x20(%1)\n"
        "sqc2 vf7, 0x30(%1)"
        : : "r"(src), "r"(inv), "r"(m) : "memory");
}

INCLUDE_ASM(EspCalcVertexScissor__FP6tagVecT0PA3_A3_fi);

INCLUDE_ASM(func_001F4158);

INCLUDE_ASM(func_001F45D8);

/* The point where the line from a to b leaves the screen, on the side of the axis (0 = x, 1 = y, 2 = z) that sign gives. */
void func_001F4888(const SCISSOR_POINT* a, const SCISSOR_POINT* b, int axis, SCISSOR_POINT* cut, float sign)
{
    asm("lqc2 vf20, 0x00(%0)\n"
        "lqc2 vf21, 0x10(%0)\n"
        "lqc2 vf22, 0x20(%0)\n"
        "lqc2 vf23, 0x00(%1)\n"
        "lqc2 vf24, 0x10(%1)\n"
        "lqc2 vf25, 0x20(%1)\n"
        "mfc1 $8, %4\n"
        "qmtc2.ni $8, vf30\n"
        "vmulx.w vf26, vf20, vf30x\n"
        "vmulx.w vf27, vf23, vf30x\n"
        "vsubw.xyz vf26, vf20, vf26w\n"
        "vsubw.xyz vf27, vf23, vf27w\n"
        "add $9, $0, %2\n"
        "0:\n"
        "beqz $9, 1f\n"
        "vnop\n"
        "vmr32.xyzw vf26, vf26\n"
        "vmr32.xyzw vf27, vf27\n"
        "addi $9, $9, -1\n"
        "b 0b\n"
        "vnop\n"
        "1:\n"
        "vsub.xyz vf28, vf27, vf26\n"
        "nop\n"
        "vdiv Q, vf26x, vf28x\n"
        "vwaitq\n"
        "vaddq.x vf29, vf0, Q\n"
        "vabs.x vf29, vf29\n"
        "vsub.xyzw vf26, vf23, vf20\n"
        "vsub.xyzw vf27, vf24, vf21\n"
        "vsub.xyzw vf28, vf25, vf22\n"
        "vmulx.xyzw vf26, vf26, vf29x\n"
        "vmulx.xyzw vf27, vf27, vf29x\n"
        "vmulx.xyzw vf28, vf28, vf29x\n"
        "vadd.xyzw vf26, vf26, vf20\n"
        "vadd.xyzw vf27, vf27, vf21\n"
        "vadd.xyzw vf28, vf28, vf22\n"
        "sqc2 vf26, 0x00(%3)\n"
        "sqc2 vf27, 0x10(%3)\n"
        "sqc2 vf28, 0x20(%3)"
        : : "r"(a), "r"(b), "r"(axis), "r"(cut), "f"(sign) : "$8", "$9", "memory");
}

INCLUDE_ASM(EspTransFan__FP4cEspiG8_GXColorUs);

INCLUDE_ASM(func_001F4CD0);

INCLUDE_ASM(func_001F51F0);

INCLUDE_ASM(EspGetScissorPos__FPA3_iP6tagVecii);

INCLUDE_ASM(EspCommonTransVu1__FP4cEsp);

