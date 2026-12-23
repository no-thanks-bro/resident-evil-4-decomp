/* The villagers and cultists of em40: kinds 0, 1, 3, 4, 7, 8, 9 of cEm10, with their models, weapons and sounds. */
#include "angle.h"
#include "em10.h"
#include "global.h"

void Em40Init(cEm* em);
void Em40Set(cEm* em);
void Em40WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em40Init;
    Em10_set_func = Em40Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em40Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em40Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    wk->em_kind = 1;
    switch (em->type) {
    default:
    case 0:
        em->type = 0;
        wk->model_tpl = DataAdr(em->motion_data, 445);
        wk->model_bin = DataAdr(em->motion_data, 444);
        wk->face_bin = DataAdr(em->motion_data, 446);
        wk->face_break_bin = DataAdr(em->motion_data, 447);
        wk->face_break_bin2 = DataAdr(em->motion_data, 447);
        wk->face_tpl = DataAdr(em->motion_data, 445);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 448);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 449);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 450);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 451);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 452);
        wk->hand_l_bin0 = DataAdr(em->motion_data, 453);
        wk->hand_l_bin1 = DataAdr(em->motion_data, 454);
        wk->hand_l_bin2 = DataAdr(em->motion_data, 455);
        wk->hand_l_bin3 = DataAdr(em->motion_data, 456);
        wk->hand_l_bin3_6 = DataAdr(em->motion_data, 456);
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
        wk->em_kind = 0;
        Em10SetSeTbl(em, 0);
        break;
    case 1:
        wk->model_tpl = DataAdr(em->motion_data, 473);
        wk->model_bin = DataAdr(em->motion_data, 472);
        wk->face_bin = DataAdr(em->motion_data, 474);
        wk->face_break_bin = DataAdr(em->motion_data, 475);
        wk->face_break_bin2 = DataAdr(em->motion_data, 475);
        wk->face_tpl = DataAdr(em->motion_data, 473);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 448);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 449);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 450);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 451);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 452);
        wk->hand_l_bin0 = DataAdr(em->motion_data, 453);
        wk->hand_l_bin1 = DataAdr(em->motion_data, 454);
        wk->hand_l_bin2 = DataAdr(em->motion_data, 455);
        wk->hand_l_bin3 = DataAdr(em->motion_data, 456);
        wk->hand_l_bin3_6 = DataAdr(em->motion_data, 456);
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
        wk->em_kind = 0;
        Em10SetSeTbl(em, 1);
        break;
    case 3:
        wk->model_tpl = DataAdr(em->motion_data, 477);
        wk->model_bin = DataAdr(em->motion_data, 476);
        wk->face_bin = DataAdr(em->motion_data, 478);
        wk->face_break_bin = DataAdr(em->motion_data, 479);
        wk->face_break_bin2 = DataAdr(em->motion_data, 479);
        wk->face_tpl = DataAdr(em->motion_data, 477);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 448);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 449);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 450);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 451);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 452);
        wk->hand_l_bin0 = DataAdr(em->motion_data, 453);
        wk->hand_l_bin1 = DataAdr(em->motion_data, 454);
        wk->hand_l_bin2 = DataAdr(em->motion_data, 455);
        wk->hand_l_bin3 = DataAdr(em->motion_data, 456);
        wk->hand_l_bin3_6 = DataAdr(em->motion_data, 456);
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
        wk->em_kind = 0;
        Em10SetSeTbl(em, 2);
        break;
    case 4:
        wk->model_tpl = DataAdr(em->motion_data, 481);
        wk->model_bin = DataAdr(em->motion_data, 480);
        wk->face_bin = DataAdr(em->motion_data, 482);
        wk->face_break_bin = DataAdr(em->motion_data, 483);
        wk->face_break_bin2 = DataAdr(em->motion_data, 483);
        wk->face_tpl = DataAdr(em->motion_data, 481);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 448);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 449);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 450);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 451);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 452);
        wk->hand_l_bin0 = DataAdr(em->motion_data, 453);
        wk->hand_l_bin1 = DataAdr(em->motion_data, 454);
        wk->hand_l_bin2 = DataAdr(em->motion_data, 455);
        wk->hand_l_bin3 = DataAdr(em->motion_data, 456);
        wk->hand_l_bin3_6 = DataAdr(em->motion_data, 456);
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
        wk->em_kind = 0;
        Em10SetSeTbl(em, 3);
        break;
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
        wk->em_kind = 1;
        if (em->list_no & 1) {
            Em10SetSeTbl(em, 0);
        } else {
            Em10SetSeTbl(em, 2);
        }
        break;
    case 8:
        em->type = 8;
        wk->model_tpl = DataAdr(em->motion_data, 538);
        wk->model_bin = DataAdr(em->motion_data, 508);
        wk->face_bin = DataAdr(em->motion_data, 539);
        wk->face_break_bin = DataAdr(em->motion_data, 511);
        wk->face_break_bin2 = DataAdr(em->motion_data, 512);
        wk->face_tpl = DataAdr(em->motion_data, 540);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 516);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 517);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 518);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 519);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 519);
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
        wk->em_kind = 1;
        Em10SetSeTbl(em, 3);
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
        wk->em_kind = 1;
        if (em->list_no & 1) {
            Em10SetSeTbl(em, 0);
        } else {
            Em10SetSeTbl(em, 2);
        }
        break;
    }
    Em40WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em40WeaponSet(cEm* em)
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
