#ifndef ESP_CALL_H
#define ESP_CALL_H

#include "types.h"
#include "vec.h"

class cModel;

enum ESP_FOOT_TYPE { ESP_FOOT_TYPE_0, ESP_FOOT_TYPE_1 };

void EffSetId();
void EspCallSeType(u8, tagVec*);
void EspFootCall(ESP_FOOT_TYPE, u8, tagVec*);
int EspPlWaterCall(ESP_FOOT_TYPE, tagVec*);
void EffCrearRoomSeFunc();
void EffSetRoomSeFunc(void (*)(tagVec*), u32);
void EffCallRoomSeFunc(u32, tagVec*);
void EffAreaUpdate();
int EffAreaCheckInRoom(const tagVec&);
int EffAreaCheckNo(const tagVec&, u32);
void EffEm2d_setTexRender(cModel*);
void EspDrawLaserLine(Vec pos, Vec end, float range);
void EspSetGatling(Vec pos, Vec dir);
void setPlWaterOtType();

#endif
