/* The semi-automatic Rifle in Ada's hand. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "global.h"
#include "eff_sys.h"
#include "est.h"
#include "item.h"
#include "motion.h"
#include "obj10.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"

/* The same weapon as in obj_hksniper.cpp, in the same module as its player functions. */
class cObjHkSniper : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();

    static const u8 ShotFrame[3];
};

const u8 cObjHkSniper::ShotFrame[3] = { 20, 10, 0 };

static cObjWep* HkSniper_create(cPlayer* pl);

void Wep40_init(cPlayer* pl)
{
    cObjWep* obj = HkSniper_create(pl);

    if (IsValidAdr(obj)) {
        pl->wep->obj = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(8), 0x47, ESP_DATALOAD_FLG_1);
    }
}

static cObjWep* HkSniper_create(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_HK_SNIPER);

    obj->init(pl);
    return obj;
}

void cObjHkSniper::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };
    u32 data;

    item_id = ITEM_RIFLE_SEMI_AUTO;
    switch (pG->wep_type) {
    case 0:
        data = WepData(10);
        break;
    default:
        data = WepData(11);
        break;
    }
    if (!modelInit(data, WepData(9))) {
        ObjMgr.destroy(this);
        return;
    }
    atari_info.off();
    parts->parent = model->getPartsPtr(10);
    parts->pos.x = 0.5f;
    parts->pos.y = -5.0f;
    parts->pos.z = -3.0f;
    light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
    parent_model = (cModel*)model;
    shot_frame[0] = ShotFrame[0];
    shot_frame[1] = ShotFrame[1];
    shot_frame[2] = ShotFrame[2];
    SetDataAdr(rest_mot, WepData(34));
    resetMotion();
    setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
}

void cObjHkSniper::moveFire()
{
    if (step == 0) {
        motion.data = NULL;
        SndCall(2, 0, &parts->world, 0, 0, NULL);
        SndCall(2, 4, &parts->world, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        VibSetData(DataAdr(pG->core_data, 7), 0, 1);
        step = 1;
    }
}

void cObjHkSniper::moveReload()
{
    if (step == 0) {
        MotionSetCore(this, &motion, (void*)WepData(37), NULL, 0, 0, 0);
        snd_id = SndCall(2, 0x20, &parts->world, 0, 0, NULL);
        step = 1;
    }
    if (MotionCheckCrossFrame(&motion, 34.0f)) {
        ItemMgr.reload();
    }
}

void cObjHkSniper::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(14);
    pl->mot_tbl[0x01] = 0;
    pl->mot_tbl[0x02] = WepData(17);
    pl->mot_tbl[0x03] = WepData(41);
    pl->mot_tbl[0x06] = WepData(19);
    pl->mot_tbl[0x07] = WepData(43);
    pl->mot_tbl[0x08] = WepData(18);
    pl->mot_tbl[0x09] = WepData(42);
    pl->mot_tbl[0x0B] = WepData(24);
    pl->mot_tbl[0x0C] = WepData(44);
    pl->mot_tbl[0x0D] = WepData(15);
    pl->mot_tbl[0x0E] = WepData(39);
    pl->mot_tbl[0x0F] = WepData(16);
    pl->mot_tbl[0x10] = WepData(40);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x3F] = WepData(56);
    pl->mot_tbl[0x40] = WepData(57);
    pl->mot_tbl[0x39] = WepData(58);
    pl->mot_tbl[0x3A] = WepData(59);
    pl->mot_tbl[0x41] = WepData(60);
    pl->mot_tbl[0x42] = WepData(61);
    pl->mot_tbl[0x5B] = WepData(46);
    pl->mot_tbl[0x57] = WepData(47);
    setHand();
}

void cObjHkSniper::setHand()
{
    cPlayer* pl = pPL;

    if (pG->pl_costume == 3) {
        pl->body->initWepHand(WepData(63));
    } else if (pG->pl_costume == 1) {
        pl->body->initWepHand(WepData(62));
    } else {
        pl->body->initWepHand(WepData(13));
    }
    pl->setRightHand(1);
    pl->setLeftHand(2);
}

void ObjHkSniper_init(cObj* obj)
{
    new (obj) cObjHkSniper;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep40_init;
    WeaponMoveFunc = PlRifleMove;
    ObjInitFunc[cObjMgr::ID_HK_SNIPER] = ObjHkSniper_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_HK_SNIPER] = NULL;
}

extern "C" void _unresolved()
{
}
