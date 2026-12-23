/* What the files of a weapon's module need of each other. */
#ifndef WEAPON_H
#define WEAPON_H

#include "types.h"
#include "global_data.h"

class cObj;
class cPlayer;

/* An address in the data file of the weapon in the player's hand. */
#define WepData(no) DataAdr(pG->wep_data, no)

/* An address in the data file that all weapons use. */
#define WepCommonData(no) DataAdr(pG->pl_data, no)

/* For how many frames the player still cannot aim at an enemy again; pl_wep.cpp. */
extern u8 lockCtr;

void PlAdaBowMove(cPlayer*);
void PlBladeMove(cPlayer*);
void PlBowMove(cPlayer*);
void PlGrenadeMove(cPlayer*);
void PlHandgunMove(cPlayer*);
void PlMachineMove(cPlayer*);
void PlRifleMove(cPlayer*);
void PlRocketMove(cPlayer*);
void PlShotgunMove(cPlayer*);
void Wep51_move(cPlayer*);
void wep14changeRightHand(cPlayer*, u32);
void wep51changeRightHand(cPlayer*, u32);

void ObjCivilian_init(cObj*);
void ObjFn57_init(cObj*);
void ObjHkSniper_init(cObj*);
void ObjLaser_init(cObj*);
void ObjMachinegun_init(cObj*);
void ObjMauser_init(cObj*);
void ObjMine_init(cObj*);
void ObjRuger_init(cObj*);
void ObjSniper_init(cObj*);
void ObjTompson_init(cObj*);
void ObjVp70_init(cObj*);

#endif
