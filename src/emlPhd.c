#include "emlPhd.h"
#include "cselib.h"
#include "libc.h"

int IsSafeHeadChunk(void* chunk) {
    return strncmp(chunk, "Head", 4) == 0;
}

int IsSafeProgChunk(void* chunk) {
    return strncmp(chunk, "Prog", 4) == 0;
}

int IsSafeSmplChunk(void* chunk) {
    return strncmp(chunk, "Smpl", 4) == 0;
}

int IsSafeVagiChunk(void* chunk) {
    return strncmp(chunk, "Vagi", 4) == 0;
}

/* The number of splits of a program */
int GetNumSplit(void* phd, u8 prog) {
    PHD_PROG_CHUNK* chunk;
    u32 offset;

    if (IsSafeHeadChunk(phd) != true) {
        CSE_ERROR("無効なHEADチャンク\n");
        return CSE_ERR_HEAD;
    }
    chunk = (PHD_PROG_CHUNK*)((u8*)phd + ((PHD_HEAD*)phd)->prog_offset);
    if (IsSafeProgChunk(chunk) != true) {
        CSE_ERROR("無効なPROGチャンク\n");
        return CSE_ERR_PROG;
    }
    if (prog <= chunk->max) {
        offset = chunk->offset[prog];
        if (offset != 0xFFFFFFFF) {
            return ((PHD_PROG*)((u8*)chunk + offset))->split_num;
        }
    }
    return CSE_ERR_NO_PROG;
}

int GetPhdParam(PHD_PARAM* param, void* phd, u8 prog_no, u8 note, u8 split_no) {
    PHD_HEAD* head = phd;
    PHD_PROG_CHUNK* progs = (PHD_PROG_CHUNK*)((u8*)head + head->prog_offset);
    PHD_SMPL_CHUNK* smpls = (PHD_SMPL_CHUNK*)((u8*)head + head->smpl_offset);
    PHD_VAGI_CHUNK* vagis = (PHD_VAGI_CHUNK*)((u8*)head + head->vagi_offset);
    PHD_PROG* prog;
    PHD_SPLIT* split;
    PHD_SMPL* smpl;
    PHD_VAGI* vagi;

    if (IsSafeHeadChunk(head) != true) {
        CSE_ERROR("無効なHEADチャンク\n");
        return CSE_ERR_HEAD;
    }
    if (IsSafeProgChunk(progs) != true) {
        CSE_ERROR("無効なPROGチャンク\n");
        return CSE_ERR_PROG;
    }
    if (IsSafeSmplChunk(smpls) != true) {
        CSE_ERROR("無効なSMPLチャンク\n");
        return CSE_ERR_SMPL;
    }
    if (IsSafeVagiChunk(vagis) != true) {
        CSE_ERROR("無効なVAGIチャンク\n");
        return CSE_ERR_VAGI;
    }
    prog = (PHD_PROG*)((u8*)progs + progs->offset[prog_no]);
    split = &prog->split[split_no];
    smpl = &smpls->smpl[split->smpl];
    vagi = &vagis->vagi[smpl->vagi];
    if (note < split->note_low || note > split->note_high) {
        return CSE_ERR_NOTE;
    }
    param->prog = prog;
    param->split = split;
    param->smpl = smpl;
    param->vagi = vagi;
    return 0;
}

int CalcPhdParam(PHD_VOICE* voice, PHD_PARAM* param, u8 note, u32 addr) {
    s16 pan;

    voice->vol = param->prog->vol;
    voice->vol = voice->vol * param->split->vol / 127;
    voice->vol = voice->vol * param->smpl->vol / 127;
    pan = param->prog->pan - 64;
    if (pan < -64) {
        pan = -64;
    } else if (pan > 63) {
        pan = 63;
    }
    pan += param->split->pan - 64;
    if (pan < -64) {
        pan = -64;
    } else if (pan > 63) {
        pan = 63;
    }
    pan += param->smpl->pan - 64;
    if (pan < -64) {
        pan = -64;
    } else if (pan > 63) {
        pan = 63;
    }
    voice->pan = pan + 64;
    voice->pitch = param->prog->semitone * 100 + param->prog->cent;
    voice->pitch += param->split->semitone * 100 + param->split->cent;
    voice->pitch += param->smpl->semitone * 100 + param->smpl->cent;
    voice->pitch += (note - param->smpl->note) * 100;
    voice->adsr[0] = param->split->adsr1;
    voice->adsr[1] = param->split->adsr2;
    voice->adsr[2] = param->smpl->adsr1;
    voice->adsr[3] = param->smpl->adsr2;
    voice->addr = addr + param->vagi->offset;
    voice->rate = param->vagi->rate;
    return 0;
}
