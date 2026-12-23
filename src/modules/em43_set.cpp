/* The soldiers of em43: kind 14 of cEm10, with their models, weapons and sounds. */
#include "angle.h"
#include "em10.h"
#include "global.h"

void Em43Init(cEm* em);
void Em43Set(cEm* em);
void Em43WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em43Init;
    Em10_set_func = Em43Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em43Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em43Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (em->type) {
    default:
    case 14:
        wk->model_tpl = DataAdr(em->motion_data, 560);
        wk->model_bin = DataAdr(em->motion_data, 559);
        em->type = 14;
        wk->face_bin = DataAdr(em->motion_data, 561);
        wk->face_break_bin = DataAdr(em->motion_data, 563);
        wk->face_break_bin2 = DataAdr(em->motion_data, 563);
        wk->face_tpl = DataAdr(em->motion_data, 562);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 564);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 565);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 566);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 567);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 567);
        wk->hand_l_bin0 = DataAdr(em->motion_data, 568);
        wk->hand_l_bin1 = DataAdr(em->motion_data, 569);
        wk->hand_l_bin2 = DataAdr(em->motion_data, 570);
        wk->hand_l_bin3 = DataAdr(em->motion_data, 571);
        wk->hand_l_bin3_6 = DataAdr(em->motion_data, 572);
        wk->field_0x144 = 0;
        wk->body_tpl = 0;
        wk->body_bin1 = 0;
        wk->body_bin0 = 0;
        wk->sub_bin = 0;
        wk->head_bin = 0;
        wk->head_tpl = 0;
        wk->parts1_bin = 0;
        wk->parts1_tpl = 0;
        wk->parts1_tpl2 = 0;
        wk->parts0_bin = 0;
        wk->parts0_bin2 = 0;
        wk->parts2_bin = 0;
        wk->parts2_tpl = 0;
        wk->parts3_bin = 0;
        wk->parts3_tpl = 0;
        wk->parts4_bin = 0;
        wk->parts4_tpl = 0;
        wk->parts5_bin = 0;
        wk->parts5_tpl = 0;
        wk->parts6_bin = 0;
        wk->parts6_tpl = 0;
        wk->parts7_bin = 0;
        wk->parts7_tpl = 0;
        wk->parts7_tpl2 = 0;
        Em10SetSeTbl(em, 0);
        break;
    }
    wk->em_kind = 2;
    Em43WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em43WeaponSet(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    wk->wep_type1_bin = 0;
    wk->wep_type1_tpl = 0;
    wk->wep_type5_bin = 0;
    wk->wep_type5_tpl = 0;
    wk->wep_type5_take_mot = 0;
    wk->wep_type5_carry_mot = 0;
    wk->wep_type5_put_mot = 0;
    wk->push_obj_bin = 0;
    wk->push_obj_tpl = 0;
    wk->push_obj_mot = 0;
    wk->push_obj_stop_mot = 0;
    wk->head_obj1_bin = 0;
    wk->head_obj1_tpl = 0;
    wk->head_obj1_tpl2 = 0;
    wk->head_obj2_bin = 0;
    wk->head_obj2_tpl = 0;
    wk->head_obj2_tpl2 = 0;
    wk->head_obj3_bin = 0;
    wk->head_obj3_tpl = 0;
    wk->head_obj3_tpl2 = 0;
    wk->face_obj_bin = 0;
    wk->face_obj_tpl = 0;
    wk->wep_type3_bin = 0;
    wk->wep_type3_tpl = 0;
    wk->wep_type2_bin = 0;
    wk->wep_type2_tpl = 0;
    wk->torch_bin = 0;
    wk->torch_tpl = 0;
    wk->wep_type6_bin = 0;
    wk->wep_type6_tpl = 0;
    wk->wep_type7_bin = 0;
    wk->wep_type7_tpl = 0;
    wk->bowgun_bin = 0;
    wk->bowgun_tpl = 0;
    wk->arrow_bin = 0;
    wk->arrow_tpl = 0;
    wk->wep_type10_bin = 0;
    wk->wep_type10_tpl = 0;
}
