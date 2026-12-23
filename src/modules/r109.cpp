/* Room 109: three walls that are always whole here; no enemies and no events */
#include "new.h"
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "em_torch.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "scr_smd.h"

struct R109_WORK {
    cSat* sat[3];                    /* 0x00: the walls of the three things below */
    cSat* eat[3];                    /* 0x0C */
};

static R109_WORK* pWork;

static void setObjTrans();

static Vec wall_pos[3] = {
    { 112971.0f, 2262.0f, 16941.0f },
    { 117073.0f, 2262.0f, 17411.0f },
    { 121549.0f, 2262.0f, 15823.0f }
};
static Vec wall_ang[3] = {
    { 0.0f, -3.1642818f, 0.0f },
    { 0.0f, -3.1642818f, 0.0f },
    { 0.0f, -4.0020398f, 0.0f }
};

void R109Init()
{
    cEmTorch* torch;

    pWork = (R109_WORK*)mem_calloc(sizeof(R109_WORK), NULL, 0, true, 13, 16);
    cObj* obj = SmdGetObjPtr(0x21);
    if (obj) {
        Vec ang = { -0.2159845f, -1.4628042f, -2.1205752f };
        obj->setAng(ang);
    }
    obj = SmdGetObjPtr(0x22);
    if (obj) {
        Vec ang = { -1.259219f, 1.5707964f, 1.259219f };
        obj->setAng(ang);
    }
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 31), 0, &wall_pos[0], &wall_ang[0], 0);
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 31), 0, &wall_pos[1], &wall_ang[1], 0);
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 31), 0, &wall_pos[2], &wall_ang[2], 0);
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 32), 0, &wall_pos[0], &wall_ang[0], 0);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 32), 0, &wall_pos[1], &wall_ang[1], 0);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 32), 0, &wall_pos[2], &wall_ang[2], 0);
    if (getRoomEtcTorch(0, &torch, 1) != 0) {
        torch->setDelete();
    }
    if (getRoomEtcTorch(1, &torch, 1) != 0) {
        torch->setDelete();
    }
    if (getRoomEtcTorch(2, &torch, 1) != 0) {
        torch->setDelete();
    }
    setObjTrans();
    SmdSetTrans(0x2C, 0);
}

void R109Main()
{
}

static void setObjTrans()
{
    SmdGetObjPtr(1)->be_flag |= BE_TRANS;
    SmdGetObjPtr(4)->be_flag |= BE_TRANS;
    SmdGetObjPtr(5)->be_flag |= BE_TRANS;
    SmdGetObjPtr(0x27)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x26)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(2)->be_flag |= BE_TRANS;
    SmdGetObjPtr(6)->be_flag |= BE_TRANS;
    SmdGetObjPtr(7)->be_flag |= BE_TRANS;
    SmdGetObjPtr(0x29)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x28)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(3)->be_flag |= BE_TRANS;
    SmdGetObjPtr(8)->be_flag |= BE_TRANS;
    SmdGetObjPtr(9)->be_flag |= BE_TRANS;
    SmdGetObjPtr(0x2B)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x2A)->be_flag &= ~BE_TRANS;
}
