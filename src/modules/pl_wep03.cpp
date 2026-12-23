#include "weapon.h"
#include "obj.h"
#include "pl_wep.h"
#include "player.h"

/* Nothing in the hand */
void Wep03_init(cPlayer*)
{
}

void Wep03_move(cPlayer*)
{
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep03_init;
    WeaponMoveFunc = Wep03_move;
    ObjInitFunc[0x27] = ObjMauser_init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
