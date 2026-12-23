/* PenClothMove3: 99.14% [regs], 1519 of 1519 instructions, 13 places. In the last loop &parts->world is in s0, the matrix
   in s2 and &move in fp; ours: fp, s0, s2. Everything else is right (PenClothMove and PenClothMove2 match in this form).
   Tried without effect: the test with a pointer variable, turned round, nested, in an inline, in do-while(0), declared in
   another order; parent or to declared in the loop makes it worse. 46 forms of the two ClothAtCk arms (inline helper with four kinds
   of parameter, locals, one call, arms turned round): registers never change.
   Cause: the place of &parts->world (8 uses, length 126, priority 190) and parts->mat (8 uses, length 59, priority 406) are dealt
   out the other way round in the game. Either &parts->world is used about eight times (joined later), or a pseudo register that
   lives in one block over a call and sits in $s0 is copied into it: then parts->mat avoids $s0 (global.c, regs_someone_prefers). */
inline void ClothFloorCk(PARTS_CLOTH* wk, PARTS_CLOTH* parent, f32 floor)
{
    if (wk->pos.y < floor) {
        wk->pos.y = floor;
        if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
            wk->pos.x += fRand1_1();
            wk->pos.z += fRand1_1();
        }
    }
}

void PenClothMove3(cEm* em, CLOTH_INFO* info, bool check)
{
    Mtx mtx;
    Vec d;
    Vec wind;
    Vec move;
    Vec dir;
    u32 i;
    u8* no;
    cParts* parts;
    PARTS_CLOTH* wk;
    cParts* to;
    PARTS_CLOTH* parent;
    f32 length;
    f32 limit;
    f32 scale;

    if (info->num == 0) {
        return;
    }
    parts = em->getPartsPtr(0);
    f32 floor = -100000.0f;
    if (!(info->flag & 0x100)) {
        floor = SatMgr.getFloor(&parts->world, NULL, 600.0f, 100000.0f, 0) + 30.0f;
    }
    if (em->be_flag & 0x200000) {
        PenClothReset(em, info);
    }
    CLOTH_AT_WORK* at = NULL;
    bool use_at = !(info->flag & 1);
    if (use_at) {
        at = ClothAtSet(info->at_em ? info->at_em : em, info->at, info->at_num);
    }
    f32 rate = 1.0f;
    if (!(info->flag & 0x40)) {
        info->wind_ang += fRand0_1() * GlobalWindAdd;
        info->wind_ang = LIMIT_ANGLE(info->wind_ang);
        rate += Vu0Sinf(info->wind_ang);
        PSVECScale(&GlobalWind, &wind, rate);
    }
    no = info->parts_no;
    for (i = 0; i < info->num; i++, no++) {
        parts = getClothPartsAt(em, info, no);
        parts->cloth.at_flag = 0;
    }
    if (!(info->flag & 0x20)) {
        if (em->be_flag & 0x100000) {
            cParts* root = em->getPartsPtr(0);
            PSVECSubtract(&root->world, &root->old_world, &move);
        } else {
            cParts* root = em->getPartsPtr(0);
            PSVECSubtract(&root->world, &root->old_world, &move);
            PSVECScale(&move, &move, info->move_rate);
        }
        if (em->carry_flag & 1) {
            move = em->carry_move;
        }
        no = info->parts_no;
        for (i = 0; i < info->num; i++, no++) {
            parts = getClothPartsAt(em, info, no);
            PSVECAdd(&parts->cloth.pos, &move, &parts->cloth.pos);
            parts->cloth.old_pos = parts->cloth.pos;
            wk = &parts->cloth;
            if (info->gravity_tbl) {
                wk->speed.y -= info->gravity_tbl[i];
            } else {
                wk->speed.y -= info->gravity;
            }
            PSVECAdd(&wk->pos, &wk->speed, &wk->pos);
            if ((pG->status_flag[0] & 0x10) && !(info->flag & 0x40) && info->wind_rate) {
                rate = 0.0f;
                if (info->wind_phase) {
                    rate = info->wind_ang + info->wind_phase[i];
                    rate = LIMIT_ANGLE(rate);
                    rate = Vu0Sinf(rate) + 1.0f;
                    PSVECScale(&GlobalWind, &wind, rate);
                }
                if (info->wind_rate) {
                    PSVECScale(&GlobalWind, &wind, rate);
                    PSVECScale(&wind, &wind, info->wind_rate[i]);
                }
                PSVECAdd(&wk->pos, &wind, &wk->pos);
            }
            if (!(info->flag & 0x100) && wk->pos.y < floor) {
                wk->pos.y = floor;
                u32 no = info->parent_no[i];
                if (no < 0xFF) {
                    PARTS_CLOTH* to = &getClothParts(em, info, no)->cloth;
                    if (wk->pos.x == to->pos.x && wk->pos.z == to->pos.z) {
                        wk->pos.x += fRand1_1();
                        wk->pos.z += fRand1_1();
                    }
                }
            }
            if (wk->flag & 1) {
                wk->pos = wk->fix_pos;
            }
        }
    }
    if (!(info->flag & 0x10) && info->limit_ang) {
        no = info->parts_no;
        for (i = 0; i < info->num; i++, no++) {
            parts = getClothPartsAt(em, info, no);
            wk = &parts->cloth;
            if (wk->flag & 1) {
                continue;
            }
            u32 parent_no = info->parent_no[i];
            if (parent_no < 0xFF) {
                to = getClothParts(em, info, parent_no);
                parts->world = to->cloth.pos;
                PSVECSubtract(&to->cloth.pos, &to->world, &move);
                if (move.x == 0.0f && move.y == 0.0f && move.z == 0.0f) {
                    move = wk->axis;
                } else {
                    VECNormalize(&move, &move);
                }
            } else {
                PSMTXMultVecSR(parts->mat, &parts->cloth.axis, &move);
                VECNormalize(&move, &move);
            }
            PSVECSubtract(&wk->pos, &parts->world, &dir);
            length = SQRTF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                dir = wk->axis;
            } else {
                VECNormalize(&dir, &dir);
            }
            rate = acosf(PSVECDotProduct(&move, &dir));
            limit = info->limit_ang[i];
            if (rate > limit && rate < PI - 0.01f) {
                PSVECCrossProduct(&move, &dir, &d);
                PSMTXRotAxisRad(mtx, &d, rate * 0.2f + limit * 0.8f);
                PSMTXMultVecSR(mtx, &move, &wk->pos);
                PSVECScale(&wk->pos, &wk->pos, length);
                PSVECAdd(&wk->pos, &parts->world, &wk->pos);
            }
        }
    }
    if (!(info->flag & 2)) {
        for (u32 n = 0; n < info->repeat; n++) {
            no = info->parts_no;
            for (i = 0; i < info->num; i++, no++) {
                parts = getClothPartsAt(em, info, no);
                wk = &parts->cloth;
                if (!(info->flag & 4)) {
                    if (info->left2) {
                        u32 near_no = info->left2[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            parent = &to->cloth;
                            if (!(info->flag & 0x100)) {
                                ClothFloorCk(wk, parent, floor);
                                if (parent->pos.y < floor) {
                                    parent->pos.y = floor;
                                }
                            }
                            if (wk->flag & 1) {
                                wk->pos = wk->fix_pos;
                            }
                            if (parent->flag & 1) {
                                parent->pos = parent->fix_pos;
                            }
                        }
                    }
                    if (info->right2) {
                        u32 near_no = info->right2[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            parent = &to->cloth;
                            if (!(info->flag & 0x100)) {
                                ClothFloorCk(wk, parent, floor);
                                if (parent->pos.y < floor) {
                                    parent->pos.y = floor;
                                }
                            }
                            if (wk->flag & 1) {
                                wk->pos = wk->fix_pos;
                            }
                            if (parent->flag & 1) {
                                parent->pos = parent->fix_pos;
                            }
                        }
                    }
                    if (info->left) {
                        u32 near_no = info->left[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            parent = &to->cloth;
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = (length * 0.5f - wk->near_len[0]) * info->spring / length;
                            PSVECScale(&d, &d, scale);
                            PSVECAdd(&wk->pos, &d, &wk->pos);
                            PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                            if (!(info->flag & 0x100)) {
                                ClothFloorCk(wk, parent, floor);
                                if (parent->pos.y < floor) {
                                    parent->pos.y = floor;
                                }
                            }
                            if (wk->flag & 1) {
                                wk->pos = wk->fix_pos;
                            }
                            if (parent->flag & 1) {
                                parent->pos = parent->fix_pos;
                            }
                        }
                    }
                    if (info->right) {
                        u32 near_no = info->right[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            parent = &to->cloth;
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = (length * 0.5f - wk->near_len[1]) * info->spring / length;
                            PSVECScale(&d, &d, scale);
                            PSVECAdd(&wk->pos, &d, &wk->pos);
                            PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                            if (!(info->flag & 0x100)) {
                                ClothFloorCk(wk, parent, floor);
                                if (parent->pos.y < floor) {
                                    parent->pos.y = floor;
                                }
                            }
                            if (wk->flag & 1) {
                                wk->pos = wk->fix_pos;
                            }
                            if (parent->flag & 1) {
                                parent->pos = parent->fix_pos;
                            }
                        }
                    }
                }
                u32 parent_no = info->parent_no[i];
                if (parent_no < 0xFF) {
                    to = getClothParts(em, info, parent_no);
                    parent = &to->cloth;
                    PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                    length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                    scale = (length - wk->length) * 0.5f * info->spring / length;
                    PSVECScale(&d, &d, scale);
                    PSVECAdd(&wk->pos, &d, &wk->pos);
                    PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                    if (!(info->flag & 0x100)) {
                        ClothFloorCk(wk, parent, floor);
                        if (parent->pos.y < floor) {
                            parent->pos.y = floor;
                        }
                    }
                    if (wk->flag & 1) {
                        wk->pos = wk->fix_pos;
                    }
                    if (parent->flag & 1) {
                        parent->pos = parent->fix_pos;
                    }
                } else {
                    PSVECSubtract(&parts->world, &wk->pos, &d);
                    length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                    scale = (length - wk->length) * 0.5f * info->spring / length;
                    PSVECScale(&d, &d, scale);
                    PSVECAdd(&wk->pos, &d, &wk->pos);
                    if (!(info->flag & 0x100) && wk->pos.y < floor) {
                        wk->pos.y = floor;
                    }
                    if (wk->flag & 1) {
                        wk->pos = wk->fix_pos;
                    }
                }
            }
        }
    }
    no = info->parts_no;
    for (i = 0; i < info->num; i++, no++) {
        parts = getClothPartsAt(em, info, no);
        wk = &parts->cloth;
        parent = NULL;
        u32 parent_no = info->parent_no[i];
        if (parent_no < 0xFF) {
            to = getClothParts(em, info, parent_no);
            parts->world = to->cloth.pos;
            parent = &to->cloth;
        }
        if (!(info->flag & 8)) {
            PSVECSubtract(&wk->pos, &parts->world, &d);
            if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
                d = wk->axis;
            } else {
                VECNormalize(&d, &d);
            }
            PSVECScale(&d, &d, wk->length);
            PSVECAdd(&parts->world, &d, &wk->pos);
        }
        if (parent) {
            if (!(info->flag & 0x80) && check && ClothAtCk(&wk->pos, &parent->pos, at)) {
                wk->at_flag |= 1;
            }
        } else {
            if (!(info->flag & 0x80) && check && ClothAtCk(&wk->pos, &parts->world, at)) {
                wk->at_flag |= 1;
            }
        }
        if (!(info->flag & 0x100) && wk->pos.y < floor) {
            wk->pos.y = floor;
            if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                wk->pos.x += fRand1_1();
                wk->pos.z += fRand1_1();
            }
        }
        if (wk->flag & 1) {
            wk->pos = wk->fix_pos;
        }
        if (info->resist_tbl) {
            limit = info->resist_tbl[i];
        } else {
            limit = info->resist;
        }
        if (wk->at_flag & 1) {
            limit *= 0.3f;
        }
        PSVECSubtract(&wk->pos, &wk->old_pos, &wk->speed);
        PSVECScale(&wk->speed, &wk->speed, limit);
        PSMTXMultVecSR(parts->mat, &wk->axis, &move);
        PSVECSubtract(&wk->pos, &parts->world, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir = wk->axis;
        } else {
            VECNormalize(&dir, &dir);
        }
        rate = acosf(PSVECDotProduct(&move, &dir));
        if (rate > 0.01f && rate < PI - 0.01f) {
            PSVECCrossProduct(&move, &dir, &move);
            PSMTXRotAxisRad(mtx, &move, rate);
            PSMTXConcat(mtx, parts->mat, parts->mat);
        }
        TransMatrix(parts->mat, parts->world);
    }
}
