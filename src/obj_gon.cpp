#include "obj_gon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_wep.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "player.h"
#include "ps2mtx.h"
#include "sce_at.h"
#include "scr_smd.h"
#include "vu0math.h"

class cEm10 : public cEm {
public:
    u8 field_0x4d0[0x240]; /* 0x4D0 */
    cEmWep* wep;           /* 0x710: the weapon in the hand */
};

/* Who is further above or below is not on it. */
static float Gon_height = 1000.0f;

static void (*Gon_move_tbl[])(cObjGon*) = {
    cObjGon::R0Init,
    cObjGon::R0Move,
};

cObjGon* SetObjGon(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u32 no)
{
    int sat_type[] = { 1, 2, 3, 4 };
    int sat_type2[] = { 5, 6, 7, 8 };
    int eat_type[] = { 12, 11, 10, 13 };
    int sce_at_no[] = { 0x27, 0x28, 0x29, 0x2A };
    cObjGon* obj = (cObjGon*)ObjMgr.create(0x40);
    OBJ_GON_WORK* wk = &obj->wk;

    if (obj == NULL) {
        return NULL;
    }
    memset(wk, 0, sizeof(OBJ_GON_WORK));
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->motion.field_0xe4 = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 3000.0f }, 0x10);
    obj->atari_info.off();
    if (pos) {
        obj->pos = *pos;
    } else {
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
    }
    obj->old_pos = obj->pos;
    if (ang) {
        obj->ang = *ang;
    } else {
        obj->ang.x = 0.0f;
        obj->ang.y = 0.0f;
        obj->ang.z = 0.0f;
    }
    RotMatrix(obj->field_0x50, obj->ang);
    TransMatrix(obj->field_0x50, obj->pos);
    ScaleMatrix(obj->field_0x50, obj->sca);
    PSMTXCopy(obj->field_0x50, obj->field_0x10);
    obj->partsMatCalc();
    obj->partsWorldCalc();

    Vec sat_pos = { 0.0f, 0.0f, 0.0f };
    Vec sat_ang = { 0.0f, 0.0f, 0.0f };
    for (int i = 0; i < 2; i++) {
        wk->sat[i] = NULL;
        wk->eat[i] = NULL;
    }
    wk->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &sat_pos, &sat_ang, sat_type[no]);
    wk->sat[1] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &sat_pos, &sat_ang, sat_type2[no]);
    wk->eat[0] = EatMgr.create(DataAdr(pG->room_data, 0x12), 0, &sat_pos, &sat_ang, eat_type[no]);

    Vec smd_pos = { 0.0f, 0.0f, 0.0f };
    Vec smd_ang = { 0.0f, 0.0f, 0.0f };
    u32* data = pG->field_0x50;
    u32 smd_model = data[8];
    u32 smd_tpl = data[9];
    cObj* smd = SetObjSmd(smd_model + (u32)data, smd_tpl + (u32)data, smd_pos, smd_ang, 0x10, true);
    wk->smd = smd;
    if (smd) {
        SceAtSetParent(sce_at_no[no], smd, 0);
        smd->be_flag &= ~2;
    }
    wk->no = no;
    obj->setRno(0, 0, 0, 0);
    return obj;
}

void cObjGon::move()
{
    Gon_move_tbl[r_no[0]](this);
}

void cObjGon::R0Init(cObjGon* obj)
{
    OBJ_GON_WORK* wk = &obj->wk;

    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x24), NULL, 0, 4, wk->no * 250);
    if (!wk->moving) {
        MotionPause(obj);
    }
    obj->setRno(1, 0, 0, 0);
}

void cObjGon::R0Move(cObjGon* obj)
{
    OBJ_GON_WORK* wk = &obj->wk;
    Vec pos;

    switch (wk->step) {
    case 0:
        wk->step++;
    case 1:
        cParts* parts = obj->getPartsPtr(1);
        pos.x = 0.0f;
        pos.y = 100.0f;
        pos.z = 0.0f;
        PSMTXMultVec(parts->field_0x10, &pos, &pos);
        MotionMove(obj, NULL);
        obj->partsWorldCalc();
        obj->SatMove(obj, &pos);
        break;
    }
}

void cObjGon::SatMove(cObjGon* obj, tagVec* old_pos)
{
    OBJ_GON_WORK* wk = &obj->wk;
    cPlayer* pl = pPL;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    Vec now;
    Vec move;
    cParts* parts = obj->getPartsPtr(1);

    pos.x = old_pos->x;
    pos.y = old_pos->y;
    pos.z = old_pos->z;
    now.x = 0.0f;
    now.y = 100.0f;
    now.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &now, &now);
    PSVECSubtract(&now, (Vec*)old_pos, &move);
    if (!(pl->field_0x524 & 0x100)) {
        if (SatMoveSub(obj, pl, &pos, &move) == 1) {
            pG->field_0x7e80 = move;
            CamCtrl.field_0x350.setPlayerLocation(pl->field_0x10, pl->field_0x150);
            STA_ON(STATUS_FLAG_1A);
        }
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive() && IsGanado(em->id) && em->id != 0x18) {
            SatMoveSub(obj, em, &pos, &move);
        }
    }
    for (int i = 0; i < 2; i++) {
        if (wk->sat[i]) {
            wk->sat[i]->setCoord(pos, ang);
        }
        if (wk->eat[i]) {
            wk->eat[i]->setCoord(pos, ang);
        }
    }
    if (wk->smd) {
        wk->smd->setPos(pos);
    }
}

int cObjGon::SatMoveSub(cObjGon* obj, cModel* model, tagVec* pos, tagVec* move)
{
    if (obj->wk.no == 3 && model->field_0x156 == 0) {
        model->be_flag &= ~0x100000;
        ((cEm*)model)->field_0x494 &= ~1;
        Vec zero = { 0.0f, 0.0f, 0.0f };
        ((cEm*)model)->field_0x470 = zero;
        if (IsGanado(model->id) == 1 && model->id != 0x18) {
            cEm* wep = ((cEm10*)model)->wep;
            if (wep) {
                wep->be_flag &= ~0x100000;
                wep->field_0x494 &= ~1;
                Vec zero = { 0.0f, 0.0f, 0.0f };
                wep->field_0x470 = zero;
            }
        }
    }
    if (pos->x - 1100.0f <= model->pos.x && model->pos.x <= pos->x + 1100.0f
        && pos->z - 1600.0f <= model->pos.z && model->pos.z <= pos->z + 1600.0f
        && fabsf(pos->y - model->pos.y) <= Gon_height) {
        Vec new_pos;
        PSVECAdd(&model->pos, (Vec*)move, &new_pos);
        model->setPos(new_pos);
        if (model->field_0x156 == 0) {
            model->be_flag |= 0x100000;
            ((cEm*)model)->field_0x494 |= 1;
            ((cEm*)model)->field_0x470 = *move;
            PSVECAdd(&((cEm*)model)->field_0x460, (Vec*)move, &((cEm*)model)->field_0x460);
            if (IsGanado(model->id) == 1 && model->id != 0x18) {
                if (((cEm10*)model)->wep) {
                    cEm* wep = ((cEm10*)model)->wep;
                    for (cParts* parts = (cParts*)(cCoord*)((cEm10*)model)->wep; parts; parts = parts->next_parts) {
                        Vec trans;
                        trans.x = parts->field_0x10[3][0];
                        trans.y = parts->field_0x10[3][1];
                        trans.z = parts->field_0x10[3][2];
                        PSVECAdd(&trans, (Vec*)move, &trans);
                        parts->field_0x10[3][0] = trans.x;
                        parts->field_0x10[3][1] = trans.y;
                        parts->field_0x10[3][2] = trans.z;
                        parts->field_0x10[3][3] = 1.0f;
                    }
                    wep->be_flag |= 0x100000;
                    wep->field_0x494 |= 1;
                    wep->field_0x470 = *move;
                }
            }
        }
        return 1;
    }
    return 0;
}
