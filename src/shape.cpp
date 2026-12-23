#include "shape.h"
#include "libc.h"
#include "model.h"
#include "motion.h"
#include "vec.h"
#include "vu0math.h"

/* The start of a motion file */
struct SHAPE_HEAD {
    u16 max_frame;
    u8 track_num;
};

struct SHAPE_POINT {
    s16 x;
    s16 y;
    s16 z;
};

/* How far a point of the model goes in a shape */
struct SHAPE_MOVE {
    s16 x;
    s16 y;
    s16 z;
    s16 no;
};

struct SHAPE_ITEM {
    u32 offset;
    int num;
};

/* The shapes of a model. The offsets count from item. */
struct SHAPE_TABLE {
    u32 num;
    SHAPE_ITEM item[1];
};

/* The points of a model, a part of its file */
struct SHAPE_SOURCE {
    u32 field_0x00;
    u32 offset;
    u32 field_0x08;
    u16 num;
};

int ShapeSet(cModelInfo* info, short frame, u32 data, u32 flag)
{
    info->shape_frame = frame;
    info->shape_data = data;
    info->shape_flag = flag;
    if (flag & SHAPE_REVERSE) {
        info->shape_frame = ((SHAPE_HEAD*)data)->max_frame - 1;
    }
    return 0;
}

/* Every frame */
int ShapeMove(cModelInfo* info)
{
    if (info == NULL) {
        return 0;
    }
    for (cModelInfo* p = info; p; p = p->next_info) {
        if (p->shape_data) {
            SetOriginalShape(p);
            SetShape(p, p->shape_frame, p->shape_data);

            SHAPE_HEAD* head = (SHAPE_HEAD*)p->shape_data;
            if (p->shape_flag & SHAPE_REVERSE) {
                p->shape_frame--;
                if (p->shape_frame < 0) {
                    if (p->shape_flag & SHAPE_LOOP) {
                        p->shape_frame = 0;
                        p->shape_frame = head->max_frame - 1;
                    } else if (p->shape_flag & SHAPE_STOP) {
                        p->shape_frame++;
                    } else {
                        ShapeEnd(p);
                    }
                }
            } else {
                p->shape_frame++;
                if (p->shape_frame >= head->max_frame - 1) {
                    if (p->shape_flag & SHAPE_LOOP) {
                        p->shape_frame = 0;
                    } else if (p->shape_flag & SHAPE_STOP) {
                        p->shape_frame--;
                    } else {
                        ShapeEnd(p);
                    }
                }
            }
        }
    }
    return 1;
}

void ShapeEnd(cModelInfo* info)
{
    info->shape_frame = 0;
    info->shape_data = 0;
    SetOriginalShape(info);
}

void SetOriginalShape(cModelInfo* info)
{
    for (int i = 0; i < 5; i++) {
        memset(&info->shape[i], 0, sizeof(MODEL_SHAPE));
    }
}

void ClrShape(cModel* model)
{
    for (cModelInfo* info = model->model_info; info; info = info->next_info) {
        if (info->be_flag & INFO_BE_SHAPE) {
            info->shape_frame = 0;
            info->shape_data = 0;
            info->shape_flag = 0;
            SetOriginalShape(info);
        }
    }
}

/* Is the frame behind the end of the file? */
int SetShape(cModelInfo* info, float frame, u32 data)
{
    for (int i = 0; i < 5; i++) {
        if (info->shape[i].data == 0) {
            info->shape[i].frame = frame;
            info->shape[i].data = data;
            break;
        }
    }
    if (((SHAPE_HEAD*)data)->max_frame < frame) {
        return 1;
    }
    return 0;
}

/* Copies the points of the model. */
void ResetShape(cModelInfo* info, u32 to)
{
    cModelData* data = info->model_data;
    SHAPE_SOURCE* source = (SHAPE_SOURCE*)&data->uv_offset;

    memcpy((void*)to, (void*)((u32)data + source->offset), source->num * sizeof(SHAPE_MOVE));
}

/* Moves the points by the shapes that the motion file mixes at this frame. */
void CalculateShape_new(cModelInfo* info, float frame, u32 data, u32 point)
{
    MOTION_INFO motion;
    _HERMITE_SET hermite;
    float value[4];
    u16 key_no[3];
    Vec move;
    MOTION_INFO* mot = &motion;
    _HERMITE_SET* set = &hermite;
    u32 i;

    memset(mot, 0, sizeof(MOTION_INFO));
    mot->data = (void*)data;
    mot->max_frame = (float)(*(u16*)data & 0x3FFF) + 1.0f;
    mot->track_num = *(u8*)(data + 2);
    mot->track_type = (u16*)((u8*)data + 4);
    mot->track_kind = (u8*)data + (mot->track_num * 2 + 3);
    u32* key = (u32*)(mot->track_kind + mot->track_num);
    key = (u32*)(((u32)key + 3) & ~3);
    key++;
    if (key[0] < 0x100000) {
        for (i = 0; i < mot->track_num; i++) {
            key[i] += (u32)mot->data;
        }
    }
    mot->key = key;
    mot->state = 0;
    mot->flag = 0;
    mot->frame = frame;
    mot->hokan_num = 0;
    if (point == 0) {
        return;
    }

    cModelData* model = info->model_data;
    SHAPE_TABLE* table = (SHAPE_TABLE*)(model->shape_offset + (u32)model);
    u32 num = table->num;
    u32 item = (u32)table->item;
    set->frame = frame;
    set->max_frame = mot->max_frame;
    set->flag = 2;
    float rate = 1.0f / (1 << model->point_shift);
    float scale = 1 << model->point_shift;

    for (i = 0; i < mot->track_num; i++) {
        if (mot->track_type[(int)i - 1] >> 8 & 4) {
            set->type = (mot->track_type[i] & 0xFF) >> 4;
            set->key = mot->key[i];
            memset(key_no, 0, sizeof(key_no));
            HermiteInterpolation(set, value, key_no, false);
            float w = value[1];
            w /= 100.0f;
            if (info->shape_flag & SHAPE_WIDE) {
                w *= 1.37f;
            }
            if (w != 0.0f) {
                u32 no = mot->track_kind[i];
                if (no < num) {
                    SHAPE_ITEM* it = (SHAPE_ITEM*)(no * sizeof(SHAPE_ITEM) + item);
                    SHAPE_MOVE* p = (SHAPE_MOVE*)(it->offset + item);
                    int n = it->num;
                    for (int j = 0; j < n; j++, p++) {
                        SHAPE_MOVE* to = &((SHAPE_MOVE*)point)[p->no];
                        move.x = p->x * rate;
                        move.y = p->y * rate;
                        move.z = p->z * rate;
                        PSVECScale(&move, &move, w);
                        to->x += (s16)(move.x * scale);
                        to->y += (s16)(move.y * scale);
                        to->z += (s16)(move.z * scale);
                    }
                }
            }
        }
    }
}
