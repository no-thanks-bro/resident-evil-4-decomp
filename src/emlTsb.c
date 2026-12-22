#include "emlTsb.h"
#include "cselib.h"
#include "emlSe.h"
#include "libc.h"

static TSB_HEAD* tsb_addr[BANK_MAX];
static void (*key_on_func)(SE_PARAM* se, TSB_DATA* data);

int mlTsbInit() {
    u32 i;

    for (i = 0; i < BANK_MAX; i++) {
        tsb_addr[i] = NULL;
    }
    key_on_func = NULL;
    return 0;
}

int mlTsbExecServer() {
    return 0;
}

int mlTsbSetBankAddr(int bank, void* tsb) {
    tsb_addr[bank] = tsb;
    return 0;
}

TSB_DATA* mlTsbGetDataAddr(u32 bank, u32 no) {
    if (tsb_addr[bank] == NULL) {
        return NULL;
    }
    return no < tsb_addr[bank]->num ? &tsb_addr[bank]->data[no] : NULL;
}

static int requestKeyOn(TSB_DATA* data, SE_PARAM* se, int prog) {
    if (data->flag & SE_FLAG_GLOBAL) {
        se->flag = data->flag & ~SE_FLAG_BANK;
    } else {
        se->flag = data->flag | SE_FLAG_BANK;
    }
    if (key_on_func) {
        key_on_func(se, data);
    }
    return mlSeKeyOn(se, prog);
}

/* Does what the table says for a sound and for those that follow it */
u32 mlTsbRequest(u16 bank, u16 no, TSB_REQUEST* request) {
    SE_PARAM se;
    TSB_DATA* data;
    u32 result;
    u16 next;

    memset(&se, 0, sizeof(se));
    result = 0;
    while (1) {
        data = mlTsbGetDataAddr(bank, no);
        if (data == NULL) {
            return 0xFFFFFFFF;
        }
        se.flag = data->flag;
        se.bank = bank;
        se.note = data->note;
        se.vol = data->vol;
        se.pan = data->pan;
        se.pitch = data->pitch;
        se.priority = data->priority;
        se.id1 = data->id1;
        se.id2 = data->id2;
        se.field_0x18 = data->field_0x10;
        se.attr = data->attr;
        se.field_0x12 = data->field_0x14;
        se.note += request->note;
        se.id1 += request->id1;
        se.id2 += request->id2;
        se.priority += request->priority;
        se.vol += request->vol;
        se.pan += request->pan;
        se.pitch += request->pitch;
        se.field_0x18 += request->field_0x20;
        se.field_0x12 += request->field_0x24;
        se.vol = se.vol * request->vol_rate / 100;
        se.attr |= request->attr;
        se.song_vol = request->song_vol;
        se.song_pan = request->song_pan;
        switch (data->kind) {
        case TSB_KEY_ON:
            result = requestKeyOn(data, &se, data->prog + request->prog);
            break;
        case TSB_KEY_OFF:
            result = mlSeKeyOff(&se);
            break;
        case TSB_STOP:
            result = mlSeStop(&se);
            break;
        case TSB_LFO:
            result = mlSeSetLfo(&se, data->lfo[0], data->lfo[1], data->lfo[2], data->lfo[3]);
            break;
        case TSB_NONE:
        case TSB_KIND_MAX:
            break;
        }
        next = data->next;
        if (next == 0xFFFF || next == no) {
            return result;
        }
        no = next;
    }
}
