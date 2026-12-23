#ifndef EST_H
#define EST_H

#include "types.h"
#include "atari.h"

/* Files compiled without optimisation keep these in .rodata. Their meaning is not known, the names are ours. */
const u8 EST_CONST_0[18] = {
    0xFF, 0x00, 0x10, 0x20, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x30, 0x31, 0x31,
};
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
