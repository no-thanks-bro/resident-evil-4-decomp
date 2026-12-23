#include "ealMidSeq.h"
#include "cselib.h"
#include "emlSe.h"
#include "libc.h"

#define SOURCE_FILE "D:/ps2/Bio4/cselib/src/al/ealMidSeq.c"

/* Player for standard MIDI files */

enum { MAX_SEQ_WORK = 4, MAX_SEQ_TRACK = 16 };

enum { SEQ_STOP, SEQ_PLAY };

#define TICKS_PER_USEC (TICKS_PER_MSEC / 1000.0)
#define TICKS_PER_MSEC 147455.99999999997

typedef struct SEQ_TRACK {
    u8 vol;         /* 0x0 */
    u8 expression;  /* 0x1 */
    u8 bank_low;    /* 0x2 */
    u8 bank;        /* 0x3 */
    u8 prog;        /* 0x4 */
    u8 pan;         /* 0x5 */
    s16 pitch;      /* 0x6 */
    s16 field_0x8;  /* 0x8 */
    u8 use_id2;     /* 0xA */
    u8 effect;      /* 0xB */
    u8 field_0xc;   /* 0xC */
    u8 song_vol;    /* 0xD */
    u8 song_pan;    /* 0xE */
} SEQ_TRACK;

typedef struct SEQ_WORK {
    int state;           /* 0x000 */
    int no;              /* 0x004 */
    int ticks;           /* 0x008: until the next event */
    int count;           /* 0x00C: the same in milliseconds */
    u8* data;            /* 0x010 */
    u8* pos;             /* 0x014 */
    u8* loop;            /* 0x018 */
    u32 tempo;           /* 0x01C: microseconds for a quarter note */
    u32 speed;           /* 0x020: percent */
    u32 header_size;     /* 0x024 */
    u16 format;          /* 0x028 */
    u16 track_num;       /* 0x02A */
    u16 division;        /* 0x02C: of a quarter note */
    u32 track_size;      /* 0x030 */
    SEQ_TRACK track[MAX_SEQ_TRACK]; /* 0x034 */
    u8 status;           /* 0x134: of the last event */
    u8 vol;              /* 0x135 */
    u8 pan;              /* 0x136 */
} SEQ_WORK;

typedef struct SEQ_SYSTEM {
    int thread;
    int timer;
    int scale;
    int field_0xc;
} SEQ_SYSTEM;

/* A note that starts or ends */
typedef struct SEQ_NOTE {
    u8 seq_no;    /* 0x0 */
    u8 song_vol;  /* 0x1 */
    u8 song_pan;  /* 0x2 */
    u8 track;     /* 0x3 */
    u8 bank;      /* 0x4 */
    u8 prog;      /* 0x5 */
    u8 note;      /* 0x6 */
    u8 vol;       /* 0x7 */
    u8 pan;       /* 0x8 */
    u8 attr;      /* 0x9 */
    u8 priority;  /* 0xA */
} SEQ_NOTE;

static u8 thread_stack[0x800] __attribute__((aligned(16)));
static SEQ_SYSTEM seq_system;
static SEQ_WORK seq_work[MAX_SEQ_WORK];

static int timerHandler(int counter, u32 count, u32 next, void* arg);
static void seqThread(void* arg);
static int resetSeq(SEQ_WORK* seq);
static u32 getDelta(SEQ_WORK* seq);
static int readHeader(SEQ_WORK* seq);
static int readTrackHeader(SEQ_WORK* seq);
static int stopNotes(int seq_no);
static int execEvent(SEQ_WORK* seq);

int ealMidSeqInit(int priority) {
    struct ThreadParam param;

    memset(&seq_system, 0, sizeof(seq_system));
    memset(thread_stack, 0, sizeof(thread_stack));
    if (sceTimerInit(0) < 0) {
        seq_system.scale = sceTimerGetPreScaleFactor();
    } else {
        seq_system.scale = sceTimerGetPreScaleFactor();
    }
    seq_system.timer = sceTimerAllocCounter();
    memset(&param, 0, sizeof(param));
    param.entry = seqThread;
    param.stack = thread_stack;
    param.stackSize = sizeof(thread_stack);
    param.gpReg = _gp;
    param.initPriority = priority;
    seq_system.thread = CreateThread(&param);
    if (seq_system.thread >= 0 && seq_system.timer >= 0) {
        sceTimerSetHandler(seq_system.timer, (u32)TICKS_PER_MSEC, timerHandler, &seq_system);
        StartThread(seq_system.thread, &seq_system);
    }
    return seq_system.thread;
}

int ealMidSeqPlay(int seq_no, u8* data) {
    SEQ_WORK* seq = &seq_work[seq_no];
    int result = 0;

    DIntr();
    if (seq->state == SEQ_PLAY) {
        ealMidSeqStop(seq_no);
    }
    resetSeq(seq);
    seq->no = seq_no;
    seq->data = data;
    seq->pos = data;
    if (result >= 0) {
        result = readHeader(seq);
        if (result >= 0) {
            result = readTrackHeader(seq);
            if (result >= 0) {
                seq->state = SEQ_PLAY;
                goto end;
            }
        }
    }
    CSE_ASSERT(false, 0x12B);
end:
    EIntr();
    return result;
}

int ealMidSeqStop(int seq_no) {
    SEQ_WORK* seq = &seq_work[seq_no];

    DIntr();
    if (seq->state == SEQ_PLAY) {
        stopNotes(seq_no);
        seq->state = SEQ_STOP;
    }
    EIntr();
    return 0;
}

int ealMidSeqSetSongVol(u32 seq_no, u32 vol) {
    SE_PARAM param;
    int i;

    memset(&param, 0, sizeof(param));
    CSE_ASSERT(seq_no<MAX_SEQ_WORK, 0x15A);
    CSE_ASSERT(vol<128, 0x15B);
    seq_work[seq_no].vol = vol;
    param.flag = SE_CHG_SONG_VOL;
    param.song_vol = vol;
    for (i = 0; i < MAX_SEQ_TRACK; i++) {
        u32 track = i | 0x80;
        mlSeChgID(0xFFFFFFFF, (seq_no << 4) | track, 0xFFFFFFFF, &param);
    }
    return 0;
}

/* GUESS: the game removed this function; known is only the text of the check of pan. */
int ealMidSeqSetSongPan(u32 seq_no, u32 pan) {
    CSE_ASSERT(seq_no<MAX_SEQ_WORK, 0x170);
    CSE_ASSERT(pan<128, 0x171);
    seq_work[seq_no].pan = pan;
    return 0;
}

/* GUESS: the game removed this function; known is only the text of the check of track_no. */
int ealMidSeqSetTrackVol(u32 seq_no, u32 track_no, u32 vol) {
    CSE_ASSERT(seq_no<MAX_SEQ_WORK, 0x17A);
    CSE_ASSERT(track_no<MAX_SEQ_TRACK, 0x17B);
    CSE_ASSERT(vol<128, 0x17C);
    seq_work[seq_no].track[track_no].song_vol = vol;
    return 0;
}

static int timerHandler(int counter, u32 count, u32 next, void* arg) {
    iWakeupThread(((SEQ_SYSTEM*)arg)->thread);
    return (u32)TICKS_PER_MSEC;
}

static void seqThread(void* arg) {
    SEQ_SYSTEM* system = arg;
    SEQ_WORK* seq;
    u32 delta;
    u32 i;

    sceTimerSetCount(system->timer, 0);
    sceTimerStartCounter(system->timer);
    while (1) {
        SleepThread();
        for (i = 0; i < MAX_SEQ_WORK; i++) {
            seq = &seq_work[i];
            if (seq->state == SEQ_PLAY) {
                if (--seq->count <= 0) {
                    delta = 0;
                    while (delta == 0) {
                        if (execEvent(seq) == 1) {
                            DIntr();
                            seq->state = SEQ_STOP;
                            EIntr();
                            break;
                        }
                        delta = getDelta(seq);
                    }
                    seq->ticks = delta * TICKS_PER_USEC * 100.0 / seq->speed;
                    seq->count = seq->ticks / TICKS_PER_MSEC;
                }
            }
        }
    }
}

static int noteKeyOn(SEQ_NOTE* note) {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_GLOBAL | SE_FLAG_NOTE | SE_FLAG_ID1 | SE_FLAG_ID2;
    se.attr = note->attr;
    se.priority = note->priority;
    se.bank = note->bank;
    se.note = note->note;
    se.id1 = (note->seq_no << 4) | 0x80 | note->track;
    se.id2 = note->note;
    se.vol = note->vol;
    se.pan = note->pan;
    se.pitch = 0;
    se.field_0x10 = 0;
    se.field_0x12 = 0;
    se.field_0x18 = 0;
    se.guid = 0;
    se.song_vol = note->song_vol;
    se.song_pan = note->song_pan;
    return mlSeKeyOn(&se, note->prog);
}

static int noteKeyOff(SEQ_NOTE* note) {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_GLOBAL | SE_FLAG_NOTE | SE_FLAG_ID1 | SE_FLAG_ID2;
    se.attr = note->attr;
    se.priority = note->priority;
    se.bank = note->bank;
    se.note = note->note;
    se.id1 = (note->seq_no << 4) | 0x80 | note->track;
    se.id2 = note->note;
    se.vol = note->vol;
    se.pan = note->pan;
    se.pitch = 0;
    se.field_0x10 = 0;
    se.field_0x12 = 0;
    se.field_0x18 = 0;
    se.guid = 0;
    se.song_vol = 0;
    se.song_pan = 0;
    return mlSeKeyOff(&se);
}

static void setPitchBend(int track, s16 pitch) {
}

/* A number of 7 bits per byte: the time to the next event, in microseconds */
static u32 readDelta(SEQ_WORK* seq) {
    u32 value = 0;
    u8 data;

    do {
        data = *seq->pos++;
        value = (value << 7) | (data & 0x7F);
    } while (data & 0x80);
    return value * seq->tempo / seq->division;
}

/* The status byte of an event; without one it is that of the last event */
static u8 readStatus(SEQ_WORK* seq) {
    u8 data = *seq->pos++;

    if ((data & 0x80) == 0) {
        seq->pos--;
        return seq->status;
    }
    seq->status = data;
    return data;
}

static int eventNoteOff(SEQ_WORK* seq, u8 status) {
    SEQ_NOTE note;

    memset(&note, 0, sizeof(note));
    note.seq_no = seq->no;
    note.track = status & 0xF;
    note.note = *seq->pos++ & 0x7F;
    note.vol = *seq->pos++ & 0x7F;
    noteKeyOff(&note);
    return 0;
}

static int eventNoteOn(SEQ_WORK* seq, u8 status) {
    SEQ_NOTE note;
    SEQ_TRACK* track;
    u32 vol;
    int pan;

    memset(&note, 0, sizeof(note));
    status &= 0xF;
    track = &seq->track[status];
    note.seq_no = seq->no;
    note.song_vol = seq->vol;
    note.song_pan = track->song_vol;
    note.track = status;
    note.bank = track->bank;
    note.prog = track->prog;
    note.note = *seq->pos++ & 0x7F;
    note.vol = 0;
    note.pan = 64;
    note.priority = track->field_0xc;
    note.attr = track->use_id2 == 0 ? 1 : 2;
    if (track->effect) {
        switch (note.attr) {
        case 1:
            note.attr |= 4;
            break;
        case 2:
            note.attr |= 8;
            break;
        }
    }
    vol = *seq->pos++ & 0x7F;
    if (vol != 0) {
        vol = vol * track->vol * track->expression / (127 * 127);
        note.vol = vol;
        pan = track->pan - 64;
        pan = pan + track->song_pan - 64;
        pan = pan + seq->pan;
        if (pan < 0) {
            pan = 0;
        }
        if (pan > 127) {
            pan = 127;
        }
        note.pan = pan;
        noteKeyOn(&note);
    } else {
        noteKeyOff(&note);
    }
    return 0;
}

static int eventPolyPressure(SEQ_WORK* seq, u8 status) {
    seq->pos += 2;
    return 0;
}

static int eventControl(SEQ_WORK* seq, u8 status) {
    SEQ_TRACK* track;
    u32 control;
    u32 value;

    status &= 0xF;
    control = *seq->pos++ & 0x7F;
    value = *seq->pos++ & 0x7F;
    track = &seq->track[status];
    switch (control) {
    case 0:
        track->bank = value;
        break;
    case 7:
        track->vol = value;
        break;
    case 10:
        track->pan = value;
        break;
    case 11:
        track->expression = value;
        break;
    case 32:
        track->bank_low = value;
        break;
    case 99:
        if (value) {
            if (seq->loop) {
                seq->pos = seq->loop;
            }
        } else {
            seq->loop = seq->pos;
        }
        break;
    case 102:
        seq->loop = seq->pos;
        break;
    case 103:
        seq->pos = seq->loop;
        break;
    case 104:
        track->use_id2 = value & 1;
        break;
    case 105:
        track->field_0xc = value;
        break;
    case 91:
        track->effect = value != 0;
        break;
    }
    return 0;
}

static int eventProgram(SEQ_WORK* seq, u8 status) {
    SEQ_TRACK* track = &seq->track[status & 0xF];

    track->prog = *seq->pos++ & 0x7F;
    return 0;
}

static int eventChannelPressure(SEQ_WORK* seq, u8 status) {
    seq->pos++;
    return 0;
}

static int eventPitchBend(SEQ_WORK* seq, u8 status) {
    s16 pitch;
    SEQ_TRACK* track;
    int high;

    status &= 0xF;
    high = *seq->pos++;
    pitch = (high << 8) + *seq->pos++;
    track = &seq->track[status];
    track->pitch = pitch;
    setPitchBend(status, pitch);
    return 0;
}

static int systemExclusive(SEQ_WORK* seq);
static int systemEscape(SEQ_WORK* seq);
static int systemMeta(SEQ_WORK* seq);

static int eventSystem(SEQ_WORK* seq, u8 status) {
    int result = 0;

    switch (status) {
    case 0xF0:
        result = systemExclusive(seq);
        break;
    case 0xF7:
        result = systemEscape(seq);
        break;
    case 0xFF:
        result = systemMeta(seq);
        break;
    }
    return result;
}

static int systemExclusive(SEQ_WORK* seq) {
    int size = *seq->pos++;

    seq->pos += size;
    return 0;
}

static int systemEscape(SEQ_WORK* seq) {
    int size = *seq->pos++;

    seq->pos += size;
    return 0;
}

/* Returns 1 at the end of the track */
static int systemMeta(SEQ_WORK* seq) {
    int result = 0;
    int size;

    switch (*seq->pos++ & 0x7F) {
    case 0x51: /* tempo */
        size = *seq->pos++;
        seq->tempo = 0;
        seq->tempo = (seq->tempo << 8) + *seq->pos++;
        seq->tempo = (seq->tempo << 8) + *seq->pos++;
        seq->tempo = (seq->tempo << 8) + *seq->pos++;
        break;
    case 0x2F: /* end of the track */
        result = 1;
        DIntr();
        seq->state = SEQ_STOP;
        EIntr();
        break;
    case 0x00: /* number, texts */
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x20: /* channel, port */
    case 0x21:
    case 0x54: /* time offset */
    case 0x58: /* time signature, key */
    case 0x59:
    case 0x7F: /* of one maker */
    default:
        size = *seq->pos++;
        seq->pos += size;
        break;
    }
    return result;
}

static int resetSeq(SEQ_WORK* seq) {
    u32 i;

    memset(seq, 0, sizeof(SEQ_WORK));
    seq->tempo = 120;
    seq->speed = 100;
    seq->vol = 127;
    seq->pan = 64;
    for (i = 0; i < MAX_SEQ_TRACK; i++) {
        seq->track[i].vol = 127;
        seq->track[i].expression = 127;
        seq->track[i].bank_low = 0;
        seq->track[i].bank = 0;
        seq->track[i].prog = 0;
        seq->track[i].pan = 64;
        seq->track[i].pitch = 0;
        seq->track[i].field_0x8 = 0;
        seq->track[i].use_id2 = 0;
        seq->track[i].effect = 0;
        seq->track[i].field_0xc = 0;
        seq->track[i].song_vol = 127;
        seq->track[i].song_pan = 64;
    }
    return 0;
}

static u32 getDelta(SEQ_WORK* seq) {
    return readDelta(seq);
}

static int readHeader(SEQ_WORK* seq) {
    u32 i;

    if (strncmp((char*)seq->pos, "MThd", 4) != 0) {
        return -100;
    }
    seq->pos += 4;
    seq->header_size = 0;
    for (i = 0; i < 4; i++) {
        seq->header_size = (seq->header_size << 8) + *seq->pos++;
    }
    seq->format = 0;
    for (i = 0; i < 2; i++) {
        seq->format = (seq->format << 8) + *seq->pos++;
    }
    seq->track_num = 0;
    for (i = 0; i < 2; i++) {
        seq->track_num = (seq->track_num << 8) + *seq->pos++;
    }
    seq->division = 0;
    for (i = 0; i < 2; i++) {
        seq->division = (seq->division << 8) + *seq->pos++;
    }
    if (seq->format != 0) {
        return -99;
    }
    return 0;
}

static int readTrackHeader(SEQ_WORK* seq) {
    u32 i;

    if (strncmp((char*)seq->pos, "MTrk", 4) != 0) {
        return -100;
    }
    seq->pos += 4;
    seq->track_size = 0;
    for (i = 0; i < 4; i++) {
        seq->track_size = (seq->track_size << 8) + *seq->pos++;
    }
    return 0;
}

static int stopNotes(int seq_no) {
    SE_PARAM se;
    int i;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_GLOBAL | SE_FLAG_ID1;
    for (i = 0; i < MAX_SEQ_TRACK; i++) {
        u32 track = i | 0x80;
        se.id1 = (seq_no << 4) | track;
        mlSeStop(&se);
    }
    return 0;
}

static int execEvent(SEQ_WORK* seq) {
    int result = 0;
    u8 status = readStatus(seq);

    switch (status & 0xF0) {
    case 0x80:
        result = eventNoteOff(seq, status);
        break;
    case 0x90:
        result = eventNoteOn(seq, status);
        break;
    case 0xA0:
        result = eventPolyPressure(seq, status);
        break;
    case 0xB0:
        result = eventControl(seq, status);
        break;
    case 0xC0:
        result = eventProgram(seq, status);
        break;
    case 0xD0:
        result = eventChannelPressure(seq, status);
        break;
    case 0xE0:
        result = eventPitchBend(seq, status);
        break;
    case 0xF0:
        result = eventSystem(seq, status);
        break;
    }
    return result;
}
