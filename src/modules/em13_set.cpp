/* The villagers of em13: kinds 0, 1, 3, 4, 6 of cEm10, with their models, weapons and sounds. */
#include "angle.h"
#include "em10.h"

void Em13Init(cEm* em);
void Em13Set(cEm* em);
void Em13WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em13Init;
    Em10_set_func = Em13Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em13Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em13Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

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
        Em10SetSeTbl(em, 3);
        break;
    case 6:
        wk->model_tpl = DataAdr(em->motion_data, 488);
        wk->model_bin = DataAdr(em->motion_data, 487);
        wk->face_bin = DataAdr(em->motion_data, 489);
        wk->face_break_bin = DataAdr(em->motion_data, 489);
        wk->face_break_bin2 = DataAdr(em->motion_data, 489);
        wk->field_0x144 = DataAdr(em->motion_data, 496);
        wk->face_tpl = DataAdr(em->motion_data, 490);
        wk->body_tpl = DataAdr(em->motion_data, 497);
        wk->hand_r_bin0 = DataAdr(em->motion_data, 500);
        wk->hand_r_bin1 = DataAdr(em->motion_data, 501);
        wk->hand_r_bin2 = DataAdr(em->motion_data, 502);
        wk->hand_r_bin3 = DataAdr(em->motion_data, 503);
        wk->hand_r_bin3_6 = DataAdr(em->motion_data, 503);
        wk->hand_l_bin0 = DataAdr(em->motion_data, 504);
        wk->hand_l_bin1 = DataAdr(em->motion_data, 505);
        wk->hand_l_bin2 = DataAdr(em->motion_data, 506);
        wk->hand_l_bin3 = DataAdr(em->motion_data, 507);
        wk->hand_l_bin3_6 = DataAdr(em->motion_data, 507);
        wk->body_bin1 = DataAdr(em->motion_data, 493);
        wk->body_bin0 = DataAdr(em->motion_data, 494);
        wk->sub_bin = DataAdr(em->motion_data, 495);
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
        Em10SetSeTbl(em, 3);
        break;
    }
    wk->em_kind = 0;
    Em13WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em13WeaponSet(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    wk->wep_type1_bin = DataAdr(em->motion_data, 596);
    wk->wep_type1_tpl = DataAdr(em->motion_data, 597);
    wk->wep_type5_bin = DataAdr(em->motion_data, 598);
    wk->wep_type5_tpl = DataAdr(em->motion_data, 599);
    wk->wep_type5_take_mot = DataAdr(em->motion_data, 600);
    wk->wep_type5_carry_mot = DataAdr(em->motion_data, 601);
    wk->wep_type5_put_mot = DataAdr(em->motion_data, 602);
    wk->push_obj_bin = DataAdr(em->motion_data, 603);
    wk->push_obj_tpl = DataAdr(em->motion_data, 604);
    wk->push_obj_mot = DataAdr(em->motion_data, 605);
    wk->push_obj_stop_mot = DataAdr(em->motion_data, 606);
    wk->head_obj1_bin = DataAdr(em->motion_data, 607);
    wk->head_obj1_tpl = DataAdr(em->motion_data, 608);
    wk->head_obj1_tpl2 = DataAdr(em->motion_data, 609);
    wk->head_obj2_bin = DataAdr(em->motion_data, 610);
    wk->head_obj2_tpl = DataAdr(em->motion_data, 611);
    wk->head_obj2_tpl2 = DataAdr(em->motion_data, 612);
    wk->head_obj3_bin = DataAdr(em->motion_data, 613);
    wk->head_obj3_tpl = DataAdr(em->motion_data, 614);
    wk->head_obj3_tpl2 = DataAdr(em->motion_data, 615);
    wk->face_obj_bin = DataAdr(em->motion_data, 616);
    wk->face_obj_tpl = DataAdr(em->motion_data, 617);
    wk->wep_type3_bin = DataAdr(em->motion_data, 618);
    wk->wep_type3_tpl = DataAdr(em->motion_data, 619);
    wk->wep_type2_bin = DataAdr(em->motion_data, 620);
    wk->wep_type2_tpl = DataAdr(em->motion_data, 621);
    wk->torch_bin = 0;
    wk->torch_tpl = 0;
    wk->wep_type6_bin = 0;
    wk->wep_type6_tpl = 0;
    wk->wep_type7_bin = DataAdr(em->motion_data, 624);
    wk->wep_type7_tpl = DataAdr(em->motion_data, 625);
    wk->bowgun_bin = 0;
    wk->bowgun_tpl = 0;
    wk->arrow_bin = 0;
    wk->arrow_tpl = 0;
    wk->wep_type10_bin = 0;
    wk->wep_type10_tpl = 0;
}
