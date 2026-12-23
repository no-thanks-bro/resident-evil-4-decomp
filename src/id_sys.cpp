#include "id_sys.h"
#include "TexSys.h"
#include "camera.h"
#include "flag.h"
#include "global.h"
#include "gx.h"
#include "hermite.h"
#include "id_tex.h"
#include "include_asm.h"
#include "libc.h"
#include "libvu0.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "math.h"
#include "new.h"
#include "path.h"
#include "ps2global.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "rnd.h"
#include "vu0id_sys.h"
#include "vu0math.h"
#include "vu0packet.h"

static void moveUnit(ID_UNIT* u);
static void movePath(ID_UNIT* u);
static void moveScale(ID_UNIT* u);
static void moveColor(ID_UNIT* u);
static void moveMatrix(ID_UNIT* u);
static void moveAnm(ID_UNIT* u);

static u32 move_count = 0;

void IDSystem::gameInit(int num)
{
    field_0x50 = (ID_UNIT*)mem_alloc(num * sizeof(ID_UNIT), NULL, 0, true, 13, 16);
    field_0x00 = num;
    if (field_0x50 == NULL) {
        field_0x00 = 0;
    }
    roomInit();
}

void IDSystem::roomInit()
{
    field_0x4c = NULL;
    field_0x04 = 0;
    for (int i = 0; i < field_0x00; i++) {
        memset(&field_0x50[i], 0, sizeof(ID_UNIT));
        field_0x50[i].be_flag = 0xFF;
    }
    memset(field_0x2c, 0, sizeof(field_0x2c));
    memset(field_0x0c, 0, sizeof(field_0x0c));
    m_wrap_mode = 0;
}

void IDSystem::free()
{
    Mem_free(field_0x50);
    field_0x50 = NULL;
    field_0x00 = 0;
}

int IDSystem::setCk(ID_CLASS id)
{
    return Flg_ck(field_0x0c, (u8)id) != 0;
}

void IDSystem::dispSw(ID_CLASS id, bool on)
{
    switch (on) {
    case true:
        Flg_off(field_0x2c, (u8)id);
        break;
    case false:
        Flg_on(field_0x2c, (u8)id);
        break;
    }
}

void IDSystem::unitPush(ID_UNIT* u)
{
    if (u->be_flag == 0xFF) {
        return;
    }

    ID_UNIT* next;
    for (ID_UNIT* child = u->child; child != NULL; child = next) {
        next = child->next_unit;
        unitPush(child);
    }
    u->be_flag = 0xFF;
    field_0x04--;

    ID_UNIT* prev = u->prev_unit;
    next = u->next_unit;
    if (prev == NULL) {
        if (u->parent != NULL) {
            u->parent->child = next;
        }
    } else {
        prev->next_unit = next;
    }
    if (next != NULL) {
        next->prev_unit = prev;
    }
    if (field_0x4c == u) {
        if (next != NULL) {
            field_0x4c = next;
        } else {
            field_0x4c = NULL;
        }
    }
}

ID_UNIT* IDSystem::unitPull()
{
    ID_UNIT* unit = field_0x50;

    for (int i = 0; i < field_0x00; i++, unit++) {
        if (unit->be_flag == 0xFF) {
            memset(unit, 0, sizeof(ID_UNIT));
            unit->be_flag = 0xD;
            unit->field_0x170 = 0.0f;
            unit->field_0x178 = 0.0f;
            unit->field_0x174 = 1.0f;
            unit->field_0x17c = 1.0f;
            unit->parent = NULL;
            unit->child = NULL;
            unit->prev_unit = NULL;
            unit->next_unit = NULL;
            field_0x04++;
            return unit;
        }
    }
    return NULL;
}

void IDSystem::unitParent(ID_UNIT* parent, ID_UNIT* u)
{
    if (u->prev_unit == NULL) {
        if (u->parent != NULL) {
            u->parent->child = u->next_unit;
        }
    } else {
        u->prev_unit->next_unit = u->next_unit;
    }
    if (u->next_unit != NULL) {
        u->next_unit->prev_unit = u->prev_unit;
        u->next_unit = NULL;
    }
    u->parent = parent;
    if (parent->child != NULL) {
        u->next_unit = parent->child;
    }
    parent->child = u;
}

ID_UNIT* IDSystem::unitPtr(u8 no, ID_CLASS id)
{
    ID_UNIT* unit = field_0x50;
    static ID_UNIT dummy;

    for (int i = 0; i < field_0x00; i++, unit++) {
        if (unit->be_flag == 0xFF) {
            continue;
        }
        if (no != unit->field_0x03) {
            continue;
        }
        if ((u8)id != unit->field_0x02) {
            continue;
        }
        return unit;
    }
    return &dummy;
}

/* Is it the unit with this number, or a child of it? */
static int ckData(ID_DATA_2* data, u8 no, u32 child)
{
    u8 data_no;

    switch (child) {
    case 0:
    default:
        data_no = data->no;
        break;
    case 1:
        data_no = data->parent;
        break;
    }
    return data_no == no;
}

void IDSystem::set(_ID_FILE_HEADER* file, u8 no, ID_CLASS id, u8 ot_type, u8 ot_no, u32 child)
{
    ID_DATA_2* data2 = (ID_DATA_2*)(file + 1);
    ID_DATA_1* data1 = (ID_DATA_1*)data2;

    Flg_on(field_0x0c, (u8)id);

    int version = (int)(f32)atof(file->version);
    f32 version2 = (f32)atof("2.00");
    int i;
    ID_UNIT* p;

    for (i = 0; i < file->num; i++) {
        switch (version) {
        case 1:
            if (no == 0xFF || data1->no == no) {
                ID_UNIT* unit = unitPull();

                if (unit != NULL) {
                    unit->be_flag = data1->flag;
                    unit->field_0x03 = data1->no;
                    unit->field_0x01 = data1->field_0x05;
                    unit->field_0x05 = data1->field_0x06;
                    unit->field_0x06 = data1->parent;
                    unit->field_0x07 = data1->field_0x08;
                    unit->field_0x04 = data1->field_0x09;
                    unit->tex_no = data1->field_0x0b;
                    unit->field_0xae = data1->field_0x0c;
                    unit->field_0xaf = data1->field_0x0d;
                    unit->field_0xb0 = data1->field_0x0e;
                    unit->field_0xb1 = data1->field_0x0f;
                    unit->stop_flag = data1->field_0x7d;
                    unit->pos = data1->pos;
                    unit->vtx[0] = data1->vtx[0];
                    unit->vtx[1] = data1->vtx[1];
                    unit->vtx[2] = data1->vtx[2];
                    unit->vtx[3] = data1->vtx[3];
                    unit->width = data1->width;
                    unit->height = data1->height;
                    unit->r0 = data1->color[0];
                    unit->g0 = data1->color[1];
                    unit->b0 = data1->color[2];
                    unit->a0 = data1->color[3];
                    unit->r1 = 0;
                    unit->g1 = 0;
                    unit->b1 = 0;
                    unit->a1 = 0;
                    unit->ang.x = data1->ang_x;
                    unit->ang.y = data1->ang_y;
                    unit->ang.z = data1->ang_z;
                    unit->ang.w = 1.0f;
                    unit->field_0xb8 = data1->field_0x7c;
                    unit->field_0xb6 = data1->field_0x7e;
                    unit->field_0xa1 = data1->field_0x7f;
                    unit->anm_flag = data1->field_0x80;
                    unit->field_0xb7 = data1->field_0x81;
                if (data1->path != 0) {
                    unit->field_0x198 = (FUNC_PATH_PTR*)((u32)file + data1->path);
                } else {
                    unit->field_0x198 = NULL;
                }
                if (data1->path_curve != 0) {
                    unit->field_0x19c = (B_SPLINE_3_PTR*)((u32)file + data1->path_curve);
                } else {
                    unit->field_0x19c = NULL;
                }
                if (data1->path_time != 0) {
                    unit->field_0x1a0 = (HERMITE_1_PTR*)((u32)file + data1->path_time);
                } else {
                    unit->field_0x1a0 = NULL;
                }
                if (data1->scale_time != 0) {
                    unit->field_0x1a4 = (HERMITE_1_PTR*)((u32)file + data1->scale_time);
                } else {
                    unit->field_0x1a4 = NULL;
                }
                if (data1->color_time != 0) {
                    unit->field_0x1a8 = (HERMITE_1_PTR*)((u32)file + data1->color_time);
                } else {
                    unit->field_0x1a8 = NULL;
                }
                if (data1->ang_time != 0) {
                    unit->field_0x1ac = (HERMITE_1_PTR*)((u32)file + data1->ang_time);
                } else {
                    unit->field_0x1ac = NULL;
                }
                    unit->be_flag |= 0xF;
                if (data1->parent != 0xFF) {
                    for (int j = 0; j < field_0x00; j++) {
                        p = &field_0x50[j];

                        if (p->be_flag == 0xFF) {
                            continue;
                        }
                        if (!(p->be_flag & 2)) {
                            continue;
                        }
                        if (data1->parent == p->field_0x01) {
                            unit->parent = p;
                            if (p->child == NULL) {
                                p->child = unit;
                            } else {
                                ID_UNIT* last = p->child;

                                while (last->next_unit != NULL) {
                                    last = last->next_unit;
                                }
                                last->next_unit = unit;
                                unit->prev_unit = last;
                            }
                            break;
                        }
                    }
                } else {
                    unit->parent = NULL;
                    if (field_0x4c == NULL) {
                        field_0x4c = unit;
                    } else {
                        ID_UNIT* last = field_0x4c;

                        while (last->next_unit != NULL) {
                            last = last->next_unit;
                        }
                        last->next_unit = unit;
                        unit->prev_unit = last;
                    }
                }
                if (unit->field_0x198 != NULL && !FuncPathParametrize(unit->field_0x198, unit->field_0x19c)) {
                    unit->field_0x198 = NULL;
                }
                    unit->field_0x02 = id;
                    unit->field_0xb4 = ot_type;
                    unit->field_0xb5 = ot_no;
                if (field_0x08 < data1->field_0x06) {
                    field_0x08 = data1->field_0x06;
                }
                }
            }
            data1++;
            break;
        case 2:
            if (no == 0xFF || ckData(data2, no, child)) {
                ID_UNIT* unit = unitPull();

                if (unit != NULL) {
                    unit->be_flag = data2->flag;
                    unit->field_0x03 = data2->no;
                    unit->field_0x01 = data2->field_0x05;
                    unit->field_0x05 = data2->field_0x06;
                    unit->field_0x06 = data2->parent;
                    unit->field_0x07 = data2->field_0x08;
                    unit->field_0x04 = data2->field_0x09;
                    unit->tex_no = data2->field_0x0b;
                    unit->field_0xae = data2->field_0x0c;
                    unit->field_0xaf = data2->field_0x0d;
                    unit->field_0xb0 = data2->field_0x0e;
                    unit->field_0xb1 = data2->field_0x0f;
                    unit->stop_flag = data2->field_0x81;
                    unit->pos = data2->pos;
                    unit->vtx[0] = data2->vtx[0];
                    unit->vtx[1] = data2->vtx[1];
                    unit->vtx[2] = data2->vtx[2];
                    unit->vtx[3] = data2->vtx[3];
                    unit->width = data2->width;
                    unit->height = data2->height;
                    unit->r0 = data2->color[0];
                    unit->g0 = data2->color[1];
                    unit->b0 = data2->color[2];
                    unit->a0 = data2->color[3];
                    unit->r1 = data2->end_color[0];
                    unit->g1 = data2->end_color[1];
                    unit->b1 = data2->end_color[2];
                    unit->a1 = data2->end_color[3];
                    unit->ang = data2->ang;
                    unit->field_0xb8 = data2->field_0x80;
                    unit->field_0xb6 = data2->field_0x82;
                    unit->field_0xa1 = data2->field_0x83;
                    unit->anm_flag = data2->field_0x84;
                    unit->field_0xb7 = data2->field_0x85;
                if (data2->path != 0) {
                    unit->field_0x198 = (FUNC_PATH_PTR*)((u32)file + data2->path);
                } else {
                    unit->field_0x198 = NULL;
                }
                if (data2->path_curve != 0) {
                    unit->field_0x19c = (B_SPLINE_3_PTR*)((u32)file + data2->path_curve);
                } else {
                    unit->field_0x19c = NULL;
                }
                if (data2->path_time != 0) {
                    unit->field_0x1a0 = (HERMITE_1_PTR*)((u32)file + data2->path_time);
                } else {
                    unit->field_0x1a0 = NULL;
                }
                if (data2->scale_time != 0) {
                    unit->field_0x1a4 = (HERMITE_1_PTR*)((u32)file + data2->scale_time);
                } else {
                    unit->field_0x1a4 = NULL;
                }
                if (data2->color_time != 0) {
                    unit->field_0x1a8 = (HERMITE_1_PTR*)((u32)file + data2->color_time);
                } else {
                    unit->field_0x1a8 = NULL;
                }
                if (data2->ang_time != 0) {
                    unit->field_0x1ac = (HERMITE_1_PTR*)((u32)file + data2->ang_time);
                } else {
                    unit->field_0x1ac = NULL;
                }
                    unit->be_flag |= 0xF;
                if (data2->parent != 0xFF) {
                    for (int j = 0; j < field_0x00; j++) {
                        p = &field_0x50[j];

                        if (p->be_flag == 0xFF) {
                            continue;
                        }
                        if (!(p->be_flag & 2)) {
                            continue;
                        }
                        if (data2->parent == p->field_0x01) {
                            unit->parent = p;
                            if (p->child == NULL) {
                                p->child = unit;
                            } else {
                                ID_UNIT* last = p->child;

                                while (last->next_unit != NULL) {
                                    last = last->next_unit;
                                }
                                last->next_unit = unit;
                                unit->prev_unit = last;
                            }
                            break;
                        }
                    }
                } else {
                    unit->parent = NULL;
                    if (field_0x4c == NULL) {
                        field_0x4c = unit;
                    } else {
                        ID_UNIT* last = field_0x4c;

                        while (last->next_unit != NULL) {
                            last = last->next_unit;
                        }
                        last->next_unit = unit;
                        unit->prev_unit = last;
                    }
                }
                if (unit->field_0x198 != NULL && !FuncPathParametrize(unit->field_0x198, unit->field_0x19c)) {
                    unit->field_0x198 = NULL;
                }
                    unit->field_0x02 = id;
                    unit->field_0xb4 = ot_type;
                    unit->field_0xb5 = ot_no;
                if (field_0x08 < data2->field_0x06) {
                    field_0x08 = data2->field_0x06;
                }
                if (no != 0xFF) {
                    set(file, data2->field_0x05, id, ot_type, ot_no, 1);
                }
                }
            }
            data2++;
            break;
        }
    }
    if (child != 1) {
        for (i = 0; i < field_0x00; i++) {
            p = &field_0x50[i];

            if (p->be_flag == 0xFF) {
                continue;
            }
            if (p->be_flag & 2) {
                    p->be_flag &= ~2;
            }
        }
    }
}

void IDSystem::kill(u8 no, ID_CLASS id)
{
    ID_UNIT* unit = field_0x50;

    for (int i = 0; i < field_0x00; i++, unit++) {
        if (unit->be_flag != 0xFF) {
            if (id == 0xFF) {
                unitPush(unit);
            } else if ((u8)id == unit->field_0x02) {
                if (no == 0xFF) {
                    unitPush(unit);
                } else if (no == unit->field_0x03) {
                    unitPush(unit);
                }
            }
        }
    }
    Flg_off(field_0x0c, (u8)id);
}

/* The unit, its children and all behind it */
static void moveUnit(ID_UNIT* u)
{
    if (u == NULL || u->be_flag == 0xFF || !(u->be_flag & 1)) {
        return;
    }
    if (u->be_flag & 4) {
        movePath(u);
        moveScale(u);
        moveColor(u);
        moveMatrix(u);
        moveAnm(u);
        if (u->child != NULL) {
            moveUnit(u->child);
        }
    }
    if (u->next_unit != NULL) {
        moveUnit(u->next_unit);
    }
}

void IDSystem::move()
{
    if (pG->stop_flag[0] & 0x40) {
        return;
    }

    Vec pos = { 0.0f, 0.0f, 1.0f };
    f32 dist = 240.0f / Vu0Tanf(RAD(pG->camera.fovy) * 0.5f);

    PSMTXIdentity(m_scrn_mat);
    m_scrn_mat[0][0] = -1.0f;
    m_scrn_mat[1][1] = -1.0f;
    PSVECScale(&pos, &pos, -dist);
    m_scrn_mat[3][0] = pos.x;
    m_scrn_mat[3][1] = pos.y;
    m_scrn_mat[3][2] = pos.z;
    moveUnit(field_0x4c);
    move_count++;
}

void IDSystem::beMove(ID_UNIT* u, bool on)
{
    ID_UNIT* unit = field_0x50;

    for (int i = 0; i < field_0x00; i++, unit++) {
        if (unit->be_flag == 0xFF || !(unit->be_flag & 1)) {
            continue;
        }
        if (u == unit->parent) {
            beMove(unit, on);
        }
    }
    switch (on) {
    case true:
        u->be_flag |= 4;
        break;
    case false:
        u->be_flag &= ~4;
        break;
    }
}

void IDSystem::setTime(ID_UNIT* u, short time)
{
    ID_UNIT* unit = field_0x50;

    for (int i = 0; i < field_0x00; i++, unit++) {
        if (unit->be_flag == 0xFF || !(unit->be_flag & 1)) {
            continue;
        }
        if (u == unit->parent) {
            setTime(unit, time);
        }
    }
    if (u != NULL) {
        u->field_0xa6 = u->field_0xa8 = u->field_0xaa = u->field_0xac = time;
    }
}

void IDSystem::movePos(ID_UNIT* u)
{
    movePath(u);

    ID_UNIT* unit = field_0x50;

    for (int i = 0; i < field_0x00; i++, unit++) {
        if (unit->be_flag == 0xFF || !(unit->be_flag & 1)) {
            continue;
        }
        if (u == unit->parent) {
            movePos(unit);
        }
    }
}

static void movePath(ID_UNIT* u)
{
    if (u->field_0x198 != NULL && u->field_0x198->num != 0) {
        f32 rate;

        if (u->field_0x1a0 != NULL && u->field_0x1a0->num != -1) {
            int num = u->field_0x1a0->num;

            rate = Hermite_1CurveCalc(u->field_0x1a0, u->field_0xa6);
            u->end_flag &= ~1;
            if (!(u->stop_flag & 1)) {
                u->field_0xa6++;
                if (u->field_0xa6 >= u->field_0x1a0->point[num - 1].time) {
                    if (u->field_0xaf & 1) {
                        u->field_0xa6 = 0;
                    } else {
                        u->field_0xa6 = (s16)u->field_0x1a0->point[num - 1].time;
                        u->end_flag |= 1;
                    }
                }
            } else {
                u->field_0xa6--;
                if (u->field_0xa6 <= 0) {
                    if (u->field_0xaf & 1) {
                        u->field_0xa6 = (s16)u->field_0x1a0->point[num - 1].time;
                    } else {
                        u->field_0xa6 = 0;
                        u->end_flag |= 1;
                    }
                }
            }
        } else {
            rate = 0.0f;
        }

        Vec* pos = &u->field_0xd0;
        Vec start;
        if (!FuncPathCalc(u->field_0x198, u->field_0x19c, rate, &pos->x)) {
            memset(pos, 0, sizeof(Vec));
        } else if (!FuncPathCalc(u->field_0x198, u->field_0x19c, 0.0f, &start.x)) {
            memset(&u->field_0xd0, 0, sizeof(Vec));
        } else {
            u->field_0xd0.x -= start.x;
            u->field_0xd0.y -= start.y;
            u->field_0xd0.z -= start.z;
        }
    } else {
        memset(&u->field_0xd0, 0, sizeof(Vec));
    }
    PSVECAdd(&u->field_0xd0, &u->pos, &u->field_0xd0);
    if (u->field_0x04 != 1) {
        IdCalcVertex(u);
    }
}

/* The corners of a unit of its size: around its position, or beside it */
void IdCalcVertex(ID_UNIT* u)
{
    switch (u->field_0xae & 0xF) {
    case 0:
        u->vtx[0].x = -u->width * 0.5f;
        u->vtx[0].y = u->height * 0.5f;
        u->vtx[0].z = 0.0f;
        u->vtx[1].x = u->width * 0.5f;
        u->vtx[1].y = u->height * 0.5f;
        u->vtx[1].z = 0.0f;
        u->vtx[2].x = u->width * 0.5f;
        u->vtx[2].y = -u->height * 0.5f;
        u->vtx[2].z = 0.0f;
        u->vtx[3].x = -u->width * 0.5f;
        u->vtx[3].y = -u->height * 0.5f;
        u->vtx[3].z = 0.0f;
        break;
    case 1:
        u->vtx[0].x = u->vtx[0].y = u->vtx[0].z = 0.0f;
        u->vtx[1].x = u->width;
        u->vtx[1].y = 0.0f;
        u->vtx[1].z = 0.0f;
        u->vtx[2].x = u->width;
        u->vtx[2].y = -u->height;
        u->vtx[2].z = 0.0f;
        u->vtx[3].x = 0.0f;
        u->vtx[3].y = -u->height;
        u->vtx[3].z = 0.0f;
        break;
    case 2:
        u->vtx[0].x = -u->width;
        u->vtx[0].y = 0.0f;
        u->vtx[0].z = 0.0f;
        u->vtx[1].x = u->vtx[1].y = u->vtx[1].z = 0.0f;
        u->vtx[2].x = 0.0f;
        u->vtx[2].y = -u->height;
        u->vtx[2].z = 0.0f;
        u->vtx[3].x = -u->width;
        u->vtx[3].y = -u->height;
        u->vtx[3].z = 0.0f;
        break;
    case 3:
        u->vtx[0].x = -u->width;
        u->vtx[0].y = u->height;
        u->vtx[0].z = 0.0f;
        u->vtx[1].x = 0.0f;
        u->vtx[1].y = u->height;
        u->vtx[1].z = 0.0f;
        u->vtx[2].x = u->vtx[2].y = u->vtx[2].z = 0.0f;
        u->vtx[3].x = -u->width;
        u->vtx[3].y = 0.0f;
        u->vtx[3].z = 0.0f;
        break;
    case 4:
        u->vtx[0].x = 0.0f;
        u->vtx[0].y = u->height;
        u->vtx[0].z = 0.0f;
        u->vtx[1].x = u->width;
        u->vtx[1].y = u->height;
        u->vtx[1].z = 0.0f;
        u->vtx[2].x = u->width;
        u->vtx[2].y = 0.0f;
        u->vtx[2].z = 0.0f;
        u->vtx[3].x = u->vtx[3].y = u->vtx[3].z = 0.0f;
        break;
    }
}

static void moveScale(ID_UNIT* u)
{
    if (u->field_0x1a4 != NULL && u->field_0x1a4->num != 0) {
        int num = u->field_0x1a4->num;
        f32 scale = Hermite_1CurveCalc(u->field_0x1a4, u->field_0xa8);

        u->end_flag &= ~2;
        if (!(u->stop_flag & 2)) {
            u->field_0xa8++;
            if (u->field_0xa8 >= u->field_0x1a4->point[num - 1].time) {
                if (u->field_0xaf & 2) {
                    u->field_0xa8 = 0;
                } else {
                    u->field_0xa8 = (s16)u->field_0x1a4->point[num - 1].time;
                    u->end_flag |= 2;
                }
            }
        } else {
            u->field_0xa8--;
            if (u->field_0xa8 <= 0) {
                if (u->field_0xaf & 2) {
                    u->field_0xa8 = (s16)u->field_0x1a4->point[num - 1].time;
                } else {
                    u->field_0xa8 = 0;
                    u->end_flag |= 2;
                }
            }
        }

        int i;
        if (u->field_0xb0 & 0x10) {
            for (i = 0; i < 4; i++) {
                u->vtx[i].x = scale * u->vtx[i].x;
            }
        } else if (u->field_0xb0 & 0x20) {
            for (i = 0; i < 4; i++) {
                u->vtx[i].y = scale * u->vtx[i].y;
            }
        } else {
            for (i = 0; i < 4; i++) {
                PSVECScale(&u->vtx[i], &u->vtx[i], scale);
            }
        }
    }
}

static void moveColor(ID_UNIT* u)
{
    if (u->field_0x1a8 != NULL && u->field_0x1a8->num != 0) {
        int num = u->field_0x1a8->num;
        f32 rate = Hermite_1CurveCalc(u->field_0x1a8, u->field_0xaa);

        if (u->r1 != 0 || u->g1 != 0 || u->b1 != 0 || u->a1 != 0) {
            u->r = (1.0f - rate) * u->r0 + rate * u->r1;
            u->g = (1.0f - rate) * u->g0 + rate * u->g1;
            u->b = (1.0f - rate) * u->b0 + rate * u->b1;
            u->a = (1.0f - rate) * u->a0 + rate * u->a1;
            if (u->r > 255.0f) {
                u->r = 255.0f;
            }
            if (u->g > 255.0f) {
                u->g = 255.0f;
            }
            if (u->b > 255.0f) {
                u->b = 255.0f;
            }
            if (u->a > 255.0f) {
                u->a = 255.0f;
            }
            if (u->r < 0.0f) {
                u->r = 0.0f;
            }
            if (u->g < 0.0f) {
                u->g = 0.0f;
            }
            if (u->b < 0.0f) {
                u->b = 0.0f;
            }
            if (u->a < 0.0f) {
                u->a = 0.0f;
            }
        } else {
            if (rate > 255.0f) {
                u->a = 255.0f;
            } else {
                u->a = rate;
            }
            u->r = u->r0;
            u->g = u->g0;
            u->b = u->b0;
        }
        u->end_flag &= ~3;
        if (!(u->stop_flag & 4)) {
            u->field_0xaa++;
            if (u->field_0xaa >= u->field_0x1a8->point[num - 1].time) {
                if (u->field_0xaf & 4) {
                    u->field_0xaa = 0;
                } else {
                    u->field_0xaa = (s16)u->field_0x1a8->point[num - 1].time;
                    u->end_flag |= 3;
                }
            }
        } else {
            u->field_0xaa--;
            if (u->field_0xaa <= 0) {
                if (u->field_0xaf & 4) {
                    u->field_0xaa = (s16)u->field_0x1a8->point[num - 1].time;
                } else {
                    u->field_0xaa = 0;
                    u->end_flag |= 3;
                }
            }
        }
    } else {
        u->r = u->r0;
        u->g = u->g0;
        u->b = u->b0;
        u->a = u->a0;
    }
    if (u->parent != NULL) {
        u->r = (u8)(u->r * u->parent->r / 255.0f);
        u->g = (u8)(u->g * u->parent->g / 255.0f);
        u->b = (u8)(u->b * u->parent->b / 255.0f);
        u->a = (u8)(u->a * u->parent->a / 255.0f);
    }
}

static void moveMatrix(ID_UNIT* u)
{
    u->field_0x160 = u->ang;
    if (u->field_0x1ac != NULL && u->field_0x1ac->num != 0) {
        int num = u->field_0x1ac->num;
        f32 ang = Hermite_1CurveCalc(u->field_0x1ac, u->field_0xac);

        u->end_flag &= ~4;
        if (!(u->stop_flag & 8)) {
            u->field_0xac++;
            if (u->field_0xac >= u->field_0x1ac->point[num - 1].time) {
                if (u->field_0xaf & 8) {
                    u->field_0xac = 0;
                } else {
                    u->field_0xac = (s16)u->field_0x1ac->point[num - 1].time;
                    u->end_flag |= 4;
                }
            }
        } else {
            u->field_0xac--;
            if (u->field_0xac <= 0) {
                if (u->field_0xaf & 8) {
                    u->field_0xac = (s16)u->field_0x1ac->point[num - 1].time;
                } else {
                    u->field_0xac = 0;
                    u->end_flag |= 4;
                }
            }
        }
        switch (u->field_0xb1) {
        case 0:
            u->field_0x160.x = ang;
            break;
        case 1:
            u->field_0x160.y = ang;
            break;
        case 2:
            u->field_0x160.z = ang;
            break;
        }
    }

    Vec rad;
    rad.x = u->field_0x160.x * PI / 180.0f;
    rad.y = u->field_0x160.y * PI / 180.0f;
    rad.z = u->field_0x160.z * PI / 180.0f;
    RotMatrix(u->field_0x50, rad);
    PSMTXTransApply(u->field_0x50, u->field_0x50, u->field_0xd0.x, u->field_0xd0.y, u->field_0xd0.z);
    if (u->parent != NULL && u->parent->field_0x04 == 1) {
        PSMTXConcat(u->parent->field_0x10, u->field_0x50, u->field_0x10);
    } else {
        PSMTXCopy(u->field_0x50, u->field_0x10);
    }
}

static void moveAnm(ID_UNIT* u)
{
    cAnm* anm;

    if (u->tex_no == 0xFF) {
        return;
    }
    if (!IdGetAnmAddr(u->tex_no, &anm)) {
        u->be_flag &= ~8;
        return;
    }
    if (!(u->anm_flag & 2)) {
        u->ptn_no = u->field_0xa4;
        u->field_0xa4++;
        if (u->field_0xa4 >= anm->num) {
            u->field_0xa4 = 0;
        }
    }
    if (!(u->anm_flag & 1)) {
        return;
    }
    if (IdGetAnmAddr(u->field_0xa1, &anm) && !(u->anm_flag & 4)) {
        u->field_0xa3 = u->field_0xa5;
        u->field_0xa5++;
        if (u->field_0xa5 >= anm->num) {
            u->field_0xa5 = 0;
        }
    }
}

void IDSystem::trans()
{
    if (!(pG->disp_flag[0] & 0x2000)) {
        unitTrans(field_0x4c);
    }
}

void IDSystem::unitTrans(ID_UNIT* u)
{
    int disp = 1;

    if (u == NULL || u->be_flag == 0xFF || !(u->be_flag & 1)) {
        return;
    }
    if (!(u->be_flag & 8)) {
        disp = 0;
    }
    u8 type = u->field_0x04;
    if (type == 1) {
        if (disp && u->child != NULL) {
            unitTrans(u->child);
        }
    } else if (type != 2) {
        if (Flg_ck(field_0x2c, u->field_0x02)) {
            disp = 0;
        } else if (DPF_CK((DISP_FLAG)0xF) && u->field_0xb4 == 13) {
            disp = 0;
        }
        if (disp) {
            if (pG->status_flag[3] & 0x2000) {
                u->otw.Append(u, (void (*)(void*))IdGeneralTrans, (OT_TYPE)u->field_0xb4, u->field_0xb5);
            } else {
                u->otw.Append(u, (void (*)(void*))IdGeneralTrans, (OT_TYPE)u->field_0xb4, u->field_0xb5);
            }
        }
    }
    if (u->next_unit != NULL) {
        unitTrans(u->next_unit);
    }
}

void IdGeneralTrans(ID_UNIT* u)
{
    if (u->tex_no == 0xFF) {
        return;
    }

    _GXColor black;
    black.r = black.g = black.b = black.a = 0;
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, ZNEAR, ZFAR, black);
    u->otw.Open();
    switch (u->field_0xb6) {
    case 0:
        IdCommonTrans(u);
        break;
    case 1:
        if (u->field_0xb7 < 2) {
            IdNegativeTrans(u, u->field_0xb7);
        } else {
            IdNegativeTrans(u, 2);
        }
        break;
    case 2:
    case 3:
        IdShimmerTrans(u, u->field_0xb7, u->field_0xb6);
        break;
    default:
        IdCommonTrans(u);
        break;
    }
    LightMgr.setFog();
    u->otw.Close();
}

/* Draws a unit. */
void IdCommonTrans(ID_UNIT* u)
{
    u64 alpha[5] = {
        SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80), SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80),
        SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80)
    };
    Mtx mat;
    Vec pos[4];
    Vec st[4];
    int vtx[4][4];

    if (u->a == 0.0f) {
        return;
    }
    CameraCurrentProjection();
    PSMTXConcat(ps2gl.proj, IDSystem::m_scrn_mat, mat);
    st[0].x = u->field_0x170;
    st[0].y = u->field_0x178;
    st[0].z = 1.0f;
    st[1].x = u->field_0x174;
    st[1].y = u->field_0x178;
    st[1].z = 1.0f;
    st[2].x = u->field_0x174;
    st[2].y = u->field_0x17c;
    st[2].z = 1.0f;
    st[3].x = u->field_0x170;
    st[3].y = u->field_0x17c;
    st[3].z = 1.0f;
    for (u32 i = 0; i < 4; i++) {
        pos[i].x = u->vtx[i].x;
        pos[i].y = u->vtx[i].y;
        pos[i].z = 0.0f;
        pos[i].w = 1.0f;
        PSMTXMultVec(u->field_0x10, &pos[i], &pos[i]);
        PSMTXMultVec(mat, &pos[i], &pos[i]);
        float inv = 1.0f / pos[i].w;
        PSVECScale(&pos[i], &pos[i], inv);
        PSVECScale(&st[i], &st[i], inv);
        sceVu0FTOI4Vector(vtx[i], (float*)&pos[i]);
    }

    u32 nop = 0;
    u64 prim = SCE_GS_PRIM;
    AppendQuad(&u->otw, DMA_CNT(2), VIF_FLUSH, VIF_DIRECT(2));
    AppendQuad(&u->otw, SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1), 0xE);
    _GXColor col;
    col.r = (u8)u->r >> 1;
    col.g = (u8)u->g >> 1;
    col.b = (u8)u->b >> 1;
    col.a = (u8)u->a >> 1;
    AppendQuad(&u->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), prim);
    int flag = IdTexSet(u->tex_no, u->ptn_no, u);
    AppendQuad(&u->otw, DMA_CNT(18), nop, VIF_DIRECT(18));
    AppendQuad(&u->otw, SCE_GIF_SET_TAG(17, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&u->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    AppendQuad(&u->otw, alpha[u->field_0xb8], SCE_GS_ALPHA_1);
    if (IDSystem::m_wrap_mode == 0) {
        AppendQuad(&u->otw, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    } else {
        AppendQuad(&u->otw, SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    }
    if (flag & 1) {
        AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, *(u32*)&st[0].z), SCE_GS_RGBAQ);
        AppendST(&u->otw, st[0].y, st[0].x);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], vtx[0][2]), SCE_GS_XYZ2);
        AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, *(u32*)&st[1].z), SCE_GS_RGBAQ);
        AppendST(&u->otw, st[1].y, st[1].x);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], vtx[1][2]), SCE_GS_XYZ2);
        AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, *(u32*)&st[3].z), SCE_GS_RGBAQ);
        AppendST(&u->otw, st[3].y, st[3].x);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], vtx[3][2]), SCE_GS_XYZ2);
        AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, *(u32*)&st[2].z), SCE_GS_RGBAQ);
        AppendST(&u->otw, st[2].y, st[2].x);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], vtx[2][2]), SCE_GS_XYZ2);
    } else {
        AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, *(u32*)&st[0].z), SCE_GS_RGBAQ);
        AppendST(&u->otw, st[0].x, st[0].y);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], vtx[0][2]), SCE_GS_XYZ2);
        AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, *(u32*)&st[1].z), SCE_GS_RGBAQ);
        AppendST(&u->otw, st[1].x, st[1].y);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], vtx[1][2]), SCE_GS_XYZ2);
        AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, *(u32*)&st[3].z), SCE_GS_RGBAQ);
        AppendST(&u->otw, st[3].x, st[3].y);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], vtx[3][2]), SCE_GS_XYZ2);
        AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, *(u32*)&st[2].z), SCE_GS_RGBAQ);
        AppendST(&u->otw, st[2].x, st[2].y);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], vtx[2][2]), SCE_GS_XYZ2);
    }
    AppendQuad(&u->otw, SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    AppendQuad(&u->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
}

/* Draws a unit so that it takes its colour away from the picture. */
void IdNegativeTrans(ID_UNIT* u, u32)
{
    Mtx mat;
    Vec pos[4];
    int vtx[4][4];

    if (u->a <= 1.0f) {
        return;
    }
    CameraCurrentProjection();
    PSMTXConcat(ps2gl.proj, IDSystem::m_scrn_mat, mat);
    PSMTXConcat(mat, u->field_0x10, mat);
    for (u32 i = 0; i < 4; i++) {
        pos[i].x = u->vtx[i].x;
        pos[i].y = u->vtx[i].y;
        pos[i].z = u->vtx[i].z;
        pos[i].w = 1.0f;
        PSMTXMultVec(mat, &pos[i], &pos[i]);
        PSVECScale(&pos[i], &pos[i], 1.0f / pos[i].w);
        sceVu0FTOI4Vector(vtx[i], (float*)&pos[i]);
    }

    u32 nop = 0;
    u64 prim = SCE_GS_PRIM;
    AppendQuad(&u->otw, DMA_CNT(3), VIF_FLUSH, VIF_DIRECT(3));
    u64 rgbaq = SCE_GS_RGBAQ;
    AppendQuad(&u->otw, SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1), 0xE);
    _GXColor col;
    col.r = (u8)u->r >> 1;
    col.g = (u8)u->g >> 1;
    col.b = (u8)u->b >> 1;
    col.a = (u8)u->a >> 1;
    AppendQuad(&u->otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 0, 0), prim);
    AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, 0x3F800000), rgbaq);
    int flag = IdTexSet(u->tex_no, u->ptn_no, u);
    AppendQuad(&u->otw, DMA_CNT(12), nop, VIF_DIRECT(12));
    AppendQuad(&u->otw, SCE_GIF_SET_TAG(11, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&u->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    AppendQuad(&u->otw, SCE_GS_SET_ALPHA(0, 1, 0, 0, 0x80), SCE_GS_ALPHA_1);
    if (flag & 1) {
        AppendST(&u->otw, 0.0f, 0.0f);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], vtx[0][2]), SCE_GS_XYZ2);
        AppendST(&u->otw, 0.0f, 1.0f);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], vtx[1][2]), SCE_GS_XYZ2);
        AppendST(&u->otw, 1.0f, 0.0f);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], vtx[3][2]), SCE_GS_XYZ2);
        AppendST(&u->otw, 1.0f, 1.0f);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], vtx[2][2]), SCE_GS_XYZ2);
    } else {
        AppendST(&u->otw, 0.0f, 0.0f);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], vtx[0][2]), SCE_GS_XYZ2);
        AppendST(&u->otw, 1.0f, 0.0f);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], vtx[1][2]), SCE_GS_XYZ2);
        AppendST(&u->otw, 0.0f, 1.0f);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], vtx[3][2]), SCE_GS_XYZ2);
        AppendST(&u->otw, 1.0f, 1.0f);
        AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], vtx[2][2]), SCE_GS_XYZ2);
    }
    AppendQuad(&u->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
}

/* Points of the net of a shimmer in each direction */
#define NET_NUM 11

/* Draws a net of 10 x 10 pieces with what is behind the picture, each point a little out of its place.
   no: how strong; kind: 3 = the whole net is moved too */
void IdShimmerTrans(ID_UNIT* u, u8 no, u32 kind)
{
    /* Where the points are on the screen, and in the picture behind it */
    static sceVu0IVECTOR net_vtx[NET_NUM * NET_NUM];
    static float net_st[NET_NUM * NET_NUM][2];

    if (u->a <= 1.0f) {
        return;
    }
    u64 alpha[5] = {
        SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80), SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80),
        SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80)
    };
    float power = no / 32.0f + 1.0f;
    Vec v = { 0.0f, 0.0f, -1.0f };
    Vec pos;
    Mtx mat;
    Vec st[4];
    Vec uv;
    int scr[4];
    int vtx[4][4];
    int i;
    int j;

    pos.x = u->field_0x10[3][0];
    pos.y = u->field_0x10[3][1];
    pos.z = u->field_0x10[3][2];
    pos.w = 1.0f;
    float dist = PSVECDotProduct(&v, &pos);
    if (dist < 1500.0f) {
        dist = 1500.0f;
    }
    power *= u->a * (1.0f / 255.0f) * 0.04f * 1000.0f / dist;
    CameraCurrentProjection();
    PSMTXConcat(ps2gl.proj, IDSystem::m_scrn_mat, mat);
    PSMTXConcat(mat, u->field_0x10, mat);
    for (i = 0; i < 4; i++) {
        v.x = u->vtx[i].x;
        v.y = u->vtx[i].y;
        v.z = u->vtx[i].z;
        v.w = 1.0f;
        PSMTXMultVec(mat, &v, &v);
        PSVECScale(&v, &v, 1.0f / v.w);
        sceVu0FTOI4Vector(scr, (float*)&v);
        pos.x = ((u16)scr[0] >> 4) - 1792.0f;
        pos.y = ((u16)scr[1] >> 4) - 1824.0f;
        if ((u->anm_flag & 1) || u->tex_no == 0xE) {
            pos.x = pos.x * 0.5f + 1792.0f;
            pos.y = pos.y * 0.5f + 1824.0f;
            sceVu0FTOI4Vector(vtx[i], (float*)&pos);
        }
    }
    if (u->anm_flag & 1) {
        st[0].x = 0.0f;
        st[0].y = 0.0f;
        st[0].z = 0.0f;
        st[1].x = 1.0f;
        st[1].y = 0.0f;
        st[1].z = 0.0f;
        st[2].x = 1.0f;
        st[2].y = 1.0f;
        st[2].z = 0.0f;
        st[3].x = 0.0f;
        st[3].y = 1.0f;
        st[3].z = 0.0f;
        IdTexSetShimmer(u->field_0xa1, u->field_0xa3, u, vtx, st);
    } else if (u->tex_no == 0xE) {
        st[0].x = 0.0f;
        st[0].y = 0.0f;
        st[0].z = 0.0f;
        st[1].x = 1.0f;
        st[1].y = 0.0f;
        st[1].z = 0.0f;
        st[2].x = 1.0f;
        st[2].y = 0.4f;
        st[2].z = 0.0f;
        st[3].x = 0.0f;
        st[3].y = 0.4f;
        st[3].z = 0.0f;
        IdTexSetShimmer(u->tex_no, u->ptn_no, u, vtx, st);
    } else {
        IdTexSetShimmer(0, 0, u, NULL, NULL);
    }

    _GXColor col;
    col.r = (u8)u->r >> 1;
    col.g = (u8)u->g >> 1;
    col.b = (u8)u->b >> 1;
    col.a = (u8)u->a >> 1;
    Vec corner[4];
    {
        Vec dx;
        Vec dy;

        for (i = 0; i < 4; i++) {
            corner[i] = u->vtx[i];
            if (corner[i].x < -301.0f) {
                corner[i].x = -301.0f;
            } else if (corner[i].x > 301.0f) {
                corner[i].x = 301.0f;
            }
            if (corner[i].y < -224.0f) {
                corner[i].y = -224.0f;
            } else if (corner[i].y > 224.0f) {
                corner[i].y = 224.0f;
            }
        }
        PSVECSubtract(&corner[1], &corner[0], &dx);
        PSVECScale(&dx, &dx, 0.1f);
        PSVECSubtract(&corner[3], &corner[0], &dy);
        PSVECScale(&dy, &dy, 0.1f);
        pos.z = u->vtx[0].z;
        pos.w = 1.0f;
        uv.z = 0.0f;
        uv.w = 1.0f;
        LoadNetMatrix(mat);
        for (j = 0; j < NET_NUM; j++) {
            float rate;

            pos.x = j * dy.x + corner[0].x;
            pos.y = j * dy.y + corner[0].y;
            if (j < 6) {
                rate = 6 - j;
            } else {
                rate = -(float)(j - 4);
            }
            for (i = 0; i < NET_NUM; i++) {
                if (i != 0) {
                    pos.x += dx.x;
                    pos.y += dx.y;
                }
                NetPoint(&pos, scr);
                uv.x = (((u16)scr[0] >> 4) - 1792.0f) / Screen.w;
                uv.y = ((((u16)scr[1] >> 4) - 1824.0f) / Screen.h - 0.0625f - 0.5f) * 0.875f + 0.5f;
                if (u->tex_no == 0x11) {
                    if (kind == 3) {
                        uv.x += power;
                        uv.y -= power;
                    }
                    if (j != 5 || i != 5) {
                        float len = i < 6 ? 5 - i : i - 5;
                        float len2 = len > 0.0f ? len - 1.0f : 0.0f;

                        uv.y += Vu0Sinf((move_count * 45.0f * (len2 * 0.3f + 1.0f) + len * 90.0f + len2 * 30.0f) * DEG_TO_RAD) * (power * 4.0f)
                            / (len + 1.0f) / (rate * 3.0f);
                    }
                } else if (u->tex_no == 0xE) {
                    if (kind == 3) {
                        uv.x -= power * 0.1f;
                    }
                    uv.x += (move_count & 1) == 0 ? -power * 0.5f : power * 0.5f;
                } else {
                    uv.x += fRand1_1() * (power * 0.1f);
                    uv.y += fRand1_1() * (power * 0.1f);
                }
                net_vtx[j * NET_NUM + i] = scr;
                float (*to)[2] = net_st;
                to[j * NET_NUM + i][0] = uv.x;
                to[j * NET_NUM + i][1] = uv.y;
            }
        }
    }

    int skip = 2;
    u64 prim = SCE_GS_PRIM;
    u32 num = 1 + 5 + NET_NUM * 2 * (NET_NUM - 1) * 2 + 1;
    AppendQuad(&u->otw, DMA_CNT(num), VIF_FLUSH, VIF_DIRECT(num));
    u64 rgbaq = SCE_GS_RGBAQ;
    AppendQuad(&u->otw, SCE_GIF_SET_TAG(5 + NET_NUM * 2 * (NET_NUM - 1) * 2 + 1, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&u->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    AppendQuad(&u->otw, alpha[u->field_0xb8], SCE_GS_ALPHA_1);
    AppendQuad(&u->otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 0, 0), prim);
    AppendQuad(&u->otw, SCE_GS_SET_RGBAQ(col.r, col.g, col.b, col.a, 0x3F800000), rgbaq);
    AppendQuad(&u->otw, SCE_GS_SET_CLAMP(2, 2, 0, 255, 0, 223), SCE_GS_CLAMP_1);
    for (int i = 0; i < NET_NUM - 1; i++) {
        for (int j = 0; j < NET_NUM * 2; j++) {
            int x = j >> 1;
            int y = i + (j & 1);

            scr = net_vtx[y * NET_NUM + x];
            float* from = net_st[y * NET_NUM + x];
            uv.x = from[0];
            uv.y = from[1];
            AppendST(&u->otw, uv.x, uv.y);
            if (skip > 0) {
                AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)scr[0], (u16)scr[1], scr[2]), SCE_GS_XYZ3);
                skip--;
            } else {
                AppendQuad(&u->otw, SCE_GS_SET_XYZ((u16)scr[0], (u16)scr[1], scr[2]), SCE_GS_XYZ2);
            }
        }
        skip = 2;
    }
    AppendQuad(&u->otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
}

void IdAllocBuffer()
{
}

void IdFreeBuffer()
{
}

IDSystem IdSys;
int IDSystem::m_wrap_mode;
Mtx IDSystem::m_scrn_mat;
