#include "include_asm.h"
#include "em25.h"
#include "em_atck.h"

static void Em25DamageCk(cEm25* em);
static void Em25_R0_Init(cEm25* em);
static void Em25_R0_Move(cEm25* em);
static void Em25_R1_ck_none(cEm25* em);
static void Em25_R1_00(cEm25* em);
static void Em25_R1_01(cEm25* em);
static void Em25_R1_02(cEm25* em);
static void Em25_R1_03(cEm25* em);
static void Em25_R1_04(cEm25* em);
static void Em25_R1_05(cEm25* em);
static void Em25_R1_ck_06(cEm25* em);
static void Em25_R1_06(cEm25* em);
static void Em25_R1_07(cEm25* em);
static void Em25PlDamage_00(cEm* pl);
static void Em25_R1_08(cEm25* em);
static void Em25_R1_09(cEm25* em);
static void Em25_R1_0A(cEm25* em);
static void Em25_R1_0B(cEm25* em);
static void Em25_R0_Damage(cEm25* em);
static void Em25_R1_Dm_00(cEm25* em);
static void Em25_R1_Dm_01(cEm25* em);
static void Em25_R1_Dm_02(cEm25* em);
static void Em25_R1_Dm_03(cEm25* em);
static void Em25_R1_Dm_04(cEm25* em);
static void Em25_R0_Die(cEm25* em);
static void Em25_R1_Die_00(cEm25* em);
static void Em25_R1_Die_01(cEm25* em);
static void Em25_R1_Die_02(cEm25* em);
static void Em25ParentMove(cEm25* em);
static int Em25AtkHitCk(cEm25* em, u32 parts_no, ATK_INFO* atk);
static int Em25CatchCk(cEm25* em);
static void Em25WorldCalc(cEm25* em);
static void Em25RouteCk(cEm25* em);
static int Em25GetDamage(cEm25* em);
static void Em25TentacleSet(cEm25* em);
static void Em25TentacleClear(cEm25* em);
static void Em25BloodSet(cEm25* em);
static void Em25HeadCut();
static void Em25PoisonSet(cEm25* em);

INCLUDE_ASM(_prolog);

INCLUDE_ASM(_epilog);

INCLUDE_ASM(_unresolved);

INCLUDE_ASM(Em25Init__FP3cEm);

INCLUDE_ASM(Em25DamageCk);

INCLUDE_ASM(move__5cEm25);

INCLUDE_ASM(Em25_R0_Init);

INCLUDE_ASM(Em25_R0_Move);

INCLUDE_ASM(Em25_R1_ck_none);

INCLUDE_ASM(Em25_R1_00);

INCLUDE_ASM(Em25_R1_01);

INCLUDE_ASM(Em25_R1_02);

INCLUDE_ASM(Em25_R1_03);

INCLUDE_ASM(Em25_R1_04);

INCLUDE_ASM(Em25_R1_05);

INCLUDE_ASM(Em25_R1_ck_06);

INCLUDE_ASM(Em25_R1_06);

INCLUDE_ASM(Em25_R1_07);

INCLUDE_ASM(Em25PlDamage_00);

INCLUDE_ASM(Em25_R1_08);

INCLUDE_ASM(Em25_R1_09);

INCLUDE_ASM(Em25_R1_0A);

INCLUDE_ASM(Em25_R1_0B);

INCLUDE_ASM(Em25_R0_Damage);

INCLUDE_ASM(Em25_R1_Dm_00);

INCLUDE_ASM(Em25_R1_Dm_01);

INCLUDE_ASM(Em25_R1_Dm_02);

INCLUDE_ASM(Em25_R1_Dm_03);

INCLUDE_ASM(Em25_R1_Dm_04);

INCLUDE_ASM(Em25_R0_Die);

INCLUDE_ASM(Em25_R1_Die_00);

INCLUDE_ASM(Em25_R1_Die_01);

INCLUDE_ASM(Em25_R1_Die_02);

INCLUDE_ASM(Em25ParentMove);

INCLUDE_ASM(ckParent__5cEm25);

INCLUDE_ASM(setParent__5cEm25P3cEmUiP6tagVecT3);

INCLUDE_ASM(setGoOut__5cEm25Ui);

INCLUDE_ASM(setWait__5cEm25);

INCLUDE_ASM(setAtk__5cEm25);

INCLUDE_ASM(ckAtkHit__5cEm25);

INCLUDE_ASM(setPoison__5cEm25);

INCLUDE_ASM(ckAtkEnd__5cEm25);

INCLUDE_ASM(setDie__5cEm25);

INCLUDE_ASM(ckDie__5cEm25);

INCLUDE_ASM(setHide__5cEm25);

INCLUDE_ASM(ckHide__5cEm25);

INCLUDE_ASM(setBirth__5cEm25P6tagVecf);

INCLUDE_ASM(Em25AtkHitCk);

INCLUDE_ASM(Em25CatchCk);

INCLUDE_ASM(Em25WorldCalc);

INCLUDE_ASM(Em25RouteCk);

INCLUDE_ASM(Em25GetDamage);

INCLUDE_ASM(Em25TentacleSet);

INCLUDE_ASM(Em25TentacleClear);

INCLUDE_ASM(Em25BloodSet);

INCLUDE_ASM(Em25HeadCut);

INCLUDE_ASM(Em25PoisonSet);

INCLUDE_ASM(ckAtkEnable__5cEm25);

INCLUDE_ASM(setDamage__5cEm25);

INCLUDE_ASM(ckLock__5cEm25);

/* inline functions */
INCLUDE_ASM(create__t8cManager1Z6cLightUi);

INCLUDE_ASM(create__t8cManager1Z6cLight);

INCLUDE_ASM(create__t8cManager1Z6cLightUiUi);

INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(_$_5cEm25);

INCLUDE_ASM(__tf5cEm25);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(__dl__5cUnitPvUi);
