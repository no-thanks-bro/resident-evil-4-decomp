#include "cockpit.h"
#include "em.h"
#include "global.h"
#include "hermite.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "obj_laser.h"
#include "pl_npc.h"
#include "pl_wep.h"
#include "player.h"

enum {
    ID_BUTTON = 0x20,
    ID_LIFE_METER = 0x21,
    ID_COUNT_DOWN = 0x23,
    ID_MSG_WINDOW = 0x2F,
    ID_WEAPON = 0x32,
    ID_LASER = 0x34
};

#define PL_LIFE 1200    /* the greatest life at the start */
#define SUB_LIFE 600
#define WEAPON_NONE 0xFF
#define WEAPON_LASER 0x80

/* The pictures of the cockpit */
#define IdData(no) ((_ID_FILE_HEADER*)DataAdr(pG->field_0x50, no))

Cockpit Cckpt;

/* How much of the last value stays in a frame */
static f32 smooth_rate = 0.9f;

void Cockpit::gameInit()
{
    IdSys.roomInit();
}

void Cockpit::roomInit()
{
    IdSys.roomInit();
    IdTexRoomInit();
    IdTexDataLoad(DataAdr(pG->field_0x50, 29), (TEX_OWNER)4);
    IdSys.kill(0xFF, (ID_CLASS)ID_MSG_WINDOW);
    action_button.roomInit();
    life_meter.roomInit();
    bullet_info.roomInit();
    count_down.roomInit();
}

void Cockpit::move()
{
    if (IdSys.setCk((ID_CLASS)ID_LIFE_METER)) {
        life_meter.move();
        bullet_info.move();
        action_button.move();
        count_down.move();
    }
}

void Cockpit::msgWindow(bool on)
{
    switch (on) {
    case true:
        if (!IdSys.setCk((ID_CLASS)ID_MSG_WINDOW)) {
            IdSys.set(IdData(37), 0xFF, (ID_CLASS)ID_MSG_WINDOW, 13, 0, 0);
        }
        break;
    case false:
        IdSys.kill(0xFF, (ID_CLASS)ID_MSG_WINDOW);
        break;
    }
}

void Cockpit::lifeMeterDisp(bool on)
{
    switch (on) {
    case true:
        if (IdSys.setCk((ID_CLASS)ID_LIFE_METER)) {
            life_meter.disp(true);
        } else {
            roomInit();
        }
        break;
    case false:
        if (IdSys.setCk((ID_CLASS)ID_LIFE_METER)) {
            life_meter.disp(false);
        }
        break;
    }
}

void LifeMeter::roomInit()
{
    ID_UNIT* unit;

    IdSys.set(IdData(31), 0xFF, (ID_CLASS)ID_LIFE_METER, 13, 5, 0);
    IdSys.unitPtr(0x40, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
    IdSys.unitPtr(0x41, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
    IdSys.unitPtr(0x42, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
    IdSys.unitPtr(0x43, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
    IdSys.unitPtr(0x44, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
    IdSys.unitPtr(0x45, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
    switch (pG->field_0x7eea) {
    case 0:
        IdSys.unitPtr(0x40, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
        break;
    case 1:
        IdSys.unitPtr(0x41, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
        break;
    case 2:
        IdSys.unitPtr(0x42, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
        break;
    case 4:
        IdSys.unitPtr(0x43, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
        break;
    case 5:
        IdSys.unitPtr(0x44, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
        break;
    case 3:
        IdSys.unitPtr(0x45, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
        break;
    }
    disp(true);
    life = pG->pl_life;
    sub_life = pG->sub_life;
    unit = IdSys.unitPtr(0x11, (ID_CLASS)ID_LIFE_METER);
    good_color[0] = unit->field_0x130;
    good_color[1] = unit->field_0x131;
    good_color[2] = unit->field_0x132;
    good_color[3] = unit->field_0x133;
    good_color2[0] = unit->field_0x134;
    good_color2[1] = unit->field_0x135;
    good_color2[2] = unit->field_0x136;
    good_color2[3] = unit->field_0x137;
    unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_LIFE_METER);
    caution_color[0] = unit->field_0x130;
    caution_color[1] = unit->field_0x131;
    caution_color[2] = unit->field_0x132;
    caution_color[3] = unit->field_0x133;
    caution_color2[0] = unit->field_0x134;
    caution_color2[1] = unit->field_0x135;
    caution_color2[2] = unit->field_0x136;
    caution_color2[3] = unit->field_0x137;
    unit = IdSys.unitPtr(0xF, (ID_CLASS)ID_LIFE_METER);
    danger_color[0] = unit->field_0x130;
    danger_color[1] = unit->field_0x131;
    danger_color[2] = unit->field_0x132;
    danger_color[3] = unit->field_0x133;
    danger_color2[0] = unit->field_0x134;
    danger_color2[1] = unit->field_0x135;
    danger_color2[2] = unit->field_0x136;
    danger_color2[3] = unit->field_0x137;
    field_0x00 = 0;
    move();
}

/* The same as cPlayer::getLifeLevel for the partner */
static int getSubLifeLevel()
{
    int life = SUB_LIFE;
    int level;

    if (pG->sub_life >= life * 2 / 3) {
        level = 0;
    } else if (pG->sub_life >= life / 3) {
        level = 1;
    } else {
        level = 2;
    }
    return level;
}

void LifeMeter::move()
{
    cPlayer* pl = pPL;
    ID_UNIT* pl_color = NULL;
    ID_UNIT* sub_color_unit = NULL;
    ID_UNIT* unit;
    int base;
    int step;
    f32 ang;
    f32 rate;
    int i;
    ID_UNIT *a, *b, *c;

    if (pSUB != NULL && pSUB->id == 3 && pG->stage != 5) {
        unit = IdSys.unitPtr(1, (ID_CLASS)ID_LIFE_METER);
        unit->field_0x00 |= 8;
        unit = IdSys.unitPtr(3, (ID_CLASS)ID_LIFE_METER);
        unit->field_0x00 |= 8;
    } else {
        unit = IdSys.unitPtr(1, (ID_CLASS)ID_LIFE_METER);
        unit->field_0x00 &= ~8;
        unit = IdSys.unitPtr(3, (ID_CLASS)ID_LIFE_METER);
        unit->field_0x00 &= ~8;
    }
    if (pG->field_0x7eea == 1) {
        base = SUB_LIFE;
        step = 5;
    } else {
        base = PL_LIFE;
        step = 20;
    }
    level = lifeLevel(step, pG->pl_life_max, base);
    sub_level = lifeLevel(5, pG->sub_life_max, SUB_LIFE);
    ang = level * (-180.0f - -45.0f) / step + -45.0f;
    IdSys.unitPtr(0xFE, (ID_CLASS)ID_LIFE_METER)->field_0x150.z = ang;
    ang = sub_level * (90.0f - 0.0f) / 5.0f + 0.0f;
    IdSys.unitPtr(2, (ID_CLASS)ID_LIFE_METER)->field_0x150.z = ang;
    life = smooth_rate * life + (1.0f - smooth_rate) * pG->pl_life;
    sub_life = smooth_rate * sub_life + (1.0f - smooth_rate) * pG->sub_life;

    /* The ring of the player: three parts */
    a = IdSys.unitPtr(7, (ID_CLASS)ID_LIFE_METER);
    b = IdSys.unitPtr(8, (ID_CLASS)ID_LIFE_METER);
    c = IdSys.unitPtr(9, (ID_CLASS)ID_LIFE_METER);
    a->field_0x00 &= ~8;
    b->field_0x00 &= ~8;
    c->field_0x00 &= ~8;
    rate = life / (base / 3.0f);
    if (rate > 4.0f) {
        a->field_0x00 |= 8;
        b->field_0x00 |= 8;
        c->field_0x00 |= 8;
        a->field_0x150.z = 90.0f;
        b->field_0x150.z = 0.0f;
        c->field_0x150.z = 0.0f - (rate - 4.0f) * 45.0f;
    } else if (rate > 2.0f) {
        a->field_0x00 |= 8;
        b->field_0x00 |= 8;
        a->field_0x150.z = 90.0f;
        b->field_0x150.z = 90.0f - (rate - 2.0f) * 45.0f;
    } else if (rate >= 0.0f) {
        a->field_0x00 |= 8;
        a->field_0x150.z = 180.0f - (rate - 0.0f) * 45.0f;
    }

    /* The ring of the partner: two parts */
    a = IdSys.unitPtr(4, (ID_CLASS)ID_LIFE_METER);
    b = IdSys.unitPtr(5, (ID_CLASS)ID_LIFE_METER);
    a->field_0x00 &= ~8;
    b->field_0x00 &= ~8;
    rate = sub_life / (SUB_LIFE / 3.0f);
    if (rate > 3.0f) {
        a->field_0x00 |= 8;
        b->field_0x00 |= 8;
        a->field_0x150.z = 180.0f;
        b->field_0x150.z = (rate - 3.0f) * 30.0f - 180.0f;
    } else if (rate >= 0.0f) {
        a->field_0x00 |= 8;
        a->field_0x150.z = (rate - 0.0f) * 30.0f + 88.0f;
    }

    f32 to[4], to2[4];
    f32 sub_to[4], sub_to2[4];

    switch (pl->getLifeLevel()) {
    case 0:
        for (i = 0; i < 4; i++) {
            to[i] = good_color[i];
            to2[i] = good_color2[i];
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            to[i] = caution_color[i];
            to2[i] = caution_color2[i];
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            to[i] = danger_color[i];
            to2[i] = danger_color2[i];
        }
        break;
    }
    for (i = 0; i < 4; i++) {
        color[i] = smooth_rate * color[i] + (1.0f - smooth_rate) * to[i];
        color2[i] = smooth_rate * color2[i] + (1.0f - smooth_rate) * to2[i];
    }
    switch (getSubLifeLevel()) {
    case 0:
        for (i = 0; i < 4; i++) {
            sub_to[i] = good_color[i];
            sub_to2[i] = good_color2[i];
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            sub_to[i] = caution_color[i];
            sub_to2[i] = caution_color2[i];
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            sub_to[i] = danger_color[i];
            sub_to2[i] = danger_color2[i];
        }
        break;
    }
    for (i = 0; i < 4; i++) {
        sub_color[i] = smooth_rate * sub_color[i] + (1.0f - smooth_rate) * sub_to[i];
        sub_color2[i] = smooth_rate * sub_color2[i] + (1.0f - smooth_rate) * sub_to2[i];
    }

    switch (pl->getLifeLevel()) {
    case 0:
        pl_color = IdSys.unitPtr(0x11, (ID_CLASS)ID_LIFE_METER);
        break;
    case 1:
        pl_color = IdSys.unitPtr(0x10, (ID_CLASS)ID_LIFE_METER);
        break;
    case 2:
        pl_color = IdSys.unitPtr(0xF, (ID_CLASS)ID_LIFE_METER);
        break;
    }
    {
        ID_UNIT* wave = IdSys.unitPtr(0x12, (ID_CLASS)ID_LIFE_METER);

        wave->field_0x130 = (u8)color[0];
        wave->field_0x131 = (u8)color[1];
        wave->field_0x132 = (u8)color[2];
        wave->field_0x133 = 0xFF;
        wave->field_0x134 = (u8)color2[0];
        wave->field_0x135 = (u8)color2[1];
        wave->field_0x136 = (u8)color2[2];
        wave->field_0x137 = 0xFF;
        wave->field_0x1a8 = pl_color->field_0x1a8;
        wave->field_0xaf |= 4;
    }
    switch (getSubLifeLevel()) {
    case 0:
        sub_color_unit = IdSys.unitPtr(0x11, (ID_CLASS)ID_LIFE_METER);
        break;
    case 1:
        sub_color_unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_LIFE_METER);
        break;
    case 2:
        sub_color_unit = IdSys.unitPtr(0xF, (ID_CLASS)ID_LIFE_METER);
        break;
    }
    {
        ID_UNIT* wave = IdSys.unitPtr(3, (ID_CLASS)ID_LIFE_METER);

        wave->field_0x130 = (u8)sub_color[0];
        wave->field_0x131 = (u8)sub_color[1];
        wave->field_0x132 = (u8)sub_color[2];
        wave->field_0x133 = 0xFF;
        wave->field_0x134 = (u8)sub_color2[0];
        wave->field_0x135 = (u8)sub_color2[1];
        wave->field_0x136 = (u8)sub_color2[2];
        wave->field_0x137 = 0xFF;
        wave->field_0x1a8 = sub_color_unit->field_0x1a8;
        wave->field_0xaf |= 4;
    }

    {
        ID_UNIT* caution = IdSys.unitPtr(0x13, (ID_CLASS)ID_LIFE_METER);
        ID_UNIT* danger = IdSys.unitPtr(0x14, (ID_CLASS)ID_LIFE_METER);

        switch (pl->getLifeLevel()) {
        case 0:
            caution->field_0x00 &= ~8;
            danger->field_0x00 &= ~8;
            break;
        case 1:
            caution->field_0x00 |= 8;
            danger->field_0x00 &= ~8;
            break;
        case 2:
            caution->field_0x00 &= ~8;
            danger->field_0x00 |= 8;
            break;
        }
    }
    {
        ID_UNIT* caution = IdSys.unitPtr(0x18, (ID_CLASS)ID_LIFE_METER);
        ID_UNIT* danger = IdSys.unitPtr(0x19, (ID_CLASS)ID_LIFE_METER);

        switch (getSubLifeLevel()) {
        case 0:
            caution->field_0x00 &= ~8;
            danger->field_0x00 &= ~8;
            break;
        case 1:
            caution->field_0x00 |= 8;
            danger->field_0x00 &= ~8;
            break;
        case 2:
            caution->field_0x00 &= ~8;
            danger->field_0x00 |= 8;
            break;
        }
    }

    /* What the partner does */
    if (pSUB != NULL) {
        IdSys.unitPtr(0x1A, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
        IdSys.unitPtr(0x1B, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
        IdSys.unitPtr(0x1C, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
        IdSys.unitPtr(0x1D, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
        IdSys.unitPtr(0x1E, (ID_CLASS)ID_LIFE_METER)->field_0x00 &= ~8;
        if (pSUB->id == 3) {
            int cond = SubCharGetCondition();

            if (cond & 8) {
                IdSys.unitPtr(0x1C, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
            } else {
                if (cond & 1) {
                    IdSys.unitPtr(0x1E, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
                } else if (cond & 2) {
                    IdSys.unitPtr(0x1A, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
                }
                if (cond & 0x10) {
                    IdSys.unitPtr(0x1D, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
                }
                if (cond & 0x24) {
                    IdSys.unitPtr(0x1B, (ID_CLASS)ID_LIFE_METER)->field_0x00 |= 8;
                }
            }
        }
    }
}

void LifeMeter::fix(u32 in)
{
    ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_LIFE_METER);

    unit->field_0x00 |= 8;
    if (in == 0) {
        unit->field_0xb2 |= 0xF;
        IdSys.setTime(unit, 0);
    } else {
        HERMITE_1_PTR* path = unit->field_0x1a0;
        u8 time = (u8)path->point[path->num - 1].time;

        unit->field_0xb2 &= 0xF0;
        IdSys.setTime(unit, time);
    }
}

void LifeMeter::disp(bool on)
{
    ID_UNIT* unit;

    switch (on) {
    case true:
        unit = IdSys.unitPtr(0, (ID_CLASS)ID_LIFE_METER);
        unit->field_0xb2 |= 0xF;
        unit->field_0x00 |= 8;
        break;
    case false:
        unit = IdSys.unitPtr(0, (ID_CLASS)ID_LIFE_METER);
        unit->field_0xb2 &= 0xF0;
        unit->field_0x00 &= ~8;
        break;
    }
}

void LifeMeter::frameOut()
{
    ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_LIFE_METER);

    unit->field_0xb2 &= 0xF0;
    unit->field_0x00 |= 8;
}

void LifeMeter::frameIn()
{
    ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_LIFE_METER);

    unit->field_0xb2 |= 0xF;
    unit->field_0x00 |= 8;
}

void ActionButton::roomInit()
{
    IdSys.set(IdData(32), 1, (ID_CLASS)ID_BUTTON, 13, 5, 0);
    IdSys.set(IdData(32), 0xF0, (ID_CLASS)ID_BUTTON, 13, 5, 0);
    btn_old = 0;
    btn = 0;
    key_type = pSys->field_0x0b;
}

void ActionButton::move()
{
    u8 no;
    u8 text;

    if (btn != btn_old || pSys->field_0x0b != key_type) {
        switch (btn) {
        case 1:
            no = 0x14;
            break;
        case 6:
            switch (pSys->field_0x0b) {
            case 0:
            default:
                no = 9;
                break;
            case 1:
                no = 0x13;
                break;
            }
            break;
        case 2:
            no = 0xC;
            break;
        case 3:
            no = 3;
            break;
        case 4:
            no = 4;
            break;
        case 12:
            no = 5;
            break;
        case 11:
            no = 6;
            break;
        case 5:
            no = 7;
            break;
        case 9:
            no = 0xA;
            break;
        case 10:
            no = 0xB;
            break;
        case 13:
            no = 2;
            break;
        case 14:
            no = 0x15;
            break;
        case 15:
            no = 0x16;
            break;
        case 16:
            no = 0xE;
            break;
        default:
            no = 0;
            break;
        }
        IdSys.kill(0xFF, (ID_CLASS)ID_BUTTON);
        IdSys.set(IdData(32), 1, (ID_CLASS)ID_BUTTON, 13, 5, 0);
        IdSys.set(IdData(32), 0xF0, (ID_CLASS)ID_BUTTON, 13, 5, 0);
        if (btn != 0) {
            IdSys.set(IdData(32), no, (ID_CLASS)ID_BUTTON, 13, 5, 0);
            switch (no) {
            case 5:
                text = 0xF;
                break;
            case 6:
                text = 0x10;
                break;
            case 13:
                text = 0x11;
                break;
            case 14:
                text = 0x12;
                break;
            case 0x16:
                text = 0xF1;
                break;
            default:
                text = 0xFF;
                break;
            }
            if (text != 0xFF) {
                ID_UNIT* unit = IdSys.unitPtr(text, (ID_CLASS)ID_BUTTON);

                setLanguageAnm(unit);
                if (no == 14) {
                    switch (pSys->field_0x08) {
                    case 6:
                        unit->field_0xc0.x = -12.0f;
                        break;
                    case 5:
                        unit->field_0xc0.x = -14.0f;
                        break;
                    }
                }
            }
        }
    }
    btn_old = btn;
    key_type = pSys->field_0x0b;
}

void BulletInfo::roomInit()
{
    icon = -1;
    IdSys.kill(0xFF, (ID_CLASS)ID_WEAPON);
    IdSys.set(IdData(40), 0xFF, (ID_CLASS)ID_LASER, 13, 5, 0);

    ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_LASER);

    IdSys.unitParent(IdSys.unitPtr(0x30, (ID_CLASS)ID_LIFE_METER), unit);
    unit->field_0x00 &= ~8;
}

static int isBulletDisp(u8 no, u8 type);
static u8 getWeaponIcon(u8 no);

void BulletInfo::move()
{
    s8 digit[3];
    ID_UNIT* num[3];
    ID_UNIT* unit;
    bool empty = false;
    int no = WeaponId2WeaponNo(ItemMgr.weapon_id);
    int type = WeaponId2WeaponType(ItemMgr.weapon_id);
    bool endless = false;

    switch (ItemMgr.weapon_id) {
    case 0x6D:
        endless = true;
        break;
    case 0x34:
    case 0x37:
    case 0x53:
        if (WeaponId2ChargeNum(ItemMgr.equip->id, ItemMgr.equip->chargeLevel()) == 0x8000) {
            endless = true;
        }
        break;
    }

    u16 bullet = ItemMgr.bulletNum();

    if (bullet == 0) {
        u16 id;

        if (itemType(ItemMgr.weapon_id) == ITEM_TYPE_WEAPON) {
            id = WeaponId2BulletId(ItemMgr.equip->id, ItemMgr.equip->bulletType());
        } else {
            id = WeaponId2BulletId(ItemMgr.weapon_id, 0);
        }
        empty = ItemMgr.search(id) == NULL;
    }
    if (endless) {
        digit[0] = 13;
        digit[1] = 13;
        digit[2] = 13;
    } else {
        for (int i = 0; i < 3; i++) {
            digit[i] = bullet % 10;
            bullet /= 10;
        }
    }

    ID_UNIT* none = IdSys.unitPtr(0x3F, (ID_CLASS)ID_LIFE_METER);

    none->field_0x00 &= ~8;
    num[0] = IdSys.unitPtr(0xB, (ID_CLASS)ID_LIFE_METER);
    num[0]->field_0xb3 |= 2;
    num[0]->field_0xa2 = digit[0];
    num[1] = IdSys.unitPtr(0xA, (ID_CLASS)ID_LIFE_METER);
    num[1]->field_0xb3 |= 2;
    num[1]->field_0xa2 = digit[1];
    num[2] = IdSys.unitPtr(0x17, (ID_CLASS)ID_LIFE_METER);
    num[2]->field_0xb3 |= 2;
    num[2]->field_0xa2 = digit[2];

    u8 now = getWeaponIcon(no);

    if (now == WEAPON_LASER || now == WEAPON_NONE) {
        IdSys.kill(0xFF, (ID_CLASS)ID_WEAPON);
    }
    if (icon != now) {
        if (now == WEAPON_NONE || now == WEAPON_LASER) {
            IdSys.kill(0xFF, (ID_CLASS)ID_WEAPON);
        } else {
            IdSys.kill(0xFF, (ID_CLASS)ID_WEAPON);
            IdSys.set(IdData(38), now, (ID_CLASS)ID_WEAPON, 13, 5, 0);

            ID_UNIT* wep = IdSys.unitPtr(now, (ID_CLASS)ID_WEAPON);

            IdSys.unitParent(IdSys.unitPtr(0x30, (ID_CLASS)ID_LIFE_METER), wep);
        }
    }
    icon = now;
    if (isBulletDisp(no, type) == 1) {
        if (!empty) {
            num[0]->field_0x00 |= 8;
            num[1]->field_0x00 |= 8;
            num[2]->field_0x00 |= 8;
        } else {
            num[0]->field_0x00 &= ~8;
            num[1]->field_0x00 &= ~8;
            num[2]->field_0x00 &= ~8;
            none->field_0x00 |= 8;
            none->field_0xb3 |= 2;
            switch (pSys->field_0x08) {
            case 3:
                none->field_0xa2 = 3;
                break;
            case 4:
                none->field_0xa2 = 4;
                break;
            case 5:
                none->field_0xa2 = 1;
                break;
            case 6:
                none->field_0xa2 = 2;
                break;
            default:
                none->field_0xa2 = 0;
                break;
            }
        }
        unit = IdSys.unitPtr(now, (ID_CLASS)ID_WEAPON);
        if (!empty) {
            unit->field_0x00 |= 8;
        } else {
            unit->field_0x00 &= ~8;
        }
    } else {
        num[0]->field_0x00 &= ~8;
        num[1]->field_0x00 &= ~8;
        num[2]->field_0x00 &= ~8;
    }
    if (digit[2] == 0) {
        num[2]->field_0x00 &= ~8;
    }

    if (now == WEAPON_LASER) {
        cObjLaser* laser = (cObjLaser*)pPL->field_0x958->field_0x34;
        int state;

        if (pG->field_0x7ee2 == 0x2E && laser != NULL) {
            if (ckState(laser, cObjLaser::FLAG_FULL)) {
                state = 4;
            } else if (ckState(laser, cObjLaser::FLAG_CHARGE)) {
                state = 3;
            } else if (ckState(laser, cObjLaser::FLAG_READY)) {
                state = 2;
            } else {
                state = 1;
            }
        } else {
            state = 0;
        }
        IdSys.unitPtr(0, (ID_CLASS)ID_LASER)->field_0x00 |= 8;
        unit = IdSys.unitPtr(0x11, (ID_CLASS)ID_LASER);
        unit->field_0x00 &= ~8;
        unit = IdSys.unitPtr(0x12, (ID_CLASS)ID_LASER);
        unit->field_0x00 &= ~8;
        unit = IdSys.unitPtr(0x13, (ID_CLASS)ID_LASER);
        unit->field_0x00 &= ~8;
        switch (state) {
        case 4:
            unit = IdSys.unitPtr(0x13, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            break;
        case 3:
            unit = IdSys.unitPtr(0x12, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            break;
        case 2:
            unit = IdSys.unitPtr(0x11, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            break;
        }
        if (state == 0) {
            unit = IdSys.unitPtr(0x21, (ID_CLASS)ID_LASER);
            unit->field_0x00 &= ~8;
            unit = IdSys.unitPtr(0x22, (ID_CLASS)ID_LASER);
            unit->field_0x00 &= ~8;
            unit = IdSys.unitPtr(0x23, (ID_CLASS)ID_LASER);
            unit->field_0x00 &= ~8;
        } else if (laser->wait < laser->wait_max) {
            unit = IdSys.unitPtr(0x22, (ID_CLASS)ID_LASER);
            unit->field_0x00 &= ~8;
            unit = IdSys.unitPtr(0x23, (ID_CLASS)ID_LASER);
            unit->field_0x00 &= ~8;
            unit = IdSys.unitPtr(0x21, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            unit->field_0x150.z = 180.0f - laser->wait * 90.0f / laser->wait_max;
        } else if (laser->charge < laser->charge_max * 0.5f) {
            unit = IdSys.unitPtr(0x23, (ID_CLASS)ID_LASER);
            unit->field_0x00 &= ~8;
            unit = IdSys.unitPtr(0x21, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            unit->field_0x150.z = 90.0f;
            unit = IdSys.unitPtr(0x22, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            unit->field_0x150.z = 90.0f - laser->charge * 90.0f / (laser->charge_max * 0.5f);
        } else {
            unit = IdSys.unitPtr(0x21, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            unit->field_0x150.z = 90.0f;
            unit = IdSys.unitPtr(0x22, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            unit->field_0x150.z = 0.0f;
            unit = IdSys.unitPtr(0x23, (ID_CLASS)ID_LASER);
            unit->field_0x00 |= 8;
            unit->field_0x150.z =
                0.0f - (laser->charge - laser->charge_max * 0.5f) * 90.0f / (laser->charge_max * 0.5f);
        }
    } else {
        IdSys.unitPtr(0, (ID_CLASS)ID_LASER)->field_0x00 &= ~8;
    }
}

/* Does the weapon have a number of bullets? */
static int isBulletDisp(u8 no, u8 type)
{
    if (pG->field_0x7eea == 1) {
        return 0;
    }
    if (pPL->r_no[0] == 0 && pPL->r_no[1] == 0xF) {
        return 0;
    }
    switch (no) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 15:
    case 17:
    case 19:
    case 22:
    case 23:
    case 25:
    case 28:
    case 29:
    case 31:
    case 32:
    case 33:
    case 48:
        return 1;
    case 13:
        switch (type) {
        case 0:
        case 1:
            return 0;
        case 2:
            return 1;
        }
        break;
    }
    return 0;
}

static u8 getWeaponIcon(u8 no)
{
    if (pG->field_0x7eea == 1) {
        return WEAPON_NONE;
    }
    if (pPL->r_no[0] == 0 && pPL->r_no[1] == 0xF) {
        if (pG->room_no == 0x333) {
            return WEAPON_NONE;
        }
        if (pG->room_no == 0x10E) {
            return WEAPON_NONE;
        }
        return 0x33;
    }
    switch (no) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 11:
    case 12:
    case 15:
    case 17:
        return 0x31;
    case 7:
    case 8:
    case 33:
        return 0x37;
    case 9:
    case 10:
    case 29:
        return 0x36;
    case 13:
        return 0x38;
    case 14:
        return 0x39;
    case 16:
        return 0x34;
    case 19:
    case 22:
    case 23:
        return 0x32;
    case 21:
        return 0x33;
    case 25:
    case 31:
    case 32:
        return 0x3A;
    case 28:
    case 48:
        return 0x3B;
    case 46:
        return WEAPON_LASER;
    }
    return WEAPON_NONE;
}

void CountDown::roomInit()
{
    IdSys.set(IdData(33), 0xFF, (ID_CLASS)ID_COUNT_DOWN, 13, 5, 0);
    IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN)->field_0x00 &= ~8;
    IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN)->field_0xb2 &= 0xF0;
    flag = 0;
    initTime(0, 0, 0);
    warnTime(0, 0, 0);
}

void CountDown::move()
{
    f32 shake[6] = { 0.0f, 1.0f, -1.0f, 0.0f, 1.5f, -0.5f };

    if (flag & FLAG_USE) {
        ID_UNIT* unit;
        u8 digit[2];

        if (!STA_CK(STATUS_FLAG_4C) && !STA_CK(STATUS_FLAG_4E) && (STA_CK(STATUS_FLAG_23) || SPF_CK(STOP_FLAG_03))) {
            flagOn(FLAG_STOP);
        } else {
            flagOff(FLAG_STOP);
        }
        if (pG->field_0x7e92 != 0) {
            frame += pG->field_0x7e92 * 30;
            pG->field_0x7e92 = 0;
        }
        if (!STA_CK(STATUS_FLAG_0D) && !(flag & FLAG_STOP)) {
            if (frame != 0) {
                frame--;
            } else {
                frame = 0;
            }
        }
        if (frame < warn_frame) {
            ID_UNIT* clock = IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN);
            ID_UNIT* warn = IdSys.unitPtr(8, (ID_CLASS)ID_COUNT_DOWN);

            clock->field_0x130 = (u8)warn->field_0x138;
            clock->field_0x131 = (u8)warn->field_0x13c;
            clock->field_0x132 = (u8)warn->field_0x140;
            clock->field_0x133 = (u8)warn->field_0x144;
        }

        int old = csec / 10;
        f32 time = frame * 10.0f / 3.0f + 0.5f;
        u32 rest = (u32)time;
        int now = rest % 100;

        csec = now;
        rest /= 100;
        sec = rest % 60;
        rest /= 60;
        min = rest;
        if (old != now / 10) {
            count++;
            count %= 6;
        }
        unit = IdSys.unitPtr(6, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = 11;
        unit = IdSys.unitPtr(7, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = 12;
        digit[0] = min / 10;
        digit[1] = min % 10;
        unit = IdSys.unitPtr(0, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = digit[0];
        unit = IdSys.unitPtr(1, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = digit[1];
        digit[0] = sec / 10;
        digit[1] = sec % 10;
        unit = IdSys.unitPtr(2, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = digit[0];
        unit = IdSys.unitPtr(3, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = digit[1];
        digit[0] = csec / 10;
        digit[1] = csec % 10;
        unit = IdSys.unitPtr(4, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = digit[0];
        /* The hundredths would always show the same: they are shaken */
        if (time != 0.0f) {
            u32 tens = (u32)time;

            tens = tens - tens % 10;
            time -= tens;
            digit[1] = (u8)(time + shake[count]);
            digit[1] = digit[1] % 10;
        }
        unit = IdSys.unitPtr(5, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = digit[1];
        if (frame == 0) {
            unit->field_0xa2 = 0;
        } else {
            unit->field_0xa2 = digit[1];
        }
    }
}

void CountDown::disp(bool on)
{
    ID_UNIT* unit;

    switch (on) {
    case true:
        unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb2 |= 0xF;
        unit->field_0x00 |= 8;
        flagOff(FLAG_HIDE);
        break;
    case false:
        unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN);
        unit->field_0xb2 &= 0xF0;
        unit->field_0x00 &= ~8;
        flagOn(FLAG_HIDE);
        break;
    }
}

void CountDown::frameIn()
{
    ID_UNIT* unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN);

    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
    IdSys.setTime(unit, 30);
}

void CountDown::frameOut()
{
    IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN)->field_0xb2 |= 0xF;
}

void CountDown::initTime(int m, int s, int cs)
{
    frame = (u32)(((m * 60.0f + s) * 100.0f + cs) * 3.0f / 10.0f + 0.5f);
    min = m;
    sec = s;
    csec = cs;
    count = 0;

    ID_UNIT* unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN);

    unit->field_0x130 = 0xFF;
    unit->field_0x131 = 0xFF;
    unit->field_0x132 = 0xFF;
    unit->field_0x133 = 0xFF;
}

void CountDown::initTimeFrame(int time)
{
    frame = time;
}

void CountDown::warnTime(int m, int s, int cs)
{
    warn_frame = (u32)(((m * 60.0f + s) * 100.0f + cs) * 3.0f / 10.0f + 0.5f);
}

void CountDown::getTime(int& m, int& s, int& cs)
{
    m = min;
    s = sec;
    cs = csec;
}

int CountDown::getFrame()
{
    return frame;
}

void CountDown::save(COUNT_DOWN_SAVE* save)
{
    save->flag = flag;
    save->frame = frame;
    save->is_disp = 0;
    save->warn_frame = warn_frame;
    if (flag & FLAG_USE) {
        ID_UNIT* unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN);

        if (unit->field_0x00 & 8) {
            save->is_disp = 1;
            save->field_0x0c = unit->field_0xb2;
            save->time = unit->field_0xaa;
            disp(false);
        }
    }
}

void CountDown::load(COUNT_DOWN_SAVE* save)
{
    flag = save->flag;
    frame = save->frame;
    warn_frame = save->warn_frame;
    if (flag & FLAG_USE) {
        ID_UNIT* unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_COUNT_DOWN);

        if (save->is_disp) {
            disp(true);
            frameIn();
            unit->field_0xb2 = save->field_0x0c;
            IdSys.setTime(unit, save->time);
        }
    }
}
