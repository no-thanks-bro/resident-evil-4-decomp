/* r1_fly (em_mine), parked at 97.13% (97.42% with the order of the third round), class order (the length is right, 349 instructions).
   Left: the last `else` of the hit branch (no effect info, no water: est_id 0, est_no 0x36, se_type 1, se_no 0x14, state 1/2/0/0, SndCall).
   The game: 0x14 in v1 stored first, then est_no, est_id's zero late; the constant 1 is shared by se_type and r_no[0].
   Tried: all 24 orders of the four values before the state, setRno inline or direct in each place, 560 of the 1680
   interleavings of the four values with the four direct writes of r_no (best: this one).
   With it back, its declaration and `homing` are static again.
   All 1680 interleavings are tried by now (best 97.13%), also an inline helper that sets the four values, before and after setRno (96.57%).
   Third round: 1,500 random orders of all eight writes, r_no in any order: best 97.42% (se_no, est_id, r_no[1], est_no, se_type, r_no[2],
   r_no[3], r_no[0]); two orders with r_no together after the four values and the four values in any order give 95.42% or 94.84%.
   A hint: `if (wk->hit_wall) { r_no.. } else { r_no.. }` with equal arms behind the four values gives exactly the game's registers
   (1 in a1, 0x14 in v1, 0x36 and 2 in v0) but leaves the `lbu` and a block that is not scheduled together with the call. So in the game
   the values and r_no were given registers in two blocks, or the arguments of SndCall were there earlier (the game sets t0 and t1 first).
   The sister r1_flyArrow has `if (type == TYPE_BOMB_ARROW) setBomb(); else r_no..` at this place.
   Next: something that ends a block before the registers are given and is gone before the second scheduling. */
static void r1_fly(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec d;
    Vec cross;
    AtEffInfo* info;

    switch (em->r_no[2]) {
    case 0:
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0, 0x38, 0, wk->esp_no, em, NULL);
        wk->life_timer = 210;
        em->r_no[2]++;
    case 1:
        if (wk->life_timer) {
            wk->life_timer--;
        } else {
            em->setBomb();
            return;
        }
        break;
    }
    if (em->field_0x11d == cEmMine::TYPE_HOMING) {
        if (wk->straight_timer) {
            wk->straight_timer--;
        } else {
            searchTarget(em, 0);
            homing(em);
        }
    }
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (checkHitEm(em)) {
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        return;
    }
    wk->hit_wall = 0;
    u32 attr = EatMgr.hitCheck(em->old_pos, em->pos, &cross, &wk->normal, 0, 0x404000);
    if (attr) {
        float water;
        if (attr & 0x40) {
            em->setBomb();
            return;
        }
        wk->hit_wall = 1;
        em->pos = cross;
        info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)EatGetEffectType(attr));
        if (info) {
            if (info->field_0x00 & 1) {
                if (!(info->field_0x04 == 0xD6 && info->field_0x08 == 1)) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, info->field_0x04, info->field_0x08, 0, 0, NULL, NULL);
                }
            }
            wk->est_id = info->field_0x34;
            wk->est_no = info->field_0x38;
            if (info->field_0x00 & 1) {
                wk->se_type = 1;
                wk->se_no = 0x17;
                wk->hit_wall = 0;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                wk->se_type = 1;
                wk->se_no = 0x14;
                SndCall(2, 0x14, &em->pos, 0, 0, em);
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (GetWaterHeight(em->pos, &water) && em->pos.y <= water) {
            em->pos.y = water;
            wk->hit_wall = 0;
            info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)2);
            if (info) {
                if (!(info->field_0x04 == 0xD6 && info->field_0x08 == 1)) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, info->field_0x04, info->field_0x08, 0, 0, NULL, NULL);
                }
                wk->est_id = info->field_0x34;
                wk->est_no = info->field_0x38;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
            } else {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, (u32)0, 0x3A, 0, 0, NULL, NULL);
                wk->est_id = 0;
                wk->est_no = 0x39;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
                wk->est_no = 0x39;
                wk->est_id = 0;
            }
            wk->se_type = 1;
            wk->se_no = 0x17;
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        } else {
            wk->est_id = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            wk->se_no = 0x14;
            wk->est_no = 0x36;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->se_type = 1;
            SndCall(2, 0x14, &em->pos, 0, 0, em);
        }
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
    } else {
        float water;
        if (GetWaterHeight(em->pos, &water) && em->pos.y <= water) {
            em->pos.y = water;
            info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)2);
            if (info) {
                if (!(info->field_0x04 == 0xD6 && info->field_0x08 == 1)) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, info->field_0x04, info->field_0x08, 0, 0, NULL, NULL);
                }
                wk->est_id = info->field_0x34;
                wk->est_no = info->field_0x38;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
            } else {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, (u32)0, 0x3A, 0, 0, NULL, NULL);
                wk->est_id = 0;
                wk->est_no = 0x39;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
                wk->est_no = 0x39;
                wk->est_id = 0;
            }
            wk->se_type = 1;
            wk->se_no = 0x17;
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            PSVECSubtract(&em->pos, &em->old_pos, &d);
            em->ang.x = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
            em->ang.y = Vu0Atan2f(d.x, d.z);
            em->ang.z = 0.0f;
            RotMatrix(em->field_0x10, em->ang);
            TransMatrix(em->field_0x10, em->pos);
            em->partsWorldCalc();
        }
    }
}
