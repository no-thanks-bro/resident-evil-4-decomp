#include "se_at.h"
#include "global.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"

void SeAtInit()
{
    SND_WORK* snd = &Snd;

    snd->se_at_file = (SE_AT_FILE*)GetDataExt(pG->room_data, "ESE", 0);
    if (snd->se_at_file) {
        if (snd->se_at_file->version != 0x100) {
            snd->se_at_file = NULL;
            snd->se_at = NULL;
        } else {
            snd->se_at = snd->se_at_file->item;
        }
    }
}

/* Every frame: plays the sounds whose time has come. */
void SeAtCheck()
{
    SND_WORK* snd = &Snd;

    if (pG->field_0x1c4 & 0x800) {
        return;
    }
    if (pG->r_no != 3) {
        return;
    }
    if (snd->se_at_file == NULL) {
        return;
    }
    for (int i = 0; i < snd->se_at_file->num; i++) {
        SE_AT* p = &snd->se_at[i];

        if (p->flag & 1 && p->count >= 0) {
            if (p->delay == 0) {
                if (p->timer == 0) {
                    Vec* pos = NULL;
                    if ((p->attr & 1) == 0) {
                        pos = &p->pos;
                    }
                    if (SndCall(p->bank, p->se, pos, 0, 0, NULL)) {
                        if (p->count == 1) {
                            p->count = -1;
                        } else {
                            if (p->count) {
                                p->count--;
                            }
                            if (p->interval == 0) {
                                if (p->rnd_num == 0) {
                                    p->timer = p->rnd_min + Rnd();
                                } else {
                                    p->timer = p->rnd_min + Rnd() % p->rnd_num;
                                }
                            } else {
                                p->timer = p->interval;
                            }
                        }
                    }
                } else {
                    p->timer--;
                }
            } else {
                p->delay--;
            }
        }
    }
}

int SeAtSetOnOff(u32 id, u8 on)
{
    SE_AT* p = GetSeAtPtr(id);
    int ret = 0;

    if (p) {
        if (on == 1) {
            p->flag |= 1;
        } else {
            p->flag &= ~1;
        }
        ret = 1;
    }
    return ret;
}

SE_AT* GetSeAtPtr(u32 id)
{
    if (Snd.se_at_file == NULL) {
        return NULL;
    }
    for (u32 i = 0; i < Snd.se_at_file->num; i++) {
        SE_AT* p = &Snd.se_at[i];
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

int SeAtSndCall(u32 id)
{
    SE_AT* p = GetSeAtPtr(id);

    if (p) {
        if (p->attr & 1) {
            return SndCall(p->bank, p->se, NULL, 0, 0, NULL);
        } else {
            return SndCall(p->bank, p->se, &p->pos, 0, 0, NULL);
        }
    }
    return 0;
}
