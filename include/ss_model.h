#ifndef SS_MODEL_H
#define SS_MODEL_H

#include "types.h"

class cModel;

void weaponFilename(char*, int);
void em18ModelInit();
void tel00ModelInit(cModel*, u32*);
void hunniganModelInit(cModel*, u32*, u32);
void playerModelInit();
void leonModelInit(u16, u16);
void ashleyModelInit();
void adaModelInit(u16, u16);
void klauserModelInit(u16, u16);
void hunkModelInit(u16, u16);
void weskerModelInit(u16, u16);

/* The player on the screens, the weapon in the hand and what hangs on the belt */
extern cModel* g_pPl;
extern cModel* g_pWp;
extern cModel* g_pBl;
extern int g_pl_flag; /* 1 = there is one */
extern int g_wp_flag;
extern int g_bl_flag;

#endif
