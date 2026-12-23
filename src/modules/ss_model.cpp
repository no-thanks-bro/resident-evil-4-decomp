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

/* The one who is played, field_0x7eea of the global work */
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
    switch (pG->field_0x7eea) {
    case PL_LEON:
        switch (no) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x21:
            sprintf(path, "SS/cmn/ss_wep%02d.dat", no);
            break;
        case 0x1D:
            sprintf(path, "SS/cmn/ss_wep10.dat");
            break;
        case 0x13:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
            sprintf(path, "SS/cmn/ss_wep19.dat");
            break;
        case 0x2E:
            sprintf(path, "SS/cmn/ss_wep51.dat");
            break;
        case 0xC:
            if (pG->field_0x7eeb == 4) {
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
        case 0:
            sprintf(path, "SS/cmn/ss_wep34.dat");
            break;
        case 1:
            sprintf(path, "SS/cmn/ss_wep38.dat");
            break;
        case 0xB:
            sprintf(path, "SS/cmn/ss_wep39.dat");
            break;
        case 0xA:
            sprintf(path, "SS/cmn/ss_wep40.dat");
            break;
        case 0x13:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
            sprintf(path, "SS/cmn/ss_wep30.dat");
            break;
        case 7:
            sprintf(path, "SS/cmn/ss_wep48.dat");
            break;
        case 0xC:
            sprintf(path, "SS/cmn/ss_wep49.dat");
            break;
        case 0x30:
            sprintf(path, "SS/cmn/ss_wep50.dat");
            break;
        case 4:
            sprintf(path, "SS/cmn/ss_wep54.dat");
            break;
        }
        break;
    case PL_KLAUSER:
        switch (no) {
        case 0:
            sprintf(path, "SS/cmn/ss_wep36.dat");
            break;
        case 0x1C:
            sprintf(path, "SS/cmn/ss_wep28.dat");
            break;
        case 0x13:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
            sprintf(path, "SS/cmn/ss_wep42.dat");
            break;
        }
        break;
    case PL_HUNK:
        switch (no) {
        case 0:
            sprintf(path, "SS/cmn/ss_wep35.dat");
            break;
        case 0xB:
            sprintf(path, "SS/cmn/ss_wep29.dat");
            break;
        case 0x13:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
            sprintf(path, "SS/cmn/ss_wep41.dat");
            break;
        }
        break;
    case PL_WESKER:
        switch (no) {
        case 0:
            sprintf(path, "SS/cmn/ss_wep37.dat");
            break;
        case 2:
            sprintf(path, "SS/cmn/ss_wep43.dat");
            break;
        case 6:
            sprintf(path, "SS/cmn/ss_wep44.dat");
            break;
        case 0xA:
            sprintf(path, "SS/cmn/ss_wep47.dat");
            break;
        case 0x13:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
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

    model->modelInit(DataAdr(pG->field_0x58, 4), DataAdr(pG->field_0x58, 5));
    model->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 10), DataAdr(pG->field_0x58, 5)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x25c, 10), DataAdr(wk->field_0x25c, 11)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x25c, 12), DataAdr(data, 16)));
    model->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 9), DataAdr(pG->field_0x58, 7)));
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
    g_pBl->be_flag &= ~2;
    switch (pG->field_0x7eea) {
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

    pl->modelInit(DataAdr(pG->field_0x58, 4), DataAdr(pG->field_0x58, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 8), DataAdr(pG->field_0x58, 11)));
    if (pG->field_0x7eeb == 2) {
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), DataAdr(pG->field_0x58, 5)));
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 21), DataAdr(pG->field_0x58, 5)));
    } else {
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 17), DataAdr(pG->field_0x58, 5)));
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), DataAdr(pG->field_0x58, 5)));
    }
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = ashley_pos;
    pl->ang = ashley_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = ashley_sca;
    if (pG->field_0x7eeb == 2) {
        if (Rnd() & 7) {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x24c, 23), NULL, 0, 4, 0);
        } else {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x24c, 24), NULL, 0, 4, 0);
        }
    } else {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x24c, 22), NULL, 0, 4, 0);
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

    pl->modelInit(DataAdr(pG->field_0x58, 4), DataAdr(pG->field_0x58, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 6), DataAdr(pG->field_0x58, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 8), DataAdr(pG->field_0x58, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 9), DataAdr(pG->field_0x58, 10)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = ada_pos;
    pl->ang = ada_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = ada_sca;
    MotionClear(wp, 0);
    switch (no) {
    case 0:
        adaKnife(attached);
        break;
    case 1:
        adaWep01(attached);
        break;
    case 0xB:
        adaWep0B(attached);
        break;
    case 0xA:
        adaWep0A(attached);
        break;
    case 0x13:
        adaGrenade(no, attached);
        break;
    case 0x16:
        adaGrenade(no, attached);
        break;
    case 0x17:
        adaGrenade(no, attached);
        break;
    case 0x19:
        adaGrenade(no, attached);
        break;
    case 0x1F:
        adaGrenade(no, attached);
        break;
    case 0x20:
        adaGrenade(no, attached);
        break;
    case 7:
        adaWep07(attached);
        break;
    case 0xC:
        adaWep0C(attached);
        break;
    case 0x30:
        adaWep30(attached);
        break;
    case 4:
        adaWep04(attached);
        break;
    default:
        adaKnife(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= 2;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~2;
    case 0:
        g_wp_flag = 0;
        break;
    }
    if (pG->field_0x7eeb == 0) {
        cParts* parts = pl->getPartsPtr(0x4E);

        if (parts) {
            parts->ang.x = -70.0f * PI / 180.0f;
        }
    }
    if (pG->field_0x7eeb == 3) {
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

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 5), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), tex));
    wp->modelInit(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 107));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~2;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
    wp->be_flag &= ~2;
}

static void adaWep01(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 8), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), tex);
    }
    pl->addModel(info);
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 21), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), tex);
    }
    pl->addModel(info);
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = 22.0f;
    wp->parts->pos.y = 0.0f;
    wp->parts->pos.z = -5.0f;
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
}

static void adaWep0B(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 8), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 19), tex));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->parts->pos.x = 35.0f;
    wp->parts->pos.y = -25.0f;
    wp->parts->pos.z = 4.0f;
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
}

static void adaWep0A(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 9), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 8), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), tex));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 10), NULL, 0, 4, 0);
}

static void adaGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 5), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), tex));

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case 0x13:
    default:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 107);
        break;
    case 0x16:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 109);
        break;
    case 0x17:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 111);
        break;
    case 0x19:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 126);
        break;
    case 0x1F:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 127);
        break;
    case 0x20:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 128);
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
    case 0x13:
    case 0x16:
    case 0x17:
        break;
    case 0x19:
    case 0x1F:
    case 0x20:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
        wp->be_flag &= ~2;
    } else {
        switch (no) {
        case 0x13:
        case 0x16:
        case 0x17:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
            break;
        case 0x19:
        case 0x1F:
        case 0x20:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
            MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->field_0x280, 10), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= 2;
    }
}

static void adaWep07(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 22), tex));
    wp->modelInit(DataAdr(wk->field_0x280, 4), DataAdr(wk->field_0x280, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void adaWep0C(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 23), tex));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void adaWep30(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), tex));
    wp->modelInit(DataAdr(wk->field_0x280, 4), DataAdr(wk->field_0x280, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
    MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void adaWep04(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    u32 tex;
    cModelInfo* info;

    if (pG->field_0x7eeb == 3) {
        tex = DataAdr(pG->field_0x58, 16);
    } else {
        tex = DataAdr(pG->field_0x58, 5);
    }
    if (pG->field_0x7eeb == 3) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), tex);
    } else if (pG->field_0x7eeb == 1) {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), tex);
    } else {
        info = sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), tex);
    }
    pl->addModel(info);
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 21), tex));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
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

    pl->modelInit(DataAdr(pG->field_0x58, 4), DataAdr(pG->field_0x58, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 6), DataAdr(pG->field_0x58, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 8), DataAdr(pG->field_0x58, 9)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 14), DataAdr(pG->field_0x58, 15)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), DataAdr(pG->field_0x58, 17)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = klauser_pos;
    pl->ang = klauser_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = klauser_sca;
    MotionClear(wp, 0);
    switch (no) {
    case 0:
        klauserKnife(attached);
        break;
    case 0x1C:
        klauserWep1C(attached);
        break;
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        klauserGrenade(no, attached);
        break;
    default:
        klauserKnife(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= 2;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~2;
    case 0:
        g_wp_flag = 0;
        break;
    }
}

static void klauserKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 13), DataAdr(pG->field_0x58, 9)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 107));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~2;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 4), NULL, 0, 4, 0);
    wp->be_flag &= ~2;
}

static void klauserWep1C(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 4), DataAdr(wk->field_0x280, 5));
    wp->parts->parent = pl->getPartsPtr(16);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
    MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void klauserGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), DataAdr(pG->field_0x58, 17)));

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case 0x13:
    default:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 107);
        break;
    case 0x16:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 109);
        break;
    case 0x17:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 111);
        break;
    case 0x19:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 126);
        break;
    case 0x1F:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 127);
        break;
    case 0x20:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 128);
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
    case 0x13:
    case 0x16:
    case 0x17:
        break;
    case 0x19:
    case 0x1F:
    case 0x20:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 5), NULL, 0, 4, 0);
        wp->be_flag &= ~2;
    } else {
        switch (no) {
        case 0x13:
        case 0x16:
        case 0x17:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 6), NULL, 0, 4, 0);
            break;
        case 0x19:
        case 0x1F:
        case 0x20:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= 2;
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

    pl->modelInit(DataAdr(pG->field_0x58, 4), DataAdr(pG->field_0x58, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 6), DataAdr(pG->field_0x58, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), DataAdr(pG->field_0x58, 17)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = hunk_pos;
    pl->ang = hunk_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = hunk_sca;
    switch (no) {
    case 0:
        hunkKnife(attached);
        break;
    case 0xB:
        hunkWep0B(attached);
        break;
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        hunkGrenade(no, attached);
        break;
    default:
        hunkKnife(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= 2;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~2;
    case 0:
        g_wp_flag = 0;
        break;
    }
}

static void hunkKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 107));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~2;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 4), NULL, 0, 4, 0);
    wp->be_flag &= ~2;
}

static void hunkWep0B(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
}

static void hunkGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), DataAdr(pG->field_0x58, 17)));

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case 0x13:
    default:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 107);
        break;
    case 0x16:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 109);
        break;
    case 0x17:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 111);
        break;
    case 0x19:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 126);
        break;
    case 0x1F:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 127);
        break;
    case 0x20:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 128);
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
    case 0x13:
    case 0x16:
    case 0x17:
        break;
    case 0x19:
    case 0x1F:
    case 0x20:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 5), NULL, 0, 4, 0);
        wp->be_flag &= ~2;
    } else {
        switch (no) {
        case 0x13:
        case 0x16:
        case 0x17:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 6), NULL, 0, 4, 0);
            break;
        case 0x19:
        case 0x1F:
        case 0x20:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 6), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= 2;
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

    pl->modelInit(DataAdr(pG->field_0x58, 4), DataAdr(pG->field_0x58, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 10), DataAdr(pG->field_0x58, 5)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 8), DataAdr(pG->field_0x58, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 6), DataAdr(pG->field_0x58, 7)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = wesker_pos;
    pl->ang = wesker_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = wesker_sca;
    switch (no) {
    case 0:
        weskerKnife(attached);
        break;
    case 2:
        weskerWep02(attached);
        break;
    case 6:
        weskerWep06(attached);
        break;
    case 0xA:
        weskerWep0A(attached);
        break;
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        weskerGrenade(no, attached);
        break;
    default:
        weskerKnife(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= 2;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~2;
    case 0:
        g_wp_flag = 0;
        break;
    }
}

static void weskerKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 107));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~2;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 4), NULL, 0, 4, 0);
    wp->be_flag &= ~2;
}

static void weskerWep02(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 22), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void weskerWep06(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void weskerGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), DataAdr(pG->field_0x58, 17)));

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case 0x13:
    default:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 107);
        break;
    case 0x16:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 109);
        break;
    case 0x17:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 111);
        break;
    case 0x19:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 126);
        break;
    case 0x1F:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 127);
        break;
    case 0x20:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 128);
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
    case 0x13:
    case 0x16:
    case 0x17:
        break;
    case 0x19:
    case 0x1F:
    case 0x20:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 5), NULL, 0, 4, 0);
        wp->be_flag &= ~2;
    } else {
        switch (no) {
        case 0x13:
        case 0x16:
        case 0x17:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 6), NULL, 0, 4, 0);
            break;
        case 0x19:
        case 0x1F:
        case 0x20:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= 2;
    }
}

static void weskerWep0A(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 22), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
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

    pl->modelInit(DataAdr(pG->field_0x58, 4), DataAdr(pG->field_0x58, 5));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 10), DataAdr(pG->field_0x58, 5)));
    if (pG->field_0x7eeb >= 1 && pG->field_0x7eeb <= 3) {
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 16), DataAdr(pG->field_0x58, 5)));
    }
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 8), DataAdr(pG->field_0x58, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 6), DataAdr(pG->field_0x58, 7)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 9), DataAdr(pG->field_0x58, 7)));
    pl->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    pl->pos = leon_pos;
    pl->ang = leon_ang;
    pl->sca.x = pl->sca.y = pl->sca.z = leon_sca;
    MotionClear(wp, 0);
    g_bl_flag = 0;
    g_pBl->be_flag &= ~2;
    switch (no) {
    case 0:
        leonKnife(attached);
        break;
    case 1:
        leonWep01(attached);
        break;
    case 2:
        leonWep02(attached);
        break;
    case 3:
        leonWep03(attached);
        break;
    case 4:
        leonWep04(attached);
        break;
    case 5:
        leonWep05(attached);
        break;
    case 6:
        leonWep06(attached);
        break;
    case 7:
        leonWep07(attached);
        break;
    case 8:
        leonWep08(attached);
        break;
    case 9:
        leonWep09(attached);
        break;
    case 0xA:
        leonWep0A(attached);
        break;
    case 0xB:
        leonWep0B(attached);
        break;
    case 0xC:
        leonWep0C(attached);
        break;
    case 0xD:
        leonWep0D(attached);
        break;
    case 0xE:
        leonWep0E(attached);
        break;
    case 0xF:
        leonWep0F(attached);
        break;
    case 0x10:
        leonWep10(attached);
        break;
    case 0x11:
        leonWep11(attached);
        break;
    case 0x21:
        leonWep21(attached);
        break;
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        leonGrenade(no, attached);
        break;
    case 0x2E:
        leonWep2E(attached);
        break;
    default:
        leonWep02(attached);
        break;
    }
    g_pl_flag = 1;
    g_wp_flag = 1;
    switch (no) {
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1F:
    case 0x20:
        if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached))) {
            wp->be_flag |= 2;
            g_wp_flag = 1;
            break;
        }
        wp->be_flag &= ~2;
    case 0:
        g_wp_flag = 0;
        break;
    }
}

static void leonKnife(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 18), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 0.0f;
    wp->be_flag &= ~2;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
    wp->be_flag &= ~2;
}

static void leonWep01(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void leonWep02(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void leonWep03(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else if (attached == 2) {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (attached == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
    } else if (attached == 2) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
    }
}

static void leonWep04(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void leonWep05(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void leonWep06(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 8), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
}

static void leonWep07(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 22), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 4), DataAdr(wk->field_0x280, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
}

static void leonWep08(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 25), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 4), DataAdr(wk->field_0x280, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
}

static void leonWep09(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 8), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 22), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    } else if (attached == 2) {
        wp->modelInit(DataAdr(wk->field_0x280, 7), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
}

static void leonWep0A(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 8), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 22), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else if (attached == 1) {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
    } else {
        wp->modelInit(DataAdr(wk->field_0x280, 7), DataAdr(wk->field_0x280, 4));
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
}

static void leonWep0B(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 9), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 21), DataAdr(pG->field_0x58, 17)));
    switch (attached) {
    case 0:
    default:
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
        break;
    case 1:
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
        break;
    case 2:
        wp->modelInit(DataAdr(wk->field_0x280, 7), DataAdr(wk->field_0x280, 4));
        break;
    case 3:
        wp->modelInit(DataAdr(wk->field_0x280, 8), DataAdr(wk->field_0x280, 4));
        break;
    }
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    switch (attached) {
    case 0:
    case 1:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 11), NULL, 0, 4, 0);
        break;
    case 2:
    case 3:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 12), NULL, 0, 4, 0);
        break;
    }
}

static void leonWep0C(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 22), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (pG->field_0x7eeb == 4) {
        if (Rnd() & 7) {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
        } else {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
        }
    } else {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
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

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    info = wp->modelInit(DataAdr(pG->field_0x58, 118), DataAdr(pG->field_0x58, 117));
    if (attached == 1) {
        info->color.r = 0xA0;
        info->color.g = 0xD0;
        info->color.b = 0xE0;
        info->color.a = 0xFF;
    }
    wp->parts->parent = pl->getPartsPtr(10);
    info = bl->modelInit(DataAdr(pG->field_0x58, 112), DataAdr(pG->field_0x58, 113));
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
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(0xD, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 6), NULL, 0, 4, 0);
        wp->be_flag &= ~2;
        bl->be_flag &= ~2;
    } else {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 5), NULL, 0, 4, 0);
        wp->be_flag |= 2;
        bl->be_flag |= 2;
    }
}

static void leonWep0E(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;
    cParts* parts;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    if (attached == 0) {
        wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    } else {
        wp->modelInit(DataAdr(wk->field_0x280, 6), DataAdr(wk->field_0x280, 4));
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
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
    } else {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
    }
}

static void leonWep0F(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 7), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
}

static void leonWep10(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
}

static void leonWep11(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
}

static void leonWep21(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 22), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 4), DataAdr(wk->field_0x280, 5));
    wp->parts->parent = pl->getPartsPtr(10);
    wp->sca.x = wp->sca.y = wp->sca.z = 1.0f;
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
}

static void leonGrenade(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 4), DataAdr(pG->field_0x58, 17)));
    switch (no) {
    case 0x13:
    case 0x16:
    case 0x17:
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 20), DataAdr(pG->field_0x58, 17)));
        break;
    case 0x19:
    case 0x1F:
    case 0x20:
        pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 21), DataAdr(pG->field_0x58, 17)));
        break;
    }

    u32 mdl;
    u32 wp_tex;

    switch (no) {
    case 0x13:
    default:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 107);
        break;
    case 0x16:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 109);
        break;
    case 0x17:
        mdl = DataAdr(pG->field_0x58, 106);
        wp_tex = DataAdr(pG->field_0x58, 111);
        break;
    case 0x19:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 126);
        break;
    case 0x1F:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 127);
        break;
    case 0x20:
        mdl = DataAdr(pG->field_0x58, 125);
        wp_tex = DataAdr(pG->field_0x58, 128);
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
    case 0x13:
    case 0x16:
    case 0x17:
        break;
    case 0x19:
    case 0x1F:
    case 0x20:
        wp->parts->sca.x = wp->parts->sca.y = wp->parts->sca.z = 0.5f;
        break;
    }
    wp->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    if (ItemMgr.bulletNum(WeaponNo2WeaponId(no, attached)) == 0) {
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
        wp->be_flag &= ~2;
    } else {
        switch (no) {
        case 0x13:
        case 0x16:
        case 0x17:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 5), NULL, 0, 4, 0);
            break;
        case 0x19:
        case 0x1F:
        case 0x20:
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 6), NULL, 0, 4, 0);
            MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);
            break;
        }
        wp->be_flag |= 2;
    }
}

static void leonWep2E(u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* pl = g_pPl;
    cModel* wp = g_pWp;
    cParts* parts;

    pl->addModel(sscrnModInfoMgr.create(DataAdr(wk->field_0x280, 6), DataAdr(pG->field_0x58, 17)));
    pl->addModel(sscrnModInfoMgr.create(DataAdr(pG->field_0x58, 24), DataAdr(pG->field_0x58, 17)));
    wp->modelInit(DataAdr(wk->field_0x280, 5), DataAdr(wk->field_0x280, 4));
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
    MotionSetCore(pl, &pl->motion, (void*)DataAdr(wk->field_0x280, 7), NULL, 0, 4, 0);

    bool is_on = false;

    if (pG->field_0x7ee2 == 0x2E) {
        is_on = ckState((cObjLaser*)pPL->field_0x958->field_0x34, 4);
    }
    if (is_on) {
        MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->field_0x280, 8), NULL, 0, 4, 0);
    } else {
        MotionSetCore(wp, &wp->motion, (void*)DataAdr(wk->field_0x280, 9), NULL, 0, 4, 0);
    }
}
