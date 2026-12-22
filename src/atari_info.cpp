#include "atari_info.h"
#include "libc.h"
#include "model.h"
#include "sub.h"
#include "vu0math.h"

cAtariInfo::cAtariInfo()
{
    memset(this, 0, sizeof(cAtariInfo));
}

void cAtariInfo::init0(float x, float y, float z, float r, float h, float f, float g, short parts, u16 time, u16 flg)
{
    field_0x00.x = x;
    field_0x00.y = y;
    field_0x00.z = z;
    field_0x10 = field_0x20 = r;
    field_0x14 = field_0x24 = h;
    field_0x30 = f;
    field_0x18 = g;
    field_0x1c = parts;
    field_0x28 = time;
    flag = flg | 0x300;
    field_0x60 = 0;
    field_0x2a = 1;
}

void cAtariInfo::init(float x, float y, float z, float r, float h, float f, float g, short parts, u16 flg, u16 time)
{
    init0(x, y, z, r, h, f, g, parts, time, flg);
    flag |= 1;
}

/* A new size, reached in some frames. Less than 0: from 100 on. */
void cAtariInfo::set(float r, float h, int time)
{
    if (time < 0) {
        time = -time;
        field_0x14 = 100.0f;
        field_0x10 = 100.0f;
        field_0x20 = r;
        field_0x24 = h;
    } else {
        if (time == 0) {
            field_0x10 = r;
            field_0x14 = h;
        }
        field_0x20 = r;
        field_0x24 = h;
    }
    field_0x28 = time;
}

/* Where it is now, and where it was in the last frame */
void cAtariInfo::getSpeedVector(cModel* model, tagVec* old_pos, tagVec* pos)
{
    Vec v;

    if (field_0x1c) {
        cParts* parts = model->getPartsPtr(field_0x1c - 1);

        v.x = field_0x00.x;
        v.y = field_0x00.y;
        v.z = field_0x00.z;
        RotVector(&v, &model->ang, &v);
        PSVECAdd(&parts->world, &v, (Vec*)pos);
        PSVECAdd(&parts->field_0xa0, &v, (Vec*)old_pos);
        pos->y = model->pos.y + field_0x10;
        old_pos->y = model->old_pos.y + field_0x10;
    } else {
        v.x = field_0x00.x;
        v.y = field_0x00.y + field_0x10;
        v.z = field_0x00.z;
        RotVector(&v, &model->ang, &v);
        PSVECAdd(&model->pos, &v, (Vec*)pos);
        PSVECAdd(&model->old_pos, &v, (Vec*)old_pos);
    }
}

void cAtariInfo::move()
{
    if (field_0x28) {
        field_0x10 += (field_0x20 - field_0x10) / field_0x28;
        field_0x14 += (field_0x24 - field_0x14) / field_0x28;
        field_0x28--;
    }
}

void cAtariInfo::getPos(const cModel* model, tagVec& pos)
{
    Vec v;

    RotVector(&field_0x00, &model->ang, &v);
    if (field_0x1c) {
        PSVECAdd(&model->getPartsPtr(field_0x1c - 1)->world, &v, (Vec*)&pos);
    } else {
        PSVECAdd(&model->pos, &v, (Vec*)&pos);
    }
}

void cAtariInfo::setPriority(PRIORITY priority)
{
    flag &= ~0x1C;
    switch (priority) {
    case PRIORITY_0:
        break;
    case PRIORITY_1:
        flag |= 0x4;
        break;
    case PRIORITY_2:
        flag |= 0x8;
        break;
    case PRIORITY_3:
        flag |= 0x10;
        break;
    }
}
