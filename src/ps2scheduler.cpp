#include "ps2scheduler.h"
#include "include_asm.h"

INCLUDE_ASM(PPCSync);

INCLUDE_ASM(TaskSchedulerInit__Fv);

INCLUDE_ASM(TaskAllClear__Fv);

INCLUDE_ASM(GetStackSize__FUi);

INCLUDE_ASM(CheckMainThread__Fv);

INCLUDE_ASM(TaskScheduler__Fv);

INCLUDE_ASM(TaskSchedulerMain__FP4TASK);

INCLUDE_ASM(TaskExec__FUiPvT1);

INCLUDE_ASM(TaskSleep__FUi);

INCLUDE_ASM(TaskChain__FPvT0);

INCLUDE_ASM(TaskExit__Fv);

INCLUDE_ASM(TaskKill__FUi);

INCLUDE_ASM(TaskKill__FP4TASK);

INCLUDE_ASM(TaskSuspend__FUi);

INCLUDE_ASM(TaskSignal__FUi);

INCLUDE_ASM(TaskStatus__FUi);

INCLUDE_ASM(SetTaskModelPtr__FP6cModelP4TASK);

INCLUDE_ASM(iTaskScheduler__Fv);

INCLUDE_ASM(iTaskExec__FPv);

INCLUDE_ASM(iTaskKill__Fv);

INCLUDE_ASM(iTaskExit__Fv);

INCLUDE_ASM(func_002563F8);

INCLUDE_ASM(_GLOBAL_$I$D__ps2_Bio4_Prog_ps2scheduler.cpp0Fdaaa);
