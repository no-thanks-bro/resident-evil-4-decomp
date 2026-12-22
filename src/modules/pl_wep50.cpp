#include "eff_sys.h"
#include "global.h"
#include "include_asm.h"
#include "light.h"
#include "motion.h"
#include "obj.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"

/* The arrow on Ada's bow */
class cObjAdaAllow : public cObjWep {
public:
    virtual void moveFire();
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
};

/* Ada's bow */
class cObjAdaBow : public cObjWep {
public:
    cObjWep* allow; /* 0x440 */

    virtual void moveReady();
    virtual void moveFire();
    virtual void moveDown();
    virtual void moveReload();
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
    virtual void setHand();
    virtual void interrupt();

    void setDispAllow(bool);
    void setAllow();
};

void Wep50_init(cPlayer*);
void PlAdaBowMove(cPlayer*);

cMot3 mot3Wep50;

void Wep50_init(cPlayer* pl)
{
    cObjWep* bow = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_ADA_BOW);

    if (bow) {
        pl->field_0x958->field_0x34 = bow;
        bow->init(pl);
        bow->setMotion(pl);

        cObjWep* allow = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_ADA_ALLOW);
        if (allow) {
            pl->field_0x958->field_0x38 = allow;
            allow->init(pl);
            allow->setDisp(1, false);
            ((cObjAdaBow*)pl->field_0x958->field_0x34)->allow = allow;

            u32* data = pG->field_0x4c;
            u32 eff = data[4];
            EspDataLoad(eff + (u32)data, 0x53, (ESP_DATALOAD_FLG)1);
        }
    }
}

void cObjAdaBow::moveReady()
{
}

INCLUDE_ASM(moveFire__10cObjAdaBow);

INCLUDE_ASM(moveReload__10cObjAdaBow);

void cObjAdaBow::moveDown()
{
    if (field_0x417 == 0) {
        resetMotion();
        MotionBlendOff(this);
        field_0x417 = 1;
    }
    if (MotionGetState(this)) {
        field_0x416 = 0;
        field_0x417 = 0;
    }
}

INCLUDE_ASM(init__10cObjAdaBowPC6cModel);

/* The arrow that lies on the bow is a part of its model. */
void cObjAdaBow::setDispAllow(bool disp)
{
    cParts* parts = getPartsPtr(3);

    if (disp == true) {
        parts->sca.x = 1.0f;
        parts->sca.y = 1.0f;
        parts->sca.z = 1.0f;
    } else {
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    }
}

INCLUDE_ASM(setMotion__10cObjAdaBowP7cPlayer);

INCLUDE_ASM(setHand__10cObjAdaBow);

INCLUDE_ASM(setAllow__10cObjAdaBow);

void cObjAdaBow::interrupt()
{
    cPlayer* pl = pPL;

    cObjWep::interrupt();
    if (pl->field_0x958->field_0x34->bulletNum()) {
        setDispAllow(true);
        pl->field_0x958->field_0x34->field_0x419 &= ~1;

        u32* data = pG->field_0x4c;
        u32 mot = data[43];
        motionSet(mot + (u32)data, 0, 0, 1, 0);
    } else {
        setDispAllow(false);
        pl->field_0x958->field_0x34->field_0x419 |= 1;

        u32* data = pG->field_0x4c;
        u32 mot = data[44];
        motionSet(mot + (u32)data, 0, 0, 1, 0);
    }
    if (allow) {
        allow->setDisp(1, false);
    }
    resetMotion();
    field_0x416 = 0;
    field_0x417 = 0;
}

INCLUDE_ASM(init__12cObjAdaAllowPC6cModel);

void cObjAdaAllow::moveFire()
{
}

void cObjAdaAllow::setMotion(cPlayer* pl)
{
}

void ObjAdaBow_init(cObj* obj)
{
    new (obj) cObjAdaBow;
}

void ObjAdaAllow_init(cObj* obj)
{
    new (obj) cObjAdaAllow;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep50_init;
    WeaponMoveFunc = PlAdaBowMove;
    ObjInitFunc[cObjMgr::ID_ADA_BOW] = ObjAdaBow_init;
    ObjInitFunc[cObjMgr::ID_ADA_ALLOW] = ObjAdaAllow_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_ADA_BOW] = NULL;
    ObjInitFunc[cObjMgr::ID_ADA_ALLOW] = NULL;
}

extern "C" void _unresolved()
{
}




