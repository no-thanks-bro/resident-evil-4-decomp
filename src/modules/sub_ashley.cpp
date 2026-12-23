#include "eff_sys.h"
#include "em.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "new.h"
#include "pl_class.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "shape.h"

/* A part of the file with her models. */
#define SubData(no) DataAdr(field_0x4d0->field_0x480, no)

/* Ashley as the partner */
class cSubAshley : public cSubChar {
public:
    cSubAshley();
    virtual void modelSet();
    virtual void setFace(u32);
    virtual void setHand(u32);
    virtual void initCloth() { PlClothSetGirl(this, &girlHair, &girlSkirt, &girlSweater, 0); }
    virtual void moveCloth() { PlClothMoveGirl(this, &girlHair, &girlSkirt, &girlSweater); }
};

void Pl11Init(cEm* em)
{
    cSubAshley* ashley = new (em) cSubAshley;

    ashley->modelSet();
    ashley->init();
    STA_OFF(STATUS_FLAG_2E);
}

cSubAshley::cSubAshley()
{
    hp = pG->sub_life;
    state.setFlag(1);
    field_0x398 = &pl_fs_tbl;
    EspDataLoad(SubData(20), 4, ESP_DATALOAD_FLG_0);
    pSUB = (cPlayer*)this;
}

void cSubAshley::modelSet()
{
    cModelInfo* info;

    field_0x157 = 7;
    modelInit(SubData(4), SubData(5));
    info = ModInfoMgr.create(SubData(9), SubData(8));
    if (pG->room_no != 0x20A && pG->room_no != 0x20B) {
        info->be_flag |= 0x40;
    }
    if (info) {
        addModel(info);
    }
    setHand(0);
}

/* 0 = her usual face */
void cSubAshley::setFace(u32 no)
{
    u32 shape = 0;
    u32 speed = 0;

    if (field_0xa00) {
        switch (no) {
        case 0:
            break;
        case 1:
            shape = SubData(111);
            speed = 2;
            break;
        case 2:
            shape = SubData(112);
            speed = 2;
            break;
        case 3:
            shape = SubData(111);
            speed = 6;
            break;
        case 4:
            shape = SubData(112);
            speed = 6;
            break;
        }
        if (no) {
            ShapeSet(field_0xa00, 0, shape, speed);
        } else {
            ShapeEnd(field_0xa00);
        }
    }
}

void cSubAshley::setHand(u32 no)
{
    u32 model;

    if (field_0x670) {
        deleteModelInfo(field_0x670);
        field_0x670 = NULL;
    }
    switch (no) {
    case 0:
    default:
        model = SubData(12);
        break;
    case 1:
        model = SubData(13);
        break;
    case 3:
        model = SubData(14);
        break;
    }
    field_0x670 = ModInfoMgr.create(model, SubData(17));
    if (field_0x670) {
        addModel(field_0x670);
    }

    if (field_0x674) {
        deleteModelInfo(field_0x674);
        field_0x674 = NULL;
    }
    if (no == 1) {
        model = SubData(16);
    } else {
        model = SubData(15);
    }
    field_0x674 = ModInfoMgr.create(model, SubData(17));
    if (field_0x674) {
        addModel(field_0x674);
    }
}

extern "C" void _prolog()
{
    EmInitFunc = Pl11Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
