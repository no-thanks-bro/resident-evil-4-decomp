/* A large farm animal: it stands about and kicks when it is hurt; things can stand on its back. A cow fits, but no
   text names it. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em26.h"
#include "at_check.h"
#include "atari.h"
#include "camera.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "est.h"
#include "geometry.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "pad.h"
#include "player.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sub.h"

/* The functions of this file in their order; Em26_R1_01 = the state r_no[1] 1. */
void Em26Init(cEm* em);
static void Em26DamageCk(cEm26* em);
static void Em26_R0_Init(cEm26* em);
static void Em26_R0_Move(cEm26* em);
static void Em26_R1_00(cEm26* em);
static void Em26_R1_01(cEm26* em);
static void Em26_R0_Damage(cEm26* em);
static void Em26_R1_Dm_00(cEm26* em);
static void Em26_R0_Die(cEm26* em);
static void Em26_R1_Die_00(cEm26* em);
static void Em26SatMove(cEm26* em);
static void Em26VoiceMove(cEm26* em);
static bool Em26AtkHitCk(cEm26* em);

typedef void (*Em26Func)(cEm26* em);

/* By r_no[0]. */
static Em26Func Em26_R0_tbl[] = { Em26_R0_Init, Em26_R0_Move, Em26_R0_Damage, Em26_R0_Die };

/* By r_no[1]. */
static Em26Func Em26_R1_tbl[] = { Em26_R1_00, Em26_R1_01 };

/* The same after a hit. */
static Em26Func Em26_R1_Dm_tbl[] = { Em26_R1_Dm_00 };

/* The same for its death. */
static Em26Func Em26_R1_Die_tbl[] = { Em26_R1_Die_00 };

static s16 Em26_parts_tbl[] = {
      0,   1,   2,   3,   4,   5,  10,  11,  12,  13,   6,   7,   8,   9,  14,  19,
     20,  21,  22,  15,  16,  17,  18,  23,  24,  25,  26,  27,  28,  29,  30,
};

/* Its kick. */
static ATK_INFO Em26_atk = { 600.0f, 8, 300, 4, 10 };

/* It moves only when a ball of this size around it is in the picture. */
static float Em26_view_rad = 1000.0f;

extern "C" void _prolog()
{
    EmInitFunc = Em26Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em26Init(cEm* em)
{
    em = EmMgr.cknew<cEm26>(em);
    em->motion.state |= 0x2200000;
    em->no_sca_fix = 1;
}

static void Em26DamageCk(cEm26* em)
{
    EM26_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    u32 near;
    int damage;

    if (em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            em->hp = 0;
            EmSetDie(em);
            wk->flag |= 0x20;
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        yarare = em->dmg_info.yarare;
        near = 0;
        if (yarare->dist2 < 36000000.0f) {
            near = 1;
        }
        if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
            return;
        }
        em->dmg_info.time = 1;
        if (em->dmg_info.kind == WEP_KNIFE) {
            em->dmg_info.time = 0x11;
        }
        damage = 100;
        if (em->dmg_info.kind < WEP_NUM) {
            damage = GetWepDmVal(em, em->dmg_info.kind, near);
        }
        LifeDownSet(em, damage, 0);
        wk->damage += damage;
        switch (em->dmg_info.kind) {
        case WEP_KNIFE:
            EmDmBloodSet2(em, 0x1E, 6, 0, 0, 0);
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_MACHINEGUN:
            EmDmBloodSet2(em, 0x1E, 5, 0, 0, 0);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                CAMERA* camera = &pG->camera;
                cParts* parts = em->getPartsPtr(0);

                if (SQ_DIST(&camera->pos, &parts->world) < 4000000.0f) {
                    EmDmBloodSet2(em, 0x1E, 7, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x1E, 1, 0, 0, 0);
                }
            } else {
                EmDmBloodSet2(em, 0x1E, 0, 0, 0, 0);
            }
            break;
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_VP70:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_ADA_RUGER:
        case WEP_ADA_HK_SNIPER:
        case WEP_WESKER_RUGER:
            EmDmBloodSet2(em, 0x1E, 0, 0, 0, 0);
            break;
        case WEP_KLAUSER_BLADE:
        default:
            EmDmBloodSet2(em, 0x1E, 1, 0, 0, 0);
            break;
        }
        SndCall(8, 10, &em->pos, em->id, 0, em);
        if (em->hp <= 0) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (yarare->parts_no == 5 || yarare->parts_no == 0x18 || Rnd() % 5 == 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

void cEm26::move()
{
    EM26_WORK* w = &wk;

    if (r_no[0]) {
        Em26DamageCk(this);
    }
    w->flag &= ~0xF;
    if (r_no[0]) {
        getPartsPtr(1)->sca.x = 1.0f;
        getPartsPtr(2)->sca.x = 1.0f;
    }
    if (r_no[0] && (motion.state & 0x2000000)) {
        tagGEOM_HEXAHEDRON* view = CameraViewFrustumPtr(&pG->camera);
        tagGEOM_SPHERE sphere;

        sphere.pos = pos;
        sphere.pos.y += Em26_view_rad;
        sphere.radius = Em26_view_rad;
        if (!collision_sphere_hexahedron(&sphere, view)) {
            return;
        }
    }
    Em26_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    partsWorldCalc();
    EmAtCheck(this);
    atari_info.move();
    SatMgr.check(this, 0);
}

static void Em26_R0_Init(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    switch (em->type) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 6)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    em->setStatus(EM_STATUS_B);
    em->parts_tbl = (s32)Em26_parts_tbl;
    if (Rnd() & 1) {
        wk->flag |= 0x10;
    } else {
        wk->flag &= ~0x10;
    }
    em->light_info.init2(0, 3, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 2);
    em->setTarget(5, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, 750.0f, 650.0f, 350.0f, 1250.0f, 1250.0f, 750.0f, 0, 2, 0);
    em->setStatus(EM_STATUS_3);
    em->setStatus(EM_STATUS_1);
    em->atari_info.flag &= ~0x100;
    em->atari_info.flag |= 8;
    YarareInit(em, 0.0f, -150.0f, -150.0f, 500.0f, 1200.0f, 2, 5);
    YarareAdd(em, &wk->yarare[0], 0.0f, -50.0f, -100.0f, 300.0f, 350.0f, 5, 5);
    YarareAdd(em, &wk->yarare[1], 0.0f, 0.0f, -200.0f, 100.0f, 200.0f, 24, 5);
    EspDataLoad(DataAdr(em->motion_data, 7), 0x1E, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->voice = 0;
    wk->voice_timer = Rnd() % 60 + 30;
    wk->eff_timer = Rnd() % 20 + 10;
    wk->ctrl11 = GetCtrlCtrl11();
    wk->ctrl12 = GetCtrlCtrl12();
    wk->sat = NULL;
    wk->home = em->pos;
    em->setStatus(EM_STATUS_5);
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    if (wk->flag & 0x10) {
        MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 0, 0x41, 0);
    } else {
        MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 0, 1, 0);
    }
    MotionMove(em, NULL);
    Em26_R0_Move(em);
}

static void Em26_R0_Move(cEm26* em)
{
    Em26_R1_tbl[em->r_no[1]](em);
}

/* It stands about. When it is hurt it kicks at the player who comes near its back. */
static void Em26_R1_00(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x10) {
            MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 0, 0x45, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 0, 5, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL) && !(Rnd() & 3)) {
            em->r_no[2]++;
        } else {
            Em26VoiceMove(em);
        }
        break;
    case 2:
        if (wk->flag & 0x10) {
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 0, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 0, 1, 0);
        }
        SndStop(wk->voice, 0);
        wk->voice = SndCall(8, 4, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    }
    PosToPos(&em->pos, &wk->home, &em->pos, 0.01f);
    if (wk->eff_timer) {
        wk->eff_timer--;
    } else {
        wk->eff_timer = Rnd() % 30 + 90;
        EstSet(em, -1, NULL, NULL, 0x1E, 3, 0, 0, em, NULL);
    }
    if (em->hp < em->max_hp / 2) {
        cParts* parts = em->getPartsPtr(4);

        if (SQ_DIST_XZ(&parts->world, &pPL->pos) < 1000000.0f && ABSF(em->pos.y - pPL->pos.y) < 500.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

/* Kicks to the side where the player stands. */
static void Em26_R1_01(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0: {
        float ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
        u32 attr = wk->flag & 0x10 ? 0x41 : 1;

        if (ang < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 14), EmMotion(em, 22), 0, attr, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 23), 0, attr, 0);
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    }
    case 1:
        if (em->motion.seq_frame >= 8.0f && em->motion.seq_frame <= 15.0f) {
            Em26AtkHitCk(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (wk->eff_timer) {
        wk->eff_timer--;
    } else {
        wk->eff_timer = Rnd() % 20 + 10;
        EstSet(em, -1, NULL, NULL, 0x1E, 3, 0, 0, em, NULL);
    }
}

static void Em26_R0_Damage(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em26_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em26_R1_Dm_00(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0: {
        YARARE_INFO* yarare = em->dmg_info.yarare;
        u32 attr = 1;
        u32 type;

        SndStop(wk->voice, 0);
        wk->voice = SndCall(8, 8, &em->pos, em->id, 0, em);
        type = 0;
        if (yarare->parts_no == 5) {
            type = 1;
        }
        if (yarare->parts_no == 0x18) {
            type = 2;
        }
        if (wk->flag & 0x10) {
            attr = 0x41;
        }
        switch (type) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, attr, 0);
            break;
        case 1:
            if (Rnd() & 1) {
                MotionSetCore(em, &em->motion, EmMotion(em, 11), NULL, 0, attr, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 0, attr, 0);
            }
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 0, attr, 0);
            break;
        }
        em->r_no[2]++;
    }
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em26_R0_Die(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    em->motion.state &= ~0x2000000;
    wk->flag |= 8;
    Em26_R1_Die_tbl[em->r_no[1]](em);
}

static void Em26_R1_Die_00(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0: {
        void* seq;
        u32 attr;
        u8 no;

        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        EmSetDie(em);
        no = em->list_no % 5;
        switch (no) {
        case 0:
        default:
            seq = EmMotion(em, 17);
            break;
        case 1:
            seq = EmMotion(em, 18);
            break;
        case 2:
            seq = EmMotion(em, 19);
            break;
        case 3:
            seq = EmMotion(em, 20);
            break;
        case 4:
            seq = EmMotion(em, 21);
            break;
        }
        attr = wk->flag & 0x10 ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 13), seq, 0, attr, 0);
        em->atari_info.flag &= ~0x200;
        SndStop(wk->voice, 0);
        wk->voice = SndCall(8, 8, &em->pos, em->id, 0, em);
        EstSet(em, -1, NULL, NULL, 0x1E, 2, 0, 0, em, NULL);
        em->r_no[2]++;
    }
    case 1:
        if (wk->flag & 0x20) {
            for (cModelInfo* info = em->model_info; info; info = info->next_info) {
                if (info->color.r > 0x20) {
                    info->color.r -= 0x20;
                }
                info->color.g = info->color.r;
                info->color.b = info->color.r;
            }
        }
        if (MotionMove(em, NULL)) {
            EstSet(NULL, -1, &em->getPartsPtr(2)->world, &em->ang, 0x1E, 4, 0, 0, NULL, NULL);
            em->r_no[2]++;
        }
        break;
    }
}

/* A floor on its back that goes with it. */
static void Em26SatMove(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    if (wk->sat) {
        wk->sat->flag &= ~4;
    }
    if (em->hp > 0) {
        if (wk->sat == NULL) {
            Vec v[4];

            v[0].x = -400.0f;
            v[0].y = 0.0f;
            v[0].z = 2000.0f;
            v[1].x = -400.0f;
            v[1].y = 0.0f;
            v[1].z = -500.0f;
            v[2].x = 400.0f;
            v[2].y = 0.0f;
            v[2].z = -500.0f;
            v[3].x = 400.0f;
            v[3].y = 0.0f;
            v[3].z = 2000.0f;
            wk->sat = SatMgr.create(&em->pos, &em->ang, v, 2000.0f, 0x40, 0);
        } else {
            wk->sat->flag |= 4;
            wk->sat->setCoord(em->pos, em->ang);
        }
    }
}

static void Em26VoiceMove(cEm26* em)
{
    EM26_WORK* wk = &em->wk;

    if (wk->voice_timer) {
        wk->voice_timer--;
    } else {
        wk->voice_timer = Rnd() % 60 + 30;
        SndStop(wk->voice, 0);
        wk->voice = SndCall(8, 6, &em->pos, em->id, 0, em);
    }
}

static bool Em26AtkHitCk(cEm26* em)
{
    EM26_WORK* wk = &em->wk;
    ATK_INFO* atk;
    cParts* parts;
    int hit;

    if (wk->atk_hit) {
        return false;
    }
    atk = &Em26_atk;
    parts = em->getPartsPtr(4);
    hit = EmAtkHitCk(atk, &parts->world, &parts->old_world, 0);
    if (hit) {
        if (hit & 1) {
            EmPlBloodSet2(em, &parts->old_world, 1, 0x1E, 8);
            wk->atk_hit = 1;
        }
        QuakeExec(0, 0, 5, 22.0f, 2);
        SndCall(1, 0xF, &pPL->getPartsPtr(0)->world, 0, 0, pPL);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        return true;
    }
    return false;
}
