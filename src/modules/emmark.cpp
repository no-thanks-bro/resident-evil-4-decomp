/* The figures of the shooting range, which stand up and fall when they are hit. */
#include "global.h"
#include "vu0math.h"
#include "emmark.h"
#include "at_check.h"
#include "atari.h"
#include "eff_sys.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "obj.h"
#include "pl_wep.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "r22c.h"
#include "scr_smd.h"
#include "sub.h"

static void EmMarkInit(cEm* em);
static void EmMarkStandUp(cEmMark* em);
static void EmMarkFall(cEmMark* em);
static void EmMarkWait(cEmMark* em);
static void EmMarkGo(cEmMark* em);
static void EmMarkEnd(cEmMark* em);

typedef void (*EmMarkFunc)(cEmMark* em);

/* By r_no[0]. */
static EmMarkFunc EmMark_tbl[] = { EmMarkStandUp, EmMarkFall, EmMarkWait, EmMarkGo, EmMarkEnd };

/* Away from the wall. */
static Vec EmMark_wall_dir = { 0.0f, 0.0f, 1.0f };

static void EmMarkInit(cEm* em)
{
    EmMgr.cknew<cEmMark>(em);
}

cEmMark::cEmMark()
{
    setStatus(EM_STATUS_1);
    setStatus(EM_STATUS_B);
}

void cEmMark::init(int* data)
{
    init(data[1], data[2], data[3], data[4], data + 5);
}

void cEmMark::init(u8 type, float x, float y, float z, int* list)
{
    cEmMark* em;
    u32 model;
    u32 tex;
    Vec size;
    u8 light;
    float width;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    this->type = type;
    em = this;
    switch (this->type) {
    case 0:
    default:
        model = DataAdr(em->motion_data, 5);
        tex = DataAdr(em->motion_data, 6);
        break;
    case 1:
        model = DataAdr(em->motion_data, 9);
        tex = DataAdr(em->motion_data, 10);
        break;
    case 3:
        model = DataAdr(em->motion_data, 21);
        tex = DataAdr(em->motion_data, 22);
        break;
    case 2:
    case 4:
        model = DataAdr(em->motion_data, 13);
        tex = DataAdr(em->motion_data, 14);
        break;
    case 5:
        model = DataAdr(em->motion_data, 15);
        tex = DataAdr(em->motion_data, 16);
        break;
    case 10:
        model = (u32)SmdGetObjPtr(5)->model_info->model_data;
        tex = (u32)SmdGetObjPtr(5)->model_info->tex_palette;
        break;
    case 11:
        model = (u32)SmdGetObjPtr(6)->model_info->model_data;
        tex = (u32)SmdGetObjPtr(6)->model_info->tex_palette;
        break;
    case 12:
        model = (u32)SmdGetObjPtr(0x33)->model_info->model_data;
        tex = (u32)SmdGetObjPtr(0x33)->model_info->tex_palette;
        break;
    case 13:
        model = (u32)SmdGetObjPtr(0x34)->model_info->model_data;
        tex = (u32)SmdGetObjPtr(0x34)->model_info->tex_palette;
        break;
    case 14:
        model = (u32)SmdGetObjPtr(0x35)->model_info->model_data;
        tex = (u32)SmdGetObjPtr(0x35)->model_info->tex_palette;
        break;
    case 15:
        model = (u32)SmdGetObjPtr(0x36)->model_info->model_data;
        tex = (u32)SmdGetObjPtr(0x36)->model_info->tex_palette;
        break;
    }
    modelInit(model, tex);
    if (this->type < 6) {
        model_type = 0;
    } else {
        model_type = 2;
    }
    if (this->type < 10) {
        width = 10000.0f;
        light = 2;
    } else {
        width = 10000.0f;
        light = 0x10;
    }
    size.x = width;
    size.y = width;
    size.z = 0.0f;
    light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &size, light);
    switch (this->type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        hp = 1;
        break;
    default:
        hp = 1000;
        break;
    }
    EspDataLoad(DataAdr(em->motion_data, 4), 0x33, ESP_DATALOAD_FLG_0);
    switch (this->type) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
        YarareInitCube(this, 0.0f, 1800.0f, 0.0f, 180.0f, 400.0f, 150.0f, 1, 1);
        YarareAddCube(this, &parts_yarare[0], 0.0f, 1400.0f, 0.0f, 370.0f, 400.0f, 150.0f, 1, 1);
        YarareAddCube(this, &parts_yarare[1], 0.0f, 1000.0f, 0.0f, 350.0f, 500.0f, 150.0f, 1, 1);
        YarareAddCube(this, &parts_yarare[2], 0.0f, 400.0f, 0.0f, 300.0f, 600.0f, 150.0f, 1, 1);
        if (this->type == 5) {
            YarareAddCube(this, &parts_yarare[3], -650.0f, 1200.0f, 0.0f, 200.0f, 1100.0f, 50.0f, 1, 1);
        }
        break;
    case 3:
        YarareInit(this, 0.0f, -500.0f, 0.0f, 300.0f, 150.0f, 1, 1);
        break;
    case 10:
        YarareInitCube(this, -2600.0f, 0.0f, -27000.0f, 2600.0f, 6000.0f, 150.0f, 1, 0x41);
        break;
    case 11:
        YarareInitCube(this, 2600.0f, 0.0f, -27000.0f, 2600.0f, 6000.0f, 150.0f, 1, 0x41);
        break;
    case 12:
        YarareInitCube(this, -2600.0f, 0.0f, -27000.0f, 2600.0f, 6000.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[0], -2700.0f, 800.0f, -26800.0f, 1700.0f, 4000.0f, 150.0f, 1, 0x41);
        break;
    case 13:
        YarareInitCube(this, 2600.0f, 0.0f, -27000.0f, 2600.0f, 6000.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[0], 600.0f, 2800.0f, -26800.0f, 500.0f, 1500.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[1], 3900.0f, 2400.0f, -26800.0f, 600.0f, 1200.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[2], 1300.0f, 700.0f, -26800.0f, 500.0f, 1500.0f, 150.0f, 1, 0x41);
        break;
    case 14:
        YarareInitCube(this, -2600.0f, 0.0f, -27000.0f, 2600.0f, 6000.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[0], 400.0f, 2200.0f, -26800.0f, 400.0f, 1500.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[1], -2300.0f, 3600.0f, -26800.0f, 2300.0f, 1800.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[2], -600.0f, 3900.0f, -26800.0f, 700.0f, 1400.0f, 150.0f, 1, 0x41);
        break;
    case 15:
        YarareInitCube(this, 2600.0f, 0.0f, -27000.0f, 2600.0f, 6000.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[0], 1400.0f, 2200.0f, -26800.0f, 1400.0f, 1600.0f, 150.0f, 1, 0x41);
        YarareAddCube(this, &parts_yarare[1], 2300.0f, 3600.0f, -26800.0f, 2300.0f, 1800.0f, 150.0f, 1, 0x41);
        break;
    }
    if (this->type == 5) {
        EstSet(this, -1, NULL, NULL, 0x33, 7, 0, 0, this, NULL);
    }
    instruction = list;
    time = 0;
}

void cEmMark::move()
{
    damageCheck();
    if (r_no[0] >= 2) {
        downCheck();
    }
    EmMark_tbl[r_no[0]](this);
    switch (r_no[0]) {
    case 2:
    case 3:
        time++;
        break;
    }
    matUpdate();
}

/* The other figures that are there at least as long; those behind which nobody hides do not count. */
static int EmMarkCount(cEmMark* self, int time)
{
    int num = 0;

    for (cEmMark* em = (cEmMark*)EmMgr.getActiveWork(); em; em = (cEmMark*)em->getNext()) {
        if (em == self) {
            continue;
        }
        if (!em->isAlive()) {
            continue;
        }
        if (em->id != 0x3E) {
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        switch (em->type) {
        case 2:
        case 3:
            break;
        default:
            if (em->time >= time) {
                num++;
            }
            break;
        }
    }
    return num;
}

void cEmMark::downCheck()
{
    if (type == 2) {
        if (EmMarkCount(this, time)) {
            down_wait = 10;
        } else if (down_wait > 0) {
            down_wait--;
        } else {
            setDown();
        }
    }
}

static void EmMarkStandUp(cEmMark* em)
{
    switch (em->r_no[1]) {
    case 0:
        if (em->type < 10) {
            SndCall(6, 0, &em->pos, 0, 0, NULL);
        }
        em->ang.x = RAD(90.0f);
        em->r_no[2] = 0;
        em->r_no[1] = 1;
        break;
    case 1:
        em->ang.x -= RAD(9.0f);
        em->r_no[2]++;
        if (em->r_no[2] >= 10) {
            em->ang.x = 0.0f;
            em->setNextInstruction();
        }
        break;
    }
}

static void EmMarkFall(cEmMark* em)
{
    switch (em->r_no[1]) {
    case 0:
        if (em->hp > 0) {
            em->r_no[2] = 10;
            em->r_no[1] = 1;
        } else {
            em->r_no[1] = 10;
        }
        em->hp = 0;
        break;
    case 1:
        if (--em->r_no[2] == 0) {
            em->r_no[1] = 10;
        }
        break;
    case 10:
        SndCall(6, 0, &em->pos, 0, 0, NULL);
        em->r_no[2] = 0;
        em->r_no[1] = 11;
        break;
    case 11:
        em->ang.x += RAD(9.0f);
        if (++em->r_no[2] >= 10) {
            em->r_no[1] = 12;
        }
        break;
    case 12:
        EmMgr.destroy(em);
        em->r_no[1] = 13;
        break;
    case 13:
        break;
    }
}

static void EmMarkWait(cEmMark* em)
{
    int* data = em->instruction;

    switch (em->r_no[1]) {
    case 0:
        em->wait = data[1];
        em->r_no[1] = 1;
        break;
    case 1:
        if (--em->wait <= 0) {
            em->setNextInstruction();
        }
        break;
    }
    em->standSpring();
}

static void EmMarkGo(cEmMark* em)
{
    int* data = em->instruction;

    switch (em->r_no[1]) {
    case 0:
        em->r_no[1] = 1;
    case 1: {
        Vec to;

        to.x = data[1];
        to.y = data[2];
        to.z = data[3];
        if (GetDistance(to, em->pos) > data[4] * data[4]) {
            Vec dir;

            PSVECSubtract(&to, &em->pos, &dir);
            NORMALIZE(dir);
            PSVECScale(&dir, &dir, data[4]);
            PSVECAdd(&em->pos, &dir, &em->pos);
        } else {
            em->pos = to;
            em->setNextInstruction();
        }
        break;
    }
    }
    em->standSpring();
}

static void EmMarkEnd(cEmMark* em)
{
}

void cEmMark::damageCheck()
{
    if (hp > 0 && dmg_info.flag) {
        int part;

        if (type >= 10) {
            setEffWall();
            dmg_info.clear();
            R22cHitMark(type, 0, dmg_info.yarare->hit_pos, true, time);
            return;
        }
        hp--;
        if (dmg_info.kind == WEP_BLAST || dmg_info.kind == WEP_HAND_GRE) {
            part = 5;
        } else if (type == 5 && dmg_info.yarare == &parts_yarare[3]) {
            part = 2;
        } else {
            part = dmg_info.yarare == &yarare;
        }
        if (hp <= 0) {
            setEff(true, part);
            R22cHitMark(type, part != 0, dmg_info.yarare->hit_pos, true, time);
            r_no[0] = 1;
            r_no[1] = 0;
            r_no[2] = 0;
            r_no[3] = 0;
        } else {
            setEff(false, part);
            R22cHitMark(type, part ? 3 : 2, dmg_info.yarare->hit_pos, false, time);
            ang.x -= PI / 7.0f;
            dmg_info.clear();
        }
    }
}

int cEmMark::setEff(bool down, int part)
{
    Vec snd_pos = pos;
    cEmMark* em;

    if (type != 3) {
        snd_pos.y += 1000.0f;
    } else {
        snd_pos.y -= 500.0f;
    }
    em = this;
    if (type == 3) {
        u8 eff = dmg_info.kind != WEP_SHOTGUN && dmg_info.kind != WEP_HAND_GRE ? 8 : 9;

        EstSet(this, -1, &pos, NULL, 0x33, eff, 0, 0, this, NULL);
        SndCall(6, 7, &snd_pos, 0, 0, NULL);
        be_flag &= ~BE_TRANS;
        return 1;
    }
    if (type == 2 || type == 4) {
        u8 eff = dmg_info.kind == WEP_SHOTGUN;

        EstSet(this, -1, &dmg_info.yarare->hit_pos, NULL, 0x33, eff, 0, 0, this, NULL);
        SndCall(6, 1, &snd_pos, 0, 0, NULL);
    } else if (part == 2) {
        modelInit(DataAdr(em->motion_data, 19), DataAdr(em->motion_data, 20));
        EstSet(this, -1, &pos, NULL, 0x33, 6, 0, 0, this, NULL);
        SndCall(6, 1, &snd_pos, 0, 0, NULL);
        PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 0, 6000.0f);
    } else if (part && type != 2) {
        headBomb();
    } else if (dmg_info.kind == WEP_HAND_GRE) {
        headBomb();
        if (type != 3) {
            PSVECAdd(&pos, &(Vec){ 0.0f, 1500.0f, 0.0f }, &dmg_info.yarare->hit_pos);
        } else {
            PSVECAdd(&pos, &(Vec){ 0.0f, -500.0f, 0.0f }, &dmg_info.yarare->hit_pos);
        }
    } else {
        u8 eff = dmg_info.kind == WEP_SHOTGUN;

        EstSet(this, -1, &dmg_info.yarare->hit_pos, NULL, 0x33, eff, 0, 0, this, NULL);
        SndCall(6, 1, &snd_pos, 0, 0, NULL);
    }
    return 1;
}

int cEmMark::setEffWall()
{
    setEffWallNormal();
    switch (type) {
    case 12:
        if (dmg_info.yarare == &parts_yarare[0]) {
            R22cHitEffect(R22C_EFF_TYPE_0);
        }
        break;
    case 13:
        if (dmg_info.yarare == &parts_yarare[0]) {
            R22cHitEffect(R22C_EFF_TYPE_1);
        } else if (dmg_info.yarare == &parts_yarare[1]) {
            R22cHitEffect(R22C_EFF_TYPE_2);
        } else if (dmg_info.yarare == &parts_yarare[2]) {
            R22cHitEffect(R22C_EFF_TYPE_3);
        }
        break;
    case 14:
        if (dmg_info.yarare == &parts_yarare[0]) {
            R22cHitEffect(R22C_EFF_TYPE_5);
        } else if (dmg_info.yarare == &parts_yarare[1]) {
            R22cHitEffect(R22C_EFF_TYPE_4);
        } else if (dmg_info.yarare == &parts_yarare[2]) {
            R22cHitEffect(R22C_EFF_TYPE_6);
        }
        break;
    case 15:
        if (dmg_info.yarare == &parts_yarare[0]) {
            R22cHitEffect(R22C_EFF_TYPE_5);
        } else if (dmg_info.yarare == &parts_yarare[1]) {
            R22cHitEffect(R22C_EFF_TYPE_4);
        }
        break;
    }
    return 1;
}

int cEmMark::setEffWallNormal()
{
    EspSetEatEffect(dmg_info.yarare->hit_pos, EmMark_wall_dir, EAT_EFFECT_TYPE_0, pG->wep_no);
    return 1;
}

/* Its head bursts: another model, by the weapon and the figure. */
void cEmMark::headBomb()
{
    cEmMark* em = this;
    u32 model;
    u32 tex;
    u8 eff;

    switch (dmg_info.kind) {
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_STRIKER:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_BLAST:
    default:
        switch (type) {
        case 0:
        default:
            model = DataAdr(em->motion_data, 7);
            tex = DataAdr(em->motion_data, 8);
            eff = 2;
            break;
        case 1:
            model = DataAdr(em->motion_data, 11);
            tex = DataAdr(em->motion_data, 12);
            eff = 3;
            break;
        case 2:
        case 3:
            model = DataAdr(em->motion_data, 7);
            tex = DataAdr(em->motion_data, 8);
            eff = 8;
            break;
        case 4:
            model = DataAdr(em->motion_data, 7);
            tex = DataAdr(em->motion_data, 8);
            eff = 3;
            break;
        case 5:
            model = DataAdr(em->motion_data, 17);
            tex = DataAdr(em->motion_data, 18);
            eff = 2;
            break;
        }
        break;
    case WEP_SHOTGUN:
    case WEP_HAND_GRE:
        switch (type) {
        case 0:
        default:
            model = DataAdr(em->motion_data, 7);
            tex = DataAdr(em->motion_data, 8);
            eff = 4;
            break;
        case 1:
            model = DataAdr(em->motion_data, 11);
            tex = DataAdr(em->motion_data, 12);
            eff = 5;
            break;
        case 2:
        case 3:
            model = DataAdr(em->motion_data, 7);
            tex = DataAdr(em->motion_data, 8);
            eff = 9;
            break;
        case 4:
            model = DataAdr(em->motion_data, 7);
            tex = DataAdr(em->motion_data, 8);
            eff = 5;
            break;
        case 5:
            model = DataAdr(em->motion_data, 17);
            tex = DataAdr(em->motion_data, 18);
            eff = 4;
            break;
        }
        break;
    }
    modelInit(model, tex);
    EstSet(this, -1, &pos, NULL, 0x33, eff, 0, 0, this, NULL);
    SndCall(6, 2, &pos, 0, 0, NULL);
}

void cEmMark::setNextInstruction()
{
    u32 size;

    switch (*instruction) {
    case MARK_STAND_UP:
    case MARK_FALL:
        size = sizeof(int);
        break;
    case MARK_WAIT:
        size = sizeof(int) * 2;
        break;
    case MARK_GO:
        size = sizeof(int) * 5;
        break;
    case MARK_END:
        size = 0;
        break;
    default:
        return;
    }
    instruction = (int*)(size + (u32)instruction);
    r_no[0] = *instruction;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

/* After a hit it swings back until it stands straight. */
void cEmMark::standSpring()
{
    if (ang.x < 0.0f) {
        if (ang.x < -RAD(9.0f)) {
            ang.x += RAD(9.0f);
        } else {
            ang.x = 0.0f;
        }
    }
}

void cEmMark::setDown()
{
    if (hp > 0 && !dmg_info.flag) {
        r_no[0] = 1;
        r_no[1] = 0;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

extern "C" void _prolog()
{
    EmInitFunc = EmMarkInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
