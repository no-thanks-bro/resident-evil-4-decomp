/* The cultists of em1c: kinds 7, 9, 10, 13 of cEm10, with their models, weapons and sounds. */
#include "angle.h"
#include "em10.h"

void Em1cInit(cEm* em);
void Em1cSet(cEm* em);
void Em1cWeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em1cInit;
    Em10_set_func = Em1cSet;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em1cInit(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em1cSet(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (em->type) {
    default:
    case 7:
        em->type = 7;
        wk->model_tpl = DataAdr(em->motion_data, 509);
        wk->model_bin = DataAdr(em->motion_data, 508);
        wk->face_bin = DataAdr(em->motion_data, 510);
        wk->face_break_bin = DataAdr(em->motion_data, 511);
        wk->face_break_bin2 = DataAdr(em->motion_data, 512);
        wk->face_tpl = DataAdr(em->motion_data, 513);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 516);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 517);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 518);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 519);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 519);
        wk->hand_l_bin0 = DataAdr(em->motion_data, 520);
        wk->hand_l_bin1 = DataAdr(em->motion_data, 521);
        wk->hand_l_bin2 = DataAdr(em->motion_data, 522);
        wk->hand_l_bin3 = DataAdr(em->motion_data, 523);
        wk->hand_l_bin3_6 = DataAdr(em->motion_data, 524);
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
        wk->parts0_bin = DataAdr(em->motion_data, 514);
        wk->parts0_bin2 = DataAdr(em->motion_data, 515);
        wk->parts2_bin = DataAdr(em->motion_data, 525);
        wk->parts2_tpl = DataAdr(em->motion_data, 526);
        wk->parts3_bin = DataAdr(em->motion_data, 527);
        wk->parts3_tpl = DataAdr(em->motion_data, 528);
        wk->parts4_bin = DataAdr(em->motion_data, 529);
        wk->parts4_tpl = DataAdr(em->motion_data, 530);
        wk->parts5_bin = DataAdr(em->motion_data, 531);
        wk->parts5_tpl = DataAdr(em->motion_data, 532);
        wk->parts6_bin = DataAdr(em->motion_data, 533);
        wk->parts6_tpl = DataAdr(em->motion_data, 534);
        wk->parts7_bin = DataAdr(em->motion_data, 535);
        wk->parts7_tpl = DataAdr(em->motion_data, 536);
        wk->parts7_tpl2 = DataAdr(em->motion_data, 537);
        if (em->list_no & 1) {
            Em10SetSeTbl(em, 0);
        } else {
            Em10SetSeTbl(em, 2);
        }
        break;
    case 9:
        wk->model_tpl = DataAdr(em->motion_data, 542);
        wk->model_bin = DataAdr(em->motion_data, 541);
        wk->face_bin = DataAdr(em->motion_data, 543);
        wk->face_break_bin = DataAdr(em->motion_data, 511);
        wk->face_break_bin2 = DataAdr(em->motion_data, 512);
        wk->face_tpl = DataAdr(em->motion_data, 513);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 516);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 517);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 518);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 519);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 519);
        wk->hand_l_bin0 = DataAdr(em->motion_data, 520);
        wk->hand_l_bin1 = DataAdr(em->motion_data, 521);
        wk->hand_l_bin2 = DataAdr(em->motion_data, 522);
        wk->hand_l_bin3 = DataAdr(em->motion_data, 523);
        wk->hand_l_bin3_6 = DataAdr(em->motion_data, 524);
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
        wk->parts0_bin = DataAdr(em->motion_data, 514);
        wk->parts0_bin2 = DataAdr(em->motion_data, 515);
        wk->parts2_bin = DataAdr(em->motion_data, 525);
        wk->parts2_tpl = DataAdr(em->motion_data, 526);
        wk->parts3_bin = DataAdr(em->motion_data, 527);
        wk->parts3_tpl = DataAdr(em->motion_data, 528);
        wk->parts4_bin = DataAdr(em->motion_data, 529);
        wk->parts4_tpl = DataAdr(em->motion_data, 530);
        wk->parts5_bin = DataAdr(em->motion_data, 531);
        wk->parts5_tpl = DataAdr(em->motion_data, 532);
        wk->parts6_bin = DataAdr(em->motion_data, 533);
        wk->parts6_tpl = DataAdr(em->motion_data, 534);
        wk->parts7_bin = DataAdr(em->motion_data, 535);
        wk->parts7_tpl = DataAdr(em->motion_data, 536);
        wk->parts7_tpl2 = DataAdr(em->motion_data, 537);
        if (em->list_no & 1) {
            Em10SetSeTbl(em, 0);
        } else {
            Em10SetSeTbl(em, 2);
        }
        break;
    case 10:
        wk->model_tpl = DataAdr(em->motion_data, 546);
        wk->model_bin = DataAdr(em->motion_data, 545);
        wk->face_bin = 0;
        wk->face_break_bin = 0;
        wk->face_break_bin2 = 0;
        wk->face_tpl = 0;
        wk->hand_r_bin0 = 0;
        wk->hand_r_bin1 = 0;
        wk->hand_r_bin2 = 0;
        wk->hand_r_bin3 = 0;
        wk->hand_r_bin3_6 = 0;
        wk->hand_l_bin0 = 0;
        wk->hand_l_bin1 = 0;
        wk->hand_l_bin2 = 0;
        wk->hand_l_bin3 = 0;
        wk->hand_l_bin3_6 = 0;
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
        wk->parts0_bin = DataAdr(em->motion_data, 514);
        wk->parts0_bin2 = DataAdr(em->motion_data, 515);
        wk->parts2_bin = DataAdr(em->motion_data, 525);
        wk->parts2_tpl = DataAdr(em->motion_data, 526);
        wk->parts3_bin = DataAdr(em->motion_data, 527);
        wk->parts3_tpl = DataAdr(em->motion_data, 528);
        wk->parts4_bin = DataAdr(em->motion_data, 529);
        wk->parts4_tpl = DataAdr(em->motion_data, 530);
        wk->parts5_bin = DataAdr(em->motion_data, 531);
        wk->parts5_tpl = DataAdr(em->motion_data, 532);
        wk->parts6_bin = DataAdr(em->motion_data, 533);
        wk->parts6_tpl = DataAdr(em->motion_data, 534);
        wk->parts7_bin = DataAdr(em->motion_data, 535);
        wk->parts7_tpl = DataAdr(em->motion_data, 536);
        wk->parts7_tpl2 = DataAdr(em->motion_data, 537);
        Em10SetSeTbl(em, 1);
        break;
    case 13:
        wk->model_tpl = DataAdr(em->motion_data, 548);
        wk->model_bin = DataAdr(em->motion_data, 547);
        wk->face_bin = 0;
        wk->face_break_bin = 0;
        wk->face_break_bin2 = 0;
        wk->face_tpl = 0;
        wk->hand_r_bin0 = 0;
        wk->hand_r_bin1 = 0;
        wk->hand_r_bin2 = 0;
        wk->hand_r_bin3 = 0;
        wk->hand_l_bin0 = 0;
        wk->hand_l_bin1 = 0;
        wk->hand_l_bin2 = 0;
        wk->hand_l_bin3 = 0;
        wk->hand_l_bin3_6 = 0;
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
        wk->parts0_bin = DataAdr(em->motion_data, 514);
        wk->parts0_bin2 = DataAdr(em->motion_data, 515);
        wk->parts2_bin = DataAdr(em->motion_data, 525);
        wk->parts2_tpl = DataAdr(em->motion_data, 526);
        wk->parts3_bin = DataAdr(em->motion_data, 527);
        wk->parts3_tpl = DataAdr(em->motion_data, 528);
        wk->parts4_bin = DataAdr(em->motion_data, 529);
        wk->parts4_tpl = DataAdr(em->motion_data, 530);
        wk->parts5_bin = DataAdr(em->motion_data, 531);
        wk->parts5_tpl = DataAdr(em->motion_data, 532);
        wk->parts6_bin = DataAdr(em->motion_data, 533);
        wk->parts6_tpl = DataAdr(em->motion_data, 534);
        wk->parts7_bin = DataAdr(em->motion_data, 535);
        wk->parts7_tpl = DataAdr(em->motion_data, 536);
        wk->parts7_tpl2 = DataAdr(em->motion_data, 537);
        Em10SetSeTbl(em, 1);
        break;
    }
    wk->em_kind = 1;
    Em1cWeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em1cWeaponSet(cEm* em)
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
    wk->wep_type2_bin = DataAdr(em->motion_data, 630);
    wk->wep_type2_tpl = DataAdr(em->motion_data, 631);
    wk->torch_bin = 0;
    wk->torch_tpl = 0;
    wk->wep_type6_bin = DataAdr(em->motion_data, 622);
    wk->wep_type6_tpl = DataAdr(em->motion_data, 623);
    wk->wep_type7_bin = DataAdr(em->motion_data, 624);
    wk->wep_type7_tpl = DataAdr(em->motion_data, 625);
    wk->bowgun_bin = DataAdr(em->motion_data, 626);
    wk->bowgun_tpl = DataAdr(em->motion_data, 627);
    wk->arrow_bin = DataAdr(em->motion_data, 628);
    wk->arrow_tpl = DataAdr(em->motion_data, 629);
    wk->wep_type10_bin = 0;
    wk->wep_type10_tpl = 0;
}
