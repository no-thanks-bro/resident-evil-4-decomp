/* The soldiers of em1e: kinds 6, 14, 15, 23, 25 of cEm10, with their models, weapons and sounds. */
#include "angle.h"
#include "em10.h"
#include "eff_sys.h"
#include "light.h"
#include "new.h"

void Em1eInit(cEm* em);
void Em1eSet(cEm* em);
void Em1eWeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em1eInit;
    Em10_set_func = Em1eSet;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em1eInit(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em1eSet(cEm* em)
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
    case 15:
        wk->model_tpl = DataAdr(em->motion_data, 560);
        wk->model_bin = DataAdr(em->motion_data, 559);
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
    case 23:
        wk->model_tpl = DataAdr(em->motion_data, 584);
        wk->model_bin = DataAdr(em->motion_data, 583);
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
    case 25:
        wk->model_tpl = DataAdr(em->motion_data, 584);
        wk->model_bin = DataAdr(em->motion_data, 583);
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
        Em10SetSeTbl(em, 2);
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
        Em10SetSeTbl(em, 0);
        break;
    }
    if (em->type == 6) {
        wk->em_kind = 0;
    } else {
        wk->em_kind = 2;
    }
    Em1eWeaponSet(em);
    EspDataLoad(DataAdr(em->motion_data, 632), 0xD1, ESP_DATALOAD_FLG_0);
}

/* The models of the weapons that it can have. */
void Em1eWeaponSet(cEm* em)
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
    wk->torch_bin = 0;
    wk->torch_tpl = 0;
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
