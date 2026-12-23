#include "mercenaries.h"
#include "include_asm.h"

INCLUDE_ASM(MercSysInitStage__Fv);

INCLUDE_ASM(MercSysInitRoom__FP15MercSysInitWork);

INCLUDE_ASM(MercSysMoveStart__FP11MercSysWork);

INCLUDE_ASM(MercSysMoveScore__FP11MercSysWork);

INCLUDE_ASM(MercSysMoveMain__FP11MercSysWork);

INCLUDE_ASM(MercSysComboEnd__FP11MercSysWork);

INCLUDE_ASM(MercSysResultInit__FP11MercSysWork);

INCLUDE_ASM(MercSysResultMove__FP11MercSysWork);

INCLUDE_ASM(MercSysGetSaveWork__FP15MercSysSaveWork);

INCLUDE_ASM(MercSysSetSaveWork__FP15MercSysSaveWork);

INCLUDE_ASM(MercSysSetPoint__F10MERCE_TYPEi);

INCLUDE_ASM(MercSysSetAddTime__Fi);

INCLUDE_ASM(MercSysSetBonusTime__Fi);

INCLUDE_ASM(IdSetTrans__FP8IDSystemi8ID_CLASSb);

INCLUDE_ASM(IdSetAnmStart__FP8IDSystemi8ID_CLASSb);

INCLUDE_ASM(IdSetColInit__FP8IDSystemi8ID_CLASS);

INCLUDE_ASM(IdSetColLoop__FP8IDSystemi8ID_CLASSb);

INCLUDE_ASM(IdSetColStart__FP8IDSystemii8ID_CLASS);

INCLUDE_ASM(IdSetNum__FP8IDSystemi8ID_CLASSiiiUi);

INCLUDE_ASM(IdSetTexNo__FP8IDSystemi8ID_CLASSi);

INCLUDE_ASM(IdIsAnimEnd__FP8IDSystemi8ID_CLASS);

INCLUDE_ASM(init__6MercIDUi);

INCLUDE_ASM(set__6MercID);

INCLUDE_ASM(kill__6MercID);

INCLUDE_ASM(dispMissionStart__6MercID);

INCLUDE_ASM(dispTimeUp__6MercID);

INCLUDE_ASM(init__10MercResultP11MercSysWork);

INCLUDE_ASM(move__10MercResultP11MercSysWork);

INCLUDE_ASM(quit__10MercResult);

INCLUDE_ASM(init__9AdaResult);

INCLUDE_ASM(move__9AdaResultUi);

INCLUDE_ASM(quit__9AdaResult);

/* inline functions */
INCLUDE_ASM(checkState__9CountDown11TIMER_STATE);
