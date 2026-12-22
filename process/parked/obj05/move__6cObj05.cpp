/* cObj05::move, 3,440 bytes. 99.65%, class: regs (860 of 860 instructions, 3 other registers).
   Only the place of the absolute value differs: the game has lwc1 f0; add.s f0,f0,f2; abs.s f1,f0,
   this gives lwc1 f1; add.s f1,f1,f2; abs.s f1,f1.
   Tried: the sum written directly in fabsf (2 instructions fewer: the member is not loaded again),
   ABSF (99.88%: registers right, but one addiu v0,zero,2 more, the jump to the last block can not
   skip it behind an asm), inline functions with value/pointer/reference, result or angle variable
   shared with other blocks, conditional expressions, constant on the left.
   Next: a form in which the angle and the result are two registers without ABSF (compare
   fabsf(pos->y - model->pos.y) in obj_gon.cpp, which gives abs.s f1,f0). */
void cObj05::move()
{
    OBJ05_WORK* w = &wk;

    if (w->scale_start <= w->time) {
        w->scale += w->scale_speed;
        w->scale_speed *= w->scale_rate;
        if (w->scale <= 0.0f) {
            ObjMgr.destroy(this);
            return;
        }
    }
    PSVECAdd(&ang, &w->ang_speed, &ang);
    if (w->fade_in_time < w->time) {
        if (w->time >= w->fade_in_time + w->keep_time) {
            w->r *= w->r_rate;
            w->g *= w->g_rate;
            w->b *= w->b_rate;
            w->a *= w->a_rate;
            if (w->r > 255.0f) {
                w->r = 255.0f;
            }
            if (w->g > 255.0f) {
                w->g = 255.0f;
            }
            if (w->b > 255.0f) {
                w->b = 255.0f;
            }
            if (w->a > 255.0f) {
                w->a = 255.0f;
            }
            if (w->a < 4.0f) {
                ObjMgr.destroy(this);
                return;
            }
        }
    } else if (w->fade_in_time) {
        float rate = (float)w->time / (float)w->fade_in_time;
        w->a = w->start_color.a * rate;
    }
    if (field_0x157 != 2) {
        if (w->a < 250.0f) {
            field_0x157 = 8;
        } else {
            field_0x157 = 0;
        }
    }
    if (w->life && w->time >= w->life) {
        ObjMgr.destroy(this);
        return;
    }
    w->time++;
    model_info->color.r = (int)w->r;
    model_info->color.g = (int)w->g;
    model_info->color.b = (int)w->b;
    model_info->color.a = 0xFF;
    field_0x188 = w->a * (1.0f / 128.0f);
    sca.y = w->height * w->scale;
    sca.z = sca.x = w->width * w->scale;
    if (w->power != 0.0f || w->rot != 0.0f) {
        float reach = (w->time + 1) * (w->spread * 2 + 1) + 1.0f;
        float power = w->power * 4096.0f / reach;
        float random = w->random * (1.0f / 32.0f);
        float rot = w->rot * 0.005f;
        cParts* parts = this->parts;
        for (u32 i = 0; i < parts_num; i++) {
            Mtx inv;
            Vec dir;
            Vec old_world;
            Vec speed;
            Vec reflect;
            Vec hit_pos;
            Vec normal;
            if (parts->brk.state == 0) {
                PSVECAdd(&pos, &w->center, &dir);
                PSVECSubtract(&parts->world, &dir, &dir);
                if (PSVECMag(&dir) < reach || w->spread == 0xFF) {
                    parts->brk.state = 1;
                    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                        dir.y = 1.0f;
                    }
                    VECNormalize(&dir, &parts->brk.speed);
                    PSVECScale(&parts->brk.speed, &parts->brk.speed, power);
                    parts->brk.speed.x += power * random * fRandSeed1_1(&w->seed);
                    parts->brk.speed.y += power * random * fRandSeed1_1(&w->seed);
                    parts->brk.speed.z += power * random * fRandSeed1_1(&w->seed);
                    parts->brk.ang_speed.x = rot * fRandSeed1_1(&w->seed);
                    parts->brk.ang_speed.y = rot * fRandSeed1_1(&w->seed);
                    parts->brk.ang_speed.z = rot * fRandSeed1_1(&w->seed);
                }
            }
            if (parts->brk.state == 1) {
                EspMTXInverse(&parts->parent->field_0x10, &inv);
                PSMTXMultVecSR(inv, &parts->brk.speed, &speed);
                PSVECAdd(&parts->pos, &speed, &parts->pos);
                PSVECScale(&parts->brk.speed, &parts->brk.speed, w->speed_rate);
                parts->brk.speed.y += w->gravity;
                PSVECAdd(&parts->ang, &parts->brk.ang_speed, &parts->ang);
                parts->ang.x = LIMIT_ANGLE(parts->ang.x);
                parts->ang.y = LIMIT_ANGLE(parts->ang.y);
                parts->ang.z = LIMIT_ANGLE(parts->ang.z);
                old_world = parts->world;
                PSMTXMultVec(parts->parent->field_0x10, &parts->pos, &parts->world);
                int hit = 0;
                if (w->flag & 2) {
                    if (SatMgr.hitCheck(old_world, parts->world, &hit_pos, &normal, 0, 0)) {
                        parts->world = hit_pos;
                        PSVECAdd(&normal, &parts->world, &parts->world);
                        hit = 1;
                        float length = RootSumSquare3(&parts->brk.speed);
                        normal.x = -normal.x;
                        normal.y = -normal.y;
                        normal.z = -normal.z;
                        C_VECReflect(&parts->brk.speed, &normal, &reflect);
                        PSVECScale(&reflect, &parts->brk.speed, length * w->friction);
                        PSVECScale(&parts->brk.ang_speed, &parts->brk.ang_speed, -0.8f);
                    }
                } else if (w->flag & 1) {
                    tagVec* floor_normal;
                    float floor = EatMgr.getFloor(&parts->world, &floor_normal, 600.0f, 100000.0f, 0);
                    float height = w->floor_height;
                    if (parts->world.y - height < floor) {
                        hit = 1;
                        parts->brk.speed.x *= w->friction;
                        parts->brk.speed.y *= -w->bounce;
                        parts->brk.speed.z *= w->friction;
                        parts->world.y = floor + height;
                        PSVECScale(&parts->brk.ang_speed, &parts->brk.ang_speed, 0.8f);
                        if (w->flag & 8) {
                            parts->ang.x = LIMIT_ANGLE(parts->ang.x);
                            parts->ang.y = LIMIT_ANGLE(parts->ang.y);
                            parts->ang.z = LIMIT_ANGLE(parts->ang.z);
                            parts->ang.x += PI / 2.0f;
                            PSVECScale(&parts->brk.ang_speed, &parts->brk.ang_speed, -0.9f);
                            float y = parts->ang.y;
                            PSVECScale(&parts->ang, &parts->ang, 0.55f);
                            parts->ang.y = y;
                            parts->ang.x -= PI / 2.0f;
                        }
                    }
                }
                if (hit) {
                    PSMTXMultVec(inv, &parts->world, &parts->pos);
                    if (PSVECMag(&parts->brk.speed) < 15.0f) {
                        if (w->flag & 8) {
                            float tilt = parts->ang.x;
                            tilt += PI / 2.0f;
                            if (fabsf(tilt) > 0.4f) {
                                parts->ang.x = LIMIT_ANGLE(parts->ang.x);
                                parts->ang.y = LIMIT_ANGLE(parts->ang.y);
                                parts->ang.z = LIMIT_ANGLE(parts->ang.z);
                                parts->ang.x += PI / 2.0f;
                                PSVECScale(&parts->brk.ang_speed, &parts->brk.ang_speed, -0.7f);
                                float y = parts->ang.y;
                                PSVECScale(&parts->ang, &parts->ang, 0.8f);
                                parts->ang.y = y;
                                parts->ang.x -= PI / 2.0f;
                            } else {
                                parts->brk.state = 2;
                            }
                        } else {
                            parts->brk.state = 2;
                        }
                    }
                }
            }
            parts = parts->next_parts;
        }
    }
    matUpdate();
}
