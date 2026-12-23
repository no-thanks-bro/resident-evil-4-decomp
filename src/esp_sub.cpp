#include "esp_sub.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_array.h"
#include "esp_efm.h"
#include "espgen.h"
#include "global.h"
#include "libc.h"
#include "libdma.h"
#include "libgraph.h"
#include "libvu0.h"
#include "main_sub.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2global.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "rnd.h"
#include "scr_smd.h"
#include "TexRender.h"
#include "TexSys.h"
#include "vu0esp.h"
#include "vu0math.h"
#include "vu0packet.h"

/* A corner of a polygon that is cut at the edges of the screen */
struct SCISSOR_POINT {
    Vec clip;       /* 0x00: -w to w is on the screen */
    Vec view;       /* 0x10 */
    Vec st;         /* 0x20: the place in the picture */
};

/* A square with sides of 1 and its places in the picture */
static Vec poly_pos[4] = { { 0.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 1.0f, 1.0f } };
static ST4 poly_st = { { { 0.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f } } };

/* The points of a square that is drawn as a grid */
#define MESH_NUM 4

static int mesh_scr[MESH_NUM * MESH_NUM][4];
static Vec mesh_st[MESH_NUM * MESH_NUM];
static u8 mesh_on[0x10];                    /* for each line: one bit for each point, 1 = on the screen */

/* A polygon while it is cut: from one buffer to the other for each side of the screen */
#define CUT_MAX 11

static SCISSOR_POINT cut_buf[CUT_MAX];
static SCISSOR_POINT cut_buf2[CUT_MAX];
static SCISSOR_POINT* cut_src;
static Vec* cut_dst;

void EspTransType(cEsp* esp, u8 no, int type);
void EspTransDivided(cEsp* esp);
void EspTransScr(cEsp* esp);
void EspTransCommon(cEsp* esp);

void EspSetTarget(cEsp* esp, int (*scr)[4], int num);
void EspTransFanShimmer(cEsp* esp, int num, _GXColor color, tagVec* view, tagVec* st);
void EspMoveShimmer(cEsp* esp, tagVec* st, tagVec center, int* turn, float scale, int kind);
void EspTransMeshEdge(cEsp* esp, tagVec pos, tagVec step_x, tagVec step_y, float ((*m)[4])[4], _GXColor color);
int EspCutPolygon(int num);
void func_001F4888(const SCISSOR_POINT* a, const SCISSOR_POINT* b, int axis, SCISSOR_POINT* cut, float sign);
int EspCutLine(int a_out, int b_out, int axis, float sign);

/* Writes a DMA tag for everything behind it. */
inline void EndDmaTag(OTW* otw, u64* tag)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)tag) >> 4;
    num -= 1;
    AddTag(tag, DMA_TAG(num, 1), VIF_FLUSHE, VIF_DIRECT(num));
}

/* Is the alpha of the picture drawn too? */
#define IS_ALPHA_ON(flag)                                                                                        \
    ((!STA_CK(STATUS_FLAG_38) && ((flag) & 0x8000)) || (STA_CK(STATUS_FLAG_38) && ((flag) & 0x800000)))

#define PUT_FRAME(esp)                                                                                           \
    if (IS_ALPHA_ON((esp)->flag)) {                                                                              \
        PutQuad(&(esp)->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0), SCE_GS_FRAME_1);                                   \
    } else {                                                                                                     \
        PutQuad(&(esp)->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);                          \
    }

#define PUT_ZBUF(esp)                                                                                            \
    if ((esp)->flag & 0x200000) {                                                                                \
        PutQuad(&(esp)->otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 0), SCE_GS_ZBUF_1);                            \
    } else {                                                                                                     \
        PutQuad(&(esp)->otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);                            \
    }

/* Moves a point of the screen nearer to the corner. */
#define SCALE_SCREEN_POS(scr, v, scale_x, scale_y)                                                               \
    {                                                                                                            \
        v.x = ((u16)(scr)[0] >> 4) - 1792.0f;                                                                     \
        v.y = ((u16)(scr)[1] >> 4) - 1824.0f;                                                                     \
        v.x = v.x * (scale_x) + 1792.0f;                                                                         \
        v.y = v.y * (scale_y) + 1824.0f;                                                                         \
        sceVu0FTOI4Vector(scr, (float*)&v);                                                                      \
    }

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

/* Mirrors the picture from left to right and upside down. */
inline void MirrorX(cEsp* esp)
{
    esp->mat[0][0] = -esp->mat[0][0];
    esp->mat[3][0] = -esp->mat[3][0];
}

inline void MirrorY(cEsp* esp)
{
    esp->mat[1][1] = -esp->mat[1][1];
    esp->mat[3][1] = -esp->mat[3][1];
}

inline void FlipPicture(cEsp* esp)
{
    if (esp->flag & 2) {
        MirrorX(esp);
        if (esp->flag & 4) {
            MirrorY(esp);
        }
    } else {
        if (esp->flag & 4) {
            MirrorY(esp);
        }
    }
}

/* On the screen itself y points down. */
inline void FlipPictureScreen(cEsp* esp)
{
    if (esp->flag & 2) {
        MirrorX(esp);
        if (!(esp->flag & 4)) {
            MirrorY(esp);
        }
    } else {
        if (!(esp->flag & 4)) {
            MirrorY(esp);
        }
    }
}

/* Draws an effect: its matrix from the size of the picture, its angle and its place. */
void EspCommonTrans(cEsp* esp)
{
    Mtx m;
    cAnm* anm;
    float w, h, x, y;

    if (esp->type != 0) {
        EspTransType(esp, esp->field_0x121, esp->type);
        return;
    }
    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    w = esp->width * esp->scale;
    h = esp->height * esp->scale;
    if (anm->ofs_x == 0) {
        x = -0.5f;
    } else {
        x = (float)-anm->ofs_x / (float)anm->width;
    }
    if (anm->ofs_y == 0) {
        y = -0.5f;
    } else {
        y = -1.0f + (float)anm->ofs_y / (float)anm->height;
    }
    PSMTXIdentity(esp->mat);
    esp->mat[0][0] = w;
    esp->mat[1][1] = h;
    esp->mat[3][0] = x * w;
    esp->mat[3][1] = y * h;
    if (IS_SCREEN_PARTS(esp->parts_no)) {
        FlipPictureScreen(esp);
        PSMTXRotRad(m, 'z', esp->ang.z);
        PSMTXConcat(m, esp->mat, esp->mat);
        esp->mat[3][0] += esp->pos.x;
        esp->mat[3][1] += esp->pos.y;
        esp->mat[3][2] += esp->pos.z;
        esp->pos_type = ESP_POS_SCREEN;
    } else {
        CameraCurrentProjection();
        if (!(esp->flag & 1) && !(esp->flag & 0x80000)) {
            Vec pos;
            Mtx view;

            FlipPicture(esp);
            MirrorX(esp);
            MirrorY(esp);
            PSMTXRotRad(m, 'z', esp->ang.z);
            PSMTXConcat(m, esp->mat, esp->mat);
            PSMTXConcat(pG->camera.view, esp->parent->mat, view);
            PSMTXMultVec(view, &esp->pos, &pos);
            esp->mat[3][0] += pos.x;
            esp->mat[3][1] += pos.y;
            esp->mat[3][2] += pos.z;
            esp->pos_type = ESP_POS_2D;
        } else {
            FlipPicture(esp);
            low_RotMatrix(m, esp->ang);
            PSMTXConcat(m, esp->mat, esp->mat);
            if (esp->flag & 0x80000) {
                Mtx pan;

                PSMTXRotRad(pan, 'y', RAD(EspGetCameraPan()));
                PSMTXConcat(pan, esp->mat, esp->mat);
            }
            esp->mat[3][0] += esp->pos.x;
            esp->mat[3][1] += esp->pos.y;
            esp->mat[3][2] += esp->pos.z;
            PSMTXConcat(esp->parent->mat, esp->mat, esp->mat);
            PSMTXConcat(pG->camera.view, esp->mat, esp->mat);
            esp->pos_type = ESP_POS_3D;
        }
    }
    if (esp->flag2 & 0x10) {
        EspTransDivided(esp);
    } else if (esp->flag2 & 0x20) {
        EspTransScr(esp);
    } else {
        EspTransCommon(esp);
    }
    if (esp->flag & 0x10000) {
        SetScissorState();
    }
}

/* Draws an effect that bends the picture behind it, stronger the nearer it is. */
void EspTransType(cEsp* esp, u8 no, int type)
{
    _GXColor color;
    cAnm* anm;
    float scale = no / 32.0f + 1.0f;

    if (!esp->ColorSet(color)) {
        return;
    }
    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }

    if (IS_SCREEN_PARTS(esp->parts_no)) {
        PSMTXRotRad(esp->mat, 'z', esp->ang.z);
        TransMatrix(esp->mat, esp->pos);
        esp->pos_type = ESP_POS_SCREEN;
    } else {
        CameraCurrentProjection();
        if (!(esp->flag & 1) && !(esp->flag & 0x80000)) {
            Vec pos;
            Mtx view;

            PSMTXRotRad(esp->mat, 'z', esp->ang.z);
            PSMTXConcat(pG->camera.view, esp->parent->mat, view);
            PSMTXMultVec(view, &esp->pos, &pos);
            esp->mat[3][0] = pos.x;
            esp->mat[3][1] = pos.y;
            esp->mat[3][2] = pos.z;
            esp->pos_type = ESP_POS_2D;
        } else if (esp->flag & 0x80000) {
            Mtx pan;

            low_RotMatrix(esp->mat, esp->ang);
            PSMTXRotRad(pan, 'y', RAD(EspGetCameraPan()));
            PSMTXConcat(pan, esp->mat, esp->mat);
            esp->mat[3][0] += esp->pos.x;
            esp->mat[3][1] += esp->pos.y;
            esp->mat[3][2] += esp->pos.z;
            PSMTXConcat(pG->camera.view, esp->mat, esp->mat);
            PSMTXConcat(esp->parent->mat, esp->mat, esp->mat);
            esp->pos_type = ESP_POS_3D;
        } else {
            Mtx view;

            low_RotMatrix(esp->mat, esp->ang);
            TransMatrix(esp->mat, esp->pos);
            PSMTXConcat(pG->camera.view, esp->parent->mat, view);
            PSMTXConcat(view, esp->mat, esp->mat);
            esp->pos_type = ESP_POS_3D;
        }
    }

    float s0, t0, s1, t1;
    float s = 0.0f;
    float t = 0.0f;
    float sw = 1.0f;
    float th = 1.0f;
    float w = esp->width * esp->scale;
    float h = esp->height * esp->scale;
    float px = anm->ofs_x ? -anm->ofs_x : -anm->width * 0.5f;
    float py = anm->ofs_y ? anm->ofs_y : anm->height * 0.5f;
    float x = px * w / anm->width;
    float y = py * h / anm->height;
    float z = 1.0f;
    if (esp->flag & 2) {
        if ((IS_SCREEN_PARTS(esp->parts_no) && !(esp->flag & 4)) || (!IS_SCREEN_PARTS(esp->parts_no) && (esp->flag & 4))) {
            s0 = s + sw;
            s1 = s;
            t0 = t + th;
            t1 = t;
        } else {
            s0 = s + sw;
            s1 = s;
            t0 = t;
            t1 = t + th;
        }
    } else {
        if ((IS_SCREEN_PARTS(esp->parts_no) && !(esp->flag & 4)) || (!IS_SCREEN_PARTS(esp->parts_no) && (esp->flag & 4))) {
            s0 = s;
            s1 = s + sw;
            t0 = t + th;
            t1 = t;
        } else {
            s0 = s;
            s1 = s + sw;
            t0 = t;
            t1 = t + th;
        }
    }


    float dist;
    if (esp->pos_type == ESP_POS_SCREEN) {
        dist = 2500.0f;
    } else {
        Vec world, dir, view;

        if (esp->parent != pEffParentWorld) {
            PSMTXMultVec(esp->parent->mat, &esp->pos, &world);
        } else {
            world = esp->pos;
        }
        dir = g_pEspSys->camera_dir;
        PSVECSubtract(&world, &pG->camera.pos, &view);
        dist = PSVECDotProduct(&dir, &view);
        if (dist < 1500.0f) {
            dist = 1500.0f;
        }
    }

    int i;
    Vec v;
    Vec center = { 0.0f, 0.0f, 0.0f, 1.0f };
    Vec poly[4];
    Vec st[4];
    int scr[4][4];
    int cut = 0;

    scale *= esp->a * (1.0f / 255.0f) * 0.04f * 1000.0f / dist;
    poly[0].x = x;
    poly[0].y = y;
    poly[1].x = x + w;
    poly[1].y = y;
    poly[2].x = x + w;
    poly[2].y = y - h;
    poly[3].x = x;
    poly[3].y = y - h;
    poly[0].z = poly[1].z = poly[2].z = poly[3].z = z;
    poly[0].w = poly[1].w = poly[2].w = poly[3].w = 1.0f;
    if (esp->pos_type == ESP_POS_2D) {
        st[0].x = 1.0f - s0;
        st[0].y = 1.0f - t0;
        st[1].x = 1.0f - s1;
        st[1].y = 1.0f - t0;
        st[2].x = 1.0f - s1;
        st[2].y = 1.0f - t1;
        st[3].x = 1.0f - s0;
        st[3].y = 1.0f - t1;
    } else {
        st[0].x = s0;
        st[0].y = t0;
        st[1].x = s1;
        st[1].y = t0;
        st[2].x = s1;
        st[2].y = t1;
        st[3].x = s0;
        st[3].y = t1;
    }
    st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
    st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;

    if (esp->pos_type == ESP_POS_SCREEN) {
        u32 fix = esp->flag2 & 0x100;
        EspCalcVertexScr(scr, poly, &esp->mat, 4, fix == 0);
    } else if (esp->flag & 0x4000) {
        if (esp->pos_type == ESP_POS_3D) {
            ST4 keep = *(ST4*)st;

            if (!EspCalcVertex3D(scr, poly, st, &esp->mat, 4)) {
                *(ST4*)st = keep;
                cut = EspCalcVertexScissor(poly, st, &esp->mat, 4);
                if (cut < 3) {
                    return;
                }
            }
        } else {
            if (!EspCalcVertex2D(scr, poly, &esp->mat, 4)) {
                cut = EspCalcVertexScissor(poly, st, &esp->mat, 4);
                if (cut < 3) {
                    return;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            PSMTXMultVec(esp->mat, &poly[i], &v);
            PSMTXMultVec(ps2gl.proj, &v, &v);
            PSVECScale(&v, &v, 1.0f / v.w);
            sceVu0FTOI4Vector(scr[i], (float*)&v);
        }
    } else {
        for (i = 0; i < 4; i++) {
            PSMTXMultVec(esp->mat, &poly[i], &v);
            PSMTXMultVec(ps2gl.proj, &v, &v);
            PSVECScale(&v, &v, 1.0f / v.w);
            sceVu0FTOI4Vector(scr[i], (float*)&v);
        }
    }
    for (i = 0; i < 4; i++) {
        int* q = scr[i];

        v.x = ((u16)q[0] >> 4) - 1792.0f;
        v.y = ((u16)q[1] >> 4) - 1824.0f;
        float half = 0.5f;
        center.x += v.x / 512.0f;
        center.y += v.y / 448.0f;
        if (esp->flag & 0x4000) {
            v.x = v.x * half + 1792.0f;
            v.y = v.y * half + 1824.0f;
            sceVu0FTOI4Vector(q, (float*)&v);
        }
    }
    center.x *= 0.25f;
    center.y *= 0.25f;
    if (esp->flag & 0x4000) {
        EspTexSetShimmer(esp->mask_tex_id, esp->mask_no, esp, scr, st, cut);
    } else {
        EspTexSetShimmer(0, 0, esp, NULL, NULL, 0);
    }
    if (EspCalcVertexSimmer(esp, poly, center, &esp->mat, scale, color, type)) {
        EspTransMesh(esp, 4, 4, color, 0);
        if (esp->flag & 0x10000) {
            SetScissorState();
        }
    }
}

void cEsp::move()
{
}

int cEsp::CommonMove()
{
    if (parent != pEffParentWorld && parent_time != 0xFF && time >= parent_time) {
        ApplyMatrix(&parent->mat);
        parent = pEffParentWorld;
    }
    if (!(flag2 & 0x1000) && (move_start == 0 || time >= move_start)) {
        PSVECAdd(&pos, &speed, &pos);
        PSVECAdd(&speed, &accel, &speed);
        PSVECScale(&speed, &speed, speed_rate);
    }
    if (scale_speed != 0.0f && (scale_start == 0 || time >= scale_start)) {
        scale += scale_speed;
        scale_speed *= scale_rate;
        if (scale <= 0.0f) {
            PushEsp(this);
            return 0;
        }
    }
    if (!(flag2 & 0x2000)) {
        PSVECAdd(&ang, &ang_speed, &ang);
    }
    if (!ColorUpdate()) {
        return 0;
    }
    if (life != 0 && time >= life) {
        PushEsp(this);
        return 0;
    }
    time++;
    SetLength2(&radius, width, height, scale);
    return 1;
}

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
            PSMTXMultVec(parent->mat, &pos, &world);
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
        if (!IS_ALPHA_ON(flag)) {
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
        if (core.flag & 0x200) {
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
        } else if (core.flag & 0x100) {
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

/* Makes one effect of a file: 1 when it was made. mark: sets the first bit in the core. */
int EspEstSetSelect(u32 file, u8 id, u32 no, cEsp** esp, int mark)
{
    cEffectCore core;
    Mtx m;
    u32 seed;
    int ret;
    cEspSeqHead* head = EspGetEstAddr(file, id, 0);

    if (!head) {
        return 0;
    }
    if (no >= head->num) {
    fail:
        return 0;
    }
    seed = 0x12345678;
    cEspSeqTbl* tbl = &head->tbl[no];
    if (tbl->is_gen) {
        goto fail; /* FAKE: a plain "return 0;" here takes the place of the one above */
    }
    PSMTXIdentity(m);
    memset(&core, 0, sizeof(core));
    if (mark == 1) {
        core.flag |= 1;
    }
    ret = 1;
    if (EspSeqSet(tbl, &core, &seed, NULL, &m, 0, 0.0f, esp, NULL, NULL) != 1) {
        ret = 0;
    }
    return ret;
}

/* An angle in an effect file is in degrees. */
#define ANG_RATE (3.14f / 180.0f)

#define LIMIT(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))

#define LIMIT_COLOR(c)                                                                                           \
    if (c > 255.0f) {                                                                                            \
        c = 255.0f;                                                                                              \
    }                                                                                                            \
    if (c < 0.0f) {                                                                                              \
        c = 0.0f;                                                                                                \
    }

/* Makes the effect of one line of an effect file. Returns 0 when there is none; *out is then one that nobody uses. */
int EspSeqSet(cEspSeqTbl* tbl, cEffectCore* core, u32* seed, cModel* model, float ((*mtx)[4])[4], u32 no, float ang, cEsp** out, ESPSEQ_CONTROL* ctrl, tagVec* ofs)
{
    cEsp* esp;
    int ret;

    if (tbl->id == 0xFF || tbl->id == 0xFE || tbl->id == 0xFD || tbl->id == 0xFC) {
        EfmSeqSet(tbl, core, seed, model, mtx, 0, 0.0f, ofs);
        *out = EspGetDmyPtr();
        return 1;
    }
    if (tbl->id == 0x3F) {
        *out = EspGetDmyPtr();
        return 0;
    }
    if (tbl->id != 3 && tbl->id != 9 && tbl->id != 0xC && !EspChkTexId(tbl->tex_id)) {
        *out = EspGetDmyPtr();
        return 0;
    }
    if (tbl->id == 0x11) {
        *out = EspGetDmyPtr();
        return 1;
    }
    if (PullEsp(&esp, tbl->id)) {
        esp->core = *core;
        esp->id = tbl->id;
        esp->tex_id = tbl->tex_id;
        esp->field_0x0f = tbl->field_0x03;
        esp->parts_no = tbl->parts_no;
        if (!(core->flag & 0x1000) && tbl->model_no) {
            model = SmdGetObjPtr(tbl->model_no - 1);
            if (model == NULL) {
                PushEsp(esp);
                *out = EspGetDmyPtr();
                return 0;
            }
        }
        esp->flag = tbl->flag;
        if (esp->flag & 0x8) {
            if (fRandSeed1_1(seed) > 0.0f) {
                esp->flag |= 0x2;
            } else {
                esp->flag &= ~0x2;
            }
        }
        if (esp->flag & 0x10) {
            if (fRandSeed1_1(seed) > 0.0f) {
                esp->flag |= 0x4;
            } else {
                esp->flag &= ~0x4;
            }
        }
        esp->pos.x = tbl->pos.x;
        esp->pos.y = tbl->pos.y;
        esp->pos.z = tbl->pos.z;
        esp->pos.x += tbl->pos_rand.x * fRandSeed1_1(seed);
        esp->pos.y += tbl->pos_rand.y * fRandSeed1_1(seed);
        esp->pos.z += tbl->pos_rand.z * fRandSeed1_1(seed);
        esp->speed.x = tbl->speed.x;
        esp->speed.y = tbl->speed.y;
        esp->speed.z = tbl->speed.z;
        esp->speed.x += tbl->speed_rand.x * fRandSeed1_1(seed);
        esp->speed.y += tbl->speed_rand.y * fRandSeed1_1(seed);
        esp->speed.z += tbl->speed_rand.z * fRandSeed1_1(seed);
        if (no) {
            Mtx rot;

            PSMTXRotRad(rot, 'y', ang);
            PSMTXMultVecSR(rot, &esp->speed, &esp->speed);
        }
        esp->speed_rate = tbl->speed_rate;
        esp->accel.x = tbl->accel.x;
        esp->accel.y = tbl->accel.y;
        esp->accel.z = tbl->accel.z;
        esp->accel.x += tbl->accel_rand.x * fRandSeed1_1(seed);
        esp->accel.y += tbl->accel_rand.y * fRandSeed1_1(seed);
        esp->accel.z += tbl->accel_rand.z * fRandSeed1_1(seed);
        esp->ang.x = tbl->ang.x;
        esp->ang.y = tbl->ang.y;
        esp->ang.z = tbl->ang.z;
        esp->ang.x += tbl->ang_rand.x * fRandSeed1_1(seed);
        esp->ang.y += tbl->ang_rand.y * fRandSeed1_1(seed);
        esp->ang.z += tbl->ang_rand.z * fRandSeed1_1(seed);
        PSVECScale(&esp->ang, &esp->ang, ANG_RATE);
        esp->ang_speed.x = tbl->ang_speed.x;
        esp->ang_speed.y = tbl->ang_speed.y;
        esp->ang_speed.z = tbl->ang_speed.z;
        esp->ang_speed.x += tbl->ang_speed_rand.x * fRandSeed1_1(seed);
        esp->ang_speed.y += tbl->ang_speed_rand.y * fRandSeed1_1(seed);
        esp->ang_speed.z += tbl->ang_speed_rand.z * fRandSeed1_1(seed);
        PSVECScale(&esp->ang_speed, &esp->ang_speed, ANG_RATE);
        esp->width = tbl->width;
        esp->height = tbl->height;
        esp->scale = 1.0f;
        float rand = tbl->size_rand * fRandSeed1_1(seed);
        esp->width += rand;
        esp->height += rand;
        esp->scale_speed = tbl->scale_speed;
        esp->scale_rate = tbl->scale_rate;
        esp->start_color.r = tbl->color.r;
        esp->start_color.g = tbl->color.g;
        esp->start_color.b = tbl->color.b;
        esp->start_color.a = tbl->color.a;
        esp->r = tbl->color.r;
        esp->g = tbl->color.g;
        esp->b = tbl->color.b;
        esp->a = tbl->color.a;
        esp->r_rate = tbl->r_rate;
        esp->g_rate = tbl->g_rate;
        esp->b_rate = tbl->b_rate;
        esp->a_rate = tbl->a_rate;
        if (tbl->blend >= 6) {
            PushEsp(esp);
            *out = EspGetDmyPtr();
            return 0;
        }
        esp->blend = tbl->blend;
        if (tbl->blend == 4) {
            esp->flag2 |= 0x1;
        }
        esp->fade_in_time = tbl->fade_in_time;
        esp->keep_time = tbl->keep_time;
        esp->move_start = tbl->move_start;
        esp->scale_start = tbl->scale_start;
        esp->life = tbl->life;
        esp->time = tbl->time;
        esp->anm_no = tbl->anm_no;
        esp->anm_speed = tbl->anm_speed + 0x20;
        esp->anm_count = tbl->anm_count;
        esp->parent_time = tbl->parent_time;
        esp->type = tbl->type;
        esp->field_0x121 = tbl->field_0xc4;
        esp->mask_tex_id = tbl->mask_tex_id;
        esp->fade_start = tbl->fade_start * 10;
        esp->fade_end = tbl->fade_end * 10;
        if (esp->type != 0) {
            esp->flag2 |= 0x4;
        }
        switch (esp->parts_no) {
        case 0xFF:
            esp->parent = pEffParentWorld;
            esp->ApplyMatrix(mtx);
            break;
        case 0xFD:
        case 0xFC:
        case 0xFB:
        case 0xFA:
        case 0xF9:
        case 0xF8:
            esp->parent = pEffParentWorld;
            esp->pos.x += (*mtx)[3][0];
            esp->pos.y += (*mtx)[3][1];
            esp->pos.z += (*mtx)[3][2];
            break;
        case 0xFE:
            esp->parent = pEffParentWorld;
            break;
        default:
            if (model && esp->parts_no < model->parts_num) {
                if (esp->flag & 0x20) {
                    Vec d;
                    Vec pos;
                    Mtx mat;

                    pos.x = tbl->pos.x;
                    pos.y = tbl->pos.y;
                    pos.z = tbl->pos.z;
                    pos.w = 1.0f;
                    cParts* parts = model->getPartsPtr(esp->parts_no);
                    low_RotMatrix(mat, model->ang);
                    PSMTXMultVecSR(mat, &pos, &d);
                    mat[3][0] = parts->mat[3][0] + d.x;
                    mat[3][1] = parts->mat[3][1] + d.y;
                    mat[3][2] = parts->mat[3][2] + d.z;
                    esp->parent = pEffParentWorld;
                    esp->pos.x = 0.0f;
                    esp->pos.y = 0.0f;
                    esp->pos.z = 0.0f;
                    esp->ApplyMatrix(&mat);
                    esp->pos.x += tbl->pos_rand.x * fRandSeed1_1(seed);
                    esp->pos.y += tbl->pos_rand.y * fRandSeed1_1(seed);
                    esp->pos.z += tbl->pos_rand.z * fRandSeed1_1(seed);
                } else {
                    esp->model = model;
                    esp->model_no = model->serial_no;
                    esp->parent = model->getPartsPtr(esp->parts_no);
                    if (ofs) {
                        PSVECAdd(&esp->pos, (Vec*)ofs, &esp->pos);
                    }
                }
            } else {
                PushEsp(esp);
                *out = EspGetDmyPtr();
                return 0;
            }
            break;
        }
        ret = esp->SetFreeWork(tbl, seed);
        if (ctrl) {
            if (ctrl->set & 1) {
                esp->speed = ctrl->speed;
                esp->speed.x += tbl->speed_rand.x * fRandSeed1_1(seed);
                esp->speed.y += tbl->speed_rand.y * fRandSeed1_1(seed);
                esp->speed.z += tbl->speed_rand.z * fRandSeed1_1(seed);
            }
            if (ctrl->set & 2) {
                esp->width = ctrl->width;
                esp->height = ctrl->height;
            }
            if (ctrl->set & 4) {
                esp->start_color.r = ctrl->color.r;
                esp->start_color.g = ctrl->color.g;
                esp->start_color.b = ctrl->color.b;
                esp->start_color.a = ctrl->color.a;
                esp->r = ctrl->color.r;
                esp->g = ctrl->color.g;
                esp->b = ctrl->color.b;
                esp->a = ctrl->color.a;
            }
            if (ctrl->mul & 1) {
                esp->speed.x *= ctrl->speed.x;
                esp->speed.y *= ctrl->speed.y;
                esp->speed.z *= ctrl->speed.z;
            }
            if (ctrl->mul & 2) {
                esp->width *= ctrl->width;
                esp->height *= ctrl->height;
            }
            if (ctrl->mul & 4) {
                float c;

                c = (float)esp->start_color.r * ctrl->color.r * (1.0f / 255.0f);
                LIMIT_COLOR(c);
                esp->start_color.r = c;
                c = (float)esp->start_color.g * ctrl->color.g * (1.0f / 255.0f);
                LIMIT_COLOR(c);
                esp->start_color.g = c;
                c = (float)esp->start_color.b * ctrl->color.b * (1.0f / 255.0f);
                LIMIT_COLOR(c);
                esp->start_color.b = c;
                c = (float)esp->start_color.a * ctrl->color.a * (1.0f / 255.0f);
                LIMIT_COLOR(c);
                esp->start_color.a = c;
                esp->r = esp->start_color.r;
                esp->g = esp->start_color.g;
                esp->b = esp->start_color.b;
                esp->a = esp->start_color.a;
            }
            if (ctrl->add & 1) {
                esp->speed.x += ctrl->speed.x;
                esp->speed.y += ctrl->speed.y;
                esp->speed.z += ctrl->speed.z;
            }
            if (ctrl->add & 2) {
                esp->width += ctrl->width;
                esp->height += ctrl->height;
            }
            if (ctrl->add & 4) {
                float c;

                c = esp->start_color.r;
                c += ctrl->color.r * (1.0f / 255.0f);
                LIMIT_COLOR(c);
                esp->start_color.r = c;
                c = esp->start_color.g;
                c += ctrl->color.g * (1.0f / 255.0f);
                LIMIT_COLOR(c);
                esp->start_color.g = c;
                c = esp->start_color.b;
                c += ctrl->color.b * (1.0f / 255.0f);
                LIMIT_COLOR(c);
                esp->start_color.b = c;
                c = esp->start_color.a;
                c += ctrl->color.a * (1.0f / 255.0f);
                LIMIT_COLOR(c);
                esp->start_color.a = c;
                esp->r = esp->start_color.r;
                esp->g = esp->start_color.g;
                esp->b = esp->start_color.b;
                esp->a = esp->start_color.a;
            }
        }
        if (esp->speed.x == 0.0f && esp->speed.y == 0.0f && esp->speed.z == 0.0f &&
            esp->accel.x == 0.0f && esp->accel.y == 0.0f && esp->accel.z == 0.0f) {
            esp->flag2 |= 0x1000;
        }
        if (esp->ang_speed.x == 0.0f && esp->ang_speed.y == 0.0f && esp->ang_speed.z == 0.0f) {
            esp->flag2 |= 0x2000;
        }
        switch (esp->type) {
        case 7:
            esp->field_0x144 = (s16)(tbl->prm_vec[2].x = LIMIT(tbl->prm_vec[2].x, -10.0f, 10.0f));
            esp->field_0x146 = (s16)(tbl->prm_vec[2].y = LIMIT(tbl->prm_vec[2].y, -10.0f, 10.0f));
            break;
        case 3:
        case 4:
            esp->field_0x144 = (s16)((tbl->prm_vec[2].x = LIMIT(tbl->prm_vec[2].x, -360.0f, 360.0f)) * 10.0f);
            esp->field_0x146 = (s16)((tbl->prm_vec[2].y = LIMIT(tbl->prm_vec[2].y, -360.0f, 360.0f)) * 10.0f);
            break;
        }
        if ((EspTransTbl[esp->id] == EspCommonTrans || (esp->id == 0xB && !(esp->core.flag & 0x8000))) &&
            esp->type == 0 && !IS_SCREEN_PARTS(esp->parts_no) && !(esp->flag & 0x10000) && esp->id != 0x1B) {
            esp->flag2 |= 0x80;
        }
        if (esp->flag & 0x10000) {
            esp->flag2 |= 0x100;
        }
    } else {
        ret = 0;
    }
    if (ret == 0) {
        *out = EspGetDmyPtr();
        if (esp->be_flag & 1) {
            PushEsp(esp);
        }
        return 0;
    }
    *out = esp;
    return ret;
}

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

/* What the effects that are drawn in parts have in their work */
struct ESP_DIVIDED_WORK {
    u32 num;             /* 0x00: parts in a line, and lines */
    u32 field_0x04[3];   /* 0x04 */
    Vec corner[3];       /* 0x10: how far the corners are moved; the last one stays */
};

/* A square with moved corners, drawn as num x num small ones. */
void EspTransDivided(cEsp* esp)
{
    ESP_DIVIDED_WORK* wk = (ESP_DIVIDED_WORK*)(esp + 1);
    _GXColor color;

    if (!esp->ColorSet(color)) {
        return;
    }

    Vec corner[4];
    float x;
    float y;
    float s;
    float t;
    float next_x;
    float next_s;
    float next_y;
    float next_t;
    int cut_num;
    int count = 0;
    u32 num = wk->num;

    corner[0].x = 0.0f;
    corner[0].y = 1.0f;
    corner[0].z = 1.0f;
    corner[1].x = wk->corner[0].x + 1.0f;
    corner[1].y = wk->corner[0].y + 1.0f;
    corner[1].z = wk->corner[0].z + 1.0f;
    corner[2].x = wk->corner[1].x + 1.0f;
    corner[2].y = wk->corner[1].y + 0.0f;
    corner[2].z = wk->corner[1].z + 1.0f;
    corner[3].x = wk->corner[2].x + 0.0f;
    corner[3].y = wk->corner[2].y + 0.0f;
    corner[3].z = wk->corner[2].z + 1.0f;

    y = 0.0f;
    t = 0.0f;
    float step_x = 1.0f / num;
    float step_s = 1.0f / num;
    u16 tex = EspTexSet(esp->tex_id, esp->anm_no, esp);

    esp->otw.Open();
    for (u32 i = 0; i < num; i++) {
        x = 0.0f;
        s = 0.0f;
        next_y = y + step_x;
        next_t = t + step_s;

        for (u32 j = 0; j < num; j++) {
            Vec poly[4];
            Vec st[4];
            int scr[4][4];
            next_x = x + step_x;
            next_s = s + step_s;

            EspGetSurfacePos(&corner[0], &corner[1], &corner[2], &corner[3], x, y, &poly[0]);
            EspGetSurfacePos(&corner[0], &corner[1], &corner[2], &corner[3], next_x, y, &poly[1]);
            EspGetSurfacePos(&corner[0], &corner[1], &corner[2], &corner[3], next_x, next_y, &poly[2]);
            EspGetSurfacePos(&corner[0], &corner[1], &corner[2], &corner[3], x, next_y, &poly[3]);
            st[0].x = s;
            st[0].y = t;
            st[1].x = next_s;
            st[1].y = t;
            st[2].x = next_s;
            st[2].y = next_t;
            st[3].x = s;
            st[3].y = next_t;
            st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
            st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
            if (esp->pos_type != ESP_POS_2D) {
                ST4 cut = *(ST4*)st;

                if (EspCalcVertex3D(scr, poly, st, &esp->mat, 4)) {
                    EspTrans3D(esp, scr, st, color, tex);
                    count++;
                } else if (!(esp->flag & 0x10000)) {
                    cut_num = EspCalcVertexScissor(poly, cut.v, &esp->mat, 4);

                    if (cut_num >= 3) {
                        EspTransFan(esp, cut_num, color, tex);
                    }
                }
            } else {
                if (EspCalcVertex2D(scr, poly, &esp->mat, 4)) {
                    EspTrans2D(esp, scr, st, color, tex);
                    count++;
                }
            }
            x += step_x;
            s += step_s;
        }
        y += step_x;
        t += step_s;
    }
    if (count > 0) {
        esp->otw.Close();
    }
}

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

    if (esp->pos_type == ESP_POS_SCREEN) {
        bool wide = true;

        if (esp->flag2 & 0x100) {
            wide = false;
        }
        if (EspCalcVertexScr(scr, poly, &esp->mat, 4, wide) == 1) {
            EspTrans2D(esp, scr, st, color, tex);
            return 1;
        }
    } else if (esp->pos_type != ESP_POS_2D) {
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

int EspCalcVertex3D(int (*scr)[4], tagVec* poly, tagVec* st, float ((*m)[4])[4], int num)
{
    Vec view[4];

    if (num > 4) {
        num = 4;
    }
    EspCalcViewPos(poly, view, m, num);
    return ScreenPointsST(view, (Vec*)st, scr, num, ps2gl.clip, ps2gl.proj) == 0;
}

int EspCalcVertex2D(int (*scr)[4], tagVec* poly, float ((*m)[4])[4], int num)
{
    Vec view[4];

    if (num > 4) {
        num = 4;
    }
    EspCalcViewPos(poly, view, m, num);
    return ScreenPoints(view, scr, num, ps2gl.clip, ps2gl.proj) == 0;
}

/* The same for effects that lie on the screen itself; wide: for a picture of 4:3 */
int EspCalcVertexScr(int (*scr)[4], tagVec* poly, float ((*m)[4])[4], int num, bool wide)
{
    Vec v[4];

    if (num > 4) {
        num = 4;
    }
    EspCalcViewPos(poly, v, m, num);
    for (int i = 0; i < num; i++) {
        if (wide) {
            v[i].y -= 224.0f;
            v[i].y *= 4.0f / 3.0f;
            v[i].y += 224.0f;
        }
        float ofs_x = 1792.0f;
        float ofs_y = 1824.0f;
        v[i].x += ofs_x;
        v[i].y += ofs_y;
        if (v[i].x < 0.0f) {
            v[i].x = 0.0f;
        } else if (v[i].x > 4095.0f) {
            v[i].x = 4095.0f;
        }
        if (v[i].y < 0.0f) {
            v[i].y = 0.0f;
        } else if (v[i].y > 4095.0f) {
            v[i].y = 4095.0f;
        }
        scr[i][0] = (u32)v[i].x << 4;
        scr[i][1] = (u32)v[i].y << 4;
        scr[i][2] = 0xFFFFFF - ((u32)v[i].z << 4);
    }
    return 1;
}

void EspTrans3D(cEsp* esp, int (*scr)[4], tagVec* st, _GXColor color, u16 tex)
{
    u32 nop = 0;

    AppendQuad(&esp->otw, DMA_CNT(19), nop, VIF_DIRECT(19));
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(18, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    u64 prim = SCE_GS_PRIM;
    u64 rgbaq = SCE_GS_RGBAQ;
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), prim);
    EspSetTarget(esp, scr, 4);
    if (tex & 1) {
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st[0].w), rgbaq);
        AppendST(&esp->otw, st[0].y, st[0].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ3);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st[1].w), rgbaq);
        AppendST(&esp->otw, st[1].y, st[1].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ3);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st[3].w), rgbaq);
        AppendST(&esp->otw, st[3].y, st[3].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st[2].w), rgbaq);
        AppendST(&esp->otw, st[2].y, st[2].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
    } else {
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st[0].w), rgbaq);
        AppendST(&esp->otw, st[0].x, st[0].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ3);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st[1].w), rgbaq);
        AppendST(&esp->otw, st[1].x, st[1].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ3);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st[3].w), rgbaq);
        AppendST(&esp->otw, st[3].x, st[3].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st[2].w), rgbaq);
        AppendST(&esp->otw, st[2].x, st[2].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
    }
}

void EspTrans2D(cEsp* esp, int (*scr)[4], tagVec* st, _GXColor color, u16 tex)
{
    u32 nop = 0;

    AppendQuad(&esp->otw, DMA_CNT(16), nop, VIF_DIRECT(16));
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(15, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    u64 prim = SCE_GS_PRIM;
    u64 rgbaq = SCE_GS_RGBAQ;
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 0, 0), prim);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), rgbaq);
    EspSetTarget(esp, scr, 4);
    if (tex & 1) {
        AppendST(&esp->otw, st[0].y, st[0].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ3);
        AppendST(&esp->otw, st[1].y, st[1].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ3);
        AppendST(&esp->otw, st[3].y, st[3].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
        AppendST(&esp->otw, st[2].y, st[2].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
    } else {
        AppendST(&esp->otw, st[0].x, st[0].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ3);
        AppendST(&esp->otw, st[1].x, st[1].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ3);
        AppendST(&esp->otw, st[3].x, st[3].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
        AppendST(&esp->otw, st[2].x, st[2].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
    }
}

/* Moves the place in the picture of the screen that a point of the grid shows. */
void EspMoveShimmer(cEsp* esp, tagVec* st, tagVec center, int* turn, float scale, int kind)
{
    float size;

    switch (kind) {
    case 1:
        st->x += fRand1_1() * (scale * 0.1f);
        st->y += fRand1_1() * (scale * 0.1f);
        break;
    case 2:
        st->x -= scale * 0.5f;
        st->y -= scale * 0.5f;
        if (*turn & 1) {
            st->x -= fRand0_1() * (scale * 0.1f);
        } else {
            st->x += fRand0_1() * (scale * 0.1f);
        }
        *turn ^= 1;
        break;
    case 3:
        size = scale * 0.5f;
        if (esp->field_0x144) {
            float ang = (float)esp->time * esp->field_0x144 * 0.1f * (PI / 180.0f);

            if (*turn & 1) {
                st->y -= Vu0Sinf(ang) * size;
            } else {
                st->y += Vu0Sinf(ang) * size;
            }
        }
        if (esp->field_0x146) {
            float ang = (float)esp->time * esp->field_0x146 * 0.1f * (PI / 180.0f);

            if (*turn & 0x10) {
                st->x -= Vu0Sinf(ang) * size;
            } else {
                st->x += Vu0Sinf(ang) * size;
            }
        }
        *turn ^= 1;
        break;
    case 4:
        size = scale * 0.5f;
        if (esp->field_0x144) {
            float ang = (float)esp->time * esp->field_0x144 * 0.1f * (PI / 180.0f);

            if (*turn & 1) {
                st->y -= Vu0Sinf(ang) * size;
            } else {
                st->y += Vu0Sinf(ang) * size;
            }
        }
        if (esp->field_0x146) {
            float ang = (float)esp->time * esp->field_0x146 * 0.1f * (PI / 180.0f);

            if (*turn & 1) {
                st->x -= Vu0Sinf(ang) * size;
            } else {
                st->x += Vu0Sinf(ang) * size;
            }
        }
        *turn ^= 1;
        break;
    case 5:
        size = scale * 0.1f * esp->time;
        if (*turn) {
            size *= 0.5f;
        }
        if (st->x < center.x) {
            st->x += size;
            if (st->x > center.x) {
                st->x = center.x;
            }
        } else {
            st->x -= size;
            if (st->x < center.x) {
                st->x = center.x;
            }
        }
        if (st->y < center.y) {
            st->y += size;
            if (st->y > center.y) {
                st->y = center.y;
            }
        } else {
            st->y -= size;
            if (st->y < center.y) {
                st->y = center.y;
            }
        }
        break;
    case 6:
        size = scale * 0.1f * esp->time;
        if (*turn) {
            size *= 0.5f;
        }
        if (st->x < center.x) {
            st->x -= size;
        } else {
            st->x += size;
        }
        if (st->y < center.y) {
            st->y -= size;
        } else {
            st->y += size;
        }
        break;
    case 7:
        size = scale * 0.1f * esp->time;
        st->x += esp->field_0x144 * 0.5f * size;
        st->y += esp->field_0x146 * 0.5f * size;
        break;
    }
}

/* Fills the grid with the picture of the screen that lies behind the effect, moved by kind (EspMoveShimmer). */
int EspCalcVertexSimmer(cEsp* esp, tagVec* poly, tagVec center, float ((*m)[4])[4], float scale, _GXColor color, int kind)
{
    Vec step_x, step_y;
    Vec pos, uv;
    int scr[1][4];
    int num = 0;
    int x, y;

    PSVECSubtract(&poly[1], &poly[0], &step_x);
    PSVECScale(&step_x, &step_x, 1.0f / 3.0f);
    PSVECSubtract(&poly[3], &poly[0], &step_y);
    PSVECScale(&step_y, &step_y, 1.0f / 3.0f);
    int turn = 0;
    pos.z = poly[0].z;
    pos.w = 1.0f;
    uv.z = 0.0f;
    uv.w = 1.0f;
    u32 flag = esp->flag2 & 0x100;
    int fix = flag == 0;
    for (y = 0; y < MESH_NUM; y++) {
        mesh_on[y] = 0;
        pos.x = poly[0].x + step_y.x * y;
        pos.y = poly[0].y + step_y.y * y;
        for (x = 0; x < MESH_NUM; x++) {
            if (x != 0) {
                pos.x += step_x.x;
                pos.y += step_x.y;
            }
            int off = 0;
            if (esp->pos_type == ESP_POS_SCREEN) {
                EspCalcVertexScr(scr, &pos, m, 1, fix);
            } else if (!EspCalcVertex2D(scr, &pos, m, 1)) {
                off = 1;
            }
            uv.x = (((u16)scr[0][0] >> 4) - 1792.0f) / Screen.w;
            uv.y = (((u16)scr[0][1] >> 4) - 1824.0f) / Screen.h - 0.0625f;
            uv.y = (uv.y - 0.5f) * 0.875f + 0.5f;
            if (kind == 5 || kind == 6) {
                if (y != 0 && y != MESH_NUM - 1 && x != 0 && x != MESH_NUM - 1) {
                    turn = 1;
                } else {
                    turn = 0;
                }
            }
            EspMoveShimmer(esp, &uv, center, &turn, scale, kind);
            mesh_scr[y * MESH_NUM + x] = scr[0];
            mesh_st[y * MESH_NUM + x] = uv;
            if (!off) {
                num++;
                mesh_on[y] |= 1 << x;
            }
        }
        if (kind == 3 && esp->field_0x146) {
            turn ^= 0x10;
        }
        if (kind == 4) {
            turn ^= 1;
        }
    }
    if (num < 3) {
        return 0;
    }
    if (esp->pos_type == ESP_POS_3D && num < MESH_NUM * MESH_NUM && !(esp->flag & 0x10000)) {
        EspTransMeshEdge(esp, poly[0], step_x, step_y, m, color);
    }
    return 1;
}

/* The same for Esp08, which keeps the direction itself. */
int Esp08_CalcVertexSimmer(cEsp* esp, tagVec* poly, tagVec center, float ((*m)[4])[4], float scale, _GXColor color, int& turn)
{
    Vec step_x, step_y;
    Vec pos, uv;
    int scr[1][4];
    u8 kind = esp->type;
    int num = 0;

    PSVECSubtract(&poly[1], &poly[0], &step_x);
    PSVECScale(&step_x, &step_x, 1.0f / 3.0f);
    PSVECSubtract(&poly[3], &poly[0], &step_y);
    PSVECScale(&step_y, &step_y, 1.0f / 3.0f);
    pos.z = poly[0].z;
    pos.w = 1.0f;
    uv.z = 0.0f;
    uv.w = 1.0f;
    u32 flag = esp->flag2 & 0x100;
    int fix = flag == 0;
    for (int y = 0; y < MESH_NUM; y++) {
        mesh_on[y] = 0;
        pos.x = poly[0].x + step_y.x * y;
        pos.y = poly[0].y + step_y.y * y;
        for (int x = 0; x < MESH_NUM; x++) {
            if (x != 0) {
                pos.x += step_x.x;
                pos.y += step_x.y;
            }
            int off = 0;
            if (esp->pos_type == ESP_POS_SCREEN) {
                EspCalcVertexScr(scr, &pos, m, 1, fix);
            } else if (!EspCalcVertex2D(scr, &pos, m, 1)) {
                off = 1;
            }
            uv.x = (((u16)scr[0][0] >> 4) - 1792.0f) / Screen.w;
            uv.y = (((u16)scr[0][1] >> 4) - 1824.0f) / Screen.h - 0.0625f;
            uv.y = (uv.y - 0.5f) * 0.875f + 0.5f;
            if (kind == 5 || kind == 6) {
                if (y != 0 && y != MESH_NUM - 1 && x != 0 && x != MESH_NUM - 1) {
                    turn = 1;
                } else {
                    turn = 0;
                }
            }
            EspMoveShimmer(esp, &uv, center, &turn, scale, kind);
            mesh_scr[y * MESH_NUM + x] = scr[0];
            mesh_st[y * MESH_NUM + x] = uv;
            if (!off) {
                num++;
                mesh_on[y] |= 1 << x;
            }
        }
        if (kind == 3 && esp->field_0x146) {
            turn ^= 0x10;
        }
        if (kind == 4) {
            turn ^= 1;
        }
    }
    if (num < 3) {
        return 0;
    }
    if (esp->pos_type == ESP_POS_3D && num < MESH_NUM * MESH_NUM && !(esp->flag & 0x10000)) {
        EspTransMeshEdge(esp, poly[0], step_x, step_y, m, color);
    }
    return 1;
}

/* Fills the grid between four corners and their places in the picture; 0 when too little of it is on the screen. */
int Esp18_CalcVertexSimmer(cEsp* esp, tagVec* poly, tagVec* st, float ((*m)[4])[4])
{
    Vec step_x, step_y, st_x, st_y;
    Vec pos, uv;
    int scr[1][4];
    int num = 0;

    PSVECSubtract(&poly[1], &poly[0], &step_x);
    PSVECScale(&step_x, &step_x, 1.0f / 3.0f);
    PSVECSubtract(&poly[3], &poly[0], &step_y);
    PSVECScale(&step_y, &step_y, 1.0f / 3.0f);
    PSVECSubtract(&st[1], &st[0], &st_x);
    PSVECScale(&st_x, &st_x, 1.0f / 3.0f);
    PSVECSubtract(&st[3], &st[0], &st_y);
    PSVECScale(&st_y, &st_y, 1.0f / 3.0f);
    pos.z = poly[0].z;
    pos.w = 1.0f;
    uv.z = 0.0f;
    uv.w = 1.0f;
    u32 flag = esp->flag2 & 0x100;
    int fix = flag == 0;
    for (int y = 0; y < MESH_NUM; y++) {
        mesh_on[y] = 0;
        pos.x = poly[0].x + step_y.x * y;
        pos.y = poly[0].y + step_y.y * y;
        uv.x = st[0].x + st_y.x * y;
        uv.y = st[0].y + st_y.y * y;
        for (int x = 0; x < MESH_NUM; x++) {
            if (x != 0) {
                pos.x += step_x.x;
                pos.y += step_x.y;
                uv.x += st_x.x;
                uv.y += st_x.y;
            }
            if (esp->pos_type == ESP_POS_SCREEN) {
                EspCalcVertexScr(scr, &pos, m, 1, fix);
            } else if (!EspCalcVertex2D(scr, &pos, m, 1)) {
                continue;
            }
            mesh_scr[y * MESH_NUM + x] = scr[0];
            mesh_st[y * MESH_NUM + x] = uv;
            mesh_on[y] |= 1 << x;
            num++;
        }
    }
    return num >= 3;
}

/* A triangle of the grid and its places in the picture */
inline void GetMeshTriangle(tagVec* tri, tagVec* st, int* no_x, int* no_y, tagVec* pos, tagVec* step_x, tagVec* step_y)
{
    for (int i = 0; i < 3; i++) {
        tagVec* out = &tri[i];

        AddSteps(pos, step_x, step_y, no_x[i], no_y[i], out);
        st[i] = mesh_st[no_y[i] * MESH_NUM + no_x[i]];
    }
}

/* Draws the triangles of the grid that lie only partly on the screen. */
void EspTransMeshEdge(cEsp* esp, tagVec pos, tagVec step_x, tagVec step_y, float ((*m)[4])[4], _GXColor color)
{
    int no_x[3];
    int no_y[3];
    Vec tri[3];
    Vec st[3];
    Vec view[3];

    esp->otw.Open();
    tri[0].z = tri[1].z = tri[2].z = pos.z;
    tri[0].w = tri[1].w = tri[2].w = 1.0f;
    for (int y = 0; y < MESH_NUM - 1; y++) {
        int off = 0;

        for (int i = 0; i < MESH_NUM * 2; i++) {
            int line = y + (i & 1);
            int x = i >> 1;

            no_x[0] = no_x[1];
            no_x[1] = no_x[2];
            no_y[0] = no_y[1];
            no_y[1] = no_y[2];
            no_x[2] = x;
            no_y[2] = line;
            if (i == 2) {
                if (!(mesh_on[line] & 1)) {
                    off = 1;
                }
                if (!(mesh_on[line + 1] & 1)) {
                    off = 2;
                }
            }
            if (x > 0) {
                if (!((mesh_on[line] >> x) & 1) || off > 0) {
                    GetMeshTriangle(tri, st, no_x, no_y, &pos, &step_x, &step_y);
                    int num = EspCalcVertexScissor(tri, st, m, 3);
                    if (num >= 3) {
                        EspCalcViewPos(tri, view, m, 3);
                        EspTransFanShimmer(esp, num, color, view, st);
                    }
                    if (!((mesh_on[line] >> x) & 1)) {
                        off = 2;
                    } else {
                        off--;
                    }
                }
            }
        }
    }
    esp->otw.Close();
}

/* Draws the grid that the ...Simmer functions have filled. */
void EspTransMesh(cEsp* esp, int num_x, int num_y, _GXColor color, u16 tex)
{
    int scr[4];
    Vec st;

    esp->otw.Open();
    u64* dma_tag = BeginTag(&esp->otw);
    u64* gif_tag = BeginTag(&esp->otw);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    EspSetTarget(esp, mesh_scr, num_y * num_x);
    if (esp->pos_type == ESP_POS_3D) {
        AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    } else {
        AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), SCE_GS_RGBAQ);
    }
    AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(2, 2, 0, 255, 0, 223), SCE_GS_CLAMP_1);
    for (int y = 0; y < num_y - 1; y++) {
        int skip = 2;

        for (int i = 0; i < num_x * 2; i++) {
            int line = y + (i & 1);
            int x = i >> 1;


            if ((mesh_on[line] >> x) & 1) {
                scr = mesh_scr[line * num_x + x];
                st = mesh_st[line * num_x + x];
            } else {
                skip = 2;
                continue;
            }
            if (esp->pos_type == ESP_POS_3D) {
                AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st.w), SCE_GS_RGBAQ);
            }
            if (tex & 1) {
                AppendST(&esp->otw, st.y, st.x);
            } else {
                AppendST(&esp->otw, st.x, st.y);
            }
            if (skip > 0) {
                skip--;
                AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0], (u16)scr[1], scr[2]), SCE_GS_XYZ3);
            } else {
                AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0], (u16)scr[1], scr[2]), SCE_GS_XYZ2);
            }
        }
    }
    AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    EndGifTag(&esp->otw, gif_tag, 1, 0xE);
    EndDmaTag(&esp->otw, dma_tag);
    esp->otw.Close();
}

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

/* Cuts a polygon at the edges of the screen: the number of its corners, which stand in cut_buf then. */
int EspCalcVertexScissor(tagVec* poly, tagVec* st, Mtx* mat, int num)
{
    Vec view;
    Vec clip;
    int i;
    int cut = 0;

    LoadClipMatrices(*mat, ps2gl.clip);
    for (i = 0; i < num; i++, cut++) {
        ClipPoint(&poly[i], &view, &clip);
        cut_buf2[cut].clip = clip;
        cut_buf2[cut].view = view;
        cut_buf2[cut].st = st[i];
        if (i == 0) {
            cut_buf2[num].clip = clip;
            cut_buf2[num].view = view;
            cut_buf2[num].st = st[0];
        }
    }
    return EspCutPolygon(num);
}

/* At the near side, the left, the right, the lower and the upper one; 0 when nothing is left. */
int EspCutPolygon(int num)
{
    int ret = 0;
    int i;

    cut_src = cut_buf2;
    cut_dst = &cut_buf[0].clip;
    for (i = 0; i < num; i++) {
        ret += EspCutLine(0x800, 0x20, 2, -1.0f);
    }
    *cut_dst++ = cut_buf[0].clip;
    *cut_dst++ = cut_buf[0].view;
    *cut_dst++ = cut_buf[0].st;
    if (ret < 3) {
        return 0;
    }

    num = ret;
    cut_src = cut_buf;
    cut_dst = &cut_buf2[0].clip;
    ret = 0;
    for (i = 0; i < num; i++) {
        ret += EspCutLine(0x80, 0x02, 0, -1.0f);
    }
    *cut_dst++ = cut_buf2[0].clip;
    *cut_dst++ = cut_buf2[0].view;
    *cut_dst++ = cut_buf2[0].st;
    if (ret < 3) {
        return 0;
    }

    num = ret;
    cut_src = cut_buf2;
    cut_dst = &cut_buf[0].clip;
    ret = 0;
    for (i = 0; i < num; i++) {
        ret += EspCutLine(0x40, 0x01, 0, 1.0f);
    }
    *cut_dst++ = cut_buf[0].clip;
    *cut_dst++ = cut_buf[0].view;
    *cut_dst++ = cut_buf[0].st;
    if (ret < 3) {
        return 0;
    }

    num = ret;
    cut_src = cut_buf;
    cut_dst = &cut_buf2[0].clip;
    ret = 0;
    for (i = 0; i < num; i++) {
        ret += EspCutLine(0x200, 0x08, 1, -1.0f);
    }
    *cut_dst++ = cut_buf2[0].clip;
    *cut_dst++ = cut_buf2[0].view;
    *cut_dst++ = cut_buf2[0].st;
    if (ret < 3) {
        return 0;
    }

    num = ret;
    cut_src = cut_buf2;
    cut_dst = &cut_buf[0].clip;
    ret = 0;
    for (i = 0; i < num; i++) {
        ret += EspCutLine(0x100, 0x04, 1, 1.0f);
    }
    *cut_dst++ = cut_buf[0].clip;
    *cut_dst++ = cut_buf[0].view;
    *cut_dst++ = cut_buf[0].st;
    return ret < 3 ? 0 : ret;
}

/* One line of the polygon: writes its first corner and where it is cut, and gives the number of these. */
int EspCutLine(int a_out, int b_out, int axis, float sign)
{
    SCISSOR_POINT* src = cut_src;
    SCISSOR_POINT cut;
    int num = 0;
    u32 flags = ClipFlags(&src[0].clip, &src[1].clip);

    if (flags & a_out) {
        if (!(flags & b_out)) {
            func_001F4888(&src[0], &src[1], axis, &cut, sign);
            *cut_dst++ = cut.clip;
            *cut_dst++ = cut.view;
            *cut_dst++ = cut.st;
            num = 1;
        }
    } else if (flags & b_out) {
        func_001F4888(&src[0], &src[1], axis, &cut, sign);
        *cut_dst++ = src->clip;
        *cut_dst++ = src->view;
        *cut_dst++ = src->st;
        *cut_dst++ = cut.clip;
        *cut_dst++ = cut.view;
        *cut_dst++ = cut.st;
        num = 2;
    } else {
        *cut_dst++ = src->clip;
        *cut_dst++ = src->view;
        *cut_dst++ = src->st;
        num = 1;
    }
    cut_src++;
    return num;
}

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

/* Draws the polygon that EspCalcVertexScissor has cut. */
void EspTransFan(cEsp* esp, int num, _GXColor color, u16 tex)
{
    u32 nop = 0;
    u64 adr = 0;
    u32 eop = 1;

    PutQuad(&esp->otw, DMA_TAG(num * 3 + 6, 1) | adr, nop, VIF_DIRECT(num * 3 + 6));
    PutQuad(&esp->otw, SCE_GIF_SET_TAG((u32)(num * 3 + 5), eop, 0, 0, 0, 1), 0xE);
    PutQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    PutQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    PutQuad(&esp->otw, SCE_GS_SET_PRIM(5, 1, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    PUT_ZBUF(esp);
    PUT_FRAME(esp);
    SCISSOR_POINT* p = cut_buf;
    LoadScreenMatrix(ps2gl.proj);
    int scr[4];
    Vec st;
    for (int i = 0; i < num; i++, p++) {
        st = p->st;
        ScreenPoint(&p->view, &st, scr);
        PutQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, *(u32*)&st.w), SCE_GS_RGBAQ);
        if (tex & 1) {
            AppendST(&esp->otw, st.y, st.x);
        } else {
            AppendST(&esp->otw, st.x, st.y);
        }
        PutQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0], (u16)scr[1], scr[2]), SCE_GS_XYZ2);
    }
}

/* The same for what lies behind the effect: a corner that was there before the cut keeps its place in the picture. */
void EspTransFanShimmer(cEsp* esp, int num, _GXColor color, tagVec* view, tagVec* st)
{
    u32 nop = 0;
    u64 adr = 0;
    u32 eop = 1;

    PutQuad(&esp->otw, DMA_TAG(num * 2 + 10, 1) | adr, nop, VIF_DIRECT(num * 2 + 10));
    PutQuad(&esp->otw, SCE_GIF_SET_TAG((u32)(num * 2 + 9), eop, 0, 0, 0, 1), 0xE);
    PutQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    u64 rgbaq = SCE_GS_RGBAQ;
    PutQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    PutQuad(&esp->otw, SCE_GS_SET_PRIM(5, 1, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    PutQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), rgbaq);
    PUT_ZBUF(esp);
    PUT_FRAME(esp);
    PutQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_1);
    PutQuad(&esp->otw, SCE_GS_SET_CLAMP(2, 2, 0, 255, 0, 223), SCE_GS_CLAMP_1);
    SCISSOR_POINT* p = cut_buf;
    LoadScreenMatrix(ps2gl.proj);
    int scr[4];
    Vec v;
    Vec pos;
    for (int i = 0; i < num; i++, p++) {
        pos = p->view;
        ScreenPoint(&pos, scr);
        int j, found;
        for (j = 0, found = 0; j < 3; j++) {
            if (pos.x == view[j].x && pos.y == view[j].y && pos.z == view[j].z) {
                v = st[j];
                found = 1;
                break;
            }
        }
        if (!found) {
            v.x = (((u16)scr[0] >> 4) - 1792.0f) / Screen.w;
            v.y = (((u16)scr[1] >> 4) - 1824.0f) / Screen.h - 0.0625f;
            v.y = (v.y - 0.5f) * 0.875f + 0.5f;
        }
        AppendST(&esp->otw, v.x, v.y);
        PutQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0], (u16)scr[1], scr[2]), SCE_GS_XYZ2);
    }
    PutQuad(&esp->otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
}

/* Where the effect is drawn: the screen, or a texture that the game draws itself. There the points are moved together. */
void EspSetTarget(cEsp* esp, int (*scr)[4], int num)
{
    if (esp->flag & 0x10000) {
        int no = -1;

        if (esp->core.flag & 0x08) {
            no = 0;
        } else if (esp->core.flag & 0x10) {
            no = 1;
        } else if (esp->core.flag & 0x20) {
            no = 2;
        } else if (esp->core.flag & 0x40) {
            no = 3;
        } else if (esp->core.flag & 0x80) {
            no = 4;
        }
        if (no >= 0) {
            TexRenderMng* mgr = GetTexRenderMgrAddr(no);

            if (mgr && mgr->tbp) {
                u32 w = mgr->width;
                u32 h = mgr->height;

                PutQuad(&esp->otw, SCE_GS_SET_FRAME(mgr->tbp, w >> 6, 0, 0), SCE_GS_FRAME_1);
                PutQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, w - 1, 0, h - 1), SCE_GS_SCISSOR_1);
                PutQuad(&esp->otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);
                float scale_x = w / Screen.w;
                float scale_y = h / Screen.h;
                Vec v;
                for (int i = 0; i < num; i++) {
                    SCALE_SCREEN_POS(scr[i], v, scale_x, scale_y)
                }
                return;
            }
        }
    }
    u64 right = 511;
    u64 bottom = 447;
    PUT_FRAME(esp);
    PutQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, right, 0, bottom), SCE_GS_SCISSOR_1);
    PUT_ZBUF(esp);
}

/* The corners of the polygon on the screen and in the picture */
void EspGetScissorPos(int (*scr)[4], tagVec* st, int num, int half)
{
    SCISSOR_POINT* p = cut_buf;
    int i;

    LoadScreenMatrix(ps2gl.proj);
    for (i = 0; i < num; i++, p++) {
        st[i] = p->st;
        ScreenPoint(&p->view, &st[i], scr[i]);
    }
    if (half) {
        for (i = 0; i < num; i++) {
            Vec v;

            SCALE_SCREEN_POS(scr[i], v, 0.5f, 0.5f)
        }
    }
}

/* The code for the vector unit: num quadwords go to its memory at adr. */
#define VIF_UNPACK(num, adr) (0x6C000000 | (num) << 16 | (adr))

/* 1.0f in a packet */
#define F_ONE 0x3F800000

/* EspCommonTrans for a kind that has many: the vector unit works out the corners. */
void EspCommonTransVu1(cEsp* esp)
{
    _GXColor color;
    cAnm* anm;
    Mtx rot;
    float w, h, x, y;

    if (!esp->ColorSet(color)) {
        return;
    }
    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    u16 tex = EspTexSet(esp->tex_id, esp->anm_no, esp);

    w = esp->width * esp->scale;
    h = esp->height * esp->scale;
    if (anm->ofs_x == 0) {
        x = -0.5f;
    } else {
        x = (float)-anm->ofs_x / (float)anm->width;
    }
    if (anm->ofs_y == 0) {
        y = -0.5f;
    } else {
        y = -1.0f + (float)anm->ofs_y / (float)anm->height;
    }
    PSMTXIdentity(esp->mat);
    esp->mat[0][0] = w;
    esp->mat[1][1] = h;
    esp->mat[3][0] = x * w;
    esp->mat[3][1] = y * h;
    if (esp->flag & 2) {
        MirrorX(esp);
    }
    if (esp->flag & 4) {
        MirrorY(esp);
    }

    int to_camera = !(esp->flag & 1) && !(esp->flag & 0x80000);
    if (to_camera) {
        MirrorX(esp);
        MirrorY(esp);
        PSMTXRotRad(rot, 'z', esp->ang.z);
    } else {
        low_RotMatrix(rot, esp->ang);
        if (esp->flag & 0x80000) {
            Mtx pan;

            PSMTXRotRad(pan, 'y', RAD(EspGetCameraPan()));
            PSMTXConcat(pan, rot, rot);
        }
    }

    esp->otw.Open();
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_CNT(6), nop, VIF_DIRECT(6));
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    PUT_FRAME(esp);
    AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_1);
    PUT_ZBUF(esp);

    AppendQuad(&esp->otw, DMA_CNT(27), 0x01000404, VIF_UNPACK(27, 0x8000));
    /* The corners; 0x8000: nothing is drawn yet */
    AppendQuad(&esp->otw, 0, F_ONE, F_ONE, 0x8000);
    AppendQuad(&esp->otw, F_ONE, F_ONE, F_ONE, 0x8000);
    AppendQuad(&esp->otw, 0, 0, F_ONE, 0x7FFF);
    AppendQuad(&esp->otw, F_ONE, 0, F_ONE, 0x7FFF);
    /* Their places in the picture */
    AppendQuad(&esp->otw, 0, 0, F_ONE, 0);
    if (tex & 1) {
        AppendQuad(&esp->otw, 0, F_ONE, F_ONE, 0);
        AppendQuad(&esp->otw, F_ONE, 0, F_ONE, 0);
    } else {
        AppendQuad(&esp->otw, F_ONE, 0, F_ONE, 0);
        AppendQuad(&esp->otw, 0, F_ONE, F_ONE, 0);
    }
    AppendQuad(&esp->otw, F_ONE, F_ONE, F_ONE, 0);
    AppendMatrix(&esp->otw, esp->mat);
    AppendMatrix(&esp->otw, rot);
    AppendMatrix(&esp->otw, pG->camera.view);
    AppendMatrix(&esp->otw, esp->parent->mat);
    AppendQuad(&esp->otw, *(u32*)&esp->pos.x, *(u32*)&esp->pos.y, *(u32*)&esp->pos.z, to_camera);
    AppendQuad(&esp->otw, color.r, color.g, color.b, color.a);
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3), 0x512, 0);
    AppendQuad(&esp->otw, DMA_CNT(0), 0, VIF_MSCAL(0x601));
    esp->otw.Close();
}

