#ifndef TRANS_LIGHT_H
#define TRANS_LIGHT_H

#include "types.h"

class cModel;

/* How much brighter the light makes a model, by cModel::color_scale: 0 = 1, 1 = 2, 2 = 4 times */
extern u8 gxCsScale[4];

void LightSetInit();
void LightSetModel(cModel*);
void LightDisable();

#endif
