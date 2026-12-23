#include "sce_cable.h"
#include "fade_white.h"
#include "noname.h"
#include "em.h"
#include "eprintf.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "motion.h"
#include "obj_wep.h"
#include "pad.h"
#include "player.h"
#include "ps2snd.h"
#include "sce_at.h"
#include "sce_sys.h"
#include "sscrn.h"

#define WIRE_NUM 12

/* A place where Ada uses her hook, as it stands in SCE_AT_DATA */
struct SCE_AT_WIRE {
    Vec from;          /* 0x00 */
    Vec to;            /* 0x10 */
    u8 field_0x20[0x10];
    float ang_y;       /* 0x30 */
    u8 id;             /* 0x34: WireIdEnum */
};

struct WIRE_DATA {
    int type;          /* 0x00: 1 = one motion only, she stays where she is */
    int stream;        /* 0x04 */
    u8 est[4][2];      /* 0x08: effects of each step, on the player and on the hook */
    u8 se_frame[2];    /* 0x10 */
    u8 se_no[2];       /* 0x12 */
};

struct WIRE_MOTION {
    u32 pl;
    u32 obj;
};

struct WIRE_MOT {
    WIRE_MOTION step[4];
};

struct WIRE_MOD {
    u32 bin;
    u32 tpl;
};

WIRE_DATA WireDataTbl[WIRE_NUM] = {
    { 0, 0x106, { { 0x0, 0x1a }, { 0x0, 0x1b }, { 0x1c, 0x0 }, { 0x1d, 0x0 } }, { 26, 28 }, { 0xe, 0xd } },
    { 1, 0x107, { { 0x21, 0x20 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
    { 0, 0x106, { { 0x0, 0x1a }, { 0x0, 0x1b }, { 0x1c, 0x0 }, { 0x26, 0x0 } }, { 33, 35 }, { 0xe, 0xd } },
    { 0, 0x106, { { 0x0, 0x1a }, { 0x0, 0x1b }, { 0x1c, 0x0 }, { 0x26, 0x0 } }, { 33, 35 }, { 0xe, 0xd } },
    { 0, 0x106, { { 0x0, 0x1a }, { 0x0, 0x1b }, { 0x1c, 0x0 }, { 0x26, 0x0 } }, { 33, 35 }, { 0xe, 0xd } },
    { 1, 0x107, { { 0x2a, 0x29 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
    { 0, 0x106, { { 0x0, 0x22 }, { 0x0, 0x23 }, { 0x24, 0x0 }, { 0x25, 0x0 } }, { 33, 0 }, { 0x14, 0x0 } },
    { 0, 0x106, { { 0x0, 0x22 }, { 0x0, 0x23 }, { 0x24, 0x0 }, { 0x25, 0x0 } }, { 33, 0 }, { 0x14, 0x0 } },
    { 1, 0x108, { { 0x28, 0x27 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 113, 0 }, { 0x14, 0x0 } },
    { 1, 0x107, { { 0x2a, 0x29 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
    { 1, 0x107, { { 0x2b, 0x29 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
    { 1, 0x107, { { 0x2c, 0x29 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
};

WIRE_MOT WireMotTbl[WIRE_NUM];
WIRE_MOD WireModTbl;

void WireSetMod(u32 bin, u32 tpl)
{
    WireModTbl.bin = bin;
    WireModTbl.tpl = tpl;
}

void WireSetMot(WireIdEnum id, u32 pl0, u32 obj0, u32 pl1, u32 obj1, u32 pl2, u32 obj2, u32 pl3, u32 obj3)
{
    if (pl0) {
        WireMotTbl[id].step[0].pl = pl0;
    }
    if (obj0) {
        WireMotTbl[id].step[0].obj = obj0;
    }
    if (pl1) {
        WireMotTbl[id].step[1].pl = pl1;
    }
    if (obj1) {
        WireMotTbl[id].step[1].obj = obj1;
    }
    if (pl2) {
        WireMotTbl[id].step[2].pl = pl2;
    }
    if (obj2) {
        WireMotTbl[id].step[2].obj = obj2;
    }
    if (pl3) {
        WireMotTbl[id].step[3].pl = pl3;
    }
    if (obj3) {
        WireMotTbl[id].step[3].obj = obj3;
    }
}

/* All places get the motions of the first. */
void WireSetMotInit()
{
    for (int i = 1; i < WIRE_NUM; i++) {
        WireMotTbl[i].step[0].pl = WireMotTbl[0].step[0].pl;
        WireMotTbl[i].step[0].obj = WireMotTbl[0].step[0].obj;
        WireMotTbl[i].step[1].pl = WireMotTbl[0].step[1].pl;
        WireMotTbl[i].step[1].obj = WireMotTbl[0].step[1].obj;
        WireMotTbl[i].step[2].pl = WireMotTbl[0].step[2].pl;
        WireMotTbl[i].step[2].obj = WireMotTbl[0].step[2].obj;
        WireMotTbl[i].step[3].pl = WireMotTbl[0].step[3].pl;
        WireMotTbl[i].step[3].obj = WireMotTbl[0].step[3].obj;
    }
}

/* Ada shoots her hook and is pulled up, or swings over and back. */
void SceAdaHookShot(SCE_AT_DATA* data)
{
    cPlayer* pl = pPL;
    SCE_AT_WIRE* wire = (SCE_AT_WIRE*)&data->field_0x60;
    cObjWep* obj;
    tagVec ang;

    ang.x = 0.0f;
    ang.y = wire->ang_y;
    ang.z = 0.0f;
    if (pG->field_0x7eea != 2 || pl->r_no[0] == 4) {
        SceExit();
        return;
    }
    KeyStop(0x540EFCF1000);
    SubScreenWait(20);
    pPL->dmg_info.set(0, 0x80);
    SceSleep(1);
    SndStrPlayBlock(1, WireDataTbl[wire->id].stream, 0.0f);
    pPL->beginEvent(0);
    MotionClear(pPL, 1);
    pPL->setPos(wire->from);
    pPL->setAng(ang);
    pl->setLeftHand(7);
    pPL->dmg_info.set(0, 0x80);
    pPL->be_flag &= ~0x10;
    pPL->be_flag |= 0x200000;
    pPL->matUpdate();

    obj = (cObjWep*)ObjMgr.createBack(11);
    if (obj == NULL) {
        SceExit();
    }
    if (!obj->modelInit(WireModTbl.bin, WireModTbl.tpl)) {
        ObjMgr.destroy(obj);
        SceExit();
    }
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec rot = { 0.0f, 0.0f, 0.0f };
    obj->parentSet(pPL, 0x10, &pos, &rot);
    obj->setNoSuspend(1);
    obj->be_flag |= 0x1000;
    obj->setPos(pos);

    if (WireDataTbl[wire->id].type == 1) {
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[0].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[0].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[0][0]) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[0][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[0][1]) {
            EstSet(obj, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[0][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->from);
        while (!MotionGetState(pPL)) {
            if (WireDataTbl[wire->id].se_frame[0] && MotionCheckCrossFrame(&pPL->motion, WireDataTbl[wire->id].se_frame[0])) {
                SndCall(5, WireDataTbl[wire->id].se_no[0], &pPL->parts->world, 0, 0, pPL);
            }
            if (WireDataTbl[wire->id].se_frame[1] && MotionCheckCrossFrame(&pPL->motion, WireDataTbl[wire->id].se_frame[1])) {
                SndCall(5, WireDataTbl[wire->id].se_no[1], &pPL->parts->world, 0, 0, pPL);
            }
            SubScreenWait(20);
            SceSleep(1);
        }
    } else {
        MotionClear(pPL, 1);
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[0].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[0].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[0][0]) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[0][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[0][1]) {
            EstSet(obj, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[0][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->from);
        while (!MotionGetState(pPL)) {
            SubScreenWait(20);
            SceSleep(1);
        }
        MotionClear(pPL, 1);
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[1].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[1].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[1][0]) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[1][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[1][1]) {
            EstSet(obj, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[1][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->to);
        while (!MotionGetState(pPL)) {
            SubScreenWait(20);
            SceSleep(1);
        }
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[2].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[2].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[2][0]) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[2][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[2][1]) {
            EstSet(obj, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[2][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->from);
        while (!MotionGetState(pPL)) {
            SubScreenWait(20);
            SceSleep(1);
        }
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[3].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[3].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[3][0]) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[3][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[3][1]) {
            EstSet(obj, 0xFFFFFFFF, NULL, NULL, 3, WireDataTbl[wire->id].est[3][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->to);
        while (!MotionGetState(pPL)) {
            if (WireDataTbl[wire->id].se_frame[0] && MotionCheckCrossFrame(&pPL->motion, WireDataTbl[wire->id].se_frame[0])) {
                SndCall(5, WireDataTbl[wire->id].se_no[0], &pPL->parts->world, 0, 0, pPL);
            }
            if (WireDataTbl[wire->id].se_frame[1] && MotionCheckCrossFrame(&pPL->motion, WireDataTbl[wire->id].se_frame[1])) {
                SndCall(5, WireDataTbl[wire->id].se_no[1], &pPL->parts->world, 0, 0, pPL);
            }
            SubScreenWait(20);
            SceSleep(1);
        }
    }

    SPF_OFF(STOP_FLAG_00);
    pPL->be_flag |= 0x10;
    pl->dmg_info.clear();
    pPL->endEvent(2);
    pPL->setNoSuspend(0);
    if (obj) {
        ObjMgr.destroy(obj);
        pl->setLeftHand(0x63);
    }
    SubScreenWait(20);
    SceExit();
}

/* The texts for the use of the planter, before there were any others.
   GUESS: the game removed this function; known are only the texts. */
int ScePlanterMes(int step, int yes)
{
    if (step == 0) {
        eprintf(100, 100, 0, 0, "Do you use the PLANTER?");
    } else if (step == 1) {
        eprintf(100, 100, 0, 0, "You used the PLANTER.");
    } else if (step == 2) {
        eprintf(100, 100, 0, 0, "You cannot use a PLANTER.");
    }
    if (step == 0) {
        if (yes) {
            eprintf(100, 116, 0, 0, "              >YES  NO");
        } else {
            eprintf(100, 116, 0, 0, "               YES >NO");
        }
    }
    return step;
}
