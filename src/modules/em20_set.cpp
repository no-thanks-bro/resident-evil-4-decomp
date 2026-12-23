/* The soldiers of em20: kinds 14, 15, 16, 17, 18, 19, 20, 21, 22 of cEm10, with their models, weapons and sounds. */
#include "angle.h"
#include "em10.h"
#include "eff_sys.h"
#include "light.h"
#include "new.h"

void Em20Init(cEm* em);
void Em20Set(cEm* em);
void Em20WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em20Init;
    Em10_set_func = Em20Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em20Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em20Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (em->type) {
    default:
    case 14:
    case 18:
        if (em->type == 18) {
            wk->model_tpl = DataAdr(em->motion_data, 584);
            wk->model_bin = DataAdr(em->motion_data, 583);
        } else {
            wk->model_tpl = DataAdr(em->motion_data, 560);
            wk->model_bin = DataAdr(em->motion_data, 559);
            em->type = 14;
        }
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
    case 15:
    case 19:
        if (em->type == 15) {
            wk->model_tpl = DataAdr(em->motion_data, 560);
            wk->model_bin = DataAdr(em->motion_data, 559);
        } else {
            wk->model_tpl = DataAdr(em->motion_data, 584);
            wk->model_bin = DataAdr(em->motion_data, 583);
        }
        wk->face_bin = DataAdr(em->motion_data, 585);
        wk->face_break_bin = DataAdr(em->motion_data, 563);
        wk->face_break_bin2 = DataAdr(em->motion_data, 563);
        wk->face_tpl = DataAdr(em->motion_data, 586);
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
        Em10SetSeTbl(em, 2);
        break;
    case 16:
    case 20:
        if (em->type == 16) {
            wk->model_tpl = DataAdr(em->motion_data, 560);
            wk->model_bin = DataAdr(em->motion_data, 559);
        } else {
            wk->model_tpl = DataAdr(em->motion_data, 584);
            wk->model_bin = DataAdr(em->motion_data, 583);
        }
        wk->face_bin = DataAdr(em->motion_data, 587);
        wk->face_break_bin = DataAdr(em->motion_data, 563);
        wk->face_break_bin2 = DataAdr(em->motion_data, 563);
        wk->face_tpl = DataAdr(em->motion_data, 588);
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
        Em10SetSeTbl(em, 3);
        break;
    case 17:
    case 21:
        if (em->type == 17) {
            wk->model_tpl = DataAdr(em->motion_data, 560);
            wk->model_bin = DataAdr(em->motion_data, 559);
        } else {
            wk->model_tpl = DataAdr(em->motion_data, 584);
            wk->model_bin = DataAdr(em->motion_data, 583);
        }
        wk->face_bin = DataAdr(em->motion_data, 589);
        wk->face_break_bin = DataAdr(em->motion_data, 563);
        wk->face_break_bin2 = DataAdr(em->motion_data, 563);
        wk->face_tpl = DataAdr(em->motion_data, 590);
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
        Em10SetSeTbl(em, 2);
        break;
    case 22:
        wk->model_tpl = DataAdr(em->motion_data, 481);
        wk->model_bin = DataAdr(em->motion_data, 480);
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
        em->em_flag |= 0x10000000;
        Em10SetSeTbl(em, 1);
        break;
    }
    wk->em_kind = 2;
    Em20WeaponSet(em);
    EspDataLoad(DataAdr(em->motion_data, 632), 0xD1, ESP_DATALOAD_FLG_0);
}

/* The models of the weapons that it can have. */
void Em20WeaponSet(cEm* em)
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
    wk->wep_type3_bin = DataAdr(em->motion_data, 620);
    wk->wep_type3_tpl = DataAdr(em->motion_data, 621);
    wk->wep_type2_bin = DataAdr(em->motion_data, 630);
    wk->wep_type2_tpl = DataAdr(em->motion_data, 631);
    wk->torch_bin = DataAdr(em->motion_data, 260);
    wk->torch_tpl = DataAdr(em->motion_data, 261);
    wk->wep_type6_bin = DataAdr(em->motion_data, 618);
    wk->wep_type6_tpl = DataAdr(em->motion_data, 619);
    wk->wep_type7_bin = DataAdr(em->motion_data, 624);
    wk->wep_type7_tpl = DataAdr(em->motion_data, 625);
    wk->bowgun_bin = DataAdr(em->motion_data, 626);
    wk->bowgun_tpl = DataAdr(em->motion_data, 627);
    wk->arrow_bin = DataAdr(em->motion_data, 628);
    wk->arrow_tpl = DataAdr(em->motion_data, 629);
    wk->wep_type10_bin = 0;
    wk->wep_type10_tpl = 0;
}
