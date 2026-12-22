#include "cam_motion.h"
#include "camera.h"
#include "libc.h"
#include "motion.h"
#include "ps2mtx.h"

/* The start of a motion file. The track types and kinds and the table of the keys follow. */
struct MOTION_HEAD {
    u16 max_frame;
    u8 track_num;
};

enum {
    TRACK_POS,
    TRACK_TARGET,
    TRACK_ROLL,
    TRACK_FOVY
};

enum {
    MOTION_LOOP = 0x4,
    MOTION_STOP = 0x8
};

enum {
    MOTION_STATE_LOOP = 1,
    MOTION_STATE_END = 4
};

static int motionNextFrame(MOTION_INFO* info);

CameraMotion::CameraMotion(void* data, u16 no, u32 flag, float frame)
{
    MOTION_INFO* info = &motion;
    int i;

    memset(info, 0, sizeof(MOTION_INFO));
    info->data = data;
    info->max_frame = (float)(((MOTION_HEAD*)data)->max_frame & 0x3FFF) + 1.0f;
    info->track_num = ((MOTION_HEAD*)data)->track_num;
    info->track_type = (u8(*)[2])((u8*)data + 4);
    info->track_kind = (u8*)data + (info->track_num * 2 + 3);
    u32* key = (u32*)(info->track_kind + info->track_num);
    key = (u32*)(((u32)key + 3) & ~3);
    key++;
    if (key[0] < (u32)data) {
        for (i = 0; i < info->track_num; i++) {
            key[i] += (u32)info->data;
        }
    }
    info->key = key;
    for (i = 0; i < info->track_num; i++) {
        info->key_no[i][0] = info->key_no[i][1] = info->key_no[i][2] = 0;
    }
    info->field_0xde = no;
    info->flag = flag;
    info->frame = frame;
    info->state = 0;
    base = NULL;
    is_end = 0;
}

CameraMotion::~CameraMotion()
{
    memset(this, 9, sizeof(CameraMotion));
}

void CameraMotion::move()
{
    MOTION_INFO* info = &motion;
    _HERMITE_SET set;
    Vec new_pos;
    Vec new_target;
    _HERMITE_SET* hs = &set;
    Vec new_roll = { 0.0f, 0.0f, 0.0f };
    Vec new_fovy;

    hs->frame = info->frame;
    hs->max_frame = info->max_frame;
    hs->field_0x8 = 2;
    for (int i = 0; i < info->track_num; i++) {
        hs->type = info->track_type[i][0] >> 4;
        hs->key = info->key[i];
        switch (info->track_kind[i]) {
        case TRACK_POS:
            HermiteInterpolation(hs, &new_pos.x, info->key_no[i], false);
            break;
        case TRACK_TARGET:
            HermiteInterpolation(hs, &new_target.x, info->key_no[i], false);
            break;
        case TRACK_ROLL:
            HermiteInterpolation(hs, &new_roll.x, info->key_no[i], false);
            break;
        case TRACK_FOVY:
            HermiteInterpolation(hs, &new_fovy.x, info->key_no[i], false);
            break;
        }
    }
    pos = new_pos;
    target = new_target;
    roll = new_roll.y;
    fovy = new_fovy.y * 180.0f;
    fovy /= 3.14159265f;
    CameraSetOrientationRoll(this);
    if (base) {
        PSMTXMultVec(*base, &pos, &pos);
        PSMTXMultVec(*base, &target, &target);
        PSMTXMultVec(*base, &up, &up);
        CameraSetOrientationUp(this);
    }
    is_end = 0;
    if (motionNextFrame(&motion) == MOTION_STATE_END) {
        is_end = 1;
    }
}

static int motionNextFrame(MOTION_INFO* info)
{
    if (!(info->flag & MOTION_STOP)) {
        if (info->frame >= info->max_frame) {
            if (info->flag & MOTION_LOOP) {
                info->frame = 0.0f;
                info->state = MOTION_STATE_LOOP;
            } else {
                info->state = MOTION_STATE_END;
            }
        } else {
            info->frame += 1.0f;
        }
    }
    return info->state;
}
