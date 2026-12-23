/* The villagers of em16: kinds 3, 4, 11, 12 of cEm10, with their models, weapons and sounds. */
#include "angle.h"
#include "em10.h"

void Em16Init(cEm* em);
void Em16Set(cEm* em);
void Em16WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em16Init;
    Em10_set_func = Em16Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em16Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em16Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (em->type) {
    default:
    case 12:
        em->type = 12;
        wk->model_tpl = DataAdr(em->motion_data, 462);
        wk->model_bin = DataAdr(em->motion_data, 461);
        wk->face_bin = DataAdr(em->motion_data, 463);
        wk->face_break_bin = DataAdr(em->motion_data, 464);
        wk->face_break_bin2 = DataAdr(em->motion_data, 464);
        wk->face_tpl = DataAdr(em->motion_data, 462);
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
        wk->head_bin = DataAdr(em->motion_data, 465);
        wk->head_tpl = DataAdr(em->motion_data, 466);
        wk->parts1_bin = DataAdr(em->motion_data, 467);
        wk->parts1_tpl = DataAdr(em->motion_data, 468);
        wk->parts1_tpl2 = DataAdr(em->motion_data, 469);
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
    case 11:
        em->type = 11;
        wk->model_tpl = DataAdr(em->motion_data, 458);
        wk->model_bin = DataAdr(em->motion_data, 457);
        wk->face_bin = DataAdr(em->motion_data, 459);
        wk->face_break_bin = DataAdr(em->motion_data, 460);
        wk->face_break_bin2 = DataAdr(em->motion_data, 460);
        wk->face_tpl = DataAdr(em->motion_data, 458);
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
        wk->head_bin = DataAdr(em->motion_data, 465);
        wk->head_tpl = DataAdr(em->motion_data, 466);
        wk->parts1_bin = DataAdr(em->motion_data, 467);
        wk->parts1_tpl = DataAdr(em->motion_data, 468);
        wk->parts1_tpl2 = DataAdr(em->motion_data, 469);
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
        wk->head_bin = DataAdr(em->motion_data, 484);
        wk->head_tpl = DataAdr(em->motion_data, 486);
        wk->parts1_bin = DataAdr(em->motion_data, 467);
        wk->parts1_tpl = DataAdr(em->motion_data, 468);
        wk->parts1_tpl2 = DataAdr(em->motion_data, 469);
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
        wk->head_bin = DataAdr(em->motion_data, 484);
        wk->head_tpl = DataAdr(em->motion_data, 485);
        wk->parts1_bin = DataAdr(em->motion_data, 467);
        wk->parts1_tpl = DataAdr(em->motion_data, 468);
        wk->parts1_tpl2 = DataAdr(em->motion_data, 469);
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
    Em16WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em16WeaponSet(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    wk->wep_type1_bin = DataAdr(em->motion_data, 596);
    wk->wep_type1_tpl = DataAdr(em->motion_data, 597);
    wk->wep_type5_bin = 0;
    wk->wep_type5_tpl = 0;
    wk->wep_type5_take_mot = 0;
    wk->wep_type5_carry_mot = 0;
    wk->wep_type5_put_mot = 0;
    wk->push_obj_bin = 0;
    wk->push_obj_tpl = 0;
    wk->push_obj_mot = 0;
    wk->push_obj_stop_mot = 0;
    wk->head_obj1_bin = DataAdr(em->motion_data, 607);
    wk->head_obj1_tpl = DataAdr(em->motion_data, 608);
    wk->head_obj1_tpl2 = DataAdr(em->motion_data, 609);
    wk->head_obj2_bin = 0;
    wk->head_obj2_tpl = 0;
    wk->head_obj2_tpl2 = 0;
    wk->head_obj3_bin = DataAdr(em->motion_data, 613);
    wk->head_obj3_tpl = DataAdr(em->motion_data, 614);
    wk->head_obj3_tpl2 = DataAdr(em->motion_data, 615);
    wk->face_obj_bin = DataAdr(em->motion_data, 616);
    wk->face_obj_tpl = DataAdr(em->motion_data, 617);
    wk->wep_type3_bin = DataAdr(em->motion_data, 618);
    wk->wep_type3_tpl = DataAdr(em->motion_data, 619);
    wk->wep_type2_bin = DataAdr(em->motion_data, 620);
    wk->wep_type2_tpl = DataAdr(em->motion_data, 621);
    if (em->type == 4) {
        wk->torch_bin = DataAdr(em->motion_data, 260);
        wk->torch_tpl = DataAdr(em->motion_data, 261);
    } else {
        wk->torch_bin = DataAdr(em->motion_data, 262);
        wk->torch_tpl = DataAdr(em->motion_data, 263);
    }
    wk->wep_type6_bin = 0;
    wk->wep_type6_tpl = 0;
    wk->wep_type7_bin = DataAdr(em->motion_data, 624);
    wk->wep_type7_tpl = DataAdr(em->motion_data, 625);
    wk->bowgun_bin = 0;
    wk->bowgun_tpl = 0;
    wk->arrow_bin = 0;
    wk->arrow_tpl = 0;
    wk->wep_type10_bin = DataAdr(em->motion_data, 470);
    wk->wep_type10_tpl = DataAdr(em->motion_data, 471);
}
