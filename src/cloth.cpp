#include "cloth.h"
#include "math.h"
#include "vu0math.h"
#include "global.h"
#include "main_mem.h"
#include "ps2_dealtim2.h"
#include "include_asm.h"

void clothTrans(void*);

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

INCLUDE_ASM(Set__5ClothG6tagVecT1UcUcfffPP9TEXHeaderP9_GXTexObjP10_GXTlutObji);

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

INCLUDE_ASM(clothTrans__FPv);
