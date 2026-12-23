#include "motion.h"
#include "model.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "eeregs.h"
#include "em.h"
#include "geometry.h"
#include "global.h"
#include "ik.h"
#include "libc.h"
#include "main.h"
#include "math.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "vu0math.h"
#include "vu0model.h"
#include "esp_sub.h"
#include "include_asm.h"

/* Moves the model with its parts by the way it has gone since the last time. */
void PartsWorldPosCalc(cModel* model)
{
    Vec d;

    PSVECSubtract(&model->pos, &model->motion.field_0x70, &d);
    f32 mag = PSVECMag(&d);
    model->field_0x10[3][0] += d.x;
    model->field_0x10[3][1] += d.y;
    model->field_0x10[3][2] += d.z;
    cParts* p = model->parts;
    if (mag == 0.0f) {
        return;
    }
    for (; p; p = p->next_parts) {
        PSVECAdd(&p->world, &d, &p->world);
        p->field_0x10[3][0] += d.x;
        p->field_0x10[3][1] += d.y;
        p->field_0x10[3][2] += d.z;
    }
    model->motion.field_0x70 = model->pos;
}

void MotionBlendOff(cModel* model)
{
    model->field_0x310 = NULL;
}

void MotionPause(cModel* model)
{
    model->motion.flag |= MOTION_STOP;
}

void MotionPlay(cModel* model)
{
    model->motion.flag &= ~MOTION_STOP;
}

/* Puts all parts back to where they are without a motion. */
void MotionClear(cModel* model, u32 flag)
{
    MOTION_INFO* info = &model->motion;

    for (cParts* p = model->parts; p; p = p->next_parts) {
        Mtx inv;
        Mtx m;
        if (model != p->parent) {
            PSMTXInverse(p->field_0x120, inv);
            PSMTXConcat(((cParts*)p->parent)->field_0x120, inv, m);
        } else {
            PSMTXInverse(p->field_0x120, m);
        }
        p->pos.x = m[3][0];
        p->pos.y = m[3][1];
        p->pos.z = m[3][2];
        p->ang.x = 0.0f;
        p->ang.y = 0.0f;
        p->ang.z = 0.0f;
        if (!(flag & 1)) {
            p->sca.x = 1.0f;
            p->sca.y = 1.0f;
            p->sca.z = 1.0f;
        }
        p->field_0x114 &= ~0x4;
        p->field_0x114 &= ~0x100;
        p->field_0x114 &= ~0x10;
        p->field_0x114 &= ~0x200;
    }
    if (info->field_0xe4) {
        for (int i = 0; i < 5; i++) {
            info->field_0xe4->track[i] = 0xFF;
        }
        info->field_0xe4->type = 0;
        for (int i = 0; i < 5; i++) {
            memset(&info->field_0xe4->value[i], 0, sizeof(Vec));
        }
    }
    model->motion.data = NULL;
}

/* Starts a motion: at a frame, and out of the pose of now in some frames. */
void MotionSetCore(cModel* model, MOTION_INFO* info, void* data, void* seq, u8 hokan, u16 flag, u16 frame)
{
    _HERMITE_SET hermite;
    u16 pos_key[3];
    u16 ang_key[3];
    Vec first;
    Vec last;
    Vec cam_value;
    _HERMITE_SET* set = &hermite;
    int i;

    memset(pos_key, 0, sizeof(pos_key));
    memset(ang_key, 0, sizeof(ang_key));
    if (!(info->state & 0x20000000)) {
        model->field_0x310 = NULL;
    }
    info->pos = info->old_pos = vecZero;
    info->loop_pos = vecZero;
    info->ang = info->old_ang = vecZero;
    info->loop_ang = vecZero;
    info->data = data;
    info->flag = flag;
    info->field_0xbe = 0;
    info->state &= 0x7FFFFFFF;
    info->state |= 0x4000000;
    if (data == NULL) {
        return;
    }

    if (seq == NULL) {
        info->seq = NULL;
        info->field_0xdc = *(u16*)data & 0x3FFF;
        if (!(flag & MOTION_LOOP)) {
            info->field_0xdc++;
        }
        if (frame >= info->field_0xdc) {
            frame = info->field_0xdc - 1;
        }
        info->field_0xd4 = frame;
        info->next_seq.field_0x0 = info->next_seq.se_no = 0;
        info->now_seq.field_0x0 = info->now_seq.se_no = 0;
        info->old_seq.field_0x0 = info->old_seq.se_no = 0;
    } else {
        info->seq = (MOTION_SEQ*)((u8*)seq + 4);
        info->field_0xdc = *(u16*)seq;
        if (frame >= info->field_0xdc) {
            frame = info->field_0xdc - 1;
        }
        info->field_0xd4 = frame;
        if (((u8*)seq)[2] & 1) {
            info->flag = flag | MOTION_SEQ_BACK;
        } else {
            info->flag = flag & ~MOTION_SEQ_BACK;
        }
    }
    if (info->seq == NULL) {
        info->now_seq.frame = info->next_seq.frame = info->field_0xd4 * 64.0f;
    } else {
        info->next_seq = info->now_seq = info->old_seq = info->seq[(u16)info->field_0xd4];
        info->old_seq.field_0x0 = info->old_seq.se_no = 0;
    }

    info->max_frame = *(u16*)info->data;
    info->track_num = ((u8*)info->data)[2];
    info->track_type = (u16*)((u8*)info->data + 4);
    info->track_kind = (u8*)info->data + (info->track_num * 2 + 3);
    if (!(info->state & 0x10000000)) {
        IKInit(model, info);
    }
    u32* key = (u32*)(info->track_kind + info->track_num);
    key = (u32*)(((u32)key + 3) & ~3);
    key++;
    if (key[0] < 0x100000) {
        for (i = 0; i < info->track_num; i++) {
            key[i] += (u32)info->data;
        }
    }
    info->key = key;
    info->ang_track = 0xFFFF;
    info->pos_track = 0xFFFF;
    if (info->field_0xe4) {
        for (i = 0; i < 5; i++) {
            info->field_0xe4->track[i] = 0xFF;
        }
        info->field_0xe4->type = 0;
        for (i = 0; i < 5; i++) {
            memset(&info->field_0xe4->value[i], 0, sizeof(Vec));
        }
    }

    for (i = 0; i < info->track_num; i++) {
        int kind = info->track_type[i - 1] >> 8;
        u8 root = info->track_type[i] & 0xF;
        if (kind == 1) {
            info->pos_track = i;
        } else if (kind == 0x40) {
            info->ang_track = i;
        } else if (info->field_0xe4) {
            if ((root == 6 || root == 7) && !(info->flag & MOTION_NO_CAMERA)) {
                if (root == 6) {
                    info->field_0xe4->type = 1;
                } else if (root == 7) {
                    info->field_0xe4->type = 2;
                }
                int no = info->track_kind[i];
                if (kind == 4) {
                    if (no == 0) {
                        info->field_0xe4->track[0] = i;
                    } else if (no == 1) {
                        info->field_0xe4->track[1] = i;
                    } else if (no == 4) {
                        info->field_0xe4->track[4] = i;
                    }
                } else if (kind == 2) {
                    if (no == 2) {
                        info->field_0xe4->track[2] = i;
                    } else if (no == 3) {
                        info->field_0xe4->track[3] = i;
                    }
                }
            }
        }
    }

    cParts* p;
    for (p = model->parts; p; p = p->next_parts) {
        if (!(p->field_0x114 & 0x4000000)) {
            memset(p->ang_key, 0, sizeof(p->ang_key));
            memset(p->pos_key, 0, sizeof(p->pos_key));
            memset(p->sca_key, 0, sizeof(p->sca_key));
            memset(p->blend_ang_key, 0, sizeof(p->blend_ang_key));
            memset(p->blend_pos_key, 0, sizeof(p->blend_pos_key));
            memset(p->blend_sca_key, 0, sizeof(p->blend_sca_key));
        }
    }
    info->key_no[0][0] = info->key_no[0][1] = info->key_no[0][2] = 0;
    info->key_no[1][0] = info->key_no[1][1] = info->key_no[1][2] = 0;
    info->key_no[2][0] = info->key_no[2][1] = info->key_no[2][2] = 0;
    info->key_no[3][0] = info->key_no[3][1] = info->key_no[3][2] = 0;
    if (info->field_0xe4) {
        memset(info->field_0xe4->key_no[0], 0, sizeof(info->field_0xe4->key_no[0]));
        memset(info->field_0xe4->key_no[1], 0, sizeof(info->field_0xe4->key_no[1]));
        memset(info->field_0xe4->key_no[2], 0, sizeof(info->field_0xe4->key_no[2]));
        memset(info->field_0xe4->key_no[3], 0, sizeof(info->field_0xe4->key_no[3]));
        memset(info->field_0xe4->key_no[4], 0, sizeof(info->field_0xe4->key_no[4]));
    }

    if (hokan) {
        info->hokan_count = info->field_0xde = hokan;
        for (p = model->parts; p; p = p->next_parts) {
            PSMTXCopy(p->field_0x50, p->old_mtx);
        }
    } else {
        info->hokan_count = info->field_0xde = 0;
    }
    info->field_0xbe = 0;

    /* where the motion was one frame before */
    int prev;
    if (info->flag & MOTION_BACK) {
        prev = frame + 1;
        if (prev >= info->field_0xdc) {
            prev = info->field_0xdc - 1;
        }
    } else {
        prev = frame - 1;
        if (prev < 0) {
            prev = 0;
        }
    }
    set->max_frame = info->max_frame;
    set->field_0x8 = 0;
    if (info->flag & MOTION_BACK) {
        if (info->flag & MOTION_SEQ_BACK) {
            set->field_0x8 = 0;
        } else {
            set->field_0x8 = 2;
        }
    } else {
        if (info->flag & MOTION_SEQ_BACK) {
            set->field_0x8 = 2;
        } else {
            set->field_0x8 = 0;
        }
    }
    if (info->seq == NULL) {
        info->frame = prev;
    } else {
        info->frame = (info->seq[prev].frame >> 6) + (info->seq[prev].frame & 0x3F) * (1.0f / 640.0f);
    }
    info->now_frame = info->frame;
    info->old_frame = info->frame;
    set->frame = info->frame;
    if (info->pos_track != 0xFFFF) {
        set->type = (info->track_type[info->pos_track] & 0xFF) >> 4;
        set->key = info->key[info->pos_track];
        HermiteInterpolation(set, &info->pos.x, pos_key, false);
        info->old_pos = info->pos;
    }
    if (info->ang_track != 0xFFFF) {
        set->type = (info->track_type[info->ang_track] & 0xFF) >> 4;
        set->key = info->key[info->ang_track];
        HermiteInterpolation(set, &info->ang.x, ang_key, false);
        info->old_ang = info->ang;
    }
    if (info->pos_track != 0xFFFF) {
        set->frame = 0.0f;
        set->type = (info->track_type[info->pos_track] & 0xFF) >> 4;
        set->key = info->key[info->pos_track];
        HermiteInterpolation(set, &first.x, pos_key, false);
        set->frame = info->max_frame;
        set->field_0x8 |= 2;
        HermiteInterpolation(set, &last.x, pos_key, false);
        PSVECSubtract(&last, &first, &info->loop_pos);
    }
    if (info->ang_track != 0xFFFF) {
        set->frame = 0.0f;
        set->type = (info->track_type[info->ang_track] & 0xFF) >> 4;
        set->key = info->key[info->ang_track];
        HermiteInterpolation(set, &first.x, ang_key, false);
        set->frame = info->max_frame;
        set->field_0x8 |= 2;
        HermiteInterpolation(set, &last.x, ang_key, false);
        PSVECSubtract(&last, &first, &info->loop_ang);
        VecRadLimit(&info->loop_ang.x);
    }

    ATTACH_CAMERA* cam = info->field_0xe4;
    if (cam) {
        if (cam->type) {
            if (cam->track[4] != 0xFF) {
                set->frame = 0.0f;
                set->type = (info->track_type[cam->track[4]] & 0xFF) >> 4;
                set->key = info->key[cam->track[4]];
                HermiteInterpolation(set, &cam_value.x, pos_key, false);
                cam->field_0xc4 = 0;
            } else {
                cam->field_0xc4 = 0;
            }
            if (cam->type == 1) {
                cam->base = &model->field_0x10;
            } else if (cam->type == 2) {
                cam->mtx = model->field_0x10;
                cam->base = &cam->mtx;
            }
        }
        if (info->field_0xe4) {
            if (info->field_0xe4->type) {
                CamCtrl.registAttachCamera(info->field_0xe4, model);
            } else {
                CamCtrl.deleteAttachCamera(info->field_0xe4, model);
            }
        }
    }
}

extern f32 g_cam_circle_dist; /* a model nearer to the camera than this is always moved */
extern f32 g_cam_front_dist;  /* models farther in front of the camera than this move in the simple way */
extern f32 cam_model_height;  /* the radius of a model for the test whether the camera sees it */
extern u32 blend_marked;

/* A part between two others: how far from the second to the first, in percent */
struct MOTION_MIX {
    u16 no;
    u16 from;
    u16 to;
    u16 ratio;
};

struct MOTION_MIX_TABLE {
    int num;
    MOTION_MIX mix[1];
};

/* Moves the model and its parts by its motion, and by the one that is mixed in. */
int MotionMove(cModel* model, CAMERA* camera)
{
    int visible = true;
    bool scaled = false;
    f32 ratio;
    Vec speed;
    Vec ang_speed;
    Vec blend_speed;
    Vec blend_ang;

    if (model->field_0x310) {
        model->field_0x310->field_0xd8 = model->motion.field_0xd8;
    }
    MOTION_INFO* info = &model->motion;
    if (model->motion.flag & 1) {
        MotionGetSpeed(model, info, 0, &speed, &ang_speed);
        if (model->field_0x310) {
            model->field_0x310->state |= 0x8000000;
            ratio = model->field_0x310->blend_ratio;
            if (!(model->field_0x310->state & 0x80000000)) {
                if (ratio != 0.0f) {
                    model->field_0x310->hokan_count = 0;
                    MotionGetSpeed(model, model->field_0x310, 0, &blend_speed, &blend_ang);
                    f32 rest = 1.0f - ratio;
                    VecLinearCombination(blend_speed, ratio, speed, rest, speed);
                    VecLinearCombination(blend_ang, ratio, ang_speed, rest, ang_speed);
                }
            } else {
                if (ratio != 0.0f) {
                    model->field_0x310->hokan_count = 0;
                    MotionGetSpeed(model, model->field_0x310, 0, &blend_speed, &blend_ang);
                    f32 rest = 1.0f;
                    VecLinearCombination(blend_speed, ratio, speed, rest, speed);
                    VecLinearCombination(blend_ang, ratio, ang_speed, rest, ang_speed);
                }
            }
        }
        MotionAddSpeed(model, info, &speed, &ang_speed);
        model->motion.state &= ~0x400000;
        if (!(pG->status_flag[0] & 0x8000)) {
            if (!(pG->status_flag[0] & 0x1000)) {
                if (model->motion.state & 0x2000000) {
                    tagGEOM_HEXAHEDRON* frustum = CameraViewFrustumPtr(&pG->camera);
                    tagGEOM_SPHERE sphere;
                    sphere.pos = model->pos;
                    sphere.radius = cam_model_height;
                    sphere.pos.y += cam_model_height;
                    if (PSVECDistance(&pG->camera.pos, &model->pos) < g_cam_circle_dist) {
                        visible = true;
                    } else if (pPL->r_no[0] == 0 && pPL->r_no[1] == 5) {
                        Vec v;
                        visible = false;
                        PSMTXMultVec(pG->camera.view, &model->pos, &v);
                        if (v.z < 0.0f) {
                            visible = true;
                        }
                    } else {
                        visible = collision_sphere_hexahedron(&sphere, frustum);
                    }
                }
                if (model->motion.state & 0x200000) {
                    Vec v;
                    PSMTXMultVec(pG->camera.view, &model->pos, &v);
                    if (v.z < -g_cam_front_dist) {
                        model->motion.state |= 0x400000;
                    }
                }
                if (pPL != model) {
                    if (pG->room_no >= 0x400 && pG->room_no <= 0x404) {
                        model->motion.state |= 0x400000;
                    }
                }
            }
        }
    }
    MotionMoveCore(model, info, NULL);
    MotionSequenceCtrl(info);
    if (visible == true) {
        model->partsMatCalc();
        if (model->motion.state & 0x100000) {
            model->motion.hokan_count = 0;
        }
        model->motion.state &= ~0x100000;
    } else {
        model->motion.state |= 0x100000;
        goto end;
    }
    {
        cParts* p;
        model->motion.flag &= ~0x2000;
        if (model->field_0x310) {
            model->field_0x310->state |= 0x8000000;
            ratio = model->field_0x310->blend_ratio;
            if (!(model->field_0x310->state & 0x80000000)) {
                if (ratio != 0.0f) {
                    for (p = model->parts; p; p = p->next_parts) {
                        if (!(p->field_0x114 & 0x3000000)) {
                            SavePoseM(p);
                        }
                    }
                    MotionMoveCore(model, model->field_0x310, NULL);
                    MotionSequenceCtrl(model->field_0x310);
                    model->matBlend(model->field_0x310->blend_ratio, 0);
                } else {
                    MotionSequenceCtrl(model->field_0x310);
                }
            } else {
                if (ratio != 0.0f) {
                    for (p = model->parts; p; p = p->next_parts) {
                        if (!(p->field_0x114 & 0x3000000)) {
                            SavePoseM(p);
                        }
                    }
                    model->motion.flag |= 0x2000;
                    for (p = model->parts; p; p = p->next_parts) {
                        if (!(p->field_0x114 & 0x3000000)) {
                            ClearPose(p);
                        }
                    }
                    MotionMoveCore(model, model->field_0x310, NULL);
                    MotionSequenceCtrl(model->field_0x310);
                    for (p = model->parts; p; p = p->next_parts) {
                        if (!(p->field_0x114 & 0x3000000)) {
                            AddPose(p);
                        }
                    }
                    model->matBlend(model->field_0x310->blend_ratio, blend_marked);
                } else {
                    MotionSequenceCtrl(model->field_0x310);
                }
            }
        }

        /* the parts are led to their places without the size of the model */
        {
            Mtx inverse;
            Mtx unscaled;
            if ((model->sca.x != 0.0f || model->sca.y != 0.0f || model->sca.z != 0.0f) && (model->sca.x != 1.0f || model->sca.y != 1.0f || model->sca.z != 1.0f)) {
                PSMTXScale(inverse, 1.0f / model->sca.x, 1.0f / model->sca.y, 1.0f / model->sca.z);
                scaled = true;
                unscaled = model->field_0x10;
            }
            if (scaled) {
                PSMTXConcat(model->field_0x10, inverse, inverse);
                model->field_0x10 = inverse;
            }
            model->partsWorldCalc();
            InverseKinematics((cEm*)model, 1);
            if (scaled) {
                model->field_0x10 = unscaled;
            }
            if (scaled || (model->motion.state & 0x800000)) {
                model->partsWorldCalc();
            }
        }
        if (model->motion.hokan_count) {
            MotionHokan(model, info);
            model->partsWorldCalc();
        }

        MOTION_MIX_TABLE* table = (MOTION_MIX_TABLE*)model->field_0x318;
        if (table) {
            u16* data = (u16*)table->mix;
            int num = table->num;
            for (int i = 0; i < num; i++) {
                cParts* part = model->getPartsPtr(*data++);
                cParts* from = model->getPartsPtr(*data++);
                cParts* to = model->getPartsPtr(*data++);
                f32 rate = *data++ / 100.0f;
                if (part->field_0x114 & 0x10000) {
                    part->field_0x114 &= ~0x10000;
                } else {
                    Mtx from_rot;
                    Mtx to_rot;
                    Quaternion from_quat;
                    Quaternion to_quat;
                    Quaternion quat;
                    Mtx rot;
                    Mtx inv;
                    part->field_0x114 &= ~0x10000000;
                    PSMTXIdentity(from_rot);
                    from_rot[0][0] = from->field_0x10[0][0];
                    from_rot[0][1] = from->field_0x10[0][1];
                    from_rot[0][2] = from->field_0x10[0][2];
                    from_rot[1][0] = from->field_0x10[1][0];
                    from_rot[1][1] = from->field_0x10[1][1];
                    from_rot[1][2] = from->field_0x10[1][2];
                    from_rot[2][0] = from->field_0x10[2][0];
                    from_rot[2][1] = from->field_0x10[2][1];
                    from_rot[2][2] = from->field_0x10[2][2];
                    C_QUATMtx(&from_quat, from_rot);
                    PSMTXIdentity(to_rot);
                    to_rot[0][0] = to->field_0x10[0][0];
                    to_rot[0][1] = to->field_0x10[0][1];
                    to_rot[0][2] = to->field_0x10[0][2];
                    to_rot[1][0] = to->field_0x10[1][0];
                    to_rot[1][1] = to->field_0x10[1][1];
                    to_rot[1][2] = to->field_0x10[1][2];
                    to_rot[2][0] = to->field_0x10[2][0];
                    to_rot[2][1] = to->field_0x10[2][1];
                    to_rot[2][2] = to->field_0x10[2][2];
                    C_QUATMtx(&to_quat, to_rot);
                    C_QUATSlerp(&to_quat, &from_quat, &quat, rate);
                    PSMTXQuat(rot, &quat);
                    part->field_0x10[0][0] = rot[0][0];
                    part->field_0x10[0][1] = rot[0][1];
                    part->field_0x10[0][2] = rot[0][2];
                    part->field_0x10[1][0] = rot[1][0];
                    part->field_0x10[1][1] = rot[1][1];
                    part->field_0x10[1][2] = rot[1][2];
                    part->field_0x10[2][0] = rot[2][0];
                    part->field_0x10[2][1] = rot[2][1];
                    part->field_0x10[2][2] = rot[2][2];
                    part->field_0xf0.x = to->field_0xf0.x * (1.0f - rate) + from->field_0xf0.x * rate;
                    part->field_0xf0.y = to->field_0xf0.y * (1.0f - rate) + from->field_0xf0.y * rate;
                    part->field_0xf0.z = to->field_0xf0.z * (1.0f - rate) + from->field_0xf0.z * rate;
                    ScaleMatrix(part->field_0x10, part->field_0xf0);
                    EspMTXInverse(&part->parent->field_0x10, &inv);
                    PSMTXConcat(inv, part->field_0x10, part->field_0x50);
                }
            }
        }
    }
end:
    model->ang.y = LIMIT_ANGLE(model->ang.y);
    return model->motion.field_0xbe;
}

/* Moves the parts by a motion that is not the model's own. */
int MotionMoveSub(cModel* model, MOTION_INFO* info)
{
    MotionMoveCore(model, info, NULL);
    MotionSequenceCtrl(info);
    if (info->hokan_count) {
        MotionHokan(model, info);
    }
    return info->field_0xbe;
}

/* Puts the parts to where they are at the frame of now. */
void MotionMoveCore(cModel* model, MOTION_INFO* info, CAMERA* camera)
{
    _HERMITE_SET hermite;
    _HERMITE_SET* set = &hermite;
    int track_num = info->track_num;
    s16* mirror = (s16*)model->field_0x314;

    int i = 0;

    if (info->data == NULL) {
        return;
    }
    bool linear = false;
    if (model->motion.state & 0x400000) {
        linear = true;
    }
    if (!(info->flag & 0x8000)) {
        info->frame = (info->next_seq.frame >> 6) + (info->next_seq.frame & 0x3F) * (1.0f / 64.0f);
    } else {
        info->frame = info->field_0xd4;
    }
    info->old_frame = info->now_frame;
    info->now_frame = info->frame;
    set->frame = info->frame;
    set->max_frame = info->max_frame;
    set->field_0x8 = 0;
    if ((info->flag & MOTION_LOOP) && info->seq == NULL) {
        set->field_0x8 = 4;
    }
    if (info->flag & MOTION_BACK) {
        if (info->flag & MOTION_SEQ_BACK) {
            set->field_0x8 &= ~2;
        } else {
            set->field_0x8 |= 2;
        }
    } else {
        if (info->flag & MOTION_SEQ_BACK) {
            set->field_0x8 |= 2;
        } else {
            set->field_0x8 &= ~2;
        }
    }
    if (!(info->state & 0x40000000)) {
        RotMatrix(model->field_0x10, model->ang);
        TransMatrix(model->field_0x10, model->pos);
        ScaleMatrix(model->field_0x10, model->sca);
    }

    bool blend = false;
    if (info->state & 0x8000000) {
        blend = true;
    }
    info->state &= ~0x4000000;
    ATTACH_CAMERA* cam = NULL;
    if (info->field_0xe4 && info->field_0xe4->type) {
        cam = info->field_0xe4;
    }
    if ((info->flag & MOTION_MIRROR) && mirror == NULL) {
        info->flag &= ~MOTION_MIRROR;
    }

    do {
        u8 root = info->track_type[i] & 0xF;
        int no = info->track_kind[i];
        int kind = info->track_type[i - 1] >> 8;
        if (root == 6 || root == 7) {
            if (cam == NULL) {
                continue;
            }
            set->type = (info->track_type[i] & 0xFF) >> 4;
            set->key = info->key[i];
            if (i == cam->track[0]) {
                HermiteInterpolation(set, &cam->value[0].x, cam->key_no[0], linear);
                if (info->flag & MOTION_MIRROR) {
                    cam->value[0].x = -cam->value[0].x;
                }
            } else if (i == cam->track[1]) {
                HermiteInterpolation(set, &cam->value[1].x, cam->key_no[1], linear);
                if (info->flag & MOTION_MIRROR) {
                    cam->value[1].x = -cam->value[1].x;
                }
            } else if (i == cam->track[2]) {
                HermiteInterpolation(set, &cam->value[2].x, cam->key_no[2], linear);
                if (info->flag & MOTION_MIRROR) {
                    cam->value[2].y = -cam->value[2].y;
                }
            } else if (i == cam->track[3]) {
                HermiteInterpolation(set, &cam->value[3].x, cam->key_no[3], linear);
            } else if (i == cam->track[4]) {
                HermiteInterpolation(set, &cam->value[4].x, cam->key_no[4], linear);
                cam->field_0xc4 = cam->value[4].y / 100.0f;
            }
        } else {
            if (info->flag & MOTION_MIRROR) {
                if ((u16)mirror[no] != 0xFFFF) {
                    no = mirror[no];
                }
            }
            cParts* p = model->getPartsPtr(no);
            if (p == NULL) {
                continue;
            }
            if (p->field_0x114 & 0x20000000) {
                continue;
            }
            p->field_0x114 |= 0x10010000;
            if (info->state & 0x80000000) {
                p->field_0x114 |= 0x80000000;
            }
            set->type = (info->track_type[i] & 0xFF) >> 4;
            set->key = info->key[i];
            if (p->field_0x114 & 0x4000000) {
                set->field_0x8 |= 8;
            } else {
                set->field_0x8 &= ~8;
            }
            if (kind & 2) {
                HermiteInterpolation(set, &p->ang.x, blend ? p->blend_ang_key : p->ang_key, linear);
                VecRadLimit(&p->ang.x);
                if (info->flag & MOTION_MIRROR) {
                    p->ang.y = -p->ang.y;
                    p->ang.z = -p->ang.z;
                }
            } else if (kind & 4) {
                HermiteInterpolation(set, &p->pos.x, blend ? p->blend_pos_key : p->pos_key, linear);
                if (info->flag & MOTION_MIRROR) {
                    p->pos.x = -p->pos.x;
                }
            } else if (kind & 8) {
                HermiteInterpolation(set, &p->sca.x, blend ? p->blend_sca_key : p->sca_key, linear);
            } else if (kind & 0x30) {
                HermiteInterpolation(set, &p->ang.x, blend ? p->blend_ang_key : p->ang_key, linear);
                VecRadLimit(&p->ang.x);
                if (info->flag & MOTION_MIRROR) {
                    p->ang.y = -p->ang.y;
                    p->ang.z = -p->ang.z;
                }
            }
        }
    } while (++i < track_num);
}

inline bool isHumanSize(int id)
{
    if (id >= 0x10 && id <= 0x20) {
        return true;
    }
    return false;
}

/* Whether the parts of this model may have a size of their own */
static bool isScaleModel(cModel* model)
{
    if (model->field_0x156) {
        return true;
    }
    return !isHumanSize(model->id);
}

extern f32 sca_same;    /* 2e-05 */
extern f32 sca_inverse; /* 0.1 */

inline bool isSameSize(f32 x)
{
    bool ret = false;
    f32 limit = sca_same;
    if (ABSF(1.0f - x) < limit) {
        ret = true;
    }
    return ret;
}

inline bool isInverseSize(f32 x)
{
    bool ret = false;
    f32 limit = sca_inverse;
    if (ABSF(1.0f - x) < limit) {
        ret = true;
    }
    return ret;
}

/* Goes over from the pose before into the motion, for as many frames as were given. */
void MotionHokan(cModel* model, MOTION_INFO* info)
{
    Vec pos;
    Quaternion old_quat;
    Quaternion now_quat;
    Quaternion quat;
    Mtx old_rot;
    Mtx now_rot;
    Vec x;
    Vec y;
    Vec z;
    bool is_scale = isScaleModel(model);

    info->hokan_count--;
    f32 rate = info->field_0xde - info->hokan_count;
    rate /= info->field_0xde;
    f32 rest = 1.0f - rate;
    cParts* p = model->parts;
    while (p) {
        if (!(model->motion.flag & 0x2000)) {
            if (!(p->field_0x114 & 0x10000000)) {
                p = p->next_parts;
                continue;
            }
            p->field_0x114 &= ~0x10000000;
        } else {
            if (!(p->field_0x114 & 0x80000000)) {
                p = p->next_parts;
                continue;
            }
        }
        pos.x = p->old_mtx[3][0] * rest + p->field_0x50[3][0] * rate;
        pos.y = p->old_mtx[3][1] * rest + p->field_0x50[3][1] * rate;
        pos.z = p->old_mtx[3][2] * rest + p->field_0x50[3][2] * rate;

        x.x = p->old_mtx[0][0];
        x.y = p->old_mtx[0][1];
        x.z = p->old_mtx[0][2];
        y.x = p->old_mtx[1][0];
        y.y = p->old_mtx[1][1];
        y.z = p->old_mtx[1][2];
        z.x = p->old_mtx[2][0];
        z.y = p->old_mtx[2][1];
        z.z = p->old_mtx[2][2];
        f32 old_x = PSVECMag(&x);
        f32 old_y = PSVECMag(&y);
        f32 old_z = PSVECMag(&z);
        if (old_x != 0.0f) {
            PSVECScale(&x, &x, 1.0f / old_x);
        }
        if (old_y != 0.0f) {
            PSVECScale(&y, &y, 1.0f / old_y);
        }
        if (old_z != 0.0f) {
            PSVECScale(&z, &z, 1.0f / old_z);
        }
        old_rot[0][0] = x.x;
        old_rot[0][1] = x.y;
        old_rot[0][2] = x.z;
        old_rot[1][0] = y.x;
        old_rot[1][1] = y.y;
        old_rot[1][2] = y.z;
        old_rot[2][0] = z.x;
        old_rot[2][1] = z.y;
        old_rot[2][2] = z.z;

        x.x = p->field_0x50[0][0];
        x.y = p->field_0x50[0][1];
        x.z = p->field_0x50[0][2];
        y.x = p->field_0x50[1][0];
        y.y = p->field_0x50[1][1];
        y.z = p->field_0x50[1][2];
        z.x = p->field_0x50[2][0];
        z.y = p->field_0x50[2][1];
        z.z = p->field_0x50[2][2];
        f32 now_x = PSVECMag(&x);
        f32 now_y = PSVECMag(&y);
        f32 now_z = PSVECMag(&z);
        if (now_x != 0.0f) {
            PSVECScale(&x, &x, 1.0f / now_x);
        }
        if (now_y != 0.0f) {
            PSVECScale(&y, &y, 1.0f / now_y);
        }
        if (now_z != 0.0f) {
            PSVECScale(&z, &z, 1.0f / now_z);
        }
        now_rot[0][0] = x.x;
        now_rot[0][1] = x.y;
        now_rot[0][2] = x.z;
        now_rot[1][0] = y.x;
        now_rot[1][1] = y.y;
        now_rot[1][2] = y.z;
        now_rot[2][0] = z.x;
        now_rot[2][1] = z.y;
        now_rot[2][2] = z.z;

        C_QUATMtx(&old_quat, old_rot);
        C_QUATMtx(&now_quat, now_rot);
        C_QUATSlerp(&old_quat, &now_quat, &quat, rate);
        PSMTXQuat(p->field_0x50, &quat);

        /* a part that takes the size of its parent back */
        if (is_scale) {
            if (!(isSameSize(p->sca.x) && isSameSize(p->sca.y) && isSameSize(p->sca.z))) {
                cCoord* parent = p->parent;
                if (isInverseSize(parent->field_0xf0.x * p->sca.x) &&
                    isInverseSize(parent->field_0xf0.y * p->sca.y) &&
                    isInverseSize(parent->field_0xf0.z * p->sca.z)) {
                    p->field_0x114 |= 0x20000;
                }
            }
        } else {
            p->field_0x114 &= ~0x20000;
        }

        f32 sca_x;
        f32 sca_y;
        f32 sca_z;
        if (p->field_0x114 & 0x20000) {
            sca_x = 1.0f / p->parent->sca.x;
            sca_y = 1.0f / p->parent->sca.y;
            sca_z = 1.0f / p->parent->sca.z;
        } else if (info->state & 0x80000) {
            sca_x = now_x;
            sca_y = now_y;
            sca_z = now_z;
        } else {
            sca_x = old_x * rest + now_x * rate;
            sca_y = old_y * rest + now_y * rate;
            sca_z = old_z * rest + now_z * rate;
        }
        p->field_0x114 &= ~0x20000;
        p->field_0x50[0][0] *= sca_x;
        p->field_0x50[0][1] *= sca_x;
        p->field_0x50[0][2] *= sca_x;
        p->field_0x50[1][0] *= sca_y;
        p->field_0x50[1][1] *= sca_y;
        p->field_0x50[1][2] *= sca_y;
        p->field_0x50[2][0] *= sca_z;
        p->field_0x50[2][1] *= sca_z;
        p->field_0x50[2][2] *= sca_z;
        p->field_0xf0 = p->sca;
        p->sca.x = sca_x;
        p->sca.y = sca_y;
        p->sca.z = sca_z;
        TransMatrix(p->field_0x50, pos);
        PSMTXCopy(p->field_0x50, p->old_mtx);
        p = p->next_parts;
    }
}

/* The way and the turn of the model since the last frame. */
void MotionGetSpeed(cModel* model, MOTION_INFO* info, u8 flag, tagVec* speed, tagVec* ang_speed)
{
    _HERMITE_SET hermite;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    _HERMITE_SET* set = &hermite;

    set->field_0x8 = 0;
    info->frame = (info->next_seq.frame >> 6) + (info->next_seq.frame & 0x3F) * (1.0f / 64.0f);
    info->old_ang = info->ang;
    info->old_pos = info->pos;
    if (info->flag & MOTION_BACK) {
        if (info->flag & MOTION_SEQ_BACK) {
            set->field_0x8 = 0;
        } else {
            set->field_0x8 = 2;
        }
    } else {
        if (info->flag & MOTION_SEQ_BACK) {
            set->field_0x8 = 2;
        } else {
            set->field_0x8 = 0;
        }
    }
    bool blend = false;
    if (info->state & 0x8000000) {
        blend = true;
    }
    if (info->pos_track != 0xFFFF) {
        set->frame = info->frame;
        set->max_frame = info->max_frame;
        set->key = info->key[info->pos_track];
        set->type = (info->track_type[info->pos_track] & 0xFF) >> 4;
        HermiteInterpolation(set, &pos.x, info->key_no[blend * 2 + 1], false);
    }
    if (info->ang_track != 0xFFFF) {
        set->frame = info->frame;
        set->max_frame = info->max_frame;
        set->key = info->key[info->ang_track];
        set->type = (info->track_type[info->ang_track] & 0xFF) >> 4;
        HermiteInterpolation(set, &ang.x, info->key_no[blend * 2], false);
    }
    PSVECSubtract(&ang, &info->old_ang, (Vec*)ang_speed);
    PSVECSubtract(&pos, &info->old_pos, (Vec*)speed);
    if (info->field_0xbe & MOTION_STATE_LOOP) {
        PSVECAdd((Vec*)speed, &info->loop_pos, (Vec*)speed);
        PSVECAdd((Vec*)ang_speed, &info->loop_ang, (Vec*)ang_speed);
    } else if (info->field_0xbe & MOTION_STATE_LOOP_BACK) {
        PSVECSubtract((Vec*)speed, &info->loop_pos, (Vec*)speed);
        PSVECSubtract((Vec*)ang_speed, &info->loop_ang, (Vec*)ang_speed);
    }

    Mtx m;
    PSMTXRotRad(m, 'y', info->old_ang.y);
    m[0][2] = -m[0][2];
    m[2][0] = -m[2][0];
    PSMTXMultVecSR(m, speed, speed);
    if (info->flag & MOTION_MIRROR) {
        if (model->field_0x314 == 0) {
            info->flag &= ~MOTION_MIRROR;
        } else {
            ang_speed->y = -ang_speed->y;
            ang_speed->z = -ang_speed->z;
            speed->x = -speed->x;
        }
    }
    if ((info->flag & 0x400) && info->hokan_count - 1 > 0) {
        int num = info->field_0xde + 1;
        f32 rate = (f32)(num - info->hokan_count) / info->field_0xde;
        f32 rest = 1.0f - rate;
        speed->x = info->speed.x * rest + speed->x * rate;
        speed->z = info->speed.z * rest + speed->z * rate;
    }
    if (!(flag & 8)) {
        info->speed = *speed;
        info->ang = ang;
        info->pos = pos;
    }
}

void MotionAddSpeed(cModel* model, MOTION_INFO* info, tagVec* speed, tagVec* ang_speed)
{
    Vec v;

    PSMTXMultVecSR(model->field_0x10, speed, &v);
    PSVECAdd(&model->pos, &v, &model->pos);
    PSVECAdd(&model->ang, (Vec*)ang_speed, &model->ang);
}

/* Goes on by one frame. The result says whether the motion has come to an end or begins again. */
int MotionSequenceCtrl(MOTION_INFO* info)
{
    info->old_seq = info->now_seq;
    if (!(info->flag & MOTION_STOP)) {
        info->field_0xbe = 0;
        if (info->flag & MOTION_BACK) {
            if (info->flag & MOTION_LOOP) {
                if (info->field_0xd4 <= 0.0f) {
                    info->field_0xd4 += info->field_0xdc;
                    info->field_0xbe = MOTION_STATE_LOOP_BACK;
                } else {
                    info->field_0xd4 -= info->field_0xd8 * pG->field_0x78;
                }
            } else {
                if (info->field_0xd4 <= 0.0f) {
                    info->field_0xd4 = 0.0f;
                    info->field_0xbe = MOTION_STATE_END_BACK;
                } else {
                    info->field_0xd4 -= info->field_0xd8 * pG->field_0x78;
                }
            }
        } else {
            info->field_0xd4 += info->field_0xd8 * pG->field_0x78;
            if (info->flag & MOTION_LOOP) {
                if (info->field_0xd4 >= info->field_0xdc) {
                    info->field_0xd4 -= info->field_0xdc;
                    info->field_0xbe = MOTION_STATE_LOOP;
                }
            } else {
                if (info->field_0xd4 >= info->field_0xdc) {
                    info->field_0xd4 = info->field_0xdc - 1;
                    info->field_0xbe = MOTION_STATE_END;
                }
            }
        }
        info->now_seq = info->next_seq;
        if (info->seq == NULL) {
            info->next_seq.frame = info->field_0xd4 * 64.0f;
        } else {
            u16 no = info->field_0xd4;
            info->next_seq = info->seq[no];
            if (no != info->field_0xd4) {
                f32 rate = info->field_0xd4 - no;
                u16 next = info->field_0xd4 + 1.0f;
                if (next >= info->field_0xdc) {
                    f32 max_frame = info->max_frame * 64.0f;
                    if (max_frame == info->seq[no].frame) {
                        info->next_seq.frame = rate * 64.0f;
                    } else if (info->seq[0].frame == 0) {
                        info->next_seq.frame = info->seq[no].frame + (int)(rate * (max_frame - info->seq[no].frame));
                    }
                } else {
                    info->next_seq.frame = info->seq[no].frame + (int)(rate * (info->seq[next].frame - info->seq[no].frame));
                }
            }
        }
    } else {
        info->now_seq = info->next_seq;
        info->next_seq.se_no = 0;
        info->field_0xbe &= ~0xF;
    }
    return info->field_0xbe;
}

u16 FcvGetMaxFrame(void* data)
{
    return *(u16*)data;
}

float MotionGetMaxFrame(MOTION_INFO* info)
{
    if (info->data == NULL) {
        return -1.0f;
    }
    return info->max_frame;
}

float MotionGetCurrentFrame(MOTION_INFO* info)
{
    if (info->data == NULL) {
        return -1.0f;
    }
    return info->frame;
}

/* Has the motion gone over this frame just now? */
int MotionCheckCrossFrame(MOTION_INFO* info, float frame)
{
    if (info->data == NULL) {
        return 0;
    }
    if (info->state & 0x4000000) {
        return 0;
    }
    f32 now = info->frame;
    f32 old = info->old_frame;
    if (frame == 0.0f && now == 0.0f && old == 0.0f) {
        return 1;
    }
    if (old <= now) {
        if (frame <= now && old < frame) {
            return 1;
        }
        return 0;
    } else {
        if (old < frame || frame <= now) {
            return 1;
        }
        return 0;
    }
}

int MotionGetState(cModel* model)
{
    MOTION_INFO* info = &model->motion;

    if (info->data == NULL) {
        return -1;
    }
    return info->field_0xbe;
}

typedef void (*GET_KEY_FUNC)(u32 key, int from, int to, f32* value, f32* tangent);

void getKeyFF(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeyFS(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeyFC(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeySF(u32 key, int from, int to, f32* value, f32* tangent);
void getKeySS(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeySC(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeyCF(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeyCS(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeyCC(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeyF(u32 key, int from, int to, f32* value, f32* tangent);
static void getKeyNone(u32 key, int from, int to, f32* value, f32* tangent);

/* By the type of a track: the value of a key is a float, a short or a char, and so are its two tangents. */
GET_KEY_FUNC get_key_tbl[16] = {
    getKeyFF, getKeyFS, getKeyFC, getKeyNone,
    getKeySF, getKeySS, getKeySC, getKeyNone,
    getKeyCF, getKeyCS, getKeyCC, getKeyNone,
    getKeyNone, getKeyNone, getKeyNone, getKeyF,
};

/* What the interpolation reads out of the keys of a track; it lies in the scratch pad. */
struct HERMITE_WORK {
    f32 value[2];
    f32 tangent[2]; /* 0x08 */
    union {
        u16 time;
        u8 time_byte[2];
    };              /* 0x10 */
};

/* The keys are packed, so that a time may lie on an odd address. */
#define READ_TIME(p) (wk->time_byte[0] = ((u8*)(p))[0], wk->time_byte[1] = ((u8*)(p))[1], wk->time)

static inline f32 getKeyTime(HERMITE_WORK* wk, u16* time)
{
    return READ_TIME(time);
}

/* The three values of a track at a time. key_no keeps the keys, to look from there the next time. */
int HermiteInterpolation(_HERMITE_SET* set, float* value, u16* key_no, bool linear)
{
    HERMITE_WORK* wk = (HERMITE_WORK*)SCRATCH_PAD;
    u16* now = key_no - 1;
    f32 frame = set->frame;
    f32 result = 0.0f;
    f32 from_time = 0.0f;
    f32 to_time = 0.0f;
    u32 p = set->key;

    for (int i = 0; i < 3; i++) {
        u16* time = (u16*)(p + 2);
        now++;
        bool done = false;
        int num = READ_TIME((u16*)p);
        u32 key = p + num * 2 + 2;
        p = key + Fcc_next_axis_addr(set->type, num);
        int count = num;
        if (frame >= set->max_frame) {
            if ((set->field_0x8 & 6) == 4) {
                frame -= set->max_frame;
                if (!(set->field_0x8 & 8)) {
                    *now = 0;
                }
            } else {
                get_key_tbl[set->type](key, count - 1, 0, wk->value, wk->tangent);
                done = true;
                result = wk->value[0];
                count = 0;
            }
        }
        int no = 0;
        if (!(set->field_0x8 & 8)) {
            no = *now;
        }
        for (; count; count--) {
            u16* key_time = &time[no];
            f32 now_time = getKeyTime(wk, key_time);
            from_time = now_time;
            if (now_time == frame) {
                get_key_tbl[set->type](key, no, 0, wk->value, wk->tangent);
                result = wk->value[0];
                if (!(set->field_0x8 & 8)) {
                    *now = no;
                }
                done = true;
                break;
            }
            if (now_time < frame) {
                int next = no + 1;
                if (next > num - 1) {
                    next = 0;
                }
                key_time = &time[next];
                to_time = getKeyTime(wk, key_time);
                if (frame < to_time) {
                    get_key_tbl[set->type](key, no, next, wk->value, wk->tangent);
                    if (!(set->field_0x8 & 8)) {
                        *now = no;
                    }
                    break;
                }
            }
            if (set->field_0x8 & 1) {
                no--;
                if (no < 0) {
                    no = num - 1;
                }
            } else if (frame < now_time) {
                no--;
                if (no < 0) {
                    no = num - 1;
                }
            } else {
                no++;
                if (no > num - 1) {
                    no = 0;
                }
            }
        }
        if (!done) {
            f32 t = (frame - from_time) / (to_time - from_time);
            if (linear) {
                result = t * wk->value[1] + (1.0f - t) * wk->value[0];
            } else {
                result = hermite(wk->value, wk->tangent, t);
            }
        }
        value[i] = result;
    }
    return 0;
}

/* The keys are packed, so that they are read byte by byte. */
union KEY_FLOAT {
    u32 bits;
    u8 part[4];
};

#define READ_FLOAT(to, p) (tmp.part[0] = (p)[0], tmp.part[1] = (p)[1], tmp.part[2] = (p)[2], tmp.part[3] = (p)[3], *(u32*)&(to) = tmp.bits)
#define READ_SHORT(to, p) ((to) = (s16)((p)[0] | (p)[1] << 8) * 0.0001f)
#define READ_CHAR(to, p) ((to) = *(s8*)(p) * 0.0001f)

INCLUDE_ASM(getKeyFF__FUiiiPfT3);

static void getKeyFS(u32 key, int from, int to, f32* value, f32* tangent)
{
    KEY_FLOAT tmp;
    u8* a = (u8*)(from * 8 + key);
    u8* b = (u8*)(to * 8 + key);

    READ_FLOAT(value[0], a);
    READ_FLOAT(value[1], b);
    READ_SHORT(tangent[0], a + 6);
    READ_SHORT(tangent[1], b + 4);
}

static void getKeyFC(u32 key, int from, int to, f32* value, f32* tangent)
{
    KEY_FLOAT tmp;
    u8* a = (u8*)(from * 6 + key);
    u8* b = (u8*)(to * 6 + key);

    READ_FLOAT(value[0], a);
    READ_FLOAT(value[1], b);
    READ_CHAR(tangent[0], a + 5);
    READ_CHAR(tangent[1], b + 4);
}

static void getKeySF(u32 key, int from, int to, f32* value, f32* tangent)
{
    KEY_FLOAT tmp;
    u8* a = (u8*)(from * 10 + key);
    u8* b = (u8*)(to * 10 + key);

    READ_SHORT(value[0], a);
    READ_SHORT(value[1], b);
    READ_FLOAT(tangent[0], a + 6);
    READ_FLOAT(tangent[1], b + 2);
}

/* Keys of shorts lie on even addresses in some files. */
int key_is_aligned = 0;

INCLUDE_ASM(getKeySS__FUiiiPfT3);

static void getKeySC(u32 key, int from, int to, f32* value, f32* tangent)
{
    u8* a = (u8*)(from * 4 + key);
    u8* b = (u8*)(to * 4 + key);

    READ_SHORT(value[0], a);
    READ_SHORT(value[1], b);
    READ_CHAR(tangent[0], a + 3);
    READ_CHAR(tangent[1], b + 2);
}

static void getKeyCF(u32 key, int from, int to, f32* value, f32* tangent)
{
    KEY_FLOAT tmp;
    u8* a = (u8*)(from * 9 + key);
    u8* b = (u8*)(to * 9 + key);

    READ_CHAR(value[0], a);
    READ_CHAR(value[1], b);
    READ_FLOAT(tangent[0], a + 5);
    READ_FLOAT(tangent[1], b + 1);
}

static void getKeyCS(u32 key, int from, int to, f32* value, f32* tangent)
{
    u8* a = (u8*)(from * 5 + key);
    u8* b = (u8*)(to * 5 + key);

    READ_CHAR(value[0], a);
    READ_CHAR(value[1], b);
    READ_SHORT(tangent[0], a + 3);
    READ_SHORT(tangent[1], b + 1);
}

static void getKeyCC(u32 key, int from, int to, f32* value, f32* tangent)
{
    u8* a = (u8*)(from * 3 + key);
    u8* b = (u8*)(to * 3 + key);

    READ_CHAR(value[0], a);
    READ_CHAR(value[1], b);
    READ_CHAR(tangent[0], a + 2);
    READ_CHAR(tangent[1], b + 1);
}

static void getKeyF(u32 key, int from, int to, f32* value, f32* tangent)
{
    KEY_FLOAT tmp;
    u8* a = (u8*)(from * 4 + key);
    u8* b = (u8*)(to * 4 + key);

    READ_FLOAT(value[0], a);
    READ_FLOAT(value[1], b);
}

static void getKeyNone(u32 key, int from, int to, f32* value, f32* tangent)
{
}

/* How many bytes the keys of one axis are long. */
int Fcc_next_axis_addr(u8 type, u16 num)
{
    switch (type) {
    case 0:
        return num * 12;
    case 1:
        return num * 8;
    case 2:
    case 5:
        return num * 6;
    case 3:
    case 7:
    case 11:
    case 12:
    case 13:
    case 14:
        return -1;
    case 4:
        return num * 10;
    case 6:
    case 15:
        return num * 4;
    case 8:
        return num * 9;
    case 9:
        return num * 5;
    case 10:
        return num * 3;
    }
    return -1;
}
