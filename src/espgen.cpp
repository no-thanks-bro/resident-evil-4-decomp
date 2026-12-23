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
#include "include_asm.h"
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

static inline bool isStopped(const cEffectCore& core) { return (core.field_0x00 & 1) == 0; }

/* Is it in use, and not stopped by an event? */
static inline int ESPGEN_IsActive(cEspgen* gen)
{
    if (gen->isEmpty() || gen->be_flag & 2) {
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

u32 GetEspgenIdMax()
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
        if (gen->isEmpty() || gen->be_flag & 2) {
            memset(gen, 0, sizeof(cEspgen));
            gen->be_flag |= 1;
            *out = gen;
            break;
        }
    }
    return *out != &g_DmyEspgen;
}

INCLUDE_ASM(PushEspgen__FP7cEspgen);

/* A free one, searched from the start: it moves before the others. */
int PullEspgenFront(cEspgen** out)
{
    cEspgen* top = espgen_array;

    *out = &g_DmyEspgen;
    cEspgen* gen = top;
    for (u32 i = 0; i < espgen_num; i++, gen++) {
        if (gen->isEmpty() || gen->be_flag & 2) {
            memset(gen, 0, sizeof(cEspgen));
            gen->be_flag |= 1;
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

INCLUDE_ASM(EspgenMove__Fv);

INCLUDE_ASM(EspgenTrans__Fv);

/* Removes those of an owner; 0 = any. */
void EspgenDelete(u16 flag, u8 kind, void* owner)
{
    cEspgen* gen = espgen_array;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        if (gen->be_flag & 1 && !(gen->be_flag & 2)) {
            if (flag && (gen->core.field_0x00 & ~0x700) != flag) {
                continue;
            }
            if (kind && gen->core.field_0x02 != kind) {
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
        if (gen->be_flag & 1 && !(gen->be_flag & 2)) {
            if (isStopped(gen->core) && !(gen->core.field_0x00 & 0x800)) {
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

INCLUDE_ASM(EspgenSetFreeWork__FP7cEspgenP10cEspSeqTblP11cEspSeqHeadP6cModelUiPA3_A3_fP6tagVecT6P14ESPSEQ_CONTROLi);

INCLUDE_ASM(EspgenSeqSet__FP11cEspSeqHeadUiP11cEffectCoreP6cModelUiPA3_A3_fP6tagVecT6P14ESPSEQ_CONTROLi);
