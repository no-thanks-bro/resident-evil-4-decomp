/* The models that the menu shows, and the player with his weapon. */
#include "light.h"
#include "examine.h"
#include "global.h"
#include "item.h"
#include "libc.h"
#include "map_obj.h"
#include "math.h"
#include "model.h"
#include "motion.h"
#include "obj_laser.h"
#include "pl_wep.h"
#include "player.h"
#include "rnd.h"
#include "ss_main.h"
#include "ss_model.h"
#include "sscrn.h"

/* The one who is played, pl_type of the global work */
enum {
    PL_LEON,
    PL_ASHLEY,
    PL_ADA,
    PL_HUNK,
    PL_KLAUSER,
    PL_WESKER
};

/* The data file with the player's weapon as the screens show it */
void weaponFilename(char* path, int no)
{
    switch (pG->pl_type) {
    case PL_LEON:
        switch (no) {
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_MACHINEGUN:
        case WEP_LAUNCHER:
        case WEP_MINE:
        case WEP_MAGNUM:
        case WEP_KNIFE:
        case WEP_VP70:
        case WEP_RIOT_GUN:
            sprintf(path, "SS/cmn/ss_wep%02d.dat", no);
            break;
        case WEP_HUNK_MACHINEGUN:
            sprintf(path, "SS/cmn/ss_wep10.dat");
            break;
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            sprintf(path, "SS/cmn/ss_wep19.dat");
            break;
        case WEP_LASER:
            sprintf(path, "SS/cmn/ss_wep51.dat");
            break;
        case WEP_TOMPSON:
            if (pG->pl_costume == 4) {
                sprintf(path, "SS/cmn/ss_wep55.dat");
            } else {
                sprintf(path, "SS/cmn/ss_wep12.dat");
            }
            break;
        default:
            sprintf(path, "SS/cmn/ss_wep02.dat");
            break;
        }
        break;
    case PL_ADA:
        switch (no) {
        case WEP_NONE:
            sprintf(path, "SS/cmn/ss_wep34.dat");
            break;
        case WEP_FN57:
            sprintf(path, "SS/cmn/ss_wep38.dat");
            break;
        case WEP_MACHINEGUN:
            sprintf(path, "SS/cmn/ss_wep39.dat");
            break;
        case WEP_HK_SNIPER:
            sprintf(path, "SS/cmn/ss_wep40.dat");
            break;
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            sprintf(path, "SS/cmn/ss_wep30.dat");
            break;
        case WEP_SHOTGUN:
            sprintf(path, "SS/cmn/ss_wep48.dat");
            break;
        case WEP_TOMPSON:
            sprintf(path, "SS/cmn/ss_wep49.dat");
            break;
        case WEP_ADA_BOW:
            sprintf(path, "SS/cmn/ss_wep50.dat");
            break;
        case WEP_XD9:
            sprintf(path, "SS/cmn/ss_wep54.dat");
            break;
        }
        break;
    case PL_KLAUSER:
        switch (no) {
        case WEP_NONE:
            sprintf(path, "SS/cmn/ss_wep36.dat");
            break;
        case WEP_KLAUSER_BOW:
            sprintf(path, "SS/cmn/ss_wep28.dat");
            break;
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            sprintf(path, "SS/cmn/ss_wep42.dat");
            break;
        }
        break;
    case PL_HUNK:
        switch (no) {
        case WEP_NONE:
            sprintf(path, "SS/cmn/ss_wep35.dat");
            break;
        case WEP_MACHINEGUN:
            sprintf(path, "SS/cmn/ss_wep29.dat");
            break;
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            sprintf(path, "SS/cmn/ss_wep41.dat");
            break;
        }
        break;
    case PL_WESKER:
        switch (no) {
        case WEP_NONE:
            sprintf(path, "SS/cmn/ss_wep37.dat");
            break;
        case WEP_RUGER:
            sprintf(path, "SS/cmn/ss_wep43.dat");
            break;
        case WEP_GOVERNMENT:
            sprintf(path, "SS/cmn/ss_wep44.dat");
            break;
        case WEP_HK_SNIPER:
            sprintf(path, "SS/cmn/ss_wep47.dat");
            break;
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            sprintf(path, "SS/cmn/ss_wep45.dat");
            break;
        }
        break;
    }
}

void em18ModelInit() {}

/* The radio in the hand of the player */
void tel00ModelInit(cModel* model, u32* data)
{
    SUB_SCREEN* wk = &SubScreenWk;

    model->modelInit(DataAdr(pG->pl_data, 4), DataAdr(pG->pl_data, 5));
    model->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 10), DataAdr(pG->pl_data, 5)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(wk->term_data, 10), DataAdr(wk->term_data, 11)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(wk->term_data, 12), DataAdr(data, 16)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 9), DataAdr(pG->pl_data, 7)));
    model->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
}

/* Hunnigan at the other end; type: what she wears */
void hunniganModelInit(cModel* model, u32* data, u32 type)
{
    model->modelInit(DataAdr(data, 6), DataAdr(data, 5));
    model->addModel(sscrnModInfoMgr.create(DataAdr(data, 7), DataAdr(data, 5)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(data, 8), DataAdr(data, 5)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(data, 9), DataAdr(data, 5)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(data, 10), DataAdr(data, 5)));
    switch (type) {
    case 0:
    case 2:
        model->addModel(sscrnModInfoMgr.create(DataAdr(data, 11), DataAdr(data, 5)));
        break;
    case 1:
        break;
    }
    model->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
}

/* The player with the weapon in the hand */
void playerModelInit()
{
    u16 no = WeaponId2WeaponNo(ItemMgr.weapon_id);
    u16 attached = WeaponId2WeaponType(ItemMgr.weapon_id);

    g_pPl = MapMgr.at(0);
    g_pWp = MapMgr.at(1);
    g_pl_flag = 0;
    g_wp_flag = 0;
    g_bl_flag = 0;
    g_pBl = MapMgr.at(3);
    g_pBl->be_flag &= ~BE_TRANS;
    switch (pG->pl_type) {
    case PL_LEON:
        leonModelInit(no, attached);
        break;
    case PL_ASHLEY:
        ashleyModelInit();
        break;
    case PL_ADA:
        adaModelInit(no, attached);
        break;
    case PL_KLAUSER:
        klauserModelInit(no, attached);
        break;
    case PL_HUNK:
        hunkModelInit(no, attached);
        break;
    case PL_WESKER:
        weskerModelInit(no, attached);
        break;
    }
}

static Vec ashley_pos = { 850.0f, -1300.0f, 0.0f };
static Vec ashley_ang = { 0.0f, -0.5f, 0.0f };
static float ashley_sca = 1.0f;

void ashleyModelInit()
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;

    pl->modelInit(DataAdr(pG->pl_data, 4), DataAdr(pG->pl_data, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 8), DataAdr(pG->pl_data, 11)));
    if (pG->pl_costume == 2) {
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), DataAdr(pG->pl_data, 5)));
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 21), DataAdr(pG->pl_data, 5)));
    } else {
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 17), DataAdr(pG->pl_data, 5)));
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), DataAdr(pG->pl_data, 5)));
    }
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = ashley_pos;
    pl->ang = ashley_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = ashley_sca;
    if (pG->pl_costume == 2) {
        if (Rnd() & 7) {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->cmmn_data, 23), NULL, 0, 4, 0);
        } else {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->cmmn_data, 24), NULL, 0, 4, 0);
        }
    } else {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->cmmn_data, 22), NULL, 0, 4, 0);
    }
    g_pl_flag = 1;
}

static Vec ada_pos = { 850.0f, -1300.0f, 0.0f };
static Vec ada_ang = { 0.0f, -0.5f, 0.0f };
static float ada_sca = 1.0f;

static void adaKnife(u16 attached);
static void adaWep01(u16 attached);
static void adaWep0B(u16 attached);
static void adaWep0A(u16 attached);
static void adaGrenade(u16 no, u16 attached);
static void adaWep07(u16 attached);
static void adaWep0C(u16 attached);
static void adaWep30(u16 attached);
static void adaWep04(u16 attached);

void adaModelInit(u16 no, u16 attached)
{
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->modelInit(DataAdr(pG->pl_data, 4), DataAdr(pG->pl_data, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 6), DataAdr(pG->pl_data, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 8), DataAdr(pG->pl_data, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 9), DataAdr(pG->pl_data, 10)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = ada_pos;
    pl->ang = ada_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = ada_sca;
    MotionClear(wp, 0);
    switch (no) {
    case WEP_NONE:
        adaKnife(attached);
        break;
    case WEP_FN57:
        adaWep01(attached);
        break;
    case WEP_MACHINEGUN:
        adaWep0B(attached);
        break;
    case WEP_HK_SNIPER:
        adaWep0A(attached);
        break;
    case WEP_HAND_GRE:
        adaGrenade(no, attached);
        break;
    case WEP_GRE_FIRE:
        adaGrenade(no, attached);
        break;
    case WEP_GRE_LIGHT:
        adaGrenade(no, attached);
        break;
    case WEP_EGG:
        adaGrenade(no, attached);
        break;
    case WEP_EGG_BROWN:
        adaGrenade(no, attached);
        break;
    case WEP_EGG_GOLD:
        adaGrenade(no, attached);
        break;
    case WEP_SHOTGUN:
        adaWep07(attached);
        break;
    case WEP_TOMPSON:
        adaWep0C(attached);
        break;
    case WEP_ADA_BOW:
        adaWep30(attached);
        break;
    case WEP_XD9:
        adaWep04(attached);
        break;
    default:
        adaKnife(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= BE_TRANS;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~BE_TRANS;
    case WEP_NONE:
        g_wp_flag = 0;
        break;
    }
    if (pG->pl_costume == 0) {
        cParts* parts = pl->getPartsPtr(0x4E);

        if (parts) {
            parts->ang.x = -70.0f * PI / 180.0f;
        }
    }
    if (pG->pl_costume == 3) {
        cParts* parts = pl->getPartsPtr(0x4E);

        if (parts) {
            parts->sca.x = parts->sca.y = parts->sca.z = 0.0f;
        }
    }
}

/* Without a weapon in the hand */
static void adaKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 5), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), tex));
    wp->modelInit(DataAdr(pG->pl_data, 106), DataAdr(pG->pl_data, 107));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~BE_TRANS;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
    wp->be_flag &= ~BE_TRANS;
}

static void adaWep01(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 8), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), tex);
    }
    pl->addModel(info);
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(pG->pl_data, 21), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), tex);
    }
    pl->addModel(info);
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = 22.0f;
    wp->parts->pos.y = 0.0f;
    wp->parts->pos.z = -5.0f;
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
}

static void adaWep0B(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 8), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 19), tex));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = 35.0f;
    wp->parts->pos.y = -25.0f;
    wp->parts->pos.z = 4.0f;
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
}

static void adaWep0A(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 9), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 8), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), tex));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 10), NULL, 0, 4, 0);
}

static void adaGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 5), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), tex));

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case WEP_HAND_GRE:
    default:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 107);
        break;
    case WEP_GRE_FIRE:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 109);
        break;
    case WEP_GRE_LIGHT:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 111);
        break;
    case WEP_EGG:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 126);
        break;
    case WEP_EGG_BROWN:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 127);
        break;
    case WEP_EGG_GOLD:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 128);
        break;
    }
    wp->modelInit(mdl, wp_tex);
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = -70.0f;
    wp->parts->pos.y = -6.0f;
    wp->parts->pos.z = 0.0f;
    wp->parts->ang.x = PI / 2.0f;
    wp->parts->ang.y = 0.0f;
    wp->parts->ang.z = 0.0f;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
        wp->be_flag &= ~BE_TRANS;
    } else {
        switch (no) {
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
            break;
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
            MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->wep_data, 10), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= BE_TRANS;
    }
}

static void adaWep07(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 22), tex));
    wp->modelInit(DataAdr(wk->wep_data, 4), DataAdr(wk->wep_data, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void adaWep0C(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 23), tex));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void adaWep30(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), tex));
    wp->modelInit(DataAdr(wk->wep_data, 4), DataAdr(wk->wep_data, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
    MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void adaWep04(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->pl_costume == 3) {
        tex = DataAdr(pG->pl_data, 16);
    } else {
        tex = DataAdr(pG->pl_data, 5);
    }
    if (pG->pl_costume == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), tex);
    } else if (pG->pl_costume == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 21), tex));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static Vec klauser_pos = { 850.0f, -1300.0f, 0.0f };
static Vec klauser_ang = { 0.0f, -0.5f, 0.0f };
static float klauser_sca = 1.0f;

static void klauserKnife(u16 attached);
static void klauserWep1C(u16 attached);
static void klauserGrenade(u16 no, u16 attached);

void klauserModelInit(u16 no, u16 attached)
{
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->modelInit(DataAdr(pG->pl_data, 4), DataAdr(pG->pl_data, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 6), DataAdr(pG->pl_data, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 8), DataAdr(pG->pl_data, 9)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 14), DataAdr(pG->pl_data, 15)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), DataAdr(pG->pl_data, 17)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = klauser_pos;
    pl->ang = klauser_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = klauser_sca;
    MotionClear(wp, 0);
    switch (no) {
    case WEP_NONE:
        klauserKnife(attached);
        break;
    case WEP_KLAUSER_BOW:
        klauserWep1C(attached);
        break;
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        klauserGrenade(no, attached);
        break;
    default:
        klauserKnife(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= BE_TRANS;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~BE_TRANS;
    case WEP_NONE:
        g_wp_flag = 0;
        break;
    }
}

static void klauserKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 13), DataAdr(pG->pl_data, 9)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(pG->pl_data, 106), DataAdr(pG->pl_data, 107));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~BE_TRANS;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 4), NULL, 0, 4, 0);
    wp->be_flag &= ~BE_TRANS;
}

static void klauserWep1C(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 4), DataAdr(wk->wep_data, 5));
    wp->parts->parent = pl->getPartsPtr(16);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
    MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void klauserGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), DataAdr(pG->pl_data, 17)));

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case WEP_HAND_GRE:
    default:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 107);
        break;
    case WEP_GRE_FIRE:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 109);
        break;
    case WEP_GRE_LIGHT:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 111);
        break;
    case WEP_EGG:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 126);
        break;
    case WEP_EGG_BROWN:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 127);
        break;
    case WEP_EGG_GOLD:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 128);
        break;
    }
    wp->modelInit(mdl, wp_tex);
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = -95.0f;
    wp->parts->pos.y = -30.0f;
    wp->parts->pos.z = -5.0f;
    wp->parts->ang.x = PI / 2.0f;
    wp->parts->ang.y = 0.0f;
    wp->parts->ang.z = 0.0f;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 5), NULL, 0, 4, 0);
        wp->be_flag &= ~BE_TRANS;
    } else {
        switch (no) {
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 6), NULL, 0, 4, 0);
            break;
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= BE_TRANS;
    }
}

static Vec hunk_pos = { 850.0f, -1300.0f, 0.0f };
static Vec hunk_ang = { 0.0f, -0.5f, 0.0f };
static float hunk_sca = 1.0f;

static void hunkKnife(u16 attached);
static void hunkWep0B(u16 attached);
static void hunkGrenade(u16 no, u16 attached);

void hunkModelInit(u16 no, u16 attached)
{
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->modelInit(DataAdr(pG->pl_data, 4), DataAdr(pG->pl_data, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 6), DataAdr(pG->pl_data, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), DataAdr(pG->pl_data, 17)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = hunk_pos;
    pl->ang = hunk_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = hunk_sca;
    switch (no) {
    case WEP_NONE:
        hunkKnife(attached);
        break;
    case WEP_MACHINEGUN:
        hunkWep0B(attached);
        break;
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        hunkGrenade(no, attached);
        break;
    default:
        hunkKnife(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= BE_TRANS;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~BE_TRANS;
    case WEP_NONE:
        g_wp_flag = 0;
        break;
    }
}

static void hunkKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(pG->pl_data, 106), DataAdr(pG->pl_data, 107));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~BE_TRANS;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 4), NULL, 0, 4, 0);
    wp->be_flag &= ~BE_TRANS;
}

static void hunkWep0B(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
}

static void hunkGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), DataAdr(pG->pl_data, 17)));

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case WEP_HAND_GRE:
    default:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 107);
        break;
    case WEP_GRE_FIRE:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 109);
        break;
    case WEP_GRE_LIGHT:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 111);
        break;
    case WEP_EGG:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 126);
        break;
    case WEP_EGG_BROWN:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 127);
        break;
    case WEP_EGG_GOLD:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 128);
        break;
    }
    wp->modelInit(mdl, wp_tex);
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = -95.0f;
    wp->parts->pos.y = -30.0f;
    wp->parts->pos.z = -5.0f;
    wp->parts->ang.x = PI / 2.0f;
    wp->parts->ang.y = 0.0f;
    wp->parts->ang.z = 0.0f;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 5), NULL, 0, 4, 0);
        wp->be_flag &= ~BE_TRANS;
    } else {
        switch (no) {
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 6), NULL, 0, 4, 0);
            break;
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 6), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= BE_TRANS;
    }
}

static Vec wesker_pos = { 850.0f, -1300.0f, 0.0f };
static Vec wesker_ang = { 0.0f, -0.5f, 0.0f };
static float wesker_sca = 1.0f;

static void weskerKnife(u16 attached);
static void weskerWep02(u16 attached);
static void weskerWep06(u16 attached);
static void weskerWep0A(u16 attached);
static void weskerGrenade(u16 no, u16 attached);

void weskerModelInit(u16 no, u16 attached)
{
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->modelInit(DataAdr(pG->pl_data, 4), DataAdr(pG->pl_data, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 10), DataAdr(pG->pl_data, 5)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 8), DataAdr(pG->pl_data, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 6), DataAdr(pG->pl_data, 7)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = wesker_pos;
    pl->ang = wesker_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = wesker_sca;
    switch (no) {
    case WEP_NONE:
        weskerKnife(attached);
        break;
    case WEP_RUGER:
        weskerWep02(attached);
        break;
    case WEP_GOVERNMENT:
        weskerWep06(attached);
        break;
    case WEP_HK_SNIPER:
        weskerWep0A(attached);
        break;
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        weskerGrenade(no, attached);
        break;
    default:
        weskerKnife(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= BE_TRANS;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~BE_TRANS;
    case WEP_NONE:
        g_wp_flag = 0;
        break;
    }
}

static void weskerKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(pG->pl_data, 106), DataAdr(pG->pl_data, 107));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~BE_TRANS;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 4), NULL, 0, 4, 0);
    wp->be_flag &= ~BE_TRANS;
}

static void weskerWep02(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 22), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void weskerWep06(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void weskerGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), DataAdr(pG->pl_data, 17)));

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case WEP_HAND_GRE:
    default:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 107);
        break;
    case WEP_GRE_FIRE:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 109);
        break;
    case WEP_GRE_LIGHT:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 111);
        break;
    case WEP_EGG:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 126);
        break;
    case WEP_EGG_BROWN:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 127);
        break;
    case WEP_EGG_GOLD:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 128);
        break;
    }
    wp->modelInit(mdl, wp_tex);
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = -95.0f;
    wp->parts->pos.y = -30.0f;
    wp->parts->pos.z = -5.0f;
    wp->parts->ang.x = PI / 2.0f;
    wp->parts->ang.y = 0.0f;
    wp->parts->ang.z = 0.0f;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 5), NULL, 0, 4, 0);
        wp->be_flag &= ~BE_TRANS;
    } else {
        switch (no) {
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 6), NULL, 0, 4, 0);
            break;
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= BE_TRANS;
    }
}

static void weskerWep0A(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 22), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
}

static Vec leon_pos = { 850.0f, -1370.0f, 0.0f };
static Vec leon_ang = { 0.0f, -0.3f, 0.0f };
static float leon_sca = 1.0f;

static void leonKnife(u16 attached);
static void leonWep01(u16 attached);
static void leonWep02(u16 attached);
static void leonWep03(u16 attached);
static void leonWep04(u16 attached);
static void leonWep05(u16 attached);
static void leonWep06(u16 attached);
static void leonWep07(u16 attached);
static void leonWep08(u16 attached);
static void leonWep09(u16 attached);
static void leonWep0A(u16 attached);
static void leonWep0B(u16 attached);
static void leonWep0C(u16 attached);
static void leonWep0D(u16 attached);
static void leonWep0E(u16 attached);
static void leonWep0F(u16 attached);
static void leonWep10(u16 attached);
static void leonWep11(u16 attached);
static void leonWep21(u16 attached);
static void leonGrenade(u16 no, u16 attached);
static void leonWep2E(u16 attached);

void leonModelInit(u16 no, u16 attached)
{
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->modelInit(DataAdr(pG->pl_data, 4), DataAdr(pG->pl_data, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 10), DataAdr(pG->pl_data, 5)));
    if (pG->pl_costume >= 1 && pG->pl_costume <= 3) {
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 16), DataAdr(pG->pl_data, 5)));
    }
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 8), DataAdr(pG->pl_data, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 6), DataAdr(pG->pl_data, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 9), DataAdr(pG->pl_data, 7)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = leon_pos;
    pl->ang = leon_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = leon_sca;
    MotionClear(wp, 0);
    g_bl_flag = 0;
    g_pBl->be_flag &= ~BE_TRANS;
    switch (no) {
    case WEP_NONE:
        leonKnife(attached);
        break;
    case WEP_FN57:
        leonWep01(attached);
        break;
    case WEP_RUGER:
        leonWep02(attached);
        break;
    case WEP_MAUSER:
        leonWep03(attached);
        break;
    case WEP_XD9:
        leonWep04(attached);
        break;
    case WEP_CIVILIAN:
        leonWep05(attached);
        break;
    case WEP_GOVERNMENT:
        leonWep06(attached);
        break;
    case WEP_SHOTGUN:
        leonWep07(attached);
        break;
    case WEP_STRIKER:
        leonWep08(attached);
        break;
    case WEP_SNIPER:
        leonWep09(attached);
        break;
    case WEP_HK_SNIPER:
        leonWep0A(attached);
        break;
    case WEP_MACHINEGUN:
        leonWep0B(attached);
        break;
    case WEP_TOMPSON:
        leonWep0C(attached);
        break;
    case WEP_LAUNCHER:
        leonWep0D(attached);
        break;
    case WEP_MINE:
        leonWep0E(attached);
        break;
    case WEP_MAGNUM:
        leonWep0F(attached);
        break;
    case WEP_KNIFE:
        leonWep10(attached);
        break;
    case WEP_VP70:
        leonWep11(attached);
        break;
    case WEP_RIOT_GUN:
        leonWep21(attached);
        break;
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        leonGrenade(no, attached);
        break;
    case WEP_LASER:
        leonWep2E(attached);
        break;
    default:
        leonWep02(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= BE_TRANS;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~BE_TRANS;
    case WEP_NONE:
        g_wp_flag = 0;
        break;
    }
}

static void leonKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 18), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~BE_TRANS;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
    wp->be_flag &= ~BE_TRANS;
}

static void leonWep01(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void leonWep02(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void leonWep03(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else if (attached == 2) {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (attached == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
    } else if (attached == 2) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
    }
}

static void leonWep04(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void leonWep05(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void leonWep06(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 8), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
}

static void leonWep07(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 22), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 4), DataAdr(wk->wep_data, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
}

static void leonWep08(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 25), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 4), DataAdr(wk->wep_data, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
}

static void leonWep09(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 8), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 22), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    } else if (attached == 2) {
        wp->modelInit(DataAdr(wk->wep_data, 7), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
}

static void leonWep0A(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 8), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 22), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    } else {
        wp->modelInit(DataAdr(wk->wep_data, 7), DataAdr(wk->wep_data, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
}

static void leonWep0B(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 9), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 21), DataAdr(pG->pl_data, 17)));
    switch (attached) {
    case 0:
    default:
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
        break;
    case 1:
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
        break;
    case 2:
        wp->modelInit(DataAdr(wk->wep_data, 7), DataAdr(wk->wep_data, 4));
        break;
    case 3:
        wp->modelInit(DataAdr(wk->wep_data, 8), DataAdr(wk->wep_data, 4));
        break;
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    switch (attached) {
    case 0:
    case 1:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 11), NULL, 0, 4, 0);
        break;
    case 2:
    case 3:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 12), NULL, 0, 4, 0);
        break;
    }
}

static void leonWep0C(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 22), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (pG->pl_costume == 4) {
        if (Rnd() & 7) {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
        } else {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
        }
    } else {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
    }
}

/* Where the second model lies on the weapon */
static Vec wep0d_pos = { -136.0f, -30.72f, 118.85f };
static Vec wep0d_ang = { PI / 2.0f, 0.0f, -PI / 2.0f };

static void leonWep0D(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;
    cModel* bl = g_pBl;
    cModelInfo* info;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    info = wp->modelInit(DataAdr(pG->pl_data, 118), DataAdr(pG->pl_data, 117));
    if (attached == 1) {
        info->color.r = 0xA0;
        info->color.g = 0xD0;
        info->color.b = 0xE0;
        info->color.a = 0xFF;
    }
    wp->parts->parent = pl->getPartsPtr(10);
    info = bl->modelInit(DataAdr(pG->pl_data, 112), DataAdr(pG->pl_data, 113));
    if (attached == 1) {
        info->color.r = 0xFF;
        info->color.g = 0x78;
        info->color.b = 0x80;
        info->color.a = 0xFF;
    }
    bl->setParent(wp->getPartsPtr(0), wep0d_pos, wep0d_ang);
    bl->matUpdate();
    g_bl_flag = 1;
    bl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(WEP_LAUNCHER, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 6), NULL, 0, 4, 0);
        wp->be_flag &= ~BE_TRANS;
        bl->be_flag &= ~BE_TRANS;
    } else {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 5), NULL, 0, 4, 0);
        wp->be_flag |= BE_TRANS;
        bl->be_flag |= BE_TRANS;
    }
}

static void leonWep0E(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;
    cParts* parts;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    } else {
        wp->modelInit(DataAdr(wk->wep_data, 6), DataAdr(wk->wep_data, 4));
    }
    wp->getPartsPtr(1)->parent = pl->getPartsPtr(10);
    parts = wp->getPartsPtr(1);
    parts->pos.x = 0.0f;
    parts->pos.y = 0.0f;
    parts->pos.z = 0.0f;
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (attached == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
    } else {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
    }
}

static void leonWep0F(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 7), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
}

static void leonWep10(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
}

static void leonWep11(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
}

static void leonWep21(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 22), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 4), DataAdr(wk->wep_data, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
}

static void leonGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 4), DataAdr(pG->pl_data, 17)));
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 20), DataAdr(pG->pl_data, 17)));
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 21), DataAdr(pG->pl_data, 17)));
        break;
    }

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case WEP_HAND_GRE:
    default:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 107);
        break;
    case WEP_GRE_FIRE:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 109);
        break;
    case WEP_GRE_LIGHT:
        mdl = DataAdr(pG->pl_data, 106);
        wp_tex = DataAdr(pG->pl_data, 111);
        break;
    case WEP_EGG:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 126);
        break;
    case WEP_EGG_BROWN:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 127);
        break;
    case WEP_EGG_GOLD:
        mdl = DataAdr(pG->pl_data, 125);
        wp_tex = DataAdr(pG->pl_data, 128);
        break;
    }
    wp->modelInit(mdl, wp_tex);
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = -95.0f;
    wp->parts->pos.y = -30.0f;
    wp->parts->pos.z = -5.0f;
    wp->parts->ang.x = PI / 2.0f;
    wp->parts->ang.y = 0.0f;
    wp->parts->ang.z = 0.0f;
    switch (no) {
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
        wp->be_flag &= ~BE_TRANS;
    } else {
        switch (no) {
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 5), NULL, 0, 4, 0);
            break;
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 6), NULL, 0, 4, 0);
            MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= BE_TRANS;
    }
}

static void leonWep2E(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;
    cParts* parts;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->wep_data, 6), DataAdr(pG->pl_data, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->pl_data, 24), DataAdr(pG->pl_data, 17)));
    wp->modelInit(DataAdr(wk->wep_data, 5), DataAdr(wk->wep_data, 4));
    wp->getPartsPtr(1)->parent = pl->getPartsPtr(10);
    parts = wp->getPartsPtr(1);
    parts->pos.x = 0.0f;
    parts->pos.y = 0.0f;
    parts->pos.z = 0.0f;
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->wep_data, 7), NULL, 0, 4, 0);

    bool is_on = false;

    if (pG->wep_no == WEP_LASER) {
        is_on = ckState((cObjLaser*)pPL->wep->obj, 4);
    }
    if (is_on) {
        MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->wep_data, 8), NULL, 0, 4, 0);
    } else {
        MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->wep_data, 9), NULL, 0, 4, 0);
    }
}
