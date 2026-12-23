#ifndef GLOBAL_H
#define GLOBAL_H

#include "types.h"
#include "global_data.h"

inline void SetDataAdr(u32& dst, u32 adr) { dst = adr; }

/* FAKE: some function in this place has a switch, which one is not known. Without optimisation it decides how the
   functions behind it end: those of flag.h, SYS_ON to DBG_CK, and _prolog to _unresolved of em40_set to em4f_set. */
inline void GlobalSwitch(int no) { switch (no) { case 0: break; } }

#include "flag.h"

inline bool isJapanese() { return pSys->field_0x08 == 0; }
inline bool isEnglishUS() { return pSys->field_0x08 == 1; }
inline bool isEnglishUK() { return pSys->field_0x08 == 2; }
inline bool isGerman() { return pSys->field_0x08 == 3; }
inline bool isFrench() { return pSys->field_0x08 == 4; }
inline bool isSpanish() { return pSys->field_0x08 == 5; }
inline bool isItalian() { return pSys->field_0x08 == 6; }
inline bool isEnglish2() { return pSys->field_0x08 == 7; }
inline bool isEurope()
{
    if (isEnglishUK() || isGerman() || isFrench() || isSpanish() || isItalian()) {
        return true;
    }
    return false;
}
inline void SYS_ON(SYSTEM_FLAG no) { Flg_on(pG->system_flag, no); }
inline void SYS_OFF(SYSTEM_FLAG no) { Flg_off(pG->system_flag, no); }
inline u32 SYS_CK(SYSTEM_FLAG no) { return Flg_ck(pG->system_flag, no); }
inline void STA_ON(STATUS_FLAG no) { Flg_on(pG->status_flag, no); }
inline void STA_OFF(STATUS_FLAG no) { Flg_off(pG->status_flag, no); }
inline u32 STA_CK(STATUS_FLAG no) { return Flg_ck(pG->status_flag, no); }
inline void SPF_ON(STOP_FLAG no) { Flg_on(pG->stop_flag, no); }
inline void SPF_OFF(STOP_FLAG no) { Flg_off(pG->stop_flag, no); }
inline u32 SPF_CK(STOP_FLAG no) { return Flg_ck(pG->stop_flag, no); }
inline void SCF_ON(SCENARIO_FLAG no) { Flg_on(pG->scenario_flag, no); }
inline void SCF_OFF(SCENARIO_FLAG no) { Flg_off(pG->scenario_flag, no); }
inline u32 SCF_CK(SCENARIO_FLAG no) { return Flg_ck(pG->scenario_flag, no); }
inline void DPF_ON(DISP_FLAG no) { Flg_on(pG->disp_flag, no); }
inline void DPF_OFF(DISP_FLAG no) { Flg_off(pG->disp_flag, no); }
inline u32 DPF_CK(DISP_FLAG no) { return Flg_ck(pG->disp_flag, no); }
inline void DBG_ON(DEBUG_FLAG no) { Flg_on(pG->debug_flag, no); }
inline void DBG_OFF(DEBUG_FLAG no) { Flg_off(pG->debug_flag, no); }
inline u32 DBG_CK(DEBUG_FLAG no) { return Flg_ck(pG->debug_flag, no); }

/* Is the enemy of this line of the list dead? */
inline u32 CkEmDie(u32 no)
{
    if (pG->em_list_no >= 0) {
        return Flg_ck(pG->em_die_flag[pG->em_list_no], no);
    }
    return 0;
}

/* This enemy does not come again. */
inline void SetEmDie(u32 no)
{
    if (pG->em_list_no >= 0) {
        Flg_on(pG->em_die_flag[pG->em_list_no], no);
    }
}

/* This enemy can come again. */
inline void ClearEmDie(u32 no)
{
    if (pG->em_list_no >= 0) {
        Flg_off(pG->em_die_flag[pG->em_list_no], no);
    }
}

#endif
