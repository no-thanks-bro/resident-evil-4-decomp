/* A model that a room moves from one place to another: doors, lifts, bridges. */
#ifndef SCE_OBJ_H
#define SCE_OBJ_H

#include "model.h"
#include "ps2mtx.h"
#include "types.h"
#include "vec.h"
#include "vu0math.h"

enum SCE_OBJ_FLAG {
    SCE_OBJ_NO_ANG = 0x1,        /* it does not turn */
    SCE_OBJ_NO_POS = 0x2,        /* it stays where it is */
    SCE_OBJ_PARTS_ANG = 0x4,     /* its first part turns, not the model */
    SCE_OBJ_VIBRATION = 0x8,
    SCE_OBJ_FALL_Y = 0x10        /* move3: it ends at a height */
};

#define SCE_OBJ_CHILD_MAX 4

class cSceObj {
public:
    u8 step;                              /* 0x00 */
    u8 reverse;                           /* 0x01: 1 = from the end to the start */
    u8 type;                              /* 0x02: which of the move functions */
    u8 flag;                              /* 0x03: SCE_OBJ_FLAG */
    cModel* model;                        /* 0x04 */
    cModel* child[SCE_OBJ_CHILD_MAX];     /* 0x08: models that go with it */
    u32 count;                            /* 0x18 */
    u32 time;                             /* 0x1C: of the whole way */
    u32 start_time;                       /* 0x20: of the part in which it gets faster */
    u32 mid_time;                         /* 0x24 */
    u32 end_time;                         /* 0x28: of the part in which it gets slower */
    Vec speed;                            /* 0x30 */
    Vec ang_speed;                        /* 0x40 */
    Vec org_pos;                          /* 0x50 */
    Vec org_ang;                          /* 0x60 */
    Vec move_pos;                         /* 0x70 */
    Vec move_ang;                         /* 0x80 */
    Vec dst_pos;                          /* 0x90 */
    Vec dst_ang;                          /* 0xA0 */
    Vec src_pos;                          /* 0xB0 */
    Vec src_ang;                          /* 0xC0 */
    Vec start_accel;                      /* 0xD0 */
    Vec end_accel;                        /* 0xE0 */
    Vec start_ang_accel;                  /* 0xF0 */
    Vec end_ang_accel;                    /* 0x100 */
    float start_rate;                     /* 0x110: parts of the time, 0 to 1 */
    float end_rate;                       /* 0x114 */
    float org_start_rate;                 /* 0x118 */
    float org_end_rate;                   /* 0x11C */
    u16 vib_start_time;                   /* 0x120 */
    u16 vib_end_time;                     /* 0x122 */
    float vib_start;                      /* 0x124 */
    float vib_mid;                        /* 0x128 */
    float vib_end;                        /* 0x12C */
    float bound;                          /* 0x130: how much speed is left when it hits the ground */
    /* size 0x140 */

    cSceObj()
    {
        step = 0;
        reverse = 0;
        type = 0;
        model = NULL;
        time = 0;
        start_time = 0;
        mid_time = 0;
        end_time = 0;
        speed.x = 0.0f;
        speed.y = 0.0f;
        speed.z = 0.0f;
        ang_speed.x = 0.0f;
        ang_speed.y = 0.0f;
        ang_speed.z = 0.0f;
        org_pos.x = 0.0f;
        org_pos.y = 0.0f;
        org_pos.z = 0.0f;
        org_ang.x = 0.0f;
        org_ang.y = 0.0f;
        org_ang.z = 0.0f;
        move_pos.x = 0.0f;
        move_pos.y = 0.0f;
        move_pos.z = 0.0f;
        move_ang.x = 0.0f;
        move_ang.y = 0.0f;
        move_ang.z = 0.0f;
        src_pos.x = 0.0f;
        src_pos.y = 0.0f;
        src_pos.z = 0.0f;
        dst_pos.x = 0.0f;
        dst_pos.y = 0.0f;
        dst_pos.z = 0.0f;
        src_ang.x = 0.0f;
        src_ang.y = 0.0f;
        src_ang.z = 0.0f;
        dst_ang.x = 0.0f;
        dst_ang.y = 0.0f;
        dst_ang.z = 0.0f;
        start_accel.x = 0.0f;
        start_accel.y = 0.0f;
        start_accel.z = 0.0f;
        end_accel.x = 0.0f;
        end_accel.y = 0.0f;
        end_accel.z = 0.0f;
        start_ang_accel.x = 0.0f;
        start_ang_accel.y = 0.0f;
        start_ang_accel.z = 0.0f;
        end_ang_accel.x = 0.0f;
        end_ang_accel.y = 0.0f;
        end_ang_accel.z = 0.0f;
        start_rate = 0.0f;
        end_rate = 0.0f;
        org_start_rate = 0.0f;
        org_end_rate = 0.0f;
        for (u32 i = 0; i < SCE_OBJ_CHILD_MAX; i++) {
            child[i] = NULL;
        }
    }

    /* This model goes with it. */
    void addChild(cModel* m)
    {
        if (m) {
            for (u32 i = 0; i < SCE_OBJ_CHILD_MAX; i++) {
                if (child[i] == NULL) {
                    child[i] = m;
                    break;
                }
            }
        }
    }
    void removeChild(cModel* m)
    {
        if (m) {
            for (u32 i = 0; i < SCE_OBJ_CHILD_MAX; i++) {
                if (child[i] == m) {
                    child[i] = NULL;
                    break;
                }
            }
        }
    }
    int move();
    int move1();
    int move2();
    int move3();
    void initMove1_pos(cModel* m, u32 frames, const tagVec& pos, float start, float end);
    void setMove1_pos(u32 frames, const tagVec& pos, float start, float end);
    void initMove1_ang(cModel* m, u32 frames, const tagVec& ang, float start, float end, u32 flags);
    void setMove1_ang(u32 frames, const tagVec& ang, float start, float end, u32 flags);
    void initMove1_all(cModel* m, u32 frames, const tagVec& pos, const tagVec& ang, float start, float end, u32 flags);
    void setMove1_all(u32 frames, const tagVec& pos, const tagVec& ang, float start, float end, u32 flags);
    void initMove3_y(cModel* m, const tagVec& spd, float accel, float height, float rate);
    void setMove3_y(const tagVec& spd, float accel, float height, float rate);
    void getVibrationValue(tagVec& pos, tagVec& ang);
    void setSrcDstPos();
    void setStartPos();
    void setEndPos();
    void setStart();
    void setReverse(bool on);
    void setVibration(u16 start_frames, u16 end_frames, float start, float mid, float end);

    /* Remembers where the model stands now. */
    void init(cModel* m, u32 flags)
    {
        if (m) {
            model = m;
            org_pos = m->pos;
            if (flags & SCE_OBJ_PARTS_ANG) {
                org_ang = m->parts->ang;
            } else {
                org_ang = m->ang;
            }
            model->be_flag |= 0x20;
        }
    }
    void addPos(const Vec& d)
    {
        if (flag & SCE_OBJ_NO_POS) {
            return;
        }
        if (!model) {
            return;
        }

        PSVECAdd(&model->pos, &d, &model->pos);
        model->setPos(model->pos);
        for (u32 i = 0; i < SCE_OBJ_CHILD_MAX; i++) {
            if (child[i]) {
                PSVECAdd(&child[i]->pos, &d, &child[i]->pos);
                child[i]->setPos(child[i]->pos);
            }
        }
    }
    void addAng(const Vec& d)
    {
        if (flag & SCE_OBJ_NO_ANG) {
            return;
        }
        if (!model) {
            return;
        }

        Vec ang;
        Vec old;

        if (flag & SCE_OBJ_PARTS_ANG) {
            old = model->parts->ang;
        } else {
            old = model->ang;
        }
        PSVECAdd(&old, &d, &ang);
        ang.x = LIMIT_ANGLE(ang.x);
        ang.y = LIMIT_ANGLE(ang.y);
        ang.z = LIMIT_ANGLE(ang.z);
        if (flag & SCE_OBJ_PARTS_ANG) {
            model->parts->ang = ang;
        } else {
            model->ang = ang;
        }
        model->matUpdate();
        for (u32 i = 0; i < SCE_OBJ_CHILD_MAX; i++) {
            if (child[i]) {
                Mtx mat;
                Vec v;

                if (flag & SCE_OBJ_PARTS_ANG) {
                    mat = model->parts->field_0x10;
                } else {
                    mat = model->field_0x10;
                }
                PSVECSubtract(&child[i]->pos, &model->pos, &v);
                PSMTXMultVec(mat, &v, &child[i]->pos);
            }
        }
    }
    void setModelPos(const Vec& pos)
    {
        if (model) {
            Vec d;

            PSVECSubtract(&pos, &model->pos, &d);
            addPos(d);
        }
    }
    void setModelAng(const Vec& ang)
    {
        if (model) {
            Vec d;

            if (flag & SCE_OBJ_PARTS_ANG) {
                PSVECSubtract(&ang, &model->parts->ang, &d);
            } else {
                PSVECSubtract(&ang, &model->ang, &d);
            }
            addAng(d);
        }
    }
};

#endif
