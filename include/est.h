#ifndef EST_H
#define EST_H

#include "types.h"
#include "atari.h"

/* Files compiled without optimisation keep these in .rodata. Their meaning is not known, the names are ours. */
const u8 EST_NO_0 = 0xFF, EST_NO_1 = 0x00, EST_NO_2 = 0x10, EST_NO_3 = 0x20, EST_NO_4 = 0x22, EST_NO_5 = 0x23;
const u8 EST_NO_6 = 0x24, EST_NO_7 = 0x25, EST_NO_8 = 0x26, EST_NO_9 = 0x27, EST_NO_10 = 0x28, EST_NO_11 = 0x29;
const u8 EST_NO_12 = 0x2A, EST_NO_13 = 0x2B, EST_NO_14 = 0x2C, EST_NO_15 = 0x30, EST_NO_16 = 0x31, EST_NO_17 = 0x31;
const int EST_CONST_1 = 11;
const float EST_CONST_2 = 0.3f;
const int EST_CONST_3 = 8;

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
class cModel;
struct tagVec;

enum ESP_CORE_KIND { ESP_CORE_KIND_0 };

extern cModel* EspEvModList[0x80]; /* the models of an event */

void EstSet(cModel*, u32, tagVec*, tagVec*, u32, u8, u16, u8, void*, ESPSEQ_CONTROL*);
void EstSet(cModel*, u32, tagVec*, tagVec*, cEspSeqHead*, u16, u8, void*, u32, ESPSEQ_CONTROL*);
void AreaSstSet(u8);
int GetSstDispFlag(u8);
void SetSstDispFlag(u8, int);
void SetSstAddAreaFlag(u32);
void SstSet(u32, u16, ESP_CORE_KIND, u8, u8, int);
void EffectEspDelete(u16, u8, void*, cModel*);
void EffectEspgenDelete(u16, u8, void*);
void EffectEfmDelete(u16, u8, void*);
void EffectDeleteAll();
void EffectEventDelete();
void EspDelete(u16, u8, void*, cModel*);
void EspSetWaterBomb(tagVec&);
void EspSetWaterHitmark(tagVec&);
int EspChkInPuddle(tagVec&, tagVec&);
void EspSetEatEffect(tagVec&, tagVec&, EAT_EFFECT_TYPE, u8);
void EventCutEstSet(u32, u32);
void EventCutEffDelete();
void EventAllEffDelete();
int ChkWaterEffectEnable(const tagVec&);
void EstSetEm10WaterFall(cModel*);

#endif
