#include "esp_array.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp.h"
#include "esp_sub.h"
#include "geometry.h"
#include "global.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2mtx.h"
#include "vu0math.h"

/* Room for the largest kind of effect */
#define ESP_SIZE 0x1D0

#define RAD_TO_DEG (180.0f / 3.1415927f)

/* The special parents: the effect stands in front of the camera. */
#define IS_SCREEN_PARTS(no) ((no) >= 0xF8 && (no) <= 0xFD)

tagGEOM_HEXAHEDRON _esp_l_box;
tagGEOM_HEXAHEDRON _esp_box;
void (*EspTransTbl[0x100])(cEsp*);
cEsp* (*EspCreateTbl[0x100])();

/* Gives a new effect of this kind; the dummy when there is no room. */
int PullEsp(cEsp** esp, u8 id)
{
    cEspSystem* sys = g_pEspSys;
    int ret = 0;
    if (EspCreateTbl[id] == NULL) {
        *esp = sys->dmy_esp;
        return 0;
    }
    *esp = EspCreateTbl[id]();
    if (*esp != sys->dmy_esp) {
        (*esp)->be_flag |= ESP_BE_ALIVE;
        ret = 1;
        sys->esp_use_num++;
        (*esp)->id = id;
    }
    return ret;
}

/* Looks for a free place; when there is none, takes that of an effect which may be removed. */
void* cEsp::operator new(u32)
{
    static u32 next = 0;

    cEspSystem* sys = g_pEspSys;
    if (next >= sys->esp_num) {
        next = 0;
    }
    cEsp* ret = sys->dmy_esp;
    u32 i;
    for (i = next; i < sys->esp_num; i++) {
        cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
        if (esp->isEmpty()) {
            memset(esp, 0, ESP_SIZE);
            next = i + 1;
            return esp;
        }
    }
    for (i = 0; i < next; i++) {
        cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
        if (esp->isEmpty()) {
            memset(esp, 0, ESP_SIZE);
            next = i + 1;
            return esp;
        }
    }
    if (ret == sys->dmy_esp) {
        for (i = next; i < sys->esp_num; i++) {
            cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
            if ((esp->be_flag & ESP_BE_ALIVE) && (esp->flag & 0x40000)) {
                PushEsp(esp);
                memset(esp, 0, ESP_SIZE);
                next = i + 1;
                return esp;
            }
        }
        for (i = 0; i < next; i++) {
            cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
            if ((esp->be_flag & ESP_BE_ALIVE) && (esp->flag & 0x40000)) {
                memset(esp, 0, ESP_SIZE);
                next = i + 1;
                return esp;
            }
        }
    }
    return ret;
}

void PushEsp(cEsp* esp)
{
    if (esp->be_flag & ESP_BE_ALIVE) {
        esp->be_flag &= ~(ESP_BE_ALIVE | 0x2);
        g_pEspSys->esp_use_num--;
        esp->Destruct();
    }
}

int EspMove()
{
    cEspSystem* sys = g_pEspSys;
    bool stop = STA_CK(STATUS_FLAG_3E) != 0;
    sys->camera_dir.x = -pG->camera.back.x;
    sys->camera_dir.y = -pG->camera.back.y;
    sys->camera_dir.z = -pG->camera.back.z;
    for (u32 i = 0; i < sys->esp_num; i++) {
        cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
        if (!ESP_IsActive(esp)) {
            continue;
        }
        if (esp->parent != pEffParentWorld && esp->model) {
            if (!esp->model->isAlive() || esp->model->serial_no != esp->model_no) {
                PushEsp(esp);
                continue;
            }
        }
        if (!stop || esp->core.flag & 0x8000) {
            esp->move();
        }
    }
    return 1;
}

float EspGetCameraPan() { return g_pEspSys->camera_pan; }

float EspGetCameraPan2() { return g_pEspSys->camera_pan2; }

/* Puts every effect that is seen into its list for drawing. */
int EspTrans()
{
    cEspSystem* sys = g_pEspSys;
    if (sys == NULL) {
        return 0;
    }

    u32 i;
    for (i = 0; i < 6; i++) {
        PSMTXMultVecSR(pG->camera.mtx, &_esp_l_box.normal[i], &_esp_box.normal[i]);
    }
    PSMTXMultVec(pG->camera.mtx, &_esp_l_box.corner[0], &_esp_box.corner[0]);
    PSMTXMultVec(pG->camera.mtx, &_esp_l_box.corner[6], &_esp_box.corner[6]);
    LightMgr.setEsp(&sys->light_env, 8);

    if (SPF_CK(STOP_FLAG_04)) {
        sys->camera_dir.x = -pG->camera.back.x;
        sys->camera_dir.y = -pG->camera.back.y;
        sys->camera_dir.z = -pG->camera.back.z;
    }
    Vec dir = sys->camera_dir;
    if (dir.x == 0.0f && dir.z == 0.0f) {
        sys->camera_pan = 0.0f;
    } else {
        sys->camera_pan = Vu0Atan2f(dir.x, dir.z) * RAD_TO_DEG;
    }
    if (dir.y == 0.0f) {
        sys->camera_pan2 = 0.0f;
    } else {
        sys->camera_pan2 = -Vu0Atan2f(dir.y, SQRTF(dir.x * dir.x + dir.z * dir.z)) * RAD_TO_DEG;
    }

    for (i = 0; i < sys->esp_num; i++) {
        cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
        if (!ESP_IsActive(esp)) {
            continue;
        }
        u16 depth = 0xFFFF;
        if (esp->model && !(esp->model->be_flag & BE_TRANS) && esp->parent_time == 0xFF) {
            continue;
        }
        void (*trans)(cEsp*) = EspTransTbl[esp->id];
        if (trans == NULL) {
            continue;
        }
        if (esp->core.flag & 0x400 && STA_CK(STATUS_FLAG_25)) {
            continue;
        }
        if (STA_CK(STATUS_FLAG_10)) {
            if (esp->flag & 0x100) {
                continue;
            }
        } else {
            if (esp->flag & 0x200) {
                continue;
            }
        }
        if (STA_CK(STATUS_FLAG_3E)) {
            if (!(esp->core.flag & 0x8000)) {
                continue;
            }
            esp->ot_type = OT_TYPE_0E;
            depth = 0;
        } else if (esp->flag & 0x10000) {
            STA_ON(STATUS_FLAG_24);
            OT_TYPE type = OT_TYPE_0;
            if (esp->core.flag & 0x8) {
                type = OT_TYPE_0;
            } else if (esp->core.flag & 0x10) {
                type = OT_TYPE_01;
            } else if (esp->core.flag & 0x20) {
                type = OT_TYPE_02;
            } else if (esp->core.flag & 0x40) {
                type = OT_TYPE_03;
            } else if (esp->core.flag & 0x80) {
                type = OT_TYPE_04;
            }
            if (IS_SCREEN_PARTS(esp->parts_no)) {
                switch (esp->parts_no) {
                case 0xFD: esp->ot_type = type; depth = 3; break;
                case 0xFC: esp->ot_type = type; depth = 2; break;
                case 0xFB: esp->ot_type = type; depth = 1; break;
                case 0xFA: esp->ot_type = type; depth = 5; break;
                case 0xF9: esp->ot_type = type; depth = 4; break;
                case 0xF8: esp->ot_type = type; depth = 6; break;
                }
            }
        } else if (esp->flag & 0x1000) {
            if (IS_SCREEN_PARTS(esp->parts_no)) {
                esp->ot_type = OT_TYPE_0C;
                depth = 8;
            } else {
                esp->ot_type = OT_TYPE_0C;
                depth = 9;
            }
        } else if (esp->flag2 & 0x8) {
            esp->ot_type = OT_TYPE_0C;
            depth = 6;
        } else if (esp->flag & 0x400000) {
            if (esp->flag & 0x400 && esp->flag & 0x800) {
                esp->ot_type = OT_TYPE_04;
                depth = 3;
            } else {
                esp->ot_type = OT_TYPE_09;
                depth = 4;
            }
        } else if (esp->flag & 0x400) {
            if (esp->flag & 0x800) {
                esp->ot_type = OT_TYPE_09;
                depth = 3;
            } else {
                esp->ot_type = OT_TYPE_09;
                depth = 2;
            }
        } else if (esp->flag & 0x800) {
            esp->ot_type = OT_TYPE_09;
            depth = 0;
        } else if (IS_SCREEN_PARTS(esp->parts_no)) {
            switch (esp->parts_no) {
            case 0xFD: esp->ot_type = OT_TYPE_0C; depth = 3; break;
            case 0xFC: esp->ot_type = OT_TYPE_0C; depth = 2; break;
            case 0xFB: esp->ot_type = OT_TYPE_0C; depth = 1; break;
            case 0xFA: esp->ot_type = OT_TYPE_0C; depth = 5; break;
            case 0xF9: esp->ot_type = OT_TYPE_0C; depth = 4; break;
            case 0xF8: esp->ot_type = OT_TYPE_0C; depth = 6; break;
            }
        } else {
            Vec pos;
            if (esp->parent != pEffParentWorld) {
                PSMTXMultVec(esp->parent->mat, &esp->pos, &pos);
            } else {
                pos = esp->pos;
            }
            if (esp->flag2 & 0x200) {
                esp->ot_type = OT_TYPE_0B;
                depth = 0x3FF;
            } else if (esp->radius == 0.0f) {
                esp->ot_type = OT_TYPE_0B;
                EspOtSort(&pos, 0.0f, 200.0f, OT_TYPE_0B, depth);
            } else {
                float near = (esp->flag2 & 0x2 || esp->flag & 0x1) ? 0.0f : 200.0f;
                esp->ot_type = OT_TYPE_0B;
                EspOtSort(&pos, esp->radius, near, OT_TYPE_0B, depth);
            }
        }
        if (depth != 0xFFFF) {
            if (!DPF_CK(DISP_FLAG_16)) {
                if (esp->flag2 & 0x80) {
                    trans = EspCommonTransVu1;
                }
            }
            esp->otw.Append(esp, (void (*)(void*))trans, esp->ot_type, depth);
        }
    }
    return 1;
}

int EspArrayAlloc(u32 num)
{
    cEspSystem* sys = g_pEspSys;
    EspArrayFree();
    if (num == 0) {
        return 0;
    }
    u32 size = num * ESP_SIZE;
    sys->esp_array = (u8*)mem_alloc(size, NULL, 0, true, 13, 16);
    if (sys->esp_array == NULL) {
        return 0;
    }
    sys->esp_num = num;
    memset(sys->esp_array, 0, size);
    return 1;
}

int EspArrayFree()
{
    cEspSystem* sys = g_pEspSys;
    if (sys->esp_array == NULL) {
        return 0;
    }
    Mem_free(sys->esp_array);
    sys->esp_array = NULL;
    return 1;
}

void EspArrayClear()
{
    cEspSystem* sys = g_pEspSys;
    for (u32 i = 0; i < sys->esp_num; i++) {
        cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
        if (esp->be_flag & ESP_BE_ALIVE) {
            PushEsp(esp);
        }
    }
}

cEsp* EspGetDmyPtr() { return g_pEspSys->dmy_esp; }

/* Does the camera see any of this ball? */
static int chkInBox(Vec* pos, float radius)
{
    if (pos != NULL) {
        if (radius == 0.0f) {
            return 1;
        }
        tagGEOM_SPHERE sphere;
        sphere.pos = *pos;
        sphere.radius = radius;
        if (collision_sphere_hexahedron(&sphere, &_esp_box) == 0) {
            return 0;
        }
    }
    return 1;
}

/* The place in the list, by the distance; 0xFFFF = not to be drawn. */
void EspOtSort(tagVec* pos, float radius, float near, OT_TYPE, u16& depth)
{
    if (chkInBox((Vec*)pos, radius) == 1) {
        Vec dir;
        Vec d;
        dir.x = -pG->camera.back.x;
        dir.y = -pG->camera.back.y;
        dir.z = -pG->camera.back.z;
        d.x = pos->x - pG->camera.pos.x;
        d.y = pos->y - pG->camera.pos.y;
        d.z = pos->z - pG->camera.pos.z;
        float z = PSVECDotProduct(&dir, &d);
        if (z + radius < near) {
            if (near != 0.0f) {
                depth = 0xFFFF;
                return;
            }
            z = near;
        }
        depth = (u16)(z * 0.01f);
    } else {
        depth = 0xFFFF;
    }
}
