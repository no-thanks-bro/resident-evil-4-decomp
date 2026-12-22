#ifndef EMLPHD_H
#define EMLPHD_H

#include "types.h"

/* A sound bank: programs -> splits (ranges of notes) -> samples -> sound data */
typedef struct PHD_HEAD {
    char id[4]; /* "Head" */
    u8 field_0x04[0x10];
    u32 prog_offset; /* 0x14 */
    u32 smpl_offset; /* 0x18 */
    u32 vagi_offset; /* 0x1C */
} PHD_HEAD;

typedef struct PHD_SPLIT {
    u8 field_0x0;
    u8 field_0x1;
    u8 note_low;  /* 0x2 */
    u8 note_high; /* 0x3 */
    u16 adsr1;    /* 0x4 */
    u16 adsr2;    /* 0x6 */
    s8 vol;       /* 0x8 */
    s8 pan;       /* 0x9 */
    s8 semitone;  /* 0xA */
    s8 cent;      /* 0xB */
    u16 smpl;     /* 0xC */
} PHD_SPLIT;

typedef struct PHD_PROG {
    u8 split_num; /* 0x0 */
    u8 field_0x1;
    u8 vol;       /* 0x2 */
    s8 pan;       /* 0x3 */
    s8 semitone;  /* 0x4 */
    s8 cent;      /* 0x5 */
    u8 field_0x6[2];
    PHD_SPLIT split[1]; /* 0x8 */
} PHD_PROG;

typedef struct PHD_PROG_CHUNK {
    char id[4]; /* "Prog" */
    u8 field_0x04[4];
    u32 max; /* 0x08: number of the last program */
    u8 field_0x0c[4];
    u32 offset[1]; /* 0x10: 0xFFFFFFFF = none */
} PHD_PROG_CHUNK;

typedef struct PHD_SMPL {
    u16 adsr1; /* 0x0 */
    u16 adsr2; /* 0x2 */
    u8 field_0x4;
    u8 note;     /* 0x5: the note it was recorded with */
    s8 vol;      /* 0x6 */
    s8 pan;      /* 0x7 */
    s8 semitone; /* 0x8 */
    s8 cent;     /* 0x9 */
    u16 vagi;    /* 0xA */
} PHD_SMPL;

typedef struct PHD_SMPL_CHUNK {
    char id[4]; /* "Smpl" */
    u8 field_0x04[0xC];
    PHD_SMPL smpl[1]; /* 0x10 */
} PHD_SMPL_CHUNK;

typedef struct PHD_VAGI {
    u32 offset; /* 0x0 */
    u8 field_0x4[8];
    u32 rate; /* 0xC */
} PHD_VAGI;

typedef struct PHD_VAGI_CHUNK {
    char id[4]; /* "Vagi" */
    u8 field_0x04[0xC];
    PHD_VAGI vagi[1]; /* 0x10 */
} PHD_VAGI_CHUNK;

/* What belongs to one split */
typedef struct PHD_PARAM {
    PHD_PROG* prog;
    PHD_SPLIT* split;
    PHD_SMPL* smpl;
    PHD_VAGI* vagi;
} PHD_PARAM;

/* What the I/O processor needs of it to start a voice */
typedef struct PHD_VOICE {
    u8 vol;     /* 0x00 */
    u8 pan;     /* 0x01 */
    s16 pitch;  /* 0x02: 100 = a semitone */
    u16 adsr[4]; /* 0x04 */
    u32 rate;   /* 0x0C */
    u32 addr;   /* 0x10 */
} PHD_VOICE;

#ifdef __cplusplus
extern "C" {
#endif
int IsSafeHeadChunk(void* chunk);
int IsSafeProgChunk(void* chunk);
int IsSafeSmplChunk(void* chunk);
int IsSafeVagiChunk(void* chunk);
int GetNumSplit(void* phd, u8 prog);
int GetPhdParam(PHD_PARAM* param, void* phd, u8 prog, u8 note, u8 split);
int CalcPhdParam(PHD_VOICE* voice, PHD_PARAM* param, u8 note, u32 addr);
#ifdef __cplusplus
}
#endif

#endif
