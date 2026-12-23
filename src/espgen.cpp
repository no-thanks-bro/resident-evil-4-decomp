#include "espgen.h"
#include "espgen00.h"
#include "espgen01.h"
#include "espgen02.h"
#include "espgen10.h"
#include "espgen40.h"
#include "espgen42.h"
#include "espgen43.h"
#include "espgen44.h"
#include "espgen45.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "libc.h"
#include "main_mem.h"
#include "new.h"

typedef void (*ESPGEN_FUNC)(cEspgen*);
typedef int (*ESPGEN_SET_FUNC)(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);
typedef int (*ESPGEN_SET_FUNC_APP)(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*);

/* The kinds from 0x40 on. */
static ESPGEN_FUNC EspgenMoveTblApp[6] = {
    Espgen40_Move, Espgen40_Move, Espgen42_Move, Espgen43_Move, Espgen44_Move, Espgen45_Move
};
ESPGEN_FUNC EspgenTransTblApp[6] = { NULL, NULL, Espgen42_Trans, Espgen43_Trans, Espgen44_Trans, Espgen45_Trans };
ESPGEN_SET_FUNC_APP EspgenSetFreeWorkTblApp[6] = {
    NULL, NULL, Espgen42_SetFreeWork, Espgen43_SetFreeWork, Espgen44_SetFreeWork, Espgen45_SetFreeWork
};
ESPGEN_FUNC EspgenDestructTblApp[6] = {
    NULL, NULL, Espgen42_Destruct, Espgen43_Destruct, Espgen44_Destruct, Espgen45_Destruct
};

static cEspgen* espgen_array = NULL;
static u32 espgen_num = 0;
static int espgen_call_no = 0;

static ESPGEN_FUNC EspgenMoveTbl[0x40] = {
    Espgen00_Move,   Espgen01_Move,   Espgen02_Move,   EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    Espgen10_Move,   EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
    EspgenDummyMove, EspgenDummyMove, EspgenDummyMove, EspgenDummyMove,
};
static ESPGEN_FUNC EspgenTransTbl[0x40] = { NULL, Espgen01_Trans };
ESPGEN_SET_FUNC EspgenSetFreeWorkTbl[0x40] = { Espgen00_SetFreeWork, Espgen01_SetFreeWork, Espgen02_SetFreeWork };
static ESPGEN_FUNC EspgenDestructTbl[0x40] = { NULL };

cEspgen g_DmyEspgen;

static inline bool isStopped(const cEffectCore& core) { return (core.flag & 1) == 0; }

/* Is it in use, and not stopped by an event? */
static inline int ESPGEN_IsActive(cEspgen* gen)
{
    if (gen->isEmpty() || gen->be_flag & GEN_BE_DIE) {
        return 0;
    }
    if (STA_CK(STATUS_FLAG_23)) {
        if (isStopped(gen->core)) {
            return 0;
        }
    }
    return 1;
}

void EspgenDummyMove(cEspgen*)
{
}

void EspgenInit()
{
    EspgenRoomInit();
}

int EspgenRoomInit()
{
    espgen_array = NULL;
    espgen_num = 0;
    espgen_call_no = 0;
    EspWaterInit();
    return 1;
}

u8 GetEspgenIdMax()
{
    return 0x46;
}

int EspgenArrayAlloc(u32 num)
{
    EspgenArrayFree();
    if (num == 0) {
        return 0;
    }
    espgen_array = (cEspgen*)mem_alloc(num * sizeof(cEspgen), NULL, 0, true, 13, 16);
    if (espgen_array == NULL) {
        return 0;
    }
    espgen_num = num;
    memset(espgen_array, 0, num * sizeof(cEspgen));
    return 1;
}

int EspgenArrayFree()
{
    if (espgen_array == NULL) {
        return 0;
    }
    Mem_free(espgen_array);
    espgen_array = NULL;
    return 1;
}

/* A free one, searched from the end. */
int PullEspgen(cEspgen** out)
{
    cEspgen* top = espgen_array;

    *out = &g_DmyEspgen;
    cEspgen* gen = &top[espgen_num - 1];
    for (u32 i = 0; i < espgen_num; i++, gen--) {
        if (gen->isEmpty() || gen->be_flag & GEN_BE_DIE) {
            memset(gen, 0, sizeof(cEspgen));
            gen->be_flag |= GEN_BE_ALIVE;
            *out = gen;
            break;
        }
    }
    return *out != &g_DmyEspgen;
}

void PushEspgen(cEspgen* gen)
{
    if (gen->be_flag & GEN_BE_ALIVE && !(gen->be_flag & GEN_BE_DIE)) {
        gen->be_flag |= GEN_BE_DIE;
        if (GetEspgenIdMax() > gen->id) {
            if (gen->id < 0x40) {
                ESPGEN_FUNC func = EspgenDestructTbl[gen->id];
                if (func) {
                    func(gen);
                }
            } else {
                ESPGEN_FUNC func = EspgenDestructTblApp[gen->id - 0x40];
                if (func) {
                    func(gen);
                }
            }
        }
    }
}

/* A free one, searched from the start: it moves before the others. */
int PullEspgenFront(cEspgen** out)
{
    cEspgen* top = espgen_array;

    *out = &g_DmyEspgen;
    cEspgen* gen = top;
    for (u32 i = 0; i < espgen_num; i++, gen++) {
        if (gen->isEmpty() || gen->be_flag & GEN_BE_DIE) {
            memset(gen, 0, sizeof(cEspgen));
            gen->be_flag |= GEN_BE_ALIVE;
            *out = gen;
            break;
        }
    }
    return *out != &g_DmyEspgen;
}

void EspgenArrayClear()
{
    cEspgen* gen = espgen_array;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        PushEspgen(gen);
    }
}

int EspgenMove()
{
    cEspgen* gen = espgen_array;
    bool stop = STA_CK(STATUS_FLAG_3E) != 0;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        gen->moved = 0;
        if (gen->be_flag & GEN_BE_DIE) {
            gen->be_flag &= ~(GEN_BE_ALIVE | GEN_BE_DIE);
            continue;
        }
        if (!ESPGEN_IsActive(gen)) {
            continue;
        }
        if (GetEspgenIdMax() > gen->id) {
            if (stop && !(gen->core.flag & 0x8000)) {
                continue;
            }
            if (gen->id < 0x40) {
                EspgenMoveTbl[gen->id](gen);
            } else {
                EspgenMoveTblApp[gen->id - 0x40](gen);
            }
            if (!(gen->be_flag & GEN_BE_DIE)) {
                gen->moved = 1;
            }
        }
    }
    return 1;
}

int EspgenTrans()
{
    cEspgen* gen = espgen_array;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        if (gen->moved && GetEspgenIdMax() > gen->id) {
            if (gen->id < 0x40) {
                ESPGEN_FUNC func = EspgenTransTbl[gen->id];
                if (func) {
                    func(gen);
                }
            } else {
                ESPGEN_FUNC func = EspgenTransTblApp[gen->id - 0x40];
                if (func) {
                    func(gen);
                }
            }
        }
    }
    return 1;
}

/* Removes those of an owner; 0 = any. */
void EspgenDelete(u16 flag, u8 kind, void* owner)
{
    cEspgen* gen = espgen_array;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        if (gen->be_flag & GEN_BE_ALIVE && !(gen->be_flag & GEN_BE_DIE)) {
            if (flag && (gen->core.flag & ~0x700) != flag) {
                continue;
            }
            if (kind && gen->core.kind != kind) {
                continue;
            }
            if (owner && gen->core.owner != owner) {
                continue;
            }
            PushEspgen(gen);
        }
    }
}

/* Removes those that are stopped by an event, but for the ones that have to stay. */
void EspgenDeleteEvent()
{
    cEspgen* gen = espgen_array;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        if (gen->be_flag & GEN_BE_ALIVE && !(gen->be_flag & GEN_BE_DIE)) {
            if (isStopped(gen->core) && !(gen->core.flag & 0x800)) {
                PushEspgen(gen);
            }
        }
    }
}

int EspgenGetCallNo()
{
    return espgen_call_no;
}

void EspgenIncCallNo()
{
    espgen_call_no++;
}

/* Calls a function for all that are active. */
int EspgenApplyFunc(void (*func)(cEspgen*))
{
    cEspgen* gen = espgen_array;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        if (ESPGEN_IsActive(gen)) {
            func(gen);
        }
    }
    return 1;
}

int EspgenSetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead* head, cModel* model, u32 parts_no, float ((*mat)[4])[4], tagVec* pos,
                      tagVec* ang, ESPSEQ_CONTROL* ctrl, int use_pos)
{
    int ret = 1;

    if (GetEspgenIdMax() > gen->id) {
        if (gen->id < 0x40) {
            ESPGEN_SET_FUNC func = EspgenSetFreeWorkTbl[gen->id];
            if (func) {
                ret = func(gen, tbl, head, model, parts_no, mat, pos, ang, ctrl, use_pos);
            }
        } else {
            ESPGEN_SET_FUNC_APP func = EspgenSetFreeWorkTblApp[gen->id - 0x40];
            if (func) {
                ret = func(gen, tbl, head, model, parts_no, mat, pos, ang, ctrl);
            }
        }
    }
    return ret;
}

/* Makes the generator of one line of an effect file. */
int EspgenSeqSet(cEspSeqHead* head, u32 no, cEffectCore* core, cModel* model, u32 parts_no, float ((*mat)[4])[4], tagVec* pos, tagVec* ang,
                 ESPSEQ_CONTROL* ctrl, int use_pos)
{
    cEspSeqTbl* tbl = &head->tbl[no];
    cEspgen* gen;
    int ret;

    if (GetEspgenIdMax() <= tbl->gen_id && tbl->gen_id != 0xFF) {
        return 0;
    }
    if (tbl->gen_id == 0xFF) {
        EspGenSetMoveLoop(tbl->gen_life);
        return 1;
    }
    if (!PullEspEspgen(&gen, core->flag, core->kind, core->no, core->owner, core->field_0x03, 0)) {
        return 0;
    }
    gen->id = tbl->gen_id;
    gen->field_0x0e = tbl->field_0x10a;
    if (EspgenSetFreeWork(gen, tbl, head, model, parts_no, mat, pos, ang, ctrl, use_pos)) {
        ret = 1;
    } else {
        PushEspgen(gen);
        ret = 0;
    }
    return ret;
}
