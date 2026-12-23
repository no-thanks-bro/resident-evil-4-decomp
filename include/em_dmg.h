#ifndef EM_DMG_H
#define EM_DMG_H

#include "types.h"
#include "wep_no.h"

class cEm;

extern int Dmg_tbl_em10[WEP_NUM];
extern float WeaponLevelTbl[WEP_NUM][7];
extern float WeaponLevelTblShotGun[3][7];

int GetWepDmVal(cEm* em, u32 kind, u32 level);

#endif
