#include "flr_at.h"
#include "area.h"
#include "global.h"
#include "libc.h"
#include "read.h"
#include "vec.h"

FLR_SYS_PTR pFlrSys;

static FLR_SYS FlrSys;

void FlrAtInit()
{
    pFlrSys = &FlrSys;
    memset(pFlrSys, 0, sizeof(FLR_SYS));

    FLR_AT_FILE* file = (FLR_AT_FILE*)GetDataExt(pG->room_data, "FSE", 0);
    if (file && strcmp(file->id, "FSE") == 0 && file->version == 0x103) {
        pFlrSys->file = file;
        pFlrSys->item = file->item;
    }
}

/* The area of the floor below a point */
FLR_AT* FlrAtCheck(u8 type, tagVec* pos, u8 mask)
{
    int hit = 0;

    if (pG->r_no != 3) {
        return NULL;
    }
    if (STA_CK(STATUS_FLAG_03)) {
        return NULL;
    }
    if (pFlrSys == NULL) {
        return NULL;
    }
    if (pFlrSys->file == NULL) {
        return NULL;
    }

    Vec p;
    p.x = pos->x;
    p.y = pos->y + 300.0f;
    p.z = pos->z;
    for (u32 i = 0; i < pFlrSys->file->num; i++) {
        FLR_AT* flr = &pFlrSys->item[i];

        if (flr->flag & 1) {
            if (flr->field_0x03 == pFlrSys->field_0x08 || pFlrSys->field_0x08 == 0xFF) {
                if (flr->type == type && AreaHitCheck(&flr->area, &p) == 1) {
                    if (type == 0) {
                        if (flr->mask & mask) {
                            hit = 1;
                        }
                    } else {
                        hit = 1;
                    }
                    if (hit == 1) {
                        return flr;
                    }
                }
            }
        }
    }
    return NULL;
}

int FlrAtSetOnOff(u32 id, u8 on)
{
    FLR_AT* flr = GetFlrAtPtr(id);
    int ret = 0;

    if (flr) {
        if (on == 1) {
            flr->flag |= 1;
        } else {
            flr->flag &= ~1;
        }
        ret = 1;
    }
    return ret;
}

FLR_AT* GetFlrAtPtr(u32 id)
{
    if (pFlrSys->file == NULL) {
        return NULL;
    }
    for (u32 i = 0; i < pFlrSys->file->num; i++) {
        FLR_AT* flr = &pFlrSys->item[i];
        if (flr->id == id) {
            return flr;
        }
    }
    return NULL;
}

int FlrAtSetDefVal(u8 no, u8 a, u8 b)
{
    if (no != 0xFF && no >= 0x40) {
        return 0;
    }
    if (no == 0xFF) {
        no = 0x40;
    }
    pFlrSys->field_0x09[no] = a;
    pFlrSys->field_0x4a[no] = b;
    return 1;
}
