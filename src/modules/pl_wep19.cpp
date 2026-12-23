/* What Leon throws: grenades and eggs. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "item.h"
#include "motion.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"

/* A grenade or an egg: one in the hand, the next one at the belt */
class cObjHandGre : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void setHand();
    virtual int keyKamae();
};

static cObjWep* HandGre_create(cPlayer* pl);

void Wep19_init(cPlayer* pl)
{
    cObjWep* obj;

    pl->wep->obj = NULL;
    pl->wep->obj2 = NULL;
    obj = HandGre_create(pl);
    if (!IsValidAdr(obj)) {
        obj = NULL;
    }
    pl->wep->obj = obj;
    if (obj != NULL) {
        obj->setMotion(pl);
    }
    EspDataLoad(WepData(4), 0x50, ESP_DATALOAD_FLG_1);
}

static u16 obj_type;

static cObjWep* HandGre_create(cPlayer* pl)
{
    cObjWep* obj;
    Vec pos;
    Vec ang;

    switch (pG->wep_no) {
    case WEP_HAND_GRE:
    default:
        obj_type = 1;
        break;
    case WEP_GRE_FIRE:
        obj_type = 2;
        break;
    case WEP_GRE_LIGHT:
        obj_type = 0xE;
        break;
    case WEP_EGG:
        obj_type = 8;
        break;
    case WEP_EGG_BROWN:
        obj_type = 9;
        break;
    case WEP_EGG_GOLD:
        obj_type = 10;
        break;
    }

    obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_HAND_GRE);
    obj->init(pl);
    pl->wep->obj = obj;
    pos.x = -145.0f;
    pos.y = -75.0f;
    pos.z = -120.0f;
    ang.x = RAD(160.0f);
    ang.y = RAD(65.0f);
    ang.z = RAD(150.0f);
    obj->parentSet(pl, 17, &pos, &ang);
    if (pG->wep_no == WEP_EGG || pG->wep_no == WEP_EGG_BROWN || pG->wep_no == WEP_EGG_GOLD) {
        obj->parts->sca.x = 0.5f;
        obj->parts->sca.y = 0.5f;
        obj->parts->sca.z = 0.5f;
    }
    if (ItemMgr.bulletNum() < 2) {
        obj->setDisp(0, false);
    }

    obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_HAND_GRE);
    obj->init(pl);
    pos.x = -95.0f;
    pos.y = -30.0f;
    pos.z = 5.0f;
    ang.x = RAD(90.0f);
    ang.y = 0.0f;
    ang.z = 0.0f;
    obj->parentSet(pl, 10, &pos, &ang);
    if (pG->wep_no == WEP_EGG || pG->wep_no == WEP_EGG_BROWN || pG->wep_no == WEP_EGG_GOLD) {
        obj->parts->sca.x = 0.5f;
        obj->parts->sca.y = 0.5f;
        obj->parts->sca.z = 0.5f;
    }
    pl->wep->obj2 = obj;
    if (ItemMgr.bulletNum() == 0) {
        obj->setDisp(0, false);
    }
    return pl->wep->obj;
}

void ObjHandGre_init(cObj* obj)
{
    new (obj) cObjHandGre;
}

void cObjHandGre::init(const cModel* model)
{
    u32 data;
    u32 tpl;

    switch (pG->wep_no) {
    case WEP_HAND_GRE:
    default:
        data = WepCommonData(106);
        tpl = WepCommonData(107);
        item_id = ITEM_HAND_GRENADE;
        break;
    case WEP_GRE_FIRE:
        data = WepCommonData(106);
        tpl = WepCommonData(109);
        item_id = ITEM_INCENDIARY_GRENADE;
        break;
    case WEP_GRE_LIGHT:
        data = WepCommonData(106);
        tpl = WepCommonData(111);
        item_id = ITEM_FLASH_GRENADE;
        break;
    case WEP_EGG:
        data = WepCommonData(125);
        tpl = WepCommonData(126);
        item_id = ITEM_CHICKEN_EGG;
        break;
    case WEP_EGG_BROWN:
        data = WepCommonData(125);
        tpl = WepCommonData(127);
        item_id = ITEM_BROWN_CHICKEN_EGG;
        break;
    case WEP_EGG_GOLD:
        data = WepCommonData(125);
        tpl = WepCommonData(128);
        item_id = ITEM_GOLD_CHICKEN_EGG;
        break;
    }
    modelInit(data, tpl);
}

void cObjHandGre::setMotion(cPlayer* pl)
{
    u32 num;

    pl->mot_tbl[0x00] = WepData(8);
    pl->mot_tbl[0x01] = 0;
    pl->mot_tbl[0x02] = WepData(9);
    pl->mot_tbl[0x03] = WepData(26);
    pl->mot_tbl[0x04] = WepData(9);
    pl->mot_tbl[0x05] = WepData(9);
    pl->mot_tbl[0x06] = WepData(11);
    pl->mot_tbl[0x07] = WepData(28);
    pl->mot_tbl[0x08] = WepData(10);
    pl->mot_tbl[0x09] = WepData(27);
    pl->mot_tbl[0x0A] = WepData(10);
    pl->mot_tbl[0x0B] = WepData(12);
    pl->mot_tbl[0x0C] = WepData(29);
    pl->mot_tbl[0x0D] = WepData(13);
    pl->mot_tbl[0x0E] = WepData(30);
    pl->mot_tbl[0x0F] = WepData(14);
    pl->mot_tbl[0x10] = WepData(31);
    pl->mot_tbl[0x12] = WepData(11);
    pl->mot_tbl[0x13] = WepData(11);
    pl->mot_tbl[0x39] = WepData(34);
    pl->mot_tbl[0x3A] = WepData(35);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x41] = WepData(36);
    pl->mot_tbl[0x42] = WepData(37);
    pl->mot_tbl[0x3F] = WepData(32);
    pl->mot_tbl[0x40] = WepData(33);
    pl->mot_tbl[0x5B] = WepData(38);
    pl->mot_tbl[0x57] = WepData(39);
    num = ItemMgr.bulletNum();
    if (num >= 2) {
        setDisp(0, true);
    } else {
        setDisp(0, false);
    }
    if (pl->wep->obj2 != NULL) {
        if (num) {
            pl->wep->obj2->setDisp(0, true);
        } else {
            pl->wep->obj2->setDisp(0, false);
        }
    }
    setHand();
}

void cObjHandGre::setHand()
{
    cPlayer* pl = pPL;
    u32 hand;

    if (bulletNum()) {
        hand = WepData(7);
    } else {
        hand = WepCommonData(18);
    }
    pl->body->initWepHand(hand);
    pl->setRightHand(1);
    pl->setLeftHand(0);
}

int cObjHandGre::keyKamae()
{
    if ((Key.on & 0x10) && ItemMgr.bulletNum()) {
        return 1;
    }
    return 0;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep19_init;
    WeaponMoveFunc = PlGrenadeMove;
    ObjInitFunc[cObjMgr::ID_HAND_GRE] = ObjHandGre_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_HAND_GRE] = NULL;
}

extern "C" void _unresolved()
{
}
