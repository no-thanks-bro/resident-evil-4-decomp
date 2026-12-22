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
#define IK_TOE 0x100        /* a part behind the end is moved along */
#define IK_TWIST 0x1000     /* the turn of the end is spread over the limb */
#define IK_AXIS_X 0x2000
#define IK_AXIS_Y 0x4000
#define IK_AXIS_Z 0x8000

#define PARTS_CALC 0x10000000   /* the matrix is made already */
#define PARTS_BLEND 0x80000000

#define PI 3.1415927f

inline void SetCalcFlag(cParts* p, MOTION_INFO* motion)
{
    p->field_0x114 |= PARTS_CALC;
    if (motion && (motion->state & 0x80000000)) {
        p->field_0x114 |= PARTS_BLEND;
    }
}

/* Finds the limbs of a motion and measures them. */
void IKInit(cModel* model, MOTION_INFO* motion)
{
    model->motion.state |= 0x1000000;
    for (cParts* p = model->parts; p; p = p->next_parts) {
        p->field_0x114 &= ~IK_ON;
        p->field_0x114 &= ~IK_TOE;
        p->field_0x114 &= ~IK_LONG;
        p->field_0x114 &= ~IK_NO_FLOOR;
    }
    for (int i = 0; i < motion->track_num; i++) {
        int kind = ((u16*)motion->track_type)[i - 1] >> 8;
        if (kind & 0x30) {
            Vec axis;
            Mtx m;
            Vec d;

            model->motion.state &= ~0x1000000;
            cParts* p = model->getPartsPtr(motion->track_kind[i]);
            cParts* mid = p->next_parts;
            cParts* end = mid->next_parts;
            p->field_0x114 |= IK_ON;
            switch (((u16*)motion->track_type)[i] & 0xF) {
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
                p->field_0x114 |= IK_TOE;
                p->next_parts->next_parts->next_parts->ik.twist = 0.0f;
            }
            if (kind & 0x80) {
                p->field_0x114 |= IK_LONG | IK_NO_FLOOR;
                if (p->field_0x114 & IK_TOE) {
                    end = mid->next_parts->next_parts;
                }
            }
            d.x = mid->field_0x120[3][0] - p->field_0x120[3][0];
            d.y = mid->field_0x120[3][1] - p->field_0x120[3][1];
            d.z = mid->field_0x120[3][2] - p->field_0x120[3][2];
            p->ik.length = PSVECMag(&d);
            if (d.y == 0.0f && d.z == 0.0f) {
                p->field_0x114 |= IK_AXIS_X;
            } else if (d.x == 0.0f && d.z == 0.0f) {
                p->field_0x114 |= IK_AXIS_Y;
            } else if (d.x == 0.0f && d.y == 0.0f) {
                p->field_0x114 |= IK_AXIS_Z;
            } else {
                p->field_0x114 &= ~IK_AXIS_X;
                p->field_0x114 &= ~IK_AXIS_Y;
                p->field_0x114 &= ~IK_AXIS_Z;
            }
            d.x = end->field_0x120[3][0] - mid->field_0x120[3][0];
            d.y = end->field_0x120[3][1] - mid->field_0x120[3][1];
            d.z = end->field_0x120[3][2] - mid->field_0x120[3][2];
            mid->ik.length = PSVECMag(&d);
            p->ik.dir.x = p->field_0x120[3][0] - end->field_0x120[3][0];
            p->ik.dir.y = p->field_0x120[3][1] - end->field_0x120[3][1];
            p->ik.dir.z = p->field_0x120[3][2] - end->field_0x120[3][2];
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
    f32 dist = GetDistance3(&p->world, &end->world);
    f32 ang1 = 0.0f;
    f32 ang2 = 0.0f;

    if (dist < p->ik.length + mid->ik.length) {
        f32 a = p->ik.length;
        f32 b = mid->ik.length;
        f32 cos1 = (a * a + dist * dist - b * b) / (2.0f * a * dist);
        f32 cos2 = (dist * dist + b * b - a * a) / (2.0f * dist * b);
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
    PSMTXMultVecSR(p->field_0x10, &p->ik.axis, &axis);
    PSVECSubtract(&end->world, &p->world, &dir);
    SetOrientationZX(&dir, &axis, m);
    PSMTXConcat(m, p->ik.to_axes, m);
    PSMTXRotAxisRad(rot1, &p->ik.axis, -ang1);
    PSMTXConcat(m, rot1, p->field_0x10);
    TransMatrix(p->field_0x10, p->world);
    PSMTXRotAxisRad(rot2, &p->ik.axis, ang2);
    PSMTXConcat(m, rot2, mid->field_0x10);
    PSMTXMultVec(p->field_0x10, &mid->pos, &mid->world);
    TransMatrix(mid->field_0x10, mid->world);
}

/* Puts a part so that the one behind it lies at pos. */
static void setEndByToe(Mtx parent, cParts* p, Vec* pos)
{
    Mtx inv;
    cParts* toe = p->next_parts;

    PSMTXConcat(parent, p->field_0x50, p->field_0x10);
    PSMTXMultVecSR(p->field_0x10, &toe->pos, &p->world);
    PSVECSubtract(pos, &p->world, &p->world);
    TransMatrix(p->field_0x10, p->world);
    PSMTXInverse(p->parent->field_0x10, inv);
    PSMTXConcat(inv, p->field_0x10, p->field_0x50);
    p->field_0x114 |= PARTS_CALC;
    TransMatrix(toe->field_0x50, toe->pos);
    PSMTXConcat(toe->parent->field_0x10, toe->field_0x50, toe->field_0x10);
    toe->world.x = toe->field_0x10[3][0];
    toe->world.y = toe->field_0x10[3][1];
    toe->world.z = toe->field_0x10[3][2];
    toe->field_0x114 |= PARTS_CALC;
}

/* Moves the limbs so that their ends are where the motion wants them, hands and feet not below the floor. */
void InverseKinematics(cEm* em, int)
{
    MOTION_INFO* motion = em->field_0x310;
    int no_floor = 0;
    Mtx inv;
    int i;

    if (em->motion.state & 0x1000000) {
        return;
    }
    for (cParts* p = em->parts; p; p = p->next_parts) {
        if (!(p->field_0x114 & IK_ON)) {
            continue;
        }
        if (p->field_0x114 & 0x80) {
            continue;
        }
        Vec pos;
        cParts* mid = p->next_parts;
        cParts* end = mid->next_parts;
        PSMTXMultVec(em->field_0x10, &end->pos, &pos);
        if (em->field_0x156 == 0) {
            if (em->checkStatus(EM_STATUS_3)) {
                no_floor = 1;
            }
        }
        if (no_floor == 0) {
            if (!(p->field_0x114 & IK_NO_FLOOR)) {
                f32 floor;
                if (!(em->atari_info.flag & 0x100)) {
                    floor = pos.y - end->pos.y;
                } else if (p->field_0x114 & 0x40) {
                    floor = SatMgr.getFloor(&pos, NULL, 6000.0f, 100000.0f, 0);
                } else {
                    floor = SatMgr.getFloor(&pos, NULL, 500.0f, 100000.0f, 0);
                }
                if (floor != -100000.0f) {
                    Vec foot;
                    foot.x = pos.x;
                    foot.y = floor + end->pos.y;
                    foot.z = pos.z;
                    f32 dist = GetDistance3(&p->world, &foot);
                    f32 length = p->ik.length + p->next_parts->ik.length;
                    if (pos.y < floor + end->pos.y || ((p->field_0x114 & 0x400) && dist < length)) {
                        pos.y = floor + end->pos.y;
                    }
                }
            }
        }
        if (!(p->field_0x114 & IK_LONG)) {
            if (p->field_0x114 & IK_TOE) {
                setEndByToe(em->field_0x10, end, &pos);
            } else {
                PSMTXConcat(em->field_0x10, end->field_0x50, end->field_0x10);
                TransMatrix(end->field_0x10, pos);
                end->world.x = end->field_0x10[3][0];
                end->world.y = end->field_0x10[3][1];
                end->world.z = end->field_0x10[3][2];
                PSMTXInverse(end->parent->field_0x10, inv);
                PSMTXConcat(inv, end->field_0x10, end->field_0x50);
                SetCalcFlag(end, motion);
            }
        } else {
            end = p->next_parts->next_parts->next_parts;
            PSMTXConcat(em->field_0x10, end->field_0x50, end->field_0x10);
            end->world.x = end->field_0x10[3][0];
            end->world.y = end->field_0x10[3][1];
            end->world.z = end->field_0x10[3][2];
            PSMTXInverse(end->parent->field_0x10, inv);
            PSMTXConcat(inv, end->field_0x10, end->field_0x50);
            SetCalcFlag(end, motion);
        }
        if (!(p->field_0x114 & IK_LONG)) {
            solveLimb(p, mid, end);
            PSMTXInverse(p->parent->field_0x10, inv);
            PSMTXConcat(inv, p->field_0x10, p->field_0x50);
            SetCalcFlag(p, motion);
            PSMTXInverse(mid->parent->field_0x10, inv);
            PSMTXConcat(inv, mid->field_0x10, mid->field_0x50);
            SetCalcFlag(mid, motion);
            if (p->field_0x114 & IK_TOE) {
                Vec d;
                d.x = mid->field_0x120[3][0] - end->field_0x120[3][0];
                d.y = mid->field_0x120[3][1] - end->field_0x120[3][1];
                d.z = mid->field_0x120[3][2] - end->field_0x120[3][2];
                PSMTXMultVec(end->parent->field_0x10, &d, &d);
                TransMatrix(end->field_0x10, d);
                end->world.x = end->field_0x10[3][0];
                end->world.y = end->field_0x10[3][1];
                end->world.z = end->field_0x10[3][2];
                PSMTXInverse(end->parent->field_0x10, inv);
                PSMTXConcat(inv, end->field_0x10, end->field_0x50);
                SetCalcFlag(end, motion);
                end->pos.x = end->field_0x50[3][0];
                end->pos.y = end->field_0x50[3][1];
                end->pos.z = end->field_0x50[3][2];
            } else {
                PSMTXInverse(end->parent->field_0x10, inv);
                PSMTXConcat(inv, end->field_0x10, end->field_0x50);
            }
            if (p->field_0x114 & IK_TOE) {
                cParts* toe = end->next_parts;
                RotMatrix(toe->field_0x50, toe->ang);
                TransMatrix(toe->field_0x50, toe->pos);
                PSMTXConcat(toe->parent->field_0x10, toe->field_0x50, toe->field_0x10);
                toe->world.x = toe->field_0x10[3][0];
                toe->world.y = toe->field_0x10[3][1];
                toe->world.z = toe->field_0x10[3][2];
                SetCalcFlag(toe, motion);
            }
            if (p->field_0x114 & IK_TWIST) {
                int axis;
                if (p->field_0x114 & IK_AXIS_X) {
                    axis = 0;
                } else if (p->field_0x114 & IK_AXIS_Y) {
                    axis = 1;
                } else if (p->field_0x114 & IK_AXIS_Z) {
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

                    PSMTXInverse(arm->field_0x10, arm_inv);
                    PSMTXConcat(arm_inv, hand->field_0x10, rel);
                    x.x = rel[0][0];
                    x.y = rel[0][1];
                    x.z = rel[0][2];
                    z.x = rel[2][0];
                    z.y = rel[2][1];
                    z.z = rel[2][2];
                    PSVECCrossProduct(&x, &up, &front);
                    f32 ang = VecAngle(front, z);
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
                    x.x = arm->field_0x10[0][0];
                    x.y = arm->field_0x10[0][1];
                    x.z = arm->field_0x10[0][2];
                    trans.x = arm->field_0x10[3][0];
                    trans.y = arm->field_0x10[3][1];
                    trans.z = arm->field_0x10[3][2];
                    PSMTXRotAxisRad(rot, &x, ang * 0.5f);
                    PSMTXConcat(rot, arm->field_0x10, arm->field_0x10);
                    TransMatrix(arm->field_0x10, trans);
                    x.x = p->field_0x10[0][0];
                    x.y = p->field_0x10[0][1];
                    x.z = p->field_0x10[0][2];
                    trans.x = p->field_0x10[3][0];
                    trans.y = p->field_0x10[3][1];
                    trans.z = p->field_0x10[3][2];
                    PSMTXRotAxisRad(rot, &x, ang * 0.25f);
                    PSMTXConcat(rot, p->field_0x10, p->field_0x10);
                    TransMatrix(p->field_0x10, trans);
                    break;
                }
                case 1: {
                    Vec x, z, trans, side;
                    Vec up = { 0.0f, 1.0f, 0.0f };
                    Vec front;
                    Mtx rot;
                    Vec y;
                    Mtx rel, arm_inv;

                    PSMTXInverse(arm->field_0x10, arm_inv);
                    PSMTXConcat(arm_inv, hand->field_0x10, rel);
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
                    f32 ang = VecAngle(front, z);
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
                    y.x = arm->field_0x10[1][0];
                    y.y = arm->field_0x10[1][1];
                    y.z = arm->field_0x10[1][2];
                    trans.x = arm->field_0x10[3][0];
                    trans.y = arm->field_0x10[3][1];
                    trans.z = arm->field_0x10[3][2];
                    PSMTXRotAxisRad(rot, &y, ang * 0.5f);
                    PSMTXConcat(rot, arm->field_0x10, arm->field_0x10);
                    TransMatrix(arm->field_0x10, trans);
                    y.x = p->field_0x10[1][0];
                    y.y = p->field_0x10[1][1];
                    y.z = p->field_0x10[1][2];
                    trans.x = p->field_0x10[3][0];
                    trans.y = p->field_0x10[3][1];
                    trans.z = p->field_0x10[3][2];
                    PSMTXRotAxisRad(rot, &y, ang * 0.25f);
                    PSMTXConcat(rot, p->field_0x10, p->field_0x10);
                    TransMatrix(p->field_0x10, trans);
                    break;
                }
                }
                cParts* now = p;
                for (i = 0; i < 3; i++) {
                    PSMTXInverse(now->parent->field_0x10, inv);
                    PSMTXConcat(inv, now->field_0x10, now->field_0x50);
                    if (i == 2) {
                        now->pos.x = now->field_0x50[3][0];
                        now->pos.y = now->field_0x50[3][1];
                        now->pos.z = now->field_0x50[3][2];
                    }
                    SetCalcFlag(now, motion);
                    now = now->next_parts;
                }
            }
        } else {
            if (p->field_0x114 & IK_TOE) {
                cParts* arm = p->next_parts;
                cParts* wrist = arm->next_parts;
                cParts* hand = wrist->next_parts;
                solveLimb(p, arm, hand);
                PSMTXConcat(arm->field_0x10, wrist->field_0x50, wrist->field_0x10);

                Vec x, z, trans, side;
                Vec up = { 0.0f, 1.0f, 0.0f };
                Vec front;
                Mtx rot, rel, wrist_inv;

                PSMTXInverse(wrist->field_0x10, wrist_inv);
                PSMTXConcat(wrist_inv, hand->field_0x10, rel);
                x.x = rel[0][0];
                x.y = rel[0][1];
                x.z = rel[0][2];
                z.x = rel[2][0];
                z.y = rel[2][1];
                z.z = rel[2][2];
                PSVECCrossProduct(&x, &up, &front);
                f32 ang = VecAngle(front, z);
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
                x.x = wrist->field_0x10[0][0];
                x.y = wrist->field_0x10[0][1];
                x.z = wrist->field_0x10[0][2];
                trans.x = wrist->field_0x10[3][0];
                trans.y = wrist->field_0x10[3][1];
                trans.z = wrist->field_0x10[3][2];
                PSMTXRotAxisRad(rot, &x, ang * 0.5f);
                PSMTXConcat(rot, wrist->field_0x10, wrist->field_0x10);
                TransMatrix(wrist->field_0x10, trans);
                x.x = arm->field_0x10[0][0];
                x.y = arm->field_0x10[0][1];
                x.z = arm->field_0x10[0][2];
                trans.x = arm->field_0x10[3][0];
                trans.y = arm->field_0x10[3][1];
                trans.z = arm->field_0x10[3][2];
                PSMTXRotAxisRad(rot, &x, ang * 0.25f);
                PSMTXConcat(rot, arm->field_0x10, arm->field_0x10);
                TransMatrix(arm->field_0x10, trans);
                x.x = p->field_0x10[0][0];
                x.y = p->field_0x10[0][1];
                x.z = p->field_0x10[0][2];
                trans.x = p->field_0x10[3][0];
                trans.y = p->field_0x10[3][1];
                trans.z = p->field_0x10[3][2];
                PSMTXRotAxisRad(rot, &x, ang * 0.125f);
                PSMTXConcat(rot, p->field_0x10, p->field_0x10);
                TransMatrix(p->field_0x10, trans);

                cParts* now = p;
                for (i = 0; i < 4; i++) {
                    PSMTXInverse(now->parent->field_0x10, inv);
                    PSMTXConcat(inv, now->field_0x10, now->field_0x50);
                    if (i == 3) {
                        now->pos.x = now->field_0x50[3][0];
                        now->pos.y = now->field_0x50[3][1];
                        now->pos.z = now->field_0x50[3][2];
                    }
                    SetCalcFlag(now, motion);
                    now = now->next_parts;
                }
            }
        }
    }
}
