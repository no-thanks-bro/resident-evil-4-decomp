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

    pl->field_0x958->field_0x34 = NULL;
    pl->field_0x958->field_0x38 = NULL;
    obj = HandGre_create(pl);
    if (!IsValidAdr(obj)) {
        obj = NULL;
    }
    pl->field_0x958->field_0x34 = obj;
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

    switch (pG->field_0x7ee2) {
    case 0x13:
    default:
        obj_type = 1;
        break;
    case 0x16:
        obj_type = 2;
        break;
    case 0x17:
        obj_type = 0xE;
        break;
    case 0x19:
        obj_type = 8;
        break;
    case 0x1F:
        obj_type = 9;
        break;
    case 0x20:
        obj_type = 10;
        break;
    }

    obj = (cObjWep*)ObjMgr.createBack(0x3C);
    obj->init(pl);
    pl->field_0x958->field_0x34 = obj;
    pos.x = -145.0f;
    pos.y = -75.0f;
    pos.z = -120.0f;
    ang.x = RAD(160.0f);
    ang.y = RAD(65.0f);
    ang.z = RAD(150.0f);
    obj->parentSet(pl, 17, &pos, &ang);
    if (pG->field_0x7ee2 == 0x19 || pG->field_0x7ee2 == 0x1F || pG->field_0x7ee2 == 0x20) {
        obj->parts->sca.x = 0.5f;
        obj->parts->sca.y = 0.5f;
        obj->parts->sca.z = 0.5f;
    }
    if (ItemMgr.bulletNum() < 2) {
        obj->setDisp(0, false);
    }

    obj = (cObjWep*)ObjMgr.createBack(0x3C);
    obj->init(pl);
    pos.x = -95.0f;
    pos.y = -30.0f;
    pos.z = 5.0f;
    ang.x = RAD(90.0f);
    ang.y = 0.0f;
    ang.z = 0.0f;
    obj->parentSet(pl, 10, &pos, &ang);
    if (pG->field_0x7ee2 == 0x19 || pG->field_0x7ee2 == 0x1F || pG->field_0x7ee2 == 0x20) {
        obj->parts->sca.x = 0.5f;
        obj->parts->sca.y = 0.5f;
        obj->parts->sca.z = 0.5f;
    }
    pl->field_0x958->field_0x38 = obj;
    if (ItemMgr.bulletNum() == 0) {
        obj->setDisp(0, false);
    }
    return pl->field_0x958->field_0x34;
}

void ObjHandGre_init(cObj* obj)
{
    new (obj) cObjHandGre;
}

void cObjHandGre::init(const cModel* model)
{
    u32 data;
    u32 tpl;

    switch (pG->field_0x7ee2) {
    case 0x13:
    default:
        data = WepCommonData(106);
        tpl = WepCommonData(107);
        field_0x414 = 1;
        break;
    case 0x16:
        data = WepCommonData(106);
        tpl = WepCommonData(109);
        field_0x414 = 2;
        break;
    case 0x17:
        data = WepCommonData(106);
        tpl = WepCommonData(111);
        field_0x414 = 0xE;
        break;
    case 0x19:
        data = WepCommonData(125);
        tpl = WepCommonData(126);
        field_0x414 = 8;
        break;
    case 0x1F:
        data = WepCommonData(125);
        tpl = WepCommonData(127);
        field_0x414 = 9;
        break;
    case 0x20:
        data = WepCommonData(125);
        tpl = WepCommonData(128);
        field_0x414 = 10;
        break;
    }
    modelInit(data, tpl);
}

void cObjHandGre::setMotion(cPlayer* pl)
{
    u32 num;

    pl->field_0x528[0x00] = WepData(8);
    pl->field_0x528[0x01] = 0;
    pl->field_0x528[0x02] = WepData(9);
    pl->field_0x528[0x03] = WepData(26);
    pl->field_0x528[0x04] = WepData(9);
    pl->field_0x528[0x05] = WepData(9);
    pl->field_0x528[0x06] = WepData(11);
    pl->field_0x528[0x07] = WepData(28);
    pl->field_0x528[0x08] = WepData(10);
    pl->field_0x528[0x09] = WepData(27);
    pl->field_0x528[0x0A] = WepData(10);
    pl->field_0x528[0x0B] = WepData(12);
    pl->field_0x528[0x0C] = WepData(29);
    pl->field_0x528[0x0D] = WepData(13);
    pl->field_0x528[0x0E] = WepData(30);
    pl->field_0x528[0x0F] = WepData(14);
    pl->field_0x528[0x10] = WepData(31);
    pl->field_0x528[0x12] = WepData(11);
    pl->field_0x528[0x13] = WepData(11);
    pl->field_0x528[0x39] = WepData(34);
    pl->field_0x528[0x3A] = WepData(35);
    pl->field_0x528[0x3D] = DataAdr(pG->field_0x58, 93);
    pl->field_0x528[0x41] = WepData(36);
    pl->field_0x528[0x42] = WepData(37);
    pl->field_0x528[0x3F] = WepData(32);
    pl->field_0x528[0x40] = WepData(33);
    pl->field_0x528[0x5B] = WepData(38);
    pl->field_0x528[0x57] = WepData(39);
    num = ItemMgr.bulletNum();
    if (num >= 2) {
        setDisp(0, true);
    } else {
        setDisp(0, false);
    }
    if (pl->field_0x958->field_0x38 != NULL) {
        if (num) {
            pl->field_0x958->field_0x38->setDisp(0, true);
        } else {
            pl->field_0x958->field_0x38->setDisp(0, false);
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
    ObjInitFunc[0x3C] = ObjHandGre_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x3C] = NULL;
}

extern "C" void _unresolved()
{
}
