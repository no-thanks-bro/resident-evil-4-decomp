/* SndCall: 99.69%, class flow, 642 of 644 instructions. Everything matches but one place, the test before the voice is
   filled in (0x538):   lb v0,vol; beqz v0,RET0; lb v0,vol2; beqz v0,RET0; li v0,1; bnez v0,NEXT; RET0: return 0
   The two instructions `beqz v0` / `li v0,1` are missing here: the game sets a flag to 1 and still tests it.
   Tried (about 700 forms by variants.py): inline functions with every return type and order of returns, a flag set in
   one or both branches, through a second variable, goto, do/while, nested functions per volume. They give `sltu`,
   `movz`, or one `daddu v0,zero,zero` too many (flag set in both branches through a second variable: 99.38%).
   `if (vol == 0 || vol2 == 0) return 0; ok = 1; if (!ok) return 0;` has the right branches when ok lies in memory
   (sh + lb too many); so in the game something keeps the compiler from seeing that ok is 1 at the test.
   Newer (600 forms): on the way out ok has the register and the value of the volume itself, `ok = vol;` (0), so nothing is loaded there:
   `static inline s8 F(s8 a, s8 b) { s8 r; if (a == 0) r = a; else if (b == 0) r = b; else r = 1; return r; }` has 644 instructions and the right blocks, 99.53%: only
   `beqz v0; li v0, 1` for the second volume is `li v0, 1; movz v0, v1, v1`. What is missing is what stops that movz (two instructions in the last arm).
   Next idea: a third condition that is an inline function, or a label between the store and the test.
   When it matches: the helpers it calls are static again (SndGetPan .. SndSetRndSe, SndCalcPos), no include_asm.h, and
   the file must give its own data. */
int SndCall(u16 blk, u16 no, tagVec* pos, u8 em, u32 flag, cModel* model)
{
    SE_PARAM param;
    s8 vol;
    s8 vol2;
    float ang;
    float dist;
    u32 guid;
    u32 guid2 = 0;
    int vol2_curve = 0;
    int vol_curve = 0;
    int pitch_curve = 0;
    int curve = 0;
    u8 plain = 0;
    int dir_move;
    int floor = 0;
    int dist_move;
    int ret;
    int dir_on;
    int dist_on;
    s16 pitch;
    int pan;
    int pan2;
    SND_SIT* sit;

    memset(&param, 0, sizeof(param));
    if (DBG_CK(DEBUG_FLAG_4C)) {
        return 0;
    }
    dir_move = 1;
    dir_on = 1;
    dist_move = 1;
    dist_on = 1;
    switch (blk) {
    case 8:
        ret = SndSetEmSe(&blk, &no, em);
        break;
    case 5:
        ret = SndSetFootSe(&no, pos);
        break;
    case 2:
        ret = SndSetCoreSe(&no, pos);
        break;
    case 3:
    case 4:
    case 6:
    case 7:
    default:
        SndSetRndSe(blk, &no);
        ret = SndBlkCheck(blk, no);
        if (!ret) {
            SndNoDataLog(blk, no);
        }
        break;
    }
    if (!ret) {
        return 0;
    }
    if (blk == 3 || blk == 4) {
        if (blk == 3) {
            ealMidSeqPlay(0, seqBuf[0]);
        } else {
            ealMidSeqPlay(1, seqBuf[1]);
        }
        if (blk == 3 || blk == 4) {
            if (flag & 0xFF) {
                vol = flag;
                vol2 = flag;
            } else {
                vol = SndGetBgmVol(blk, no);
            }
            pSnd->seq[blk - 3].used = 1;
            pSnd->seq[blk - 3].id = blk - 3;
            pSnd->seq[blk - 3].vol = vol;
            pSnd->seq[blk - 3].vol_def = SndGetBgmVol(blk, no);
            pSnd->seq[blk - 3].no = no;
            pSnd->seq[blk - 3].vol_add = 0;
            pSnd->seq[blk - 3].vol_to = pSnd->seq[blk - 3].vol;
            pSnd->seq[blk - 3].mute = 0;
            ealMidSeqSetSongVol(blk - 3, pSnd->seq[blk - 3].vol);
        }
        return 1;
    }
    if (!Flg_ck(sitfg, blk)) {
        return 0;
    }
    sit = Snd_get_sit_adrs(blk, no);
    vol = sit->vol;
    vol2 = sit->vol2;
    pan = sit->pan;
    pan2 = sit->pan2;
    pitch = 0;
    if (sit->kind == 1 || sit->kind == 4 || STA_CK(STATUS_FLAG_0D)) {
        dist_move = 0;
        dist_on = 0;
        dir_move = 0;
        dir_on = 0;
    } else if (sit->dist == -1) {
        dist_on = 0;
    }
    u8 on; /* FAKE: the number goes through a variable */
    if (sit->flag & 4) {
        on = 1;
        plain = on;
    }
    if (pos) {
        SndCalcPos(&ang, NULL, &dist, pos);
        if (plain == 0 && dir_on == 1) {
            if (sit->pan < 0) {
                pan = SndGetPan(ang);
            } else {
                pan = sit->pan;
                dir_move = 0;
            }
            if (sit->pan2 < 0) {
                pan2 = SndGetPan2(ang);
            } else {
                pan2 = sit->pan2;
                dir_move = 0;
            }
        }
    } else {
        dist_move = 0;
        dist_on = 0;
        dir_move = 0;
    }
    if (sit->dist >= 0 && pSnd->stb && pSnd->stb->dist[sit->dist]) {
        SND_DIST* d = (SND_DIST*)((u32)pSnd->stb + pSnd->stb->dist[sit->dist]);
        if (dist_on == 1) {
            int surround = pSys->sound_mode != CSE_SOUND_SURROUND;
            vol2_curve = d->vol2_curve;
            vol_curve = d->vol_curve;
            vol = SndGetDistVol(vol, vol_curve, dist);
            vol2 = SndGetDistVol(vol2, vol2_curve, dist);
            pitch_curve = d->pitch_curve[surround];
            pitch = SndGetDistPitch(pitch_curve, dist);
            curve = d->field_0x4[surround];
        } else {
            dist_move = 0;
        }
    } else {
        dist_move = 0;
    }
    if (flag & 0xFF) {
        vol = flag;
        vol2 = flag;
        dist_move = 0;
    }
    SndSetWallVol(sit, &vol, &vol2, pos);
    SndSetAreaVol(sit, &vol, &vol2, pos);
    if (sit->floor_vol) {
        if (pos == NULL) {
            floor = 1;
        }
        dist_move = 1;
        SndSetFloorVol(sit, &vol, &vol2);
    }
    if (!(vol && vol2)) {
        return 0;
    }
    if (pan == -1) {
        pan = 0x40;
    }
    if (pan2 == -1) {
        pan2 = 0x40;
    }
    param.flag = 0;
    param.attr = 0;
    if (sit->field_0x02 == 0 && sit->id1 == 0 && sit->id2 == 0) {
        param.flag |= 0x2900;
    } else {
        param.flag |= 0x2968;
    }
    if (sit->attr == -1) {
        param.attr = 0xF;
    } else {
        param.attr = 2;
    }
    if (pSys->sound_mode == CSE_SOUND_SURROUND && sit->kind) {
        if (pan2 < 0x40) {
            param.attr |= 0x80;
        }
        if (pan > 0x40) {
            param.attr |= 0x40;
        }
        param.vol = vol2;
    } else {
        param.vol = vol;
    }
    param.pan = pan;
    param.priority = sit->priority;
    param.bank = blk;
    param.note = sit->prog;
    param.id1 = sit->id1;
    param.id2 = sit->id2;
    param.field_0x12 = sit->field_0x02;
    param.song_vol = 0x7F;
    param.song_pan = 0x7F;
    if (sit->pitch != sit->pitch_max) {
        s16 range = sit->pitch_max - sit->pitch;
        s16 add;
        if (range <= 16) {
            add = Snd_rnd() % (range + 1);
        } else {
            add = (u8)(Snd_rnd() % 17u);
            add *= range / 16;
        }
        add += sit->pitch;
        pitch += add;
    } else {
        pitch += sit->pitch;
    }
    param.pitch = pitch;
    guid = mlSeKeyOn(&param, sit->prog >> 8);
    if (sit->flag & 0x2000) {
        sit++;
        param.flag = 0;
        if (sit->field_0x02 == 0 && sit->id1 == 0 && sit->id2 == 0) {
            param.flag |= 0x2900;
        } else {
            param.flag |= 0x2968;
        }
        param.priority = sit->priority;
        param.bank = blk;
        param.note = sit->prog;
        param.id1 = sit->id1;
        param.id2 = sit->id2;
        param.pan = sit->pan;
        param.song_vol = 0x7F;
        param.song_pan = 0x7F;
        if (param.pan == -1) {
            param.pan = 0x40;
        }
        param.pitch = pitch;
        param.field_0x12 = sit->field_0x02;
        guid2 = mlSeKeyOn(&param, sit->prog >> 8);
    }
    if (blk == 3 || blk == 4) {
        pSnd->seq[blk - 3].used = 1;
        pSnd->seq[blk - 3].id = guid;
        pSnd->seq[blk - 3].vol = vol;
        pSnd->seq[blk - 3].vol_def = sit->vol;
        pSnd->seq[blk - 3].no = no;
    }
    if (sit->kind == 3 || sit->kind == 5) {
        dist_move = 0;
        dir_move = 0;
    }
    if (guid) {
        if (dir_move || dist_move || sit->kind == 4 || sit->kind == 5) {
            for (int i = 0; i < SND_SE_NUM; i++) {
                SND_SE* se = &pSnd->se[i];
                if (se->flag == 0) {
                    se->flag = plain | 0x80;
                    if (sit->kind == 4 || sit->kind == 5) {
                        se->flag = plain | 0xC0;
                    }
                    se->guid = guid;
                    se->guid2 = guid2;
                    se->no = no;
                    se->blk = blk;
                    se->vol2_curve = vol2_curve;
                    se->vol_curve = vol_curve;
                    se->pitch_curve = pitch_curve;
                    se->field_0x04 = curve;
                    se->dir = dir_move;
                    se->dist = dist_move;
                    se->floor = floor;
                    se->model = model;
                    if (pos) {
                        se->pos.x = pos->x;
                        se->pos.y = pos->y;
                        se->pos.z = pos->z;
                        if (flag & 0x80000000 || model) {
                            se->pos_p = pos;
                        }
                    }
                    se->vol = vol;
                    break;
                }
            }
        }
    }
    return guid;
}
