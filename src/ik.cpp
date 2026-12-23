#include "ik.h"
#include "atari.h"
#include "em.h"
#include "libc.h"
#include "math.h"
#include "model.h"
#include "motion.h"
#include "new.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"

#define IK_ON 0x4           /* the first part of a limb */
#define IK_LONG 0x10        /* the limb has one part more */
#define IK_NO_FLOOR 0x200   /* the end may go below the floor */
#define IK_HIGH_FLOOR 0x40  /* the floor is searched from far above the end */
#define IK_OFF 0x80         /* the limb moves as the motion has it */
#define IK_TO_FLOOR 0x400   /* the end is put on the floor when the limb is long enough */
#define IK_TOE 0x100        /* a part behind the end is moved along */
#define IK_TWIST 0x1000     /* the turn of the end is spread over the limb */
#define IK_AXIS_X 0x2000
#define IK_AXIS_Y 0x4000
#define IK_AXIS_Z 0x8000

/* MOTION_INFO::state */
#define MOTION_NO_IK 0x1000000  /* the model has no limb to lead */
#define MOTION_BLEND 0x80000000

#define PARTS_CALC 0x10000000   /* the matrix is made already */
#define PARTS_BLEND 0x80000000

inline void SetCalcFlag(cParts* p, MOTION_INFO* motion)
{
    p->flag |= PARTS_CALC;
    if (motion && (motion->state & MOTION_BLEND)) {
        p->flag |= PARTS_BLEND;
    }
}

/* Finds the limbs of a motion and measures them. */
void IKInit(cModel* model, MOTION_INFO* motion)
{
    model->motion.state |= MOTION_NO_IK;
    for (cParts* p = model->parts; p; p = p->next_parts) {
        p->flag &= ~IK_ON;
        p->flag &= ~IK_TOE;
        p->flag &= ~IK_LONG;
        p->flag &= ~IK_NO_FLOOR;
    }
    for (int i = 0; i < motion->track_num; i++) {
        int kind = motion->track_type[i - 1] >> 8;
        if (kind & 0x30) {
            Vec axis;
            Mtx m;
            Vec d;

            model->motion.state &= ~MOTION_NO_IK;
            cParts* p = model->getPartsPtr(motion->track_kind[i]);
            cParts* mid = p->next_parts;
            cParts* end = mid->next_parts;
            p->flag |= IK_ON;
            switch (motion->track_type[i] & 0xF) {
            case 4:
                axis.x = 0.0f;
                axis.y = 0.0f;
                axis.z = 1.0f;
                break;
            case 5:
                axis.x = 0.0f;
                axis.y = 0.0f;
                axis.z = -1.0f;
                break;
            case 0:
                axis.x = 0.0f;
                axis.y = 1.0f;
                axis.z = 0.0f;
                break;
            case 1:
                axis.x = 0.0f;
                axis.y = -1.0f;
                axis.z = 0.0f;
                break;
            case 2:
                axis.x = 1.0f;
                axis.y = 0.0f;
                axis.z = 0.0f;
                break;
            case 3:
                axis.x = -1.0f;
                axis.y = 0.0f;
                axis.z = 0.0f;
                break;
            }
            if (kind & 0x20) {
                p->flag |= IK_TOE;
                p->next_parts->next_parts->next_parts->ik.twist = 0.0f;
            }
            if (kind & 0x80) {
                p->flag |= IK_LONG | IK_NO_FLOOR;
                if (p->flag & IK_TOE) {
                    end = mid->next_parts->next_parts;
                }
            }
            d.x = mid->offset_mat[3][0] - p->offset_mat[3][0];
            d.y = mid->offset_mat[3][1] - p->offset_mat[3][1];
            d.z = mid->offset_mat[3][2] - p->offset_mat[3][2];
            p->ik.length = PSVECMag(&d);
            if (d.y == 0.0f && d.z == 0.0f) {
                p->flag |= IK_AXIS_X;
            } else if (d.x == 0.0f && d.z == 0.0f) {
                p->flag |= IK_AXIS_Y;
            } else if (d.x == 0.0f && d.y == 0.0f) {
                p->flag |= IK_AXIS_Z;
            } else {
                p->flag &= ~IK_AXIS_X;
                p->flag &= ~IK_AXIS_Y;
                p->flag &= ~IK_AXIS_Z;
            }
            d.x = end->offset_mat[3][0] - mid->offset_mat[3][0];
            d.y = end->offset_mat[3][1] - mid->offset_mat[3][1];
            d.z = end->offset_mat[3][2] - mid->offset_mat[3][2];
            mid->ik.length = PSVECMag(&d);
            p->ik.dir.x = p->offset_mat[3][0] - end->offset_mat[3][0];
            p->ik.dir.y = p->offset_mat[3][1] - end->offset_mat[3][1];
            p->ik.dir.z = p->offset_mat[3][2] - end->offset_mat[3][2];
            SetOrientationZY(&p->ik.dir, &axis, m);
            PSMTXTranspose(m, p->ik.to_axes);
            axis.x = 1.0f;
            axis.y = 0.0f;
            axis.z = 0.0f;
            PSMTXMultVec(m, &axis, &p->ik.axis);
        }
    }
}

/* Turns the two parts of a limb so that it reaches from the first joint to the end. */
static void solveLimb(cParts* p, cParts* mid, cParts* end)
{
    Vec dir, axis;
    Mtx m, rot1, rot2;
    float dist = GetDistance3(&p->world, &end->world);
    float ang1 = 0.0f;
    float ang2 = 0.0f;

    if (dist < p->ik.length + mid->ik.length) {
        float a = p->ik.length;
        float b = mid->ik.length;
        float cos1 = (a * a + dist * dist - b * b) / (2.0f * a * dist);
        float cos2 = (dist * dist + b * b - a * a) / (2.0f * dist * b);
        if (cos1 < -1.0f) {
            cos1 = -1.0f;
        }
        if (cos1 > 1.0f) {
            cos1 = 1.0f;
        }
        if (cos2 < -1.0f) {
            cos2 = -1.0f;
        }
        if (cos2 > 1.0f) {
            cos2 = 1.0f;
        }
        ang1 = acosf(cos1);
        ang2 = acosf(cos2);
    }
    PSMTXMultVecSR(p->mat, &p->ik.axis, &axis);
    PSVECSubtract(&end->world, &p->world, &dir);
    SetOrientationZX(&dir, &axis, m);
    PSMTXConcat(m, p->ik.to_axes, m);
    PSMTXRotAxisRad(rot1, &p->ik.axis, -ang1);
    PSMTXConcat(m, rot1, p->mat);
    TransMatrix(p->mat, p->world);
    PSMTXRotAxisRad(rot2, &p->ik.axis, ang2);
    PSMTXConcat(m, rot2, mid->mat);
    PSMTXMultVec(p->mat, &mid->pos, &mid->world);
    TransMatrix(mid->mat, mid->world);
}

/* Puts a part so that the one behind it lies at pos. */
static void setEndByToe(Mtx parent, cParts* p, Vec* pos)
{
    Mtx inv;
    cParts* toe = p->next_parts;

    PSMTXConcat(parent, p->local_mat, p->mat);
    PSMTXMultVecSR(p->mat, &toe->pos, &p->world);
    PSVECSubtract(pos, &p->world, &p->world);
    TransMatrix(p->mat, p->world);
    PSMTXInverse(p->parent->mat, inv);
    PSMTXConcat(inv, p->mat, p->local_mat);
    p->flag |= PARTS_CALC;
    TransMatrix(toe->local_mat, toe->pos);
    PSMTXConcat(toe->parent->mat, toe->local_mat, toe->mat);
    toe->world.x = toe->mat[3][0];
    toe->world.y = toe->mat[3][1];
    toe->world.z = toe->mat[3][2];
    toe->flag |= PARTS_CALC;
}

/* Moves the limbs so that their ends are where the motion wants them, hands and feet not below the floor. */
void InverseKinematics(cEm* em, int)
{
    MOTION_INFO* motion = em->blend_motion;
    int no_floor = 0;
    Mtx inv;
    int i;

    if (em->motion.state & MOTION_NO_IK) {
        return;
    }
    for (cParts* p = em->parts; p; p = p->next_parts) {
        if (!(p->flag & IK_ON)) {
            continue;
        }
        if (p->flag & IK_OFF) {
            continue;
        }
        Vec pos;
        cParts* mid = p->next_parts;
        cParts* end = mid->next_parts;
        PSMTXMultVec(em->mat, &end->pos, &pos);
        if (em->model_type == 0) {
            if (em->checkStatus(EM_STATUS_3)) {
                no_floor = 1;
            }
        }
        if (no_floor == 0) {
            if (!(p->flag & IK_NO_FLOOR)) {
                float floor;
                if (!(em->atari_info.flag & 0x100)) {
                    floor = pos.y - end->pos.y;
                } else if (p->flag & IK_HIGH_FLOOR) {
                    floor = SatMgr.getFloor(&pos, NULL, 6000.0f, 100000.0f, 0);
                } else {
                    floor = SatMgr.getFloor(&pos, NULL, 500.0f, 100000.0f, 0);
                }
                if (floor != -100000.0f) {
                    Vec foot;
                    foot.x = pos.x;
                    foot.y = floor + end->pos.y;
                    foot.z = pos.z;
                    float dist = GetDistance3(&p->world, &foot);
                    float length = p->ik.length + p->next_parts->ik.length;
                    if (pos.y < floor + end->pos.y || ((p->flag & IK_TO_FLOOR) && dist < length)) {
                        pos.y = floor + end->pos.y;
                    }
                }
            }
        }
        if (!(p->flag & IK_LONG)) {
            if (p->flag & IK_TOE) {
                setEndByToe(em->mat, end, &pos);
            } else {
                PSMTXConcat(em->mat, end->local_mat, end->mat);
                TransMatrix(end->mat, pos);
                end->world.x = end->mat[3][0];
                end->world.y = end->mat[3][1];
                end->world.z = end->mat[3][2];
                PSMTXInverse(end->parent->mat, inv);
                PSMTXConcat(inv, end->mat, end->local_mat);
                SetCalcFlag(end, motion);
            }
        } else {
            end = p->next_parts->next_parts->next_parts;
            PSMTXConcat(em->mat, end->local_mat, end->mat);
            end->world.x = end->mat[3][0];
            end->world.y = end->mat[3][1];
            end->world.z = end->mat[3][2];
            PSMTXInverse(end->parent->mat, inv);
            PSMTXConcat(inv, end->mat, end->local_mat);
            SetCalcFlag(end, motion);
        }
        if (!(p->flag & IK_LONG)) {
            solveLimb(p, mid, end);
            PSMTXInverse(p->parent->mat, inv);
            PSMTXConcat(inv, p->mat, p->local_mat);
            SetCalcFlag(p, motion);
            PSMTXInverse(mid->parent->mat, inv);
            PSMTXConcat(inv, mid->mat, mid->local_mat);
            SetCalcFlag(mid, motion);
            if (p->flag & IK_TOE) {
                Vec d;
                d.x = mid->offset_mat[3][0] - end->offset_mat[3][0];
                d.y = mid->offset_mat[3][1] - end->offset_mat[3][1];
                d.z = mid->offset_mat[3][2] - end->offset_mat[3][2];
                PSMTXMultVec(end->parent->mat, &d, &d);
                TransMatrix(end->mat, d);
                end->world.x = end->mat[3][0];
                end->world.y = end->mat[3][1];
                end->world.z = end->mat[3][2];
                PSMTXInverse(end->parent->mat, inv);
                PSMTXConcat(inv, end->mat, end->local_mat);
                SetCalcFlag(end, motion);
                end->pos.x = end->local_mat[3][0];
                end->pos.y = end->local_mat[3][1];
                end->pos.z = end->local_mat[3][2];
            } else {
                PSMTXInverse(end->parent->mat, inv);
                PSMTXConcat(inv, end->mat, end->local_mat);
            }
            if (p->flag & IK_TOE) {
                cParts* toe = end->next_parts;
                RotMatrix(toe->local_mat, toe->ang);
                TransMatrix(toe->local_mat, toe->pos);
                PSMTXConcat(toe->parent->mat, toe->local_mat, toe->mat);
                toe->world.x = toe->mat[3][0];
                toe->world.y = toe->mat[3][1];
                toe->world.z = toe->mat[3][2];
                SetCalcFlag(toe, motion);
            }
            if (p->flag & IK_TWIST) {
                int axis;
                if (p->flag & IK_AXIS_X) {
                    axis = 0;
                } else if (p->flag & IK_AXIS_Y) {
                    axis = 1;
                } else if (p->flag & IK_AXIS_Z) {
                    axis = 2;
                } else {
                    axis = 1;
                }
                cParts* arm = p->next_parts;
                cParts* hand = arm->next_parts;
                switch (axis) {
                case 0: {
                    Vec x, z, trans, side;
                    Vec up = { 0.0f, 1.0f, 0.0f };
                    Vec front;
                    Mtx rot, rel, arm_inv;

                    PSMTXInverse(arm->mat, arm_inv);
                    PSMTXConcat(arm_inv, hand->mat, rel);
                    x.x = rel[0][0];
                    x.y = rel[0][1];
                    x.z = rel[0][2];
                    z.x = rel[2][0];
                    z.y = rel[2][1];
                    z.z = rel[2][2];
                    PSVECCrossProduct(&x, &up, &front);
                    float ang = VecAngle(front, z);
                    PSVECCrossProduct(&front, &z, &side);
                    if (PSVECDotProduct(&side, &x) < 0.0f) {
                        ang = -ang;
                        if (hand->ik.twist > PI / 2.0f) {
                            ang += 2.0f * PI;
                        } else {
                            hand->ik.twist = ang;
                        }
                    } else {
                        if (hand->ik.twist < -PI / 2.0f) {
                            ang -= 2.0f * PI;
                        } else {
                            hand->ik.twist = ang;
                        }
                    }
                    x.x = arm->mat[0][0];
                    x.y = arm->mat[0][1];
                    x.z = arm->mat[0][2];
                    trans.x = arm->mat[3][0];
                    trans.y = arm->mat[3][1];
                    trans.z = arm->mat[3][2];
                    PSMTXRotAxisRad(rot, &x, ang * 0.5f);
                    PSMTXConcat(rot, arm->mat, arm->mat);
                    TransMatrix(arm->mat, trans);
                    x.x = p->mat[0][0];
                    x.y = p->mat[0][1];
                    x.z = p->mat[0][2];
                    trans.x = p->mat[3][0];
                    trans.y = p->mat[3][1];
                    trans.z = p->mat[3][2];
                    PSMTXRotAxisRad(rot, &x, ang * 0.25f);
                    PSMTXConcat(rot, p->mat, p->mat);
                    TransMatrix(p->mat, trans);
                    break;
                }
                case 1: {
                    Vec x, z, trans, side;
                    Vec up = { 0.0f, 1.0f, 0.0f };
                    Vec front;
                    Mtx rot;
                    Vec y;
                    Mtx rel, arm_inv;

                    PSMTXInverse(arm->mat, arm_inv);
                    PSMTXConcat(arm_inv, hand->mat, rel);
                    Vec turn = { -PI / 2.0f, PI / 2.0f, 0.0f };
                    Mtx turn_mtx;
                    RotMatrix(turn_mtx, turn);
                    PSMTXConcat(turn_mtx, rel, rel);
                    x.x = rel[0][0];
                    x.y = rel[0][1];
                    x.z = rel[0][2];
                    z.x = rel[2][0];
                    z.y = rel[2][1];
                    z.z = rel[2][2];
                    PSVECCrossProduct(&x, &up, &front);
                    float ang = VecAngle(front, z);
                    PSVECCrossProduct(&front, &z, &side);
                    if (PSVECDotProduct(&side, &x) < 0.0f) {
                        ang = -ang;
                        if (hand->ik.twist > PI / 2.0f) {
                            ang += 2.0f * PI;
                        } else {
                            hand->ik.twist = ang;
                        }
                    } else {
                        if (hand->ik.twist < -PI / 2.0f) {
                            ang -= 2.0f * PI;
                        } else {
                            hand->ik.twist = ang;
                        }
                    }
                    y.x = arm->mat[1][0];
                    y.y = arm->mat[1][1];
                    y.z = arm->mat[1][2];
                    trans.x = arm->mat[3][0];
                    trans.y = arm->mat[3][1];
                    trans.z = arm->mat[3][2];
                    PSMTXRotAxisRad(rot, &y, ang * 0.5f);
                    PSMTXConcat(rot, arm->mat, arm->mat);
                    TransMatrix(arm->mat, trans);
                    y.x = p->mat[1][0];
                    y.y = p->mat[1][1];
                    y.z = p->mat[1][2];
                    trans.x = p->mat[3][0];
                    trans.y = p->mat[3][1];
                    trans.z = p->mat[3][2];
                    PSMTXRotAxisRad(rot, &y, ang * 0.25f);
                    PSMTXConcat(rot, p->mat, p->mat);
                    TransMatrix(p->mat, trans);
                    break;
                }
                }
                cParts* now = p;
                for (i = 0; i < 3; i++) {
                    PSMTXInverse(now->parent->mat, inv);
                    PSMTXConcat(inv, now->mat, now->local_mat);
                    if (i == 2) {
                        now->pos.x = now->local_mat[3][0];
                        now->pos.y = now->local_mat[3][1];
                        now->pos.z = now->local_mat[3][2];
                    }
                    SetCalcFlag(now, motion);
                    now = now->next_parts;
                }
            }
        } else {
            if (p->flag & IK_TOE) {
                cParts* arm = p->next_parts;
                cParts* wrist = arm->next_parts;
                cParts* hand = wrist->next_parts;
                solveLimb(p, arm, hand);
                PSMTXConcat(arm->mat, wrist->local_mat, wrist->mat);

                Vec x, z, trans, side;
                Vec up = { 0.0f, 1.0f, 0.0f };
                Vec front;
                Mtx rot, rel, wrist_inv;

                PSMTXInverse(wrist->mat, wrist_inv);
                PSMTXConcat(wrist_inv, hand->mat, rel);
                x.x = rel[0][0];
                x.y = rel[0][1];
                x.z = rel[0][2];
                z.x = rel[2][0];
                z.y = rel[2][1];
                z.z = rel[2][2];
                PSVECCrossProduct(&x, &up, &front);
                float ang = VecAngle(front, z);
                PSVECCrossProduct(&front, &z, &side);
                if (PSVECDotProduct(&side, &x) < 0.0f) {
                    ang = -ang;
                    if (hand->ik.twist > PI / 2.0f) {
                        ang += 2.0f * PI;
                    } else {
                        hand->ik.twist = ang;
                    }
                } else {
                    if (hand->ik.twist < -PI / 2.0f) {
                        ang -= 2.0f * PI;
                    } else {
                        hand->ik.twist = ang;
                    }
                }
                x.x = wrist->mat[0][0];
                x.y = wrist->mat[0][1];
                x.z = wrist->mat[0][2];
                trans.x = wrist->mat[3][0];
                trans.y = wrist->mat[3][1];
                trans.z = wrist->mat[3][2];
                PSMTXRotAxisRad(rot, &x, ang * 0.5f);
                PSMTXConcat(rot, wrist->mat, wrist->mat);
                TransMatrix(wrist->mat, trans);
                x.x = arm->mat[0][0];
                x.y = arm->mat[0][1];
                x.z = arm->mat[0][2];
                trans.x = arm->mat[3][0];
                trans.y = arm->mat[3][1];
                trans.z = arm->mat[3][2];
                PSMTXRotAxisRad(rot, &x, ang * 0.25f);
                PSMTXConcat(rot, arm->mat, arm->mat);
                TransMatrix(arm->mat, trans);
                x.x = p->mat[0][0];
                x.y = p->mat[0][1];
                x.z = p->mat[0][2];
                trans.x = p->mat[3][0];
                trans.y = p->mat[3][1];
                trans.z = p->mat[3][2];
                PSMTXRotAxisRad(rot, &x, ang * 0.125f);
                PSMTXConcat(rot, p->mat, p->mat);
                TransMatrix(p->mat, trans);

                cParts* now = p;
                for (i = 0; i < 4; i++) {
                    PSMTXInverse(now->parent->mat, inv);
                    PSMTXConcat(inv, now->mat, now->local_mat);
                    if (i == 3) {
                        now->pos.x = now->local_mat[3][0];
                        now->pos.y = now->local_mat[3][1];
                        now->pos.z = now->local_mat[3][2];
                    }
                    SetCalcFlag(now, motion);
                    now = now->next_parts;
                }
            }
        }
    }
}
