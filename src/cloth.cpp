#include "cloth.h"
#include "camera.h"
#include "esp_sub.h"
#include "global.h"
#include "libdma.h"
#include "libgraph.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2_dealtim2.h"
#include "ps2mtx.h"
#include "vu0math.h"
#include "vu0packet.h"

#define VIF_FLUSH 0x11000000
#define VIF_FLUSHA 0x13000000

void clothTrans(void*);

/* How many quadwords stand behind a tag. */
static inline u32 PacketSize(OTW* otw, u64* tag)
{
    return ((u32)otw->vif1_ptr - (u32)tag) / 16 - 1;
}

/* Writes a DMA tag for the num quadwords behind it. */
static inline void EndDmaTag(u64* tag, u32 num, u64 adr, u32 nop)
{
    AddTag(tag, DMA_TAG(num, 1) | adr, nop, VIF_DIRECT(num));
}

/* The cloths of a room */
Cloth ClothWk[8];

void ClothInit()
{
    for (int i = 7; i >= 0; i--) {
        ClothWk[i].be_flag = 0;
    }
}

void ClothRoomInit()
{
    ClothInit();
}

void Cloth::Set(tagVec ang, tagVec pos, u8 x, u8 y, float x_len, float y_len, float scale, TEXHeader** tex, _GXTexObj* tex_obj, _GXTlutObj* tlut_obj, int wave)
{
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec front = { 0.0f, 0.0f, 1.0f };

    Vec* p;
    Vec* n;
    Vec* s;
    int i;
    int j;

    x_num = x;
    y_num = y;
    this->x_len = x_len;
    this->y_len = y_len;
    this->scale = scale;
    field_0x88 = wave;
    RotMatrix(mtx, ang);
    TransMatrix(mtx, pos);

    work = (Vec*)mem_alloc(x * sizeof(Vec) * y * 3, NULL, 0, true, 13, 16);
    if (work == NULL) {
        be_flag = 0;
    }
    p = work;
    n = work + x * y;
    s = work + x * 2 * y;
    this->pos = p;
    normal = n;
    speed = s;

    for (i = 0; i < y; i++) {
        for (j = 0; j < x; j++) {
            p->x = j * this->x_len;
            p->y = -i * this->y_len;
            if (wave != 0 && (u32)i < 4) {
                p->z = Vu0Sinf((j % 6) * 6.2831855f / 6.0f) * -2.0f;
            } else {
                p->z = 0.0f;
            }
            *s = zero;
            *n = front;
            p++;
            n++;
            s++;
        }
    }

    for (int k = 0; k < 120; k++) {
        calcSpeed(0.9f);
        move();
    }

    center.x = this->x_len * x_num * 0.5f * this->scale;
    center.y = 0.0f;
    center.z = 0.0f;
    PSMTXMultVec(mtx, &center, &center);
    radius = this->x_len * x_num * 0.5f * this->scale;
    this->tex = tex;
    this->tlut_obj = tlut_obj;
    this->tex_obj = tex_obj;
    be_flag = 0x31;
    field_0x80 = 0x80;
    field_0x81 = 0x80;
    field_0x82 = 0x80;
    field_0x83 = 0x80;
    field_0x8c = 0;
}

void Cloth::SetPosAng(tagVec ang, tagVec pos)
{
    RotMatrix(mtx, ang);
    TransMatrix(mtx, pos);
}

void Cloth::Destroy()
{
    Mem_free(work);
    be_flag = 0;
}

int ClothTexSetUp(u8* data, TEXHeader** tex, _GXTexObj* tex_obj, _GXTlutObj* tlut_obj)
{
    TEXPalette* pal = (TEXPalette*)data;

    PS2TEX::Assign(pal);
    *tex = *(TEXHeader**)(data + 8);
    return 1;
}

/* Every point is pulled to its neighbours when they are too far away, and down. */
void Cloth::calcSpeed(float rate)
{
    Vec d;
    Vec* pos = this->pos;
    Vec* speed = this->speed;

    for (int i = 0; i < y_num; i++) {
        for (int j = 0; j < x_num; j++) {
            if (i == 0 && j != 0 && j != x_num - 1) {
                continue;
            }
            int w = x_num;
            int n = i * w + j;
            if (j != 0) {
                PSVECSubtract(&pos[n - 1], &pos[n], &d);
                f32 mag = PSVECMag(&d);
                if (mag > x_len) {
                    PSVECScale(&d, &d, (mag - x_len) * 7.5f / mag);
                    PSVECAdd(&d, &speed[n], &speed[n]);
                }
            }
            if (j != x_num - 1) {
                PSVECSubtract(&pos[n + 1], &pos[n], &d);
                f32 mag = PSVECMag(&d);
                if (mag > x_len) {
                    PSVECScale(&d, &d, (mag - x_len) * 7.5f / mag);
                    PSVECAdd(&d, &speed[n], &speed[n]);
                }
            }
            if (i != 0) {
                PSVECSubtract(&pos[n - w], &pos[n], &d);
                f32 mag = PSVECMag(&d);
                if (mag > y_len) {
                    PSVECScale(&d, &d, (mag - y_len) * 7.5f / mag);
                    PSVECAdd(&d, &speed[n], &speed[n]);
                }
            }
            if (i != y_num - 1) {
                PSVECSubtract(&pos[n + w], &pos[n], &d);
                f32 mag = PSVECMag(&d);
                if (mag > y_len) {
                    PSVECScale(&d, &d, (mag - y_len) * 7.5f / mag);
                    PSVECAdd(&d, &speed[n], &speed[n]);
                }
            }
            speed[n].y -= 0.5f;
            PSVECScale(&speed[n], &speed[n], rate);
        }
    }
}

int PullCloth(Cloth** cloth)
{
    *cloth = NULL;
    Cloth* p = ClothWk;
    for (int i = 0; i < 8; i++, p++) {
        if ((p->be_flag & 1) == 0) {
            *cloth = p;
            return 1;
        }
    }
    return 0;
}

void Cloth::move()
{
    for (int i = 0; i < y_num; i++) {
        if (field_0x88 == 0 && i == 0) {
            continue;
        }
        if (field_0x88 != 0 && (i >= 0 && i < 4)) {
            continue;
        }
        for (int j = 0; j < x_num; j++) {
            Vec d;
            int n = i * x_num + j;
            PSVECScale(&speed[n], &d, 0.06f);
            PSVECAdd(&pos[n], &d, &pos[n]);
        }
    }
}

void Cloth::calcNormal()
{
}

void Cloth::disturbance(u32 x, u32 y, float power)
{
    u32 n = x_num * y + x;

    speed[n].z += power;
    speed[n].y += power * 0.5f;
}

void ClothDraw()
{
    Cloth* cloth = ClothWk;
    for (int i = 0; i < 8; i++, cloth++) {
        if (cloth->be_flag & 0x20) {
            if (pG->room_no == 0x100) {
                cloth->otw.Append(cloth, clothTrans, (OT_TYPE)0xB, 0);
            } else {
                cloth->otw.Append(cloth, clothTrans, (OT_TYPE)6, 0);
            }
        }
    }
}

/* Draws the cloth as one strip of triangles for each row of points. */
void clothTrans(void* p)
{
    Cloth* cloth = (Cloth*)p;
    cModel model;

    PSMTXIdentity(model.field_0x10);
    model.light_info.init2(1, 0, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 0x10);
    model.pos = cloth->center;
    LightMgr.setCloth(&model, 8);
    CameraSetProjection(1);

    Mtx scale;
    Mtx mtx;
    Vec pos;
    Vec st;
    int scr[1][4];
    PSMTXScale(scale, cloth->scale, cloth->scale, cloth->scale);
    PSMTXConcat(cloth->mtx, scale, mtx);
    PSMTXConcat(pG->camera.view, mtx, scale);

    u64 alpha;
    u32 zmsk;
    if (cloth->field_0x8c == 0) {
        alpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
        zmsk = 0;
    } else {
        alpha = SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80);
        zmsk = 1;
    }

    TEXHeader** tex = cloth->tex;
    PS2TEX::BuildTex(*tex, &cloth->otw, 0);

    int num = 0;
    int skip = 0;
    cloth->otw.Open();
    AppendQuad(&cloth->otw, DMA_TAG(11, 1), VIF_FLUSH, VIF_DIRECT(7));
    PutQuad(&cloth->otw, SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1), 0xE);
    PutQuad(&cloth->otw, 0, SCE_GS_NOP);
    PutQuad(&cloth->otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, zmsk), SCE_GS_ZBUF_1);
    PutQuad(&cloth->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    PutQuad(&cloth->otw, alpha, SCE_GS_ALPHA_1);
    PutQuad(&cloth->otw, SCE_GS_SET_TEST(1, 6, 4, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    PutQuad(&cloth->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    AppendQuad(&cloth->otw, 0, 0, VIF_FLUSHA, VIF_DIRECT(3));
    PutQuad(&cloth->otw, SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1), 0xE);
    PutQuad(&cloth->otw, 0, SCE_GS_TEXFLUSH);
    PutQuad(&cloth->otw, (*tex)->tex0, SCE_GS_TEX0_1);

    u64* dma_tag = BeginTag(&cloth->otw);
    u64* gif_tag = BeginTag(&cloth->otw);

    for (int i = 0; i < cloth->y_num - 1; i++) {
        OTW* otw = &cloth->otw;

        for (int j = 0; j < cloth->x_num * 2; j++) {
            int row = i + (j & 1);
            pos = cloth->pos[row * cloth->x_num + (j >> 1)];
            pos.w = 1.0f;
            st.x = (f32)(j >> 1) / (cloth->x_num - 1);
            st.y = row * 0.99f / (cloth->y_num - 1);
            st.z = 0.0f;
            st.w = 1.0f;
            if (!EspCalcVertex3D(scr, &pos, &st, &scale, 1)) {
                skip = 2;
                continue;
            }
            PutQuad(&cloth->otw, SCE_GS_SET_RGBAQ(cloth->field_0x80, cloth->field_0x81, cloth->field_0x82, cloth->field_0x83, *(u32*)&st.w),
                    SCE_GS_RGBAQ);
            if ((*tex)->field_0x06 & 1) {
                AddST(otw->vif1_ptr, st.y, st.x);
            } else {
                AddST(otw->vif1_ptr, st.x, st.y);
            }
            if (skip > 0) {
                skip--;
                PutQuad(&cloth->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ3);
            } else {
                PutQuad(&cloth->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ2);
            }
            num++;
        }
        skip = 2;
    }

    if (num < 3) {
        return;
    }
    u64 adr = 0;
    u32 nop = 0;
    EndGifTag(&cloth->otw, gif_tag, 1, 0xE);
    u32 size = PacketSize(&cloth->otw, dma_tag);
    if (size == 0) {
        return;
    }
    EndDmaTag(dma_tag, size, adr, nop);
    cloth->otw.Close();
}
