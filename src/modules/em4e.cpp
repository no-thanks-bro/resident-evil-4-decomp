#include "vu0vec.h"
#include "debug.h"
#include "angle.h"
#include "unit.h"
#include "vu0math.h"
#include "atari_info.h"
#include "global.h"
#include "em4e.h"
#include "light.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "esp_array.h"
#include "esp_call.h"
#include "espgen.h"
#include "est.h"
#include "libc.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "obj.h"
#include "obj08.h"
#include "pad.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sub.h"

/* The functions of this file in their order. */
void Em4eInit(cEm* em);
static void Em4eDamageCk(cEm4e* em);
static void Em4e_R0_Init(cEm4e* em);
static void Em4e_R0_Move(cEm4e* em);
static void Em4e_R1_02(cEm4e* em);
static void Em4e_R1_00(cEm4e* em);
static void Em4e_R1_01(cEm4e* em);
static void Em4eAimMove(cEm4e* em);
static void Em4e_R0_Damage(cEm4e* em);
static void Em4e_R1_Dm_00(cEm4e* em);
static void Em4e_R0_Die(cEm4e* em);
static void Em4e_R1_Die_00(cEm4e* em);
static bool Em4eGatlingShoot(cEm4e* em);
static void Em4eTracerSet(Vec pos, Vec vec);
static bool Em4eCannonShoot(cEm4e* em);
static bool Em4eSniperMove(cEm4e* em);

typedef void (*Em4eFunc)(cEm4e* em);

/* By r_no[0]. */
static Em4eFunc Em4e_R0_tbl[] = { Em4e_R0_Init, Em4e_R0_Move, Em4e_R0_Damage, Em4e_R0_Die };

/* By r_no[1]. */
static Em4eFunc Em4e_R1_tbl[] = { Em4e_R1_00, Em4e_R1_01, Em4e_R1_02 };

/* The same after a hit. */
static Em4eFunc Em4e_R1_Dm_tbl[] = { Em4e_R1_Dm_00 };

/* The same for its end. */
static Em4eFunc Em4e_R1_Die_tbl[] = { Em4e_R1_Die_00 };

static ATK_INFO Em4e_atk_gatling = { 100.0f, 8, 1000, 0, 10 };

static ATK_INFO Em4e_atk_cannon = { 250.0f, 8, 100, 0, 10 };

extern "C" void _prolog()
{
    EmInitFunc = Em4eInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em4eInit(cEm* em)
{
    em = EmMgr.cknew<cEm4e>(em);
    em->field_0x3b4 = 1;
}

static void Em4eDamageCk(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;
    int damage = 0;
    YARARE_INFO* yarare;
    u8 near;

    if (em->r_no[0] == 3) {
        return;
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    yarare = em->dmg_info.yarare;
    near = 0;
    if (yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == 0x10) {
        em->dmg_info.time = 17;
    }
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (em->dmg_info.kind == 0xF) {
        damage /= 10;
    }
    if (em->dmg_info.kind == 0xD) {
        damage *= 10;
    }
    LifeDownSet(em, damage, 0);
    u32 blood_est[2] = { 0x35, 0x36 };

    EmDmBloodSet2(em, blood_est[em->field_0x11d], 5, 0, 0, 0);
    if (em->dmg_info.kind == 0xF) {
        RoomSeCall(29, &em->pos, 0, 0, NULL);
    }
    if (em->hp <= 0) {
        if (!(em->field_0x4ac & 0x10)) {
            EffectEspgenDelete(0, 0, em);
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            EmSetDie(em);
        } else {
            em->field_0x4ac &= ~1;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    } else {
        u32 est[2] = { 0x35, 0x36 };

        if (em->hp < wk->max_hp / 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, est[em->field_0x11d], 6, 0, 0, em, NULL);
            wk->max_hp = 0;
        }
    }
}

void cEm4e::move()
{
    if (r_no[0] == 0) {
        field_0x4ac = 0;
        Em4e_R0_tbl[r_no[0]](this);
        return;
    }
    if (field_0x11d == 1) {
        CannonBomb();
    }
    if (field_0x4ac & 1) {
        Em4eDamageCk(this);
    }
    if (hp <= 0 && !(field_0x4ac & 0x10)) {
        Em4e_R1_Die_tbl[r_no[1]](this);
        return;
    }
    if ((field_0x4ac & 0x20) && field_0x11d == 0) {
        Em4eSniperMove(this);
        return;
    }
    Em4e_R1_tbl[r_no[1]](this);
    atari_info.move();
}

static void Em4e_R0_Init(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;
    u32 mdl[2] = { DataAdr(em->field_0x480, 4), DataAdr(em->field_0x480, 6) };
    u32 tex[2] = { DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 7) };

    if (em->modelInit(mdl[em->field_0x11d], tex[em->field_0x11d]) == NULL) {
        LogErr(0, 0, "em4e() ModelInit failed.");
        em->r_no[0] = 0xFF;
        return;
    }
    if (em->field_0x4bd == 1) {
        Vec zero = { 0.0f, 0.0f, 0.0f };

        em->getPartsPtr(1)->sca = em->getPartsPtr(2)->sca = zero;
        if (em->field_0x11d == 0) {
            em->getPartsPtr(8)->sca = zero;
        }
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 3000.0f }, 4);
    em->atari_info.init(0.0f, 1000.0f, 0.0f, 600.0f, 600.0f, 600.0f, 1000.0f, 0, 0x2000, 10);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    em->atari_info.offSca();
    if (em->field_0x11d == 0) {
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 1200.0f, 1700.0f, 1300.0f, 5, 1);
        YarareAddCube(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 1200.0f, 2400.0f, 900.0f, 5, 1);
        YarareAddCube(em, &wk->yarare[1], 0.0f, -400.0f, 600.0f, 600.0f, 2600.0f, 600.0f, 6, 1);
    } else {
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 1100.0f, 1000.0f, 1600.0f, 5, 1);
        YarareAddCube(em, &wk->yarare[0], 0.0f, 0.0f, -200.0f, 800.0f, 2600.0f, 1300.0f, 5, 1);
    }
    EspDataLoad(DataAdr(em->field_0x480, 10), 0x35, ESP_DATALOAD_FLG_0);
    EspDataLoad(DataAdr(em->field_0x480, 11), 0x36, ESP_DATALOAD_FLG_0);
    wk->se = 0;
    wk->base_pos = em->pos;
    em->setStatus(EM_STATUS_5);
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    {
        void* mot[4] = { EmMotion(em, 13), EmMotion(em, 18), EmMotion(em, 12), EmMotion(em, 17) };

        MotionSetCore(em, &em->motion, mot[em->field_0x4bd * 2 + em->field_0x11d], NULL, 0, 5, 0);
    }
    MotionMove(em, NULL);
    Em4e_R0_Move(em);
    wk->max_hp = em->hp;
    wk->motion = -1;
    wk->shot_time = 150;
    wk->wait_time = 150;
    wk->shot_se = 9;
}

static void Em4e_R0_Move(cEm4e* em)
{
    Em4e_R1_tbl[em->r_no[1]](em);
}

/* The motion of setMotionNo(). */
static void Em4e_R1_02(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;

    if (em->r_no[0] == 3) {
        return;
    }
    if (wk->motion == -1) {
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    switch (em->r_no[2]) {
    default:
    case 0:
        MotionSetCore(em, &em->motion, (void*)wk->motion, NULL, 0, 0x11, 0);
        em->r_no[2]++;
        if (wk->is_voice == 0) {
            u32 se[2] = { 8, 6 };

            if (!(em->field_0x4ac & 1)) {
                wk->is_voice_stop = 1;
            }
            wk->voice = SndCall(6, se[em->field_0x4bd], &em->pos, 0, 0, NULL);
            wk->is_voice = 1;
        }
    case 1:
        if (wk->is_voice_stop == 1 && (em->field_0x4ac & 1)) {
            SndStop(wk->voice, 0);
            wk->is_voice_stop = 0;
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            SndCall(6, 7, &em->pos, 0, 0, NULL);
        }
        break;
    }
}

/* Aims and waits. */
static void Em4e_R1_00(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;
    void* mot[2] = { EmMotion(em, 12), EmMotion(em, 17) };
    void* mot2[2] = { EmMotion(em, 14), EmMotion(em, 19) };

    wk->target = em->getMyTarget();
    switch (em->r_no[2]) {
    default:
        em->r_no[2] = 0;
    case 0:
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        wk->is_voice = 1;
        MotionSetCore(em, &em->motion, mot[em->field_0x11d], NULL, 0, 5, 0);
        em->r_no[2]++;
        if (wk->is_delay) {
            em->r_no[3] = 0;
            wk->is_delay = 0;
        } else {
            em->r_no[3] = wk->wait_time;
        }
    case 1:
        if (em->r_no[3] == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            Em4eAimMove(em);
            em->r_no[3]--;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, mot2[em->field_0x11d], NULL, 0, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (em->r_no[2] != 3) {
        MotionMove(em, NULL);
    }
    PosToPos(&em->pos, &wk->base_pos, &em->pos, 0.01f);
}

/* Fires. */
static void Em4e_R1_01(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;

    wk->target = em->getMyTarget();
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 1 && wk->shell) {
            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 0, 5, 0);
            MotionMove(em, NULL);
            return;
        }
        em->r_no[2]++;
        em->r_no[3] = 32;
        if (em->field_0x11d == 0) {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 0, 5, 0);
            if (wk->is_se == 0) {
                wk->is_se = 1;
                wk->se = SndCall(6, 36, &em->pos, 0, 0, NULL);
            }
        } else {
            int frame;

            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 0, 1, 0);
            frame = *(u16*)EmMotion(em, 20) & 0x3FFF;
            if (frame > wk->shot_time) {
                em->r_no[3] = 0;
            } else {
                em->r_no[3] = wk->shot_time - frame;
            }
            em->r_no[3] += 8 + (Rnd() & 0xF);
        }
    case 1:
        Em4eAimMove(em);
        if (em->r_no[3] == 0) {
            if (em->field_0x11d == 0) {
                em->r_no[2]++;
                em->r_no[3] = wk->shot_time - 32 - (*(u16*)EmMotion(em, 16) & 0x3FFF);
                wk->shot_count = 0;
            } else {
                em->r_no[2] += 2;
                MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 0, 1, 0);
                Em4eCannonShoot(em);
                wk->is_shell = 1;
            }
        } else {
            em->r_no[3]--;
            MotionMove(em, NULL);
        }
        break;
    case 2:
        Em4eAimMove(em);
        if (wk->shot_count == 2) {
            Em4eGatlingShoot(em);
            wk->shot_count = 0;
        } else {
            wk->shot_count++;
        }
        if (em->r_no[3] == 0) {
            if (em->field_0x11d == 0) {
                MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 0, 1, 0);
                em->r_no[2]++;
            }
        } else {
            em->r_no[3]--;
            MotionMove(em, NULL);
        }
        break;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            if (em->field_0x11d == 0) {
                SndStop(wk->se, 0);
                wk->is_se = 0;
            }
        }
        break;
    }
    return;
}

/* Turns the gun to the target. */
static void Em4eAimMove(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    Vec d;
    float ang;
    float rate;
    float dist;
    float min[2] = { -50.0f, -80.0f };
    float max[2] = { 16.0f, 22.0f };

    wk->target = em->getMyTarget();
    if (wk->turn_time) {
        parts = em->getPartsPtr(4);
        parts->ang.y = LIMIT_ANGLE(parts->ang.y + wk->turn_y);
        parts = em->getPartsPtr(5);
        pos = wk->target->pos;
        if (wk->is_snipe_pos == 0) {
            pos.y += 1400.0f;
        }
        PSVECSubtract(&pos, &parts->world, &d);
        dist = SQRTF(d.x * d.x + d.z * d.z);
        ang = -Vu0Atan2f(d.y, dist);
        parts->ang.x = parts->ang.x * 0.9f + ang * 0.1f;
        if (parts->ang.x > max[em->field_0x11d] * PI / 180.0f) {
            parts->ang.x = max[em->field_0x11d] * PI / 180.0f;
        }
        if (parts->ang.x < min[em->field_0x11d] * PI / 180.0f) {
            parts->ang.x = min[em->field_0x11d] * PI / 180.0f;
        }
        wk->turn_time--;
        return;
    }
    dist = SQRTF(SQ_DIST_XZ(&em->pos, &wk->target->pos));
    if (dist < 5000.0f) {
        dist = 5000.0f;
    }
    rate = dist * (1.0f / 5000.0f);
    ang = 1.0f / rate * RAD(1.125f);
    parts = em->getPartsPtr(4);
    ang = Muku(&em->pos, &wk->target->pos, LIMIT_ANGLE(parts->ang.y + em->ang.y), ang);
    parts->ang.y += ang;
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
    pos = wk->target->pos;
    if (wk->is_snipe_pos == 0) {
        pos.y += 1400.0f;
    }
    parts = em->getPartsPtr(5);
    PSVECSubtract(&pos, &parts->world, &d);
    dist = SQRTF(d.x * d.x + d.z * d.z);
    ang = -Vu0Atan2f(d.y, dist);
    parts->ang.x = parts->ang.x * 0.9f + ang * 0.1f;
    if (parts->ang.x > max[em->field_0x11d] * PI / 180.0f) {
        parts->ang.x = max[em->field_0x11d] * PI / 180.0f;
    }
    if (parts->ang.x < min[em->field_0x11d] * PI / 180.0f) {
        parts->ang.x = min[em->field_0x11d] * PI / 180.0f;
    }
}

static void Em4e_R0_Damage(cEm4e* em)
{
    Em4e_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em4e_R1_Dm_00(cEm4e* em)
{
}

static void Em4e_R0_Die(cEm4e* em)
{
    em->motion.state &= ~0x2000000;
    Em4e_R1_Die_tbl[em->r_no[1]](em);
}

void cEm4e::setBreak()
{
    if (r_no[0] == 3) {
        return;
    }
    hp = 0;
    EmSetDie(this);
    r_no[0] = 3;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
    return;
}

static void Em4e_R1_Die_00(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;
    u32 est[2] = { 0x35, 0x36 };

    switch (em->r_no[2]) {
    case 0:
        EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, est[em->field_0x11d], 4, 0, 0, NULL, NULL);
        SndStop(wk->se, 0);
        SndCall(6, 19, &em->pos, 0, 0, NULL);
        em->be_flag &= ~2;
        em->atari_info.off();
        em->r_no[2]++;
    case 1:
        break;
    }
}

/* The shell of the cannon hits something. */
void cEm4e::CannonBomb()
{
    EM4E_WORK* wk = &this->wk;

    if (wk->is_shell) {
        if (!wk->shell->isAlive()) {
            Vec pos;

            EffectEspgenDelete(0, 0, wk->shell);
            wk->is_shell = 0;
            EstSet(NULL, 0xFFFFFFFF, &wk->shell_pos, NULL, 0x36, 1, 0, 0, NULL, NULL);
            SndStop(wk->shell_se, 0);
            SndCall(6, 5, &wk->shell_pos, 0, 0, NULL);
            STA_ON(STATUS_FLAG_08);
            pos = wk->shell_pos;
            pos.y += 800.0f;
            PlWepHitCheck2(NULL, &pos, &pos, 0x12, 3, 5000.0f);
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = wk->shell_pos;
            pG->sound_kind = 1;
            wk->shell = NULL;
        } else if (wk->shell) {
            wk->shell_pos = wk->shell->pos;
        }
    }
    return;
}

/* One shot of the gatling gun. */
static bool Em4eGatlingShoot(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos0;
    Vec pos1;
    ATK_INFO atk;
    YARARE_INFO* hit = NULL;
    Vec hit_pos;
    Vec norm;
    u32 attr;

    if (em->field_0x11d == 0) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x35, 0, 1, 0, NULL, NULL);
    }
    SndCall(6, wk->shot_se, &em->pos, 0, 0, NULL);
    pos0.x = 0.0f;
    pos0.y = 375.0f;
    pos0.z = 5000.0f;
    pos1.x = fRand1_1() * 1000.0f;
    pos1.y = fRand1_1() * 1000.0f;
    pos1.z = 50000.0f;
    parts = em->getPartsPtr(5);
    PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
    PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
    PlWepHitCheck2(NULL, &pos0, &pos1, 0xC, 3, 6000.0f);
    hit = EmAtkLineHitCk(&pos0, &pos1, &hit_pos, &norm, &attr);
    if (wk->field_0x670) {
        wk->field_0x670--;
    } else {
        wk->field_0x670 = 6;
    }
    if (hit == NULL) {
        Vec d;
        Vec vec;
        Vec ang = { 0.0f, 0.0f, 0.0f };
        float len;

        len = SQRTF(norm.x * norm.x + norm.z * norm.z);
        ang.x = -Vu0Atan2f(norm.y, len);
        ang.y = Vu0Atan2f(norm.x, norm.z);
        PSVECScale(&norm, &d, 30.0f);
        PSVECAdd(&hit_pos, &d, &hit_pos);
        EstSet(NULL, 0xFFFFFFFF, &hit_pos, &ang, 0x35, 1, 0, 0, NULL, NULL);
        PSVECSubtract(&hit_pos, &pos0, &vec);
        Em4eTracerSet(pos0, vec);
        SndCall(6, 10, &hit_pos, 0, 0, NULL);
    }
    if (hit) {
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        SndCall(6, 21, &wk->target->pos, 0, 0, NULL);
        QuakeExec(0, 0, 5, 22.0f, 2);
        EmPlBloodSet2(em, &em->pos, 1, 0x35, 2);
        atk = Em4e_atk_gatling;
        EmAtkSetDamagePL(hit, &atk, &pos0, &pos1);
        return true;
    }
    return false;
}

/* The light of a shot on its way. */
static void Em4eTracerSet(Vec pos, Vec vec)
{
    cEsp* esp;

    if (EspEstSetSelect(0x35, 3, 0, &esp, 0)) {
        esp->pos = pos;
        esp->speed = vec;
        VECNormalize(&esp->speed, &esp->speed);
        PSVECScale(&esp->speed, &esp->speed, 3000.0f);
        if (STA_CK(STATUS_FLAG_46)) {
            esp->core.field_0x00 |= 1;
        }
        esp->flag2 |= 0x40;
    }
}

void cEm4e::setMotionNo(u32 no)
{
    EM4E_WORK* wk = &this->wk;

    if (r_no[0] == 3) {
        return;
    }
    wk->motion = no;
    if (wk->motion != -1) {
        r_no[0] = 1;
        r_no[1] = 2;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm4e::setDelay(u32 shot, u32 wait)
{
    EM4E_WORK* wk = &this->wk;

    wk->shot_time = shot;
    wk->wait_time = wait;
    wk->is_delay = 1;
    r_no[3] = 0;
}

/* One shell of the cannon. */
static bool Em4eCannonShoot(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos0;
    Vec pos1;
    Vec spd;
    Vec ang;
    float x;

    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x36, 0, 0, 0, em, NULL);
    SndCall(6, 4, &em->pos, 0, 0, NULL);
    pos0.x = 0.0f;
    pos0.y = 375.0f;
    pos0.z = 5000.0f;
    x = fRand1_1() * 1000.0f + 2000.0f;
    if (Rnd() & 1) {
        x = -x;
    }
    pos1.x = x;
    pos1.y = -fRand1_1() * 3000.0f - 2000.0f;
    pos1.z = 50000.0f;
    parts = em->getPartsPtr(5);
    PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
    PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
    ang = parts->ang;
    wk->shell = SetObj08(em, DataAdr(pG->field_0x50, 8), DataAdr(pG->field_0x50, 9), &pos0, &ang, 0xC0000000, &Em4e_atk_cannon);
    if (wk->shell == NULL) {
        return false;
    }
    {
        float len;

        spd = pos1;
        spd.x -= pos0.x;
        spd.y -= pos0.y;
        spd.z -= pos0.z;
        len = sqrtf(spd.x * spd.x + spd.y * spd.y + spd.z * spd.z);
        spd.x = spd.x / len * 1000.0f;
        spd.y = spd.y / len * 1000.0f;
        spd.z = spd.z / len * 1000.0f;
        SetObj08Spd(wk->shell, &spd, 0.0f, 100.0f, 300);
    }
    wk->shell_se = RoomSeCall(26, &wk->shell->pos, 0, 0, wk->shell);
    EstSet(wk->shell, 0xFFFFFFFF, NULL, NULL, 0x36, 7, 0, 0, wk->shell, NULL);
    return false;
}

/* Aims and fires all the time. */
static bool Em4eSniperMove(cEm4e* em)
{
    EM4E_WORK* wk = &em->wk;

    wk->target = em->getMyTarget();
    Em4eAimMove(em);
    if (em->field_0x11d == 0) {
        if (wk->shot_count == 2) {
            Em4eGatlingShoot(em);
            wk->shot_count = 0;
        } else {
            wk->shot_count++;
        }
    }
    MotionMove(em, NULL);
    return true;
}

void cEm4e::SniperModeStart(tagVec* pos)
{
    cEm4e* em = this;
    EM4E_WORK* wk = &this->wk;

    if (hp == 0) {
        return;
    }
    if (!(field_0x4ac & 0x20)) {
        field_0x4ac |= 0x20;
        if (field_0x11d == 0) {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 0, 5, 0);
        }
        if (field_0x11d == 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 0, 1, 0);
        }
        if (wk->is_se == 0) {
            wk->is_se = 1;
            wk->se = SndCall(6, 36, &this->pos, 0, 0, NULL);
        }
        wk->shot_count = 0;
    }
}

void cEm4e::SniperModeEnd()
{
    EM4E_WORK* wk = &this->wk;

    if (hp == 0) {
        return;
    }
    field_0x4ac &= ~0x20;
    SndStop(wk->se, 0);
    r_no[0] = 1;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

/* Turns to the place at once. */
void cEm4e::setTurnRound(tagVec* pos)
{
    cParts* parts;
    float ang;
    float len;
    Vec d;

    parts = getPartsPtr(4);
    ang = Muku(&this->pos, pos, LIMIT_ANGLE(parts->ang.y + this->ang.y), PI);
    parts->ang.y += ang;
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
    parts = getPartsPtr(5);
    PSVECSubtract(pos, &parts->world, &d);
    len = SQRTF(d.x * d.x + d.z * d.z);
    ang = -Vu0Atan2f(d.y, len);
    parts->ang.x = ang;
    if (field_0x11d == 0) {
        if (parts->ang.x > 16.0f * PI / 180.0f) {
            parts->ang.x = 16.0f * PI / 180.0f;
        }
        if (parts->ang.x < -50.0f * PI / 180.0f) {
            parts->ang.x = -50.0f * PI / 180.0f;
        }
    } else {
        if (parts->ang.x > 22.0f * PI / 180.0f) {
            parts->ang.x = 22.0f * PI / 180.0f;
        }
        if (parts->ang.x < -80.0f * PI / 180.0f) {
            parts->ang.x = -80.0f * PI / 180.0f;
        }
    }
}

/* Aims at a place, or without one at the player; `time` = how long it turns there. */
void cEm4e::SetSnipePos(tagVec* pos, u32 time)
{
    EM4E_WORK* wk = &this->wk;

    if (hp == 0) {
        return;
    }
    if (pos) {
        wk->is_snipe_pos = 1;
        wk->snipe_pos = *(Vec*)pos;
    } else {
        wk->is_snipe_pos = 0;
        wk->snipe_pos = pPL->pos;
    }
    if (time == 0) {
        setTurnRound(&wk->snipe_pos);
    } else {
        cParts* parts;
        float ang_x;
        float len;
        float ang_y;
        float add_x;
        Vec d = { 0.0f, 0.0f, 0.0f };

        wk->turn_time = time;
        parts = getPartsPtr(4);
        ang_y = Muku(&this->pos, &wk->snipe_pos, LIMIT_ANGLE(parts->ang.y + this->ang.y), PI);
        parts = getPartsPtr(5);
        PSVECSubtract(&this->pos, &parts->world, &d);
        len = SQRTF(d.x * d.x + d.z * d.z);
        ang_x = -Vu0Atan2f(d.y, len);
        add_x = LIMIT_ANGLE(ang_x - d.x);
        wk->turn_x = add_x / time;
        wk->turn_y = ang_y / time;
    }
}

cEm* cEm4e::getMyTarget()
{
    EM4E_WORK* wk = &this->wk;

    if (wk->is_snipe_pos == 0) {
        return pPL;
    }
    return (cEm*)wk->snipe_em;
}

void cEm4e::setGatlingSound(int type)
{
    EM4E_WORK* wk = &this->wk;

    if (field_0x11d == 0) {
        if (type) {
            wk->shot_se = 13;
        } else {
            wk->shot_se = 9;
        }
    }
}

cEm4e::~cEm4e()
{
    EM4E_WORK* wk = &this->wk;

    if (wk->shell && wk->shell->id == 8) {
        ObjMgr.destroy(wk->shell);
    }
}
