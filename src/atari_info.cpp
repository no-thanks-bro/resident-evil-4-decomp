#include "atari_info.h"
#include "libc.h"
#include "model.h"
#include "sub.h"
#include "vu0math.h"

cAtariInfo::cAtariInfo()
{
    memset(this, 0, sizeof(cAtariInfo));
}

void cAtariInfo::init0(float x, float y, float z, float r, float d, float f, float h, short parts, u16 time, u16 flg)
{
    ofs.x = x;
    ofs.y = y;
    ofs.z = z;
    this->r = aim_r = r;
    this->d = aim_d = d;
    field_0x30 = f;
    this->h = h;
    parts_no = parts;
    aim_time = time;
    flag = flg | 0x300;
    field_0x60 = 0;
    field_0x2a = 1;
}

void cAtariInfo::init(float x, float y, float z, float r, float d, float f, float h, short parts, u16 flg, u16 time)
{
    init0(x, y, z, r, d, f, h, parts, time, flg);
    flag |= 1;
}

/* A new size, reached in time frames. time < 0: it grows from 100 to it in -time frames. */
void cAtariInfo::set(float r, float d, int time)
{
    if (time < 0) {
        time = -time;
        this->d = 100.0f;
        this->r = 100.0f;
        aim_r = r;
        aim_d = d;
    } else {
        if (time == 0) {
            this->r = r;
            this->d = d;
        }
        aim_r = r;
        aim_d = d;
    }
    aim_time = time;
}

/* Where its middle is now, and where it was in the last frame. */
void cAtariInfo::getSpeedVector(cModel* model, tagVec* old_pos, tagVec* pos)
{
    Vec v;

    if (parts_no) {
        cParts* parts = model->getPartsPtr(parts_no - 1);

        v.x = ofs.x;
        v.y = ofs.y;
        v.z = ofs.z;
        RotVector(&v, &model->ang, &v);
        PSVECAdd(&parts->world, &v, (Vec*)pos);
        PSVECAdd(&parts->old_world, &v, (Vec*)old_pos);
        pos->y = model->pos.y + r;
        old_pos->y = model->old_pos.y + r;
    } else {
        v.x = ofs.x;
        v.y = ofs.y + r;
        v.z = ofs.z;
        RotVector(&v, &model->ang, &v);
        PSVECAdd(&model->pos, &v, (Vec*)pos);
        PSVECAdd(&model->old_pos, &v, (Vec*)old_pos);
    }
}

void cAtariInfo::move()
{
    if (aim_time) {
        r += (aim_r - r) / aim_time;
        d += (aim_d - d) / aim_time;
        aim_time--;
    }
}

void cAtariInfo::getPos(const cModel* model, tagVec& pos)
{
    Vec v;

    RotVector(&ofs, &model->ang, &v);
    if (parts_no) {
        PSVECAdd(&model->getPartsPtr(parts_no - 1)->world, &v, (Vec*)&pos);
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
