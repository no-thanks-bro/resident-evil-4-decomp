#ifndef EST_H
#define EST_H

#include "types.h"
#include "atari.h"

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
