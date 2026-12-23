/* MotionMove: 40% as printed (one row out of step early), 726 of 719 instructions; frame and stack match, the flow does too.
   It needs two asm helpers, now in include/vu0model.h: SavePoseM (`lq` x3 into $8-$10, `sq` x3) and ClearPose (`sq $0` x3),
   both for the angle, place and size of a part, in this order. The compiler takes v0, not $8, and `por` for a zero vector.
   AddPose is vector code and may stand in vu0model.h.
   To do: model is in s4 and info in s3 in the game, ours the other way round (one use of info too many, or a declaration
   order); matBlend is called once, at the end of both halves; the hokan and the IK part are not compared yet. */
extern f32 g_cam_circle_dist;
extern f32 g_cam_front_dist;
extern f32 cam_model_height;
extern u32 blend_marked;
extern f32 sca_same;
extern f32 sca_inverse;
inline void SavePoseM(cParts* p)
{
    asm("lq $8, %3\n"
        "lq $9, %4\n"
        "lq $10, %5\n"
        "sq $8, %0\n"
        "sq $9, %1\n"
        "sq $10, %2"
        : "=m"(p->field_0x220), "=m"(p->field_0x210), "=m"(p->field_0x230) : "m"(p->ang), "m"(p->pos), "m"(p->sca) : "$8", "$9", "$10");
}
inline void ClearPose(cParts* p)
{
    asm("sq $0, %0\n"
        "sq $0, %1\n"
        "sq $0, %2"
        : "=m"(p->ang), "=m"(p->pos), "=m"(p->sca));
}
inline void AddPose(cParts* p)
{
    asm("lqc2 vf20, %3\n"
        "lqc2 vf21, %4\n"
        "lqc2 vf22, %5\n"
        "lqc2 vf23, %0\n"
        "lqc2 vf24, %1\n"
        "lqc2 vf25, %2\n"
        "vadd.xyzw vf26, vf20, vf23\n"
        "vadd.xyzw vf27, vf21, vf24\n"
        "vadd.xyzw vf28, vf22, vf25\n"
        "sqc2 vf26, %0\n"
        "sqc2 vf27, %1\n"
        "sqc2 vf28, %2"
        : "=m"(p->ang), "=m"(p->pos), "=m"(p->sca) : "m"(p->field_0x220), "m"(p->field_0x210), "m"(p->field_0x230));
}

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
    bool visible = true;
    bool scaled = false;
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
            f32 ratio = model->field_0x310->blend_ratio;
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
                if (pPL != model && pG->room_no >= 0x400 && pG->room_no <= 0x404) {
                    model->motion.state |= 0x400000;
                }
            }
        }
    }
    MotionMoveCore(model, info, NULL);
    MotionSequenceCtrl(info);
    if (visible != true) {
        model->motion.state |= 0x100000;
    } else {
        cParts* p;
        model->partsMatCalc();
        if (model->motion.state & 0x100000) {
            model->motion.hokan_count = 0;
        }
        model->motion.state &= ~0x100000;
        model->motion.flag &= ~0x2000;
        if (model->field_0x310) {
            model->field_0x310->state |= 0x8000000;
            f32 ratio = model->field_0x310->blend_ratio;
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
            f32 sca_x = model->sca.x;
            f32 sca_y = model->sca.y;
            f32 sca_z = model->sca.z;
            if ((sca_x != 0.0f || sca_y != 0.0f || sca_z != 0.0f) && (sca_x != 1.0f || sca_y != 1.0f || sca_z != 1.0f)) {
                PSMTXScale(inverse, 1.0f / sca_x, 1.0f / sca_y, 1.0f / sca_z);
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
            for (int i = 0; i < table->num; i++) {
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
    model->ang.y = LIMIT_ANGLE(model->ang.y);
    return model->motion.field_0xbe;
}
