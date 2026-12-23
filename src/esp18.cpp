/* Air that shimmers, drawn from the picture behind it. */
#include "camera.h"
#include "eff_sys.h"
#include "esp18.h"
#include "esp_sub.h"
#include "coord.h"
#include "global.h"
#include "libvu0.h"
#include "main_sub.h"
#include "math.h"
#include "new.h"
#include "ps2global.h"
#include "ps2mtx.h"
#include "TexSys.h"
#include "vu0math.h"

cEsp* Esp18_Create()
{
    return new cEsp18;
}

void cEsp18::move()
{
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}

int cEsp18::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP18_WORK* wk = &work;

    wk->base = pos;
    wk->field_0x10 = -tbl->prm_vec[0].x;
    return 1;
}

/* The picture behind the effect, drawn eight times around its place, each time weaker. */
void Esp18_Trans(cEsp* esp)
{
    cAnm* anm;
    _GXColor color;
    float s0, t0, s1, t1;
    float s, t, sw, th;
    float px, py;
    float x, y, w, h;
    float z;
    float ang;

    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (!esp->ColorSet(color)) {
        return;
    }

    if (IS_SCREEN_PARTS(esp->parts_no)) {
        float (*mat)[4] = esp->mat;

        PSMTXRotRad(mat, 'z', esp->ang.z);
        TransMatrix(mat, esp->pos);
        esp->pos_type = ESP_POS_SCREEN;
    } else {
        CameraCurrentProjection();
        if (!(esp->flag & 1)) {
            Vec view;
            Mtx m;

            PSMTXRotRad(esp->mat, 'z', esp->ang.z);
            esp->mat[0][0] = -esp->mat[0][0];
            esp->mat[3][0] = -esp->mat[3][0];
            esp->mat[1][1] = -esp->mat[1][1];
            esp->mat[3][1] = -esp->mat[3][1];
            PSMTXConcat(pG->camera.view, esp->parent->mat, m);
            PSMTXMultVec(m, &esp->pos, &view);
            esp->mat[3][0] = view.x;
            esp->mat[3][1] = view.y;
            esp->mat[3][2] = view.z;
            esp->pos_type = ESP_POS_2D;
        } else {
            Mtx m;
            float (*mat)[4] = esp->mat;

            low_RotMatrix(mat, esp->ang);
            TransMatrix(mat, esp->pos);
            PSMTXConcat(pG->camera.view, esp->parent->mat, m);
            PSMTXConcat(m, esp->mat, esp->mat);
            esp->pos_type = ESP_POS_3D;
        }
    }

    Vec ofs[4];
    s = 0.0f;
    t = 0.0f;
    sw = 1.0f;
    th = 1.0f;

    w = esp->width * esp->scale;
    h = esp->height * esp->scale;
    px = anm->ofs_x ? -anm->ofs_x : -anm->width * 0.5f;
    py = anm->ofs_y ? anm->ofs_y : anm->height * 0.5f;
    x = px * w / anm->width;
    y = py * h / anm->height;
    z = 1.0f;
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

    if (!EspGetTexWk(esp->tex_id, 1)) {
        EspTexSetShimmer(0, 0, esp, NULL, NULL, 0);
    } else {
        Vec v;
        Vec pt[4];
        int vtx[4][4];
        Vec st[4];

        pt[0].x = x;
        pt[0].y = y;
        pt[1].x = x + w;
        pt[1].y = y;
        pt[2].x = x + w;
        pt[2].y = y - h;
        pt[3].x = x;
        pt[3].y = y - h;
        pt[0].z = pt[1].z = pt[2].z = pt[3].z = z;
        pt[0].w = pt[1].w = pt[2].w = pt[3].w = 1.0f;
        if (esp->pos_type == ESP_POS_SCREEN) {
            u32 fix = esp->flag2 & 0x100;

            EspCalcVertexScr(vtx, pt, &esp->mat, 4, fix == 0);
        } else {
            for (int j = 0; j < 4; j++) {
                PSMTXMultVec(esp->mat, &pt[j], &v);
                PSMTXMultVec(ps2gl.proj, &v, &v);
                PSVECScale(&v, &v, 1.0f / v.w);
                sceVu0FTOI4Vector(vtx[j], (float*)&v);
            }
        }
        for (int k = 0; k < 4; k++) {
            int* q = vtx[k];

            v.x = ((u16)q[0] >> 4) - 1792.0f;
            v.y = ((u16)q[1] >> 4) - 1824.0f;
            float half = 0.5f;
            ofs[k].x = v.x / Screen.w;
            ofs[k].y = (v.y / Screen.h - 0.0625f - half) * 0.875f + half;
            v.x = v.x * half + 1792.0f;
            v.y = v.y * half + 1824.0f;
            sceVu0FTOI4Vector(q, (float*)&v);
        }
        st[0].x = s0;
        st[0].y = t0;
        st[1].x = s1;
        st[1].y = t0;
        st[2].x = s1;
        st[2].y = t1;
        st[3].x = s0;
        st[3].y = t1;
        EspTexSetShimmer(esp->tex_id, esp->anm_no, esp, vtx, st, 0);
    }

    Vec pos[4];

    ang = 0.0f;
    pos[0].z = pos[1].z = pos[2].z = pos[3].z = z;
    pos[0].w = pos[1].w = pos[2].w = pos[3].w = 1.0f;
    for (u32 i = 0; i < 8; i++) {
        float dx = Vu0Sinf(ang) * 5.0f * esp->a * 0.01f;
        float dy = Vu0Cosf(ang) * 5.0f * esp->a * 0.01f;
        float alpha;

        pos[0].x = x + dx;
        pos[0].y = y + dy;
        pos[1].x = x + w + dx;
        pos[1].y = y + dy;
        pos[2].x = x + w + dx;
        pos[2].y = y - h + dy;
        pos[3].x = x + dx;
        pos[3].y = y - h + dy;
        alpha = esp->a;
        if (alpha > 16.0f) {
            alpha = 255.0f;
        } else {
            alpha -= 4.0f;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            } else {
                alpha *= 21.25f;
            }
        }
        color.r = (u8)esp->r >> 1;
        color.g = (u8)esp->g >> 1;
        color.b = (u8)esp->b >> 1;
        color.a = (u8)(alpha * (1.0f / (i + 2))) >> 1;
        if (Esp18_CalcVertexSimmer(esp, pos, ofs, &esp->mat)) {
            EspTransMesh(esp, 4, 4, color, 0);
        }
        ang += PI / 4.0f;
    }
}
