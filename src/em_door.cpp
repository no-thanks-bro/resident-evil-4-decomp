#include "new.h"
#include "em_door.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "atari.h"
#include "dmg.h"
#include "em_atck.h"
#include "em_rack.h"
#include "em_wep.h"
#include "espgen42.h"
#include "est.h"
#include "flag.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "obj12.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

/* The kinds of door (type): 2 and 3 fly open when something breaks them, 4 is one large board,
   the others fall to pieces. */

static void checkDamage(cEmDoor* em);
static void checkDamageIron(cEmDoor* em);
static void checkDamageBoard(cEmDoor* em);
static void checkDamageFence(cEmDoor* em);
static void breakLock(cEmDoor* em, u32 at_once);
static void breakLockBack(cEmDoor* em, u32 at_once);
static void breakChain(cEmDoor* em, u32 no);
static void breakBoard(cEmDoor* em);
static void blowOff(cEmDoor* em, Vec* pos);
static int isBroken(cEmDoor* em);
static void r0_init(cEmDoor* em);
static void r0_move(cEmDoor* em);
static void r1_stand(cEmDoor* em);
static void r1_open(cEmDoor* em);
static void r1_openMotion(cEmDoor* em);
static void r1_down(cEmDoor* em);
static void r1_downed(cEmDoor* em);
static void r1_close(cEmDoor* em);
static void r1_broken(cEmDoor* em);
static void r1_shock(cEmDoor* em);
static void r1_openLock(cEmDoor* em);
static void r1_closeLock(cEmDoor* em);
static void swingLocks(cEmDoor* em);
static void setSat(cEmDoor* em);
static void offSat(cEmDoor* em);
static void setLockPos(cEmDoor* em);
static int autoClose(cEmDoor* em);
static void initYarare(cEmDoor* em);
static void setActBtn(cEmDoor* em);
static void pushButton(cEmDoor* em);
static void pushButtonPair(cEmDoor* em);
static void plKick(cPlayer* pl);
static void plOpen(cPlayer* pl);
static void subKick();
static void dropArrows(cEmDoor* em);

static s16 door_mirror[20] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };

static void (*door_r0_tbl[5])(cEmDoor*) = { r0_init, r0_move, NULL, NULL, (void (*)(cEmDoor*))Em_R0_Scenario };
/* r_no[1]: what it does */
enum {
    R1_STAND,
    R1_OPEN,
    R1_OPEN_MOTION,
    R1_CLOSE,
    R1_BROKEN,
    R1_SHOCK,
    R1_OPEN_LOCK,
    R1_CLOSE_LOCK,
    R1_DOWN,
    R1_DOWNED
};

static void (*door_r1_tbl[10])(cEmDoor*) = {
    r1_stand, r1_open, r1_openMotion, r1_close, r1_broken,
    r1_shock, r1_openLock, r1_closeLock, r1_down, r1_downed,
};

static inline int isNormal(EM_DOOR_WORK* wk)
{
    return (wk->flag & 1) == 0;
}

static inline void calcMatrix(cEmDoor* em)
{
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static inline void breakAll(cEmDoor* em)
{
    breakLock(em, 1);
    breakLockBack(em, 1);
    breakChain(em, 0);
    breakChain(em, 1);
    breakChain(em, 2);
}

/* Is the point, in the matrix of the shut door, in its way? */
static inline int isInWay(EM_DOOR_WORK* wk, Vec* v)
{
    int ret = 1;

    if (v->z > 1500.0f) {
        ret = 0;
    }
    if (v->z < -1500.0f) {
        ret = 0;
    }
    if (v->y > 500.0f) {
        ret = 0;
    }
    if (v->y < -500.0f) {
        ret = 0;
    }
    if (v->x > wk->width + 150.0f) {
        ret = 0;
    }
    if (wk->pair) {
        if (v->x < -(wk->width * 3.0f + 150.0f)) {
            ret = 0;
        }
    } else {
        if (v->x < -(wk->width + 150.0f)) {
            ret = 0;
        }
    }
    return ret;
}

/* The side to which the door is open */
inline void setOpenDir(EM_DOOR_WORK* wk, u8 dir) { wk->dir = dir; }

cEmDoor* SetDoor(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 etc)
{
    cEmDoor* em = (cEmDoor*)EmMgr.createBack(EM_ID_DOOR);
    if (em == NULL) {
        return NULL;
    }
    EM_DOOR_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *(Vec*)pos;
    }
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return NULL;
    }
    em->type = type;
    switch (em->type) {
    default:
        wk->height = 2300.0f;
        wk->width = 650.0f;
        break;
    case 6:
        wk->height = 4400.0f;
        wk->width = 650.0f;
        em->type = 1;
        break;
    }
    em->parts_tbl = (s32)door_mirror;
    EtcSetAddAmb(em, ETC_AMB_KIND_DOOR);
    wk->eff = 0xFF;
    em->atari_info.init(-wk->width, wk->height * 0.5f, 0.0f, wk->width + 50.0f, 150.0f, 150.0f, wk->height * 0.5f + 50.0f);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    em->atari_info.offSca();
    em->setStatus(EM_STATUS_5);
    wk->sat = NULL;
    wk->eat[2] = NULL;
    wk->eat[1] = NULL;
    wk->eat[0] = NULL;
    wk->eat[3] = NULL;
    wk->eat[4] = NULL;
    initYarare(em);
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 3000.0f }, 0x10);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~BE_FOOT_SHADOW;
    wk->lock_ang = 0.0f;
    wk->lock_back_ang = 0.0f;
    wk->chain_ang = 0.0f;
    wk->lock_hp = 0;
    wk->lock_back_hp = 0;
    wk->chain_hp[0] = 0;
    wk->chain_hp[1] = 0;
    wk->chain_hp[2] = 0;
    wk->lock = NULL;
    wk->lock_back = NULL;
    wk->chain = NULL;
    wk->se_cancel = 0;
    wk->flag = 0;
    wk->key = KEY_FLAG_NONE;
    wk->field_0x434 = Rnd() % 5;
    wk->board_hp = (int)((Rnd() & 1) + 1);
    wk->field_0x4f4 = 0;
    wk->pair = NULL;
    wk->se_id = 0;
    wk->base_ang = em->ang.y;
    PSMTXRotRad(wk->mat, 'y', wk->base_ang);
    TransMatrix(wk->mat, em->pos);
    Vec v;
    v.x = -wk->width;
    v.y = 0.0f;
    v.z = 0.0f;
    PSMTXMultVec(wk->mat, &v, &v);
    TransMatrix(wk->mat, v);
    PSMTXInverse(wk->mat, wk->inv_mat);
    wk->etc = etc;
    u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
    if (flg && *flg & 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->setRno(1, R1_BROKEN, 0, 0);
        em->clearStatus(EM_STATUS_5);
        if (flg && *flg & 0xC0) {
            if (*flg & 0x40) {
                setOpenDir(wk, 0);
            } else {
                setOpenDir(wk, 1);
            }
            em->setRno(1, R1_DOWNED, 0, 0);
        }
    } else {
        em->setRno(1, R1_STAND, 0, 0);
        em->setStatus(EM_STATUS_5);
    }
    if (em->hp > 0) {
        setSat(em);
    }
    return em;
}

static void checkDamage(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    if (em->hp > 0 && isNormal(&em->wk)) {
        Vec v;
        Vec hit;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        PSMTXMultVec(wk->mat, &v, &v);
        switch (DmgMgr.hitCheck(&v, &hit)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            em->setBreak(&hit);
            return;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
    }
    if (wk->flag & 1) {
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        return;
    }
    if (em->dmg_info.kind == WEP_KNIFE) {
        if (yarare != &wk->yarare[12] && yarare != &wk->yarare[11] && yarare != &wk->yarare[13]
            && yarare != &wk->yarare[14] && yarare != &wk->yarare[15]) {
            em->dmg_info.time = 0;
            return;
        }
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        if (yarare == &wk->yarare[12]) {
            breakLock(em, 0);
            return;
        }
        if (yarare == &wk->yarare[11]) {
            breakLockBack(em, 0);
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (yarare->parts_no) {
            if (em->pl_dist < 9000000.0f) {
                if (Rnd() % 5 == 0) {
                    wk->board_hp = 0.0f;
                } else {
                    wk->board_hp -= 1.0f;
                }
            } else {
                wk->board_hp -= 1.0f;
            }
        }
        breakBoard(em);
        break;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_ADA_HK_SNIPER:
        if (yarare == &wk->yarare[12]) {
            if (wk->flag & 2) {
                wk->lock_hp -= 4;
                breakLock(em, 0);
            } else {
                breakLock(em, 1);
            }
            return;
        }
        if (yarare == &wk->yarare[11]) {
            if (wk->flag & 2) {
                wk->lock_hp -= 4;
                breakLockBack(em, 0);
            } else {
                breakLockBack(em, 1);
            }
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (yarare->parts_no) {
            wk->board_hp = 0.0f;
        }
        breakBoard(em);
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (yarare == &wk->yarare[12]) {
            if (em->pl_dist < 25000000.0f) {
                if (wk->flag & 2) {
                    wk->lock_hp -= 4;
                } else {
                    wk->lock_hp = 0;
                }
            }
            breakLock(em, 0);
            return;
        }
        if (yarare == &wk->yarare[11]) {
            if (em->pl_dist < 25000000.0f) {
                if (wk->flag & 2) {
                    wk->lock_back_hp -= 4;
                } else {
                    wk->lock_back_hp = 0;
                }
            }
            breakLockBack(em, 0);
            return;
        }
        if (yarare->parts_no && yarare->dist2 < 64000000.0f) {
            wk->board_hp = 0.0f;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        breakBoard(em);
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_ENEMY:
    case WEP_EGG:
    case WEP_KNIFE_26:
    case WEP_KLAUSER_BOW:
    case WEP_ADA_HAND_GRE:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_HAND:
    case WEP_HUNK_HAND:
    case WEP_ROUND_KICK:
    case WEP_WESKER_BLOW:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        breakLock(em, 1);
        breakLockBack(em, 1);
        breakChain(em, 0);
        breakChain(em, 1);
        breakChain(em, 2);
        blowOff(em, &em->dmg_info.pos);
        break;
    case WEP_MINE:
        break;
    }
    if (isBroken(em)) {
        breakLock(em, 1);
        breakLockBack(em, 1);
        breakChain(em, 0);
        breakChain(em, 1);
        breakChain(em, 2);
        EstSet(em, -1, NULL, NULL, wk->eff, 6, 0, 0, em, NULL);
        SndCall(6, 0x37, &em->pos, 0, 0, em);
        em->setRno(1, R1_BROKEN, 0, 0);
    }
}

static void checkDamageIron(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
        if (yarare != &wk->yarare[12] && yarare != &wk->yarare[11] && yarare != &wk->yarare[13]
            && yarare != &wk->yarare[14] && yarare != &wk->yarare[15]) {
            em->dmg_info.time = 0;
            return;
        }
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        if (yarare == &wk->yarare[12]) {
            breakLock(em, 0);
            return;
        }
        if (yarare == &wk->yarare[11]) {
            breakLockBack(em, 0);
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_ADA_HK_SNIPER:
        if (yarare == &wk->yarare[12]) {
            if (wk->flag & 2) {
                wk->lock_hp -= 4;
                breakLock(em, 0);
            } else {
                breakLock(em, 1);
            }
            return;
        }
        if (yarare == &wk->yarare[11]) {
            if (wk->flag & 2) {
                wk->lock_back_hp -= 4;
                breakLockBack(em, 0);
            } else {
                breakLockBack(em, 1);
            }
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (yarare == &wk->yarare[12]) {
            if (em->pl_dist < 25000000.0f) {
                if (wk->flag & 2) {
                    wk->lock_hp -= 4;
                } else {
                    wk->lock_hp = 0;
                }
            }
            breakLock(em, 0);
            return;
        }
        if (yarare == &wk->yarare[11]) {
            if (em->pl_dist < 25000000.0f) {
                if (wk->flag & 2) {
                    wk->lock_back_hp -= 4;
                } else {
                    wk->lock_back_hp = 0;
                }
            }
            breakLockBack(em, 0);
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 3, 0, 0, 0);
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_ENEMY:
    case WEP_EGG:
    case WEP_KNIFE_26:
    case WEP_KLAUSER_BOW:
    case WEP_ADA_HAND_GRE:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_HAND:
    case WEP_HUNK_HAND:
    case WEP_ROUND_KICK:
    case WEP_WESKER_BLOW:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        switch (em->type) {
        default:
            if (ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI)) < PI / 2) {
                breakLock(em, 1);
            } else {
                breakLockBack(em, 1);
            }
            break;
        case 2:
        case 3:
        case 7:
            breakLock(em, 1);
            breakLockBack(em, 1);
            break;
        }
        breakChain(em, 0);
        breakChain(em, 1);
        breakChain(em, 2);
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_MINE:
        break;
    }
}

static void checkDamageBoard(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
        if (yarare != &wk->yarare[12] && yarare != &wk->yarare[11] && yarare != &wk->yarare[13]
            && yarare != &wk->yarare[14] && yarare != &wk->yarare[15]) {
            em->dmg_info.time = 0;
            return;
        }
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        if (yarare == &wk->yarare[12]) {
            breakLock(em, 0);
            return;
        }
        if (yarare == &wk->yarare[11]) {
            breakLockBack(em, 0);
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (yarare->parts_no) {
            wk->board_hp = 0.0f;
            breakBoard(em);
        } else if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_ADA_HK_SNIPER:
        if (yarare == &wk->yarare[12]) {
            if (wk->flag & 2) {
                wk->lock_hp -= 4;
                breakLock(em, 0);
            } else {
                breakLock(em, 1);
            }
            return;
        }
        if (yarare == &wk->yarare[11]) {
            if (wk->flag & 2) {
                wk->lock_back_hp -= 4;
                breakLockBack(em, 0);
            } else {
                breakLockBack(em, 1);
            }
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (yarare->parts_no) {
            wk->board_hp = 0.0f;
            breakBoard(em);
        } else if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (yarare == &wk->yarare[12]) {
            if (em->pl_dist < 25000000.0f) {
                if (wk->flag & 2) {
                    wk->lock_hp -= 4;
                } else {
                    wk->lock_hp = 0;
                }
            }
            breakLock(em, 0);
            return;
        }
        if (yarare == &wk->yarare[11]) {
            if (em->pl_dist < 25000000.0f) {
                if (wk->flag & 2) {
                    wk->lock_back_hp -= 4;
                } else {
                    wk->lock_back_hp = 0;
                }
            }
            breakLockBack(em, 0);
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (yarare->parts_no) {
            wk->board_hp = 0.0f;
            breakBoard(em);
        } else if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 3, 0, 0, 0);
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_ENEMY:
    case WEP_EGG:
    case WEP_KNIFE_26:
    case WEP_KLAUSER_BOW:
    case WEP_ADA_HAND_GRE:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_HAND:
    case WEP_HUNK_HAND:
    case WEP_ROUND_KICK:
    case WEP_WESKER_BLOW:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        switch (em->type) {
        default:
            if (ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI)) < PI / 2) {
                breakLock(em, 1);
            } else {
                breakLockBack(em, 1);
            }
            break;
        case 2:
        case 3:
        case 7:
            breakLock(em, 1);
            breakLockBack(em, 1);
            break;
        }
        breakChain(em, 0);
        breakChain(em, 1);
        breakChain(em, 2);
        if (yarare->parts_no) {
            wk->board_hp = 0.0f;
            breakBoard(em);
        } else if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_MINE:
        break;
    }
}

static void checkDamageFence(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
        if (yarare != &wk->yarare[12] && yarare != &wk->yarare[11] && yarare != &wk->yarare[13]
            && yarare != &wk->yarare[14] && yarare != &wk->yarare[15]) {
            em->dmg_info.time = 0;
            return;
        }
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        if (yarare == &wk->yarare[12]) {
            breakLock(em, 0);
            return;
        }
        if (yarare == &wk->yarare[11]) {
            breakLockBack(em, 0);
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_ADA_HK_SNIPER:
        if (yarare == &wk->yarare[12]) {
            if (wk->flag & 2) {
                wk->lock_hp -= 4;
                breakLock(em, 0);
            } else {
                breakLock(em, 1);
            }
            return;
        }
        if (yarare == &wk->yarare[11]) {
            if (wk->flag & 2) {
                wk->lock_back_hp -= 4;
                breakLockBack(em, 0);
            } else {
                breakLockBack(em, 1);
            }
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (yarare == &wk->yarare[12]) {
            if (em->pl_dist < 25000000.0f) {
                if (wk->flag & 2) {
                    wk->lock_hp -= 4;
                } else {
                    wk->lock_hp = 0;
                }
            }
            breakLock(em, 0);
            return;
        }
        if (yarare == &wk->yarare[11]) {
            if (em->pl_dist < 25000000.0f) {
                if (wk->flag & 2) {
                    wk->lock_back_hp -= 4;
                } else {
                    wk->lock_back_hp = 0;
                }
            }
            breakLockBack(em, 0);
            return;
        }
        if (yarare == &wk->yarare[13]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 0);
            return;
        }
        if (yarare == &wk->yarare[14]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 1);
            return;
        }
        if (yarare == &wk->yarare[15]) {
            SndCall(6, 0x15, &em->pos, 0, 0, em);
            EmDmBloodSet2(em, 0xCF, 0, 0, 0, 0);
            breakChain(em, 2);
            return;
        }
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 3, 0, 0, 0);
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_ENEMY:
    case WEP_EGG:
    case WEP_KNIFE_26:
    case WEP_KLAUSER_BOW:
    case WEP_ADA_HAND_GRE:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_HAND:
    case WEP_HUNK_HAND:
    case WEP_ROUND_KICK:
    case WEP_WESKER_BLOW:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        switch (em->type) {
        default:
            if (ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI)) < PI / 2) {
                breakLock(em, 1);
            } else {
                breakLockBack(em, 1);
            }
            break;
        case 2:
        case 3:
        case 7:
            breakLock(em, 1);
            breakLockBack(em, 1);
            break;
        }
        breakChain(em, 0);
        breakChain(em, 1);
        breakChain(em, 2);
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_MINE:
        break;
    }
}

/* A shot or blow at the lock on the front. */
static void breakLock(cEmDoor* em, u32 at_once)
{
    EM_DOOR_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    Vec v;

    if (wk->lock == NULL) {
        return;
    }
    YARARE_INFO* yarare = &wk->yarare[12];
    switch (at_once) {
    case 0:
    default:
        if (em->wk.flag & 2) {
            wk->lock_hp--;
        } else {
            wk->lock_hp = 0;
        }
        SndCall(6, 0x52, &em->pos, 0, 0, em);
        EmDmBloodSet2(em, 0xCD, 0, 0, 0, 0);
        EstSet(wk->lock, -1, NULL, NULL, 0xCD, 1, 0, 0, wk->lock, NULL);
        if (wk->lock_hp <= 0) {
            SndCall(6, 0x53, &em->pos, 0, 0, em);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 20.0f;
            PSMTXMultVecSR(wk->lock->mat, &v, &v);
            wk->lock->setFall(&v, 4);
            wk->lock->setFallSe(6, 60, 0);
            list->em_flag &= ~0x80000000;
            em->em_flag &= ~0x80000000;
            em->setStatus(EM_STATUS_1);
            wk->lock = NULL;
            yarare->flag &= ~1;
        }
        wk->lock_ang = PI / 4;
        break;
    case 1:
        wk->lock_hp = 0;
        SndCall(6, 0x53, &em->pos, 0, 0, em);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 20.0f;
        PSMTXMultVecSR(wk->lock->mat, &v, &v);
        wk->lock->setFall(&v, 4);
        wk->lock->setFallSe(6, 60, 0);
        SndCall(6, 0x52, &em->pos, 0, 0, em);
        EmDmBloodSet2(em, 0xCD, 0, 0, 0, 0);
        EstSet(wk->lock, -1, NULL, NULL, 0xCD, 1, 0, 0, wk->lock, NULL);
        list->em_flag &= ~0x80000000;
        em->em_flag &= ~0x80000000;
        em->setStatus(EM_STATUS_1);
        wk->lock = NULL;
        yarare->flag &= ~1;
        break;
    }
    if (wk->lock_hp <= 0) {
        u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
        if (flg) {
            *flg |= 4;
        }
    }
}

/* The same for the lock on the back. */
static void breakLockBack(cEmDoor* em, u32 at_once)
{
    EM_DOOR_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    Vec v;

    if (wk->lock_back == NULL) {
        return;
    }
    YARARE_INFO* yarare = &wk->yarare[11];
    switch (at_once) {
    case 0:
    default:
        if (em->wk.flag & 2) {
            wk->lock_back_hp--;
        } else {
            wk->lock_back_hp = 0;
        }
        SndCall(6, 0x52, &em->pos, 0, 0, em);
        EmDmBloodSet2(em, 0xCD, 0, 0, 0, 0);
        EstSet(wk->lock_back, -1, NULL, NULL, 0xCD, 1, 0, 0, wk->lock_back, NULL);
        if (wk->lock_back_hp <= 0) {
            SndCall(6, 0x53, &em->pos, 0, 0, em);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 20.0f;
            PSMTXMultVecSR(wk->lock_back->mat, &v, &v);
            wk->lock_back->setFall(&v, 4);
            wk->lock_back->setFallSe(6, 60, 0);
            list->em_flag &= ~0x40000000;
            em->em_flag &= ~0x40000000;
            em->setStatus(EM_STATUS_1);
            u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
            if (flg) {
                *flg |= 4;
            }
            wk->lock_back = NULL;
            yarare->flag &= ~1;
        }
        wk->lock_back_ang = PI / 4;
        break;
    case 1:
        wk->lock_back_hp = 0;
        SndCall(6, 0x53, &em->pos, 0, 0, em);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 20.0f;
        PSMTXMultVecSR(wk->lock_back->mat, &v, &v);
        wk->lock_back->setFall(&v, 4);
        wk->lock_back->setFallSe(6, 60, 0);
        SndCall(6, 0x52, &em->pos, 0, 0, em);
        EmDmBloodSet2(em, 0xCD, 0, 0, 0, 0);
        EstSet(wk->lock_back, -1, NULL, NULL, 0xCD, 1, 0, 0, wk->lock_back, NULL);
        list->em_flag &= ~0x40000000;
        em->em_flag &= ~0x40000000;
        em->setStatus(EM_STATUS_1);
        wk->lock_back = NULL;
        yarare->flag &= ~1;
        break;
    }
    if (wk->lock_back_hp <= 0) {
        u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
        if (flg) {
            *flg |= 2;
        }
    }
}

static void breakChain(cEmDoor* em, u32 no)
{
    EM_DOOR_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    cParts* parts;

    if (wk->chain == NULL) {
        return;
    }
    if (wk->chain_hp[no] <= 0) {
        return;
    }
    u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
    switch (no) {
    case 0:
        yarare = &wk->yarare[13];
        yarare->flag &= ~1;
        wk->chain_hp[no] = 0;
        parts = wk->chain->getPartsPtr(1);
        EstSet(NULL, -1, &parts->world, &wk->chain->ang, 0xCF, 1, 0, 0, NULL, NULL);
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
        SndCall(6, 0x16, &em->pos, 0, 0, em);
        if (flg) {
            *flg |= 0x8;
        }
        break;
    case 1:
        yarare = &wk->yarare[14];
        yarare->flag &= ~1;
        wk->chain_hp[no] = 0;
        parts = wk->chain->getPartsPtr(2);
        EstSet(NULL, -1, &parts->world, &wk->chain->ang, 0xCF, 2, 0, 0, NULL, NULL);
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
        SndCall(6, 0x16, &em->pos, 0, 0, em);
        if (flg) {
            *flg |= 0x10;
        }
        break;
    case 2:
        yarare = &wk->yarare[15];
        yarare->flag &= ~1;
        wk->chain_hp[no] = 0;
        parts = wk->chain->getPartsPtr(3);
        EstSet(NULL, -1, &parts->world, &wk->chain->ang, 0xCF, 3, 0, 0, NULL, NULL);
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
        SndCall(6, 0x16, &em->pos, 0, 0, em);
        if (flg) {
            *flg |= 0x20;
        }
        break;
    }
}

/* The board that was hit; its last hit takes it away. */
static void breakBoard(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    YARARE_INFO* yarare = em->dmg_info.yarare;

    if (yarare->parts_no) {
        cParts* parts = em->getPartsPtr(yarare->parts_no - 1);
        if (wk->board_hp <= 0.0f) {
            wk->board_hp = (int)((Rnd() & 1) + 1);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
            yarare->flag &= ~1;
            if (em->type == 4) {
                if (wk->eff != 0xFF) {
                    Vec v;
                    Vec ang;
                    cParts* p = em->getPartsPtr(yarare->parts_no - 1);
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = 1.0f;
                    PSMTXMultVecSR(em->mat, &v, &v);
                    Vec* pos = &p->world;
                    ang.x = 0.0f;
                    ang.y = Vu0Atan2f(v.x, v.z);
                    ang.z = 0.0f;
                    if (ABSF(Muku2(ang.y, GetXZAngle(pos, &em->dmg_info.pos), PI)) > PI / 2) {
                        ang.y += PI;
                        ang.y = LIMIT_ANGLE(ang.y);
                    }
                    EstSet(NULL, -1, pos, &ang, wk->eff, 0, 0, 0, NULL, NULL);
                    SndCall(6, 0x3B, &em->pos, 0, 0, em);
                    u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
                    if (flg) {
                        *flg |= 8;
                    }
                }
            } else {
                if (wk->eff != 0xFF) {
                    EmDmBloodSet2(em, wk->eff, 0, 0, 0, 0);
                }
                SndCall(6, 0x36, &em->pos, 0, 0, em);
            }
            u32 bit = 0x8000;
            for (u32 i = 3; i < 11; i++) {
                if (yarare == &wk->yarare[i]) {
                    em->em_flag |= bit;
                    list->em_flag |= bit;
                    break;
                }
                bit >>= 1;
            }
            return;
        }
    }
    if (wk->eff != 0xFF) {
        switch (em->dmg_info.kind) {
        default:
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            EmDmBloodSet2(em, wk->eff, 3, 0, 0, 0);
            break;
        }
    }
}

/* An explosion at pos. */
static void blowOff(cEmDoor* em, Vec* pos)
{
    EM_DOOR_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    switch (em->type) {
    case 2:
    case 3:
        em->setOpen(pos, 0, 0, 0);
        return;
    }
    if (wk->eff != 0xFF) {
        if (ABSF(Muku(&em->pos, pos, em->ang.y, PI)) < PI / 2) {
            EstSet(em, -1, NULL, NULL, wk->eff, 5, 0, 0, em, NULL);
        } else {
            EstSet(em, -1, NULL, NULL, wk->eff, 4, 0, 0, em, NULL);
        }
    }
    SndCall(6, 0x37, &em->pos, 0, 0, em);
    em->setRno(1, R1_BROKEN, 0, 0);
}

/* More than three boards are gone. */
static int isBroken(cEmDoor* em)
{
    if (em->hp <= 0) {
        return 0;
    }
    u32 bit = 0x8000;
    u32 num = 0;
    for (u32 i = 3; i < 11; i++) {
        if (em->em_flag & bit) {
            num++;
        }
        bit >>= 1;
    }
    if (num > 3) {
        return 1;
    }
    return 0;
}

void cEmDoor::move()
{
    EM_DOOR_WORK* p = &wk;

    switch (type) {
    case 4:
        checkDamageBoard(this);
        break;
    case 1:
    case 5:
        checkDamageIron(this);
        break;
    case 2:
        checkDamageFence(this);
        break;
    case 0:
    case 3:
    case 6:
    default:
        checkDamage(this);
        break;
    case 7:
        checkDamageIron(this);
        break;
    }
    if (p->pair && p->pair->hp <= 0) {
        p->pair = NULL;
    }
    setActBtn(this);
    be_flag &= ~0x4000;
    door_r0_tbl[r_no[0]](this);
    EmAtCheck(this);
    atari_info.move();
    if (hp > 0) {
        swingLocks(this);
        setLockPos(this);
    }
    setSat(this);
}

static void r0_init(cEmDoor* em)
{
    em->setRno(1, R1_STAND, 0, 0);
}

static void r0_move(cEmDoor* em)
{
    door_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        calcMatrix(em);
        em->r_no[2]++;
        SndStop(wk->se_id, 0);
        break;
    case 1:
        if (em->em_flag & 0xFFC0) {
            calcMatrix(em);
        }
        break;
    }
    if (!autoClose(em)) {
        if (!(em->em_flag & 0xFFC0)) {
            em->be_flag |= 0x4000;
        }
    }
}

/* It is kicked open and stays there. */
static void r1_open(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    float ang;
    float turn;

    switch (em->r_no[2]) {
    case 0:
        em->em_flag |= 0x20000000;
        wk->hit_timer = 1;
        wk->timer = 20;
        wk->field_0x4f4 = 150;
        breakAll(em);
        em->hp = 1000;
        ang = ABSF(Muku(&em->pos, &wk->open_pos, wk->base_ang, PI));
        if (ang > PI / 2) {
            setOpenDir(wk, 0);
        } else {
            setOpenDir(wk, 1);
        }
        dropArrows(em);
        em->r_no[2]++;
    case 1:
        if (wk->dir) {
            ang = wk->base_ang - PI / 2;
            ang = LIMIT_ANGLE(ang);
            turn = Muku2(em->ang.y, ang, PI / 6);
        } else {
            ang = wk->base_ang + PI / 2;
            ang = LIMIT_ANGLE(ang);
            turn = Muku2(em->ang.y, ang, PI / 7);
        }
        em->ang.y += turn;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        turn = ABSF(turn);
        if (turn < PI / 1024) {
            em->ang.y = ang;
            em->r_no[2]++;
        }
        if (wk->hit_timer) {
            wk->hit_timer--;
            em->dmg_info.time = 2;
            Vec v;
            if (wk->dir) {
                v.x = 0.0f;
                v.y = wk->width;
                v.z = -600.0f;
            } else {
                v.x = 0.0f;
                v.y = wk->width;
                v.z = 600.0f;
            }
            PSMTXMultVec(wk->mat, &v, &v);
            if (em->r_no[3]) {
                s16 life = 0;
                if (pSUB) {
                    life = pSUB->hp;
                    pSUB->hp = 0;
                }
                if (PlWepHitCheck3(&v, WEP_ENEMY, 400.0f, 10)) {
                    SndCall(1, 0xF, &v, 0, 0, em);
                }
                if (pSUB) {
                    pSUB->hp = life;
                }
            }
        }
        break;
    case 2:
        wk->timer = 2;
        em->r_no[2]++;
    case 3:
        if (wk->dir) {
            ang = wk->base_ang - PI / 2;
        } else {
            ang = wk->base_ang + PI / 2;
        }
        if (wk->timer) {
            wk->timer--;
            turn = fRand0_1() * (PI / 128) + PI / 128;
            if (pG->frame_cnt[0] & 1) {
                turn = -turn;
            }
            em->ang.y = ang + turn;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else {
            em->ang.y = ang;
            em->em_flag |= 0x10000000;
            em->setRno(1, R1_STAND, 0, 0);
            wk->se_cancel = 0;
        }
        break;
    }
    calcMatrix(em);
}

/* It is opened by hand. */
static void r1_openMotion(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->em_flag |= 0x20000000;
        breakAll(em);
        em->hp = 1000;
        switch (em->r_no[3]) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, (void*)PlData(31), NULL, 0, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, (void*)PlData(31), NULL, 0, 0x41, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, (void*)PlData(31), NULL, 0, 1, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, (void*)PlData(31), NULL, 0, 0x41, 0);
            break;
        }
        dropArrows(em);
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_frame > 14.7f && em->motion.seq_frame < 15.3f) {
            if (wk->se_cancel == 0) {
                switch (em->type) {
                case 0:
                case 3:
                case 6:
                default:
                    wk->se_id = SndCall(1, 0x42, &em->pos, 0, 0, em);
                    break;
                case 1:
                case 2:
                case 4:
                case 5:
                case 7:
                    wk->se_id = SndCall(1, 0x41, &em->pos, 0, 0, em);
                    break;
                }
            }
            wk->se_cancel = 0;
        }
        if (MotionMove(em, NULL)) {
            em->em_flag |= 0x20000000;
            em->em_flag |= 0x10000000;
            em->setRno(1, R1_STAND, 0, 0);
        }
        break;
    }
    em->partsWorldCalc();
}

/* It falls down. */
static void r1_down(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    float height;
    float turn;
    int water;

    switch (em->r_no[2]) {
    case 0: {
        em->em_flag |= 0x20000000;
        wk->hit_timer = 1;
        wk->timer = 20;
        wk->field_0x4f4 = 150;
        breakAll(em);
        if (ABSF(Muku(&em->pos, &wk->open_pos, wk->base_ang, PI)) > PI / 2) {
            setOpenDir(wk, 0);
        } else {
            setOpenDir(wk, 1);
        }
        u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
        if (flg) {
            *flg |= 1;
            if (wk->dir == 0) {
                *flg |= 0x40;
            } else {
                *flg |= 0x80;
            }
        }
        water = 0;
        if (GetWaterHeight(em->pos, &height) && em->pos.y < height) {
            water = 1;
        }
        switch (em->type) {
        case 2:
        case 3:
            if (water) {
                EstSet(em, -1, NULL, NULL, wk->eff, 10, 0, 0, em, NULL);
                SndCall(6, 3, &em->pos, 0, 0, em);
            } else {
                EstSet(em, -1, NULL, NULL, wk->eff, 7, 0, 0, em, NULL);
            }
            break;
        }
        wk->speed = 0.0f;
        dropArrows(em);
        em->hp = 0;
        if (wk->dir) {
            wk->speed = -7.0f * (PI / 180.0f);
        } else {
            wk->speed = 7.0f * (PI / 180.0f);
        }
        em->pos.y += 40.0f;
        em->r_no[2]++;
    }
    case 1:
        if (wk->dir) {
            wk->speed -= PI / 180.0f;
            em->ang.x += wk->speed;
            if (em->ang.x < -PI / 2) {
                em->ang.x = -PI / 2;
                em->r_no[2]++;
            }
        } else {
            wk->speed += PI / 180.0f;
            em->ang.x += wk->speed;
            if (em->ang.x > PI / 2) {
                em->ang.x = PI / 2;
                em->r_no[2]++;
            }
        }
        if (wk->hit_timer) {
            wk->hit_timer--;
            em->dmg_info.time = 2;
            Vec v;
            if (wk->dir) {
                v.x = 0.0f;
                v.y = wk->width;
                v.z = -600.0f;
            } else {
                v.x = 0.0f;
                v.y = wk->width;
                v.z = 600.0f;
            }
            PSMTXMultVec(wk->mat, &v, &v);
            if (em->r_no[3]) {
                s16 life = 0;
                if (pSUB) {
                    life = pSUB->hp;
                    pSUB->hp = 0;
                }
                if (PlWepHitCheck3(&v, WEP_KICK, 400.0f, 10)) {
                    SndCall(1, 0xF, &pPL->pos, 0, 0, pPL);
                }
                if (pSUB) {
                    pSUB->hp = life;
                }
            }
        }
        break;
    case 2:
        wk->timer = 2;
        water = 0;
        if (GetWaterHeight(em->pos, &height) && em->pos.y < height) {
            water = 1;
        }
        switch (em->type) {
        case 2:
        case 3:
            if (water) {
                if (wk->dir) {
                    EstSet(em, -1, NULL, NULL, wk->eff, 12, 0, 0, em, NULL);
                    SndCall(6, 3, &em->pos, 0, 0, em);
                } else {
                    EstSet(em, -1, NULL, NULL, wk->eff, 11, 0, 0, em, NULL);
                    SndCall(6, 3, &em->pos, 0, 0, em);
                }
            } else {
                if (wk->dir) {
                    EstSet(em, -1, NULL, NULL, wk->eff, 9, 0, 0, em, NULL);
                } else {
                    EstSet(em, -1, NULL, NULL, wk->eff, 8, 0, 0, em, NULL);
                }
            }
            break;
        }
        em->r_no[2]++;
    case 3:
        if (wk->dir) {
            em->ang.x = -PI / 2;
        } else {
            em->ang.x = PI / 2;
        }
        if (wk->timer) {
            wk->timer--;
            turn = fRand0_1() * (PI / 128) + PI / 128;
            if (pG->frame_cnt[0] & 1) {
                turn = -turn;
            }
            em->ang.x += turn;
        } else {
            em->em_flag |= 0x10000000;
            em->r_no[2]++;
        }
        break;
    case 4:
        break;
    }
    calcMatrix(em);
}

/* It has been lying there since the player came in. */
static void r1_downed(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        if (wk->dir) {
            em->ang.x = -PI / 2;
        } else {
            em->ang.x = PI / 2;
        }
        em->pos.y += 40.0f;
        em->em_flag |= 0x20000000;
        em->em_flag |= 0x10000000;
        em->r_no[2]++;
        break;
    }
    calcMatrix(em);
}

static void r1_close(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->em_flag &= ~0x20000000;
        em->em_flag &= ~0x10000000;
        wk->timer = 20;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->base_ang, PI) * 0.3f;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->ang.y = wk->base_ang;
            em->setRno(1, R1_STAND, 0, 0);
        }
        break;
    }
    calcMatrix(em);
}

static void r1_broken(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0: {
        em->be_flag &= ~BE_TRANS;
        em->hp = 0;
        em->clearStatus(EM_STATUS_5);
        offSat(em);
        em->em_flag |= 0x20000000;
        em->em_flag |= 0x10000000;
        u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        if (wk->key != KEY_FLAG_NONE) {
            Flg_on(pG->door_flag, wk->key);
        }
        em->r_no[2]++;
        break;
    }
    }
}

/* It shakes under a kick. */
static void r1_shock(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    float turn;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 7;
        if (!em->ckObj()) {
            em->hp -= 25;
        } else {
            em->hp -= 50;
        }
        if (em->hp <= 0) {
            em->hp = 1;
        }
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            turn = fRand0_1() * (PI / 128) + PI / 128;
            if (pG->frame_cnt[0] & 1) {
                turn = -turn;
            }
            em->ang.y = wk->base_ang + turn;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else {
            em->ang.y = wk->base_ang;
            em->setRno(1, R1_STAND, 0, 0);
        }
        break;
    }
    calcMatrix(em);
}

static void r1_openLock(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    float ang;

    switch (em->r_no[2]) {
    case 0:
        em->em_flag |= 0x20000000;
        em->em_flag |= 0x10000000;
        wk->timer = 20;
        if (em->r_no[3]) {
            setOpenDir(wk, 1);
            ang = wk->base_ang - PI / 2;
        } else {
            setOpenDir(wk, 0);
            ang = wk->base_ang + PI / 2;
        }
        em->ang.y = ang;
        em->r_no[2]++;
    case 1:
        if (isNormal(wk)) {
            em->setRno(1, R1_STAND, 0, 0);
        }
        break;
    }
    calcMatrix(em);
}

static void r1_closeLock(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->em_flag &= ~0x20000000;
        em->em_flag &= ~0x10000000;
        wk->timer = 20;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->base_ang, PI) * 0.3f;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->ang.y = wk->base_ang;
            if (isNormal(wk)) {
                em->setRno(1, R1_STAND, 0, 0);
            }
        }
        break;
    }
    calcMatrix(em);
}

static void swingLocks(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    if (wk->lock) {
        wk->lock->getPartsPtr(1)->ang.x = wk->lock_ang;
        wk->lock_ang *= 0.7f;
    }
    if (wk->lock_back) {
        wk->lock_back->getPartsPtr(1)->ang.x = wk->lock_back_ang;
        wk->lock_back_ang *= 0.7f;
    }
    if (wk->chain) {
        wk->chain->getPartsPtr(1)->ang.x = wk->chain_ang;
        wk->chain->getPartsPtr(2)->ang.x = wk->chain_ang;
        wk->chain->getPartsPtr(3)->ang.x = wk->chain_ang;
        wk->chain_ang *= 0.7f;
    }
}

/* The walls it makes for who walks and for shots. */
static void setSat(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    Vec v[4];
    u32 attr;
    float height;

    offSat(em);
    if (em->hp <= 0) {
        return;
    }
    em->atari_info.onOba();
    if (wk->sat == NULL) {
        v[0].x = -wk->width * 2.0f;
        v[0].y = 0.0f;
        v[0].z = -50.0f;
        v[1].x = 0.0f;
        v[1].y = 0.0f;
        v[1].z = -50.0f;
        v[2].x = 0.0f;
        v[2].y = 0.0f;
        v[2].z = 50.0f;
        v[3].x = -wk->width * 2.0f;
        v[3].y = 0.0f;
        v[3].z = 50.0f;
        wk->sat = SatMgr.create(&em->pos, &em->ang, v, wk->height + 50.0f, 0x40, 0);
    } else {
        wk->sat->flag |= 4;
        wk->sat->setCoord(em->pos, em->ang);
    }
    switch (em->type) {
    case 1:
    case 4:
    case 5:
        attr = 0;
        break;
    case 2:
        attr = 0x404000;
        break;
    case 3:
    case 6:
    case 7:
    default:
        attr = 0x400000;
        break;
    }
    if (wk->eat[0] == NULL) {
        switch (em->type) {
        case 4:
            v[0].x = -wk->width * 2.0f;
            v[0].y = 0.0f;
            v[0].z = -50.0f;
            v[1].x = 0.0f;
            v[1].y = 0.0f;
            v[1].z = -50.0f;
            v[2].x = 0.0f;
            v[2].y = 0.0f;
            v[2].z = 50.0f;
            v[3].x = -wk->width * 2.0f;
            v[3].y = 0.0f;
            v[3].z = 50.0f;
            height = 1300.0f;
            break;
        case 5:
            v[0].x = -wk->width * 2.0f;
            v[0].y = 0.0f;
            v[0].z = -50.0f;
            v[1].x = 0.0f;
            v[1].y = 0.0f;
            v[1].z = -50.0f;
            v[2].x = 0.0f;
            v[2].y = 0.0f;
            v[2].z = 50.0f;
            v[3].x = -wk->width * 2.0f;
            v[3].y = 0.0f;
            v[3].z = 50.0f;
            height = 1350.0f;
            break;
        default:
            v[0].x = -wk->width * 2.0f;
            v[0].y = 0.0f;
            v[0].z = -50.0f;
            v[1].x = 0.0f;
            v[1].y = 0.0f;
            v[1].z = -50.0f;
            v[2].x = 0.0f;
            v[2].y = 0.0f;
            v[2].z = 50.0f;
            v[3].x = -wk->width * 2.0f;
            v[3].y = 0.0f;
            v[3].z = 50.0f;
            height = 800.0f;
            break;
        }
        wk->eat[0] = EatMgr.create(&em->pos, &em->ang, v, height, attr, 0);
    } else {
        wk->eat[0]->flag |= 4;
        wk->eat[0]->setCoord(em->pos, em->ang);
    }
    if (!(em->em_flag & 0x7500)) {
        if (wk->eat[1] == NULL) {
            switch (em->type) {
            case 4:
                v[0].x = -wk->width * 2.0f;
                v[0].y = 1880.0f;
                v[0].z = -50.0f;
                v[1].x = 0.0f;
                v[1].y = 1880.0f;
                v[1].z = -50.0f;
                v[2].x = 0.0f;
                v[2].y = 1880.0f;
                v[2].z = 50.0f;
                v[3].x = -wk->width * 2.0f;
                v[3].y = 1880.0f;
                v[3].z = 50.0f;
                height = wk->height - 1880.0f;
                break;
            case 5:
                v[0].x = -wk->width * 2.0f;
                v[0].y = 1800.0f;
                v[0].z = -50.0f;
                v[1].x = 0.0f;
                v[1].y = 1800.0f;
                v[1].z = -50.0f;
                v[2].x = 0.0f;
                v[2].y = 1800.0f;
                v[2].z = 50.0f;
                v[3].x = -wk->width * 2.0f;
                v[3].y = 1800.0f;
                v[3].z = 50.0f;
                height = wk->height - 1800.0f;
                break;
            default:
                v[0].x = -wk->width * 2.0f;
                v[0].y = 800.0f;
                v[0].z = -50.0f;
                v[1].x = 0.0f;
                v[1].y = 800.0f;
                v[1].z = -50.0f;
                v[2].x = 0.0f;
                v[2].y = 800.0f;
                v[2].z = 50.0f;
                v[3].x = -wk->width * 2.0f;
                v[3].y = 800.0f;
                v[3].z = 50.0f;
                height = 600.0f;
                break;
            }
            wk->eat[1] = EatMgr.create(&em->pos, &em->ang, v, height, attr, 0);
        } else {
            wk->eat[1]->flag |= 4;
            wk->eat[1]->setCoord(em->pos, em->ang);
        }
    }
    if (!(em->em_flag & 0x8AC0)) {
        if (wk->eat[2] == NULL) {
            switch (em->type) {
            case 4:
                v[0].x = -wk->width * 2.0f + 320.0f;
                v[0].y = 1300.0f;
                v[0].z = -50.0f;
                v[1].x = -320.0f;
                v[1].y = 1300.0f;
                v[1].z = -50.0f;
                v[2].x = -320.0f;
                v[2].y = 1300.0f;
                v[2].z = 50.0f;
                v[3].x = -wk->width * 2.0f + 320.0f;
                v[3].y = 1300.0f;
                v[3].z = 50.0f;
                wk->eat[2] = EatMgr.create(&em->pos, &em->ang, v, 580.0f, attr, 0);
                break;
            case 5:
                v[0].x = -wk->width * 2.0f + 150.0f;
                v[0].y = 1350.0f;
                v[0].z = -50.0f;
                v[1].x = -150.0f;
                v[1].y = 1350.0f;
                v[1].z = -50.0f;
                v[2].x = -150.0f;
                v[2].y = 1350.0f;
                v[2].z = 50.0f;
                v[3].x = -wk->width * 2.0f + 150.0f;
                v[3].y = 1350.0f;
                v[3].z = 50.0f;
                wk->eat[2] = EatMgr.create(&em->pos, &em->ang, v, 500.0f, 0x404000, 0);
                break;
            default:
                v[0].x = -wk->width * 2.0f;
                v[0].y = 1400.0f;
                v[0].z = -50.0f;
                v[1].x = 0.0f;
                v[1].y = 1400.0f;
                v[1].z = -50.0f;
                v[2].x = 0.0f;
                v[2].y = 1400.0f;
                v[2].z = 50.0f;
                v[3].x = -wk->width * 2.0f;
                v[3].y = 1400.0f;
                v[3].z = 50.0f;
                wk->eat[2] = EatMgr.create(&em->pos, &em->ang, v, wk->height - 1400.0f, attr, 0);
                break;
            }
        } else {
            wk->eat[2]->flag |= 4;
            wk->eat[2]->setCoord(em->pos, em->ang);
        }
    }
    if (wk->eat[3] == NULL) {
        switch (em->type) {
        case 4:
            v[0].x = -wk->width * 2.0f;
            v[0].y = 1300.0f;
            v[0].z = -50.0f;
            v[1].x = -wk->width * 2.0f + 320.0f;
            v[1].y = 1300.0f;
            v[1].z = -50.0f;
            v[2].x = -wk->width * 2.0f + 320.0f;
            v[2].y = 1300.0f;
            v[2].z = 50.0f;
            v[3].x = -wk->width * 2.0f;
            v[3].y = 1300.0f;
            v[3].z = 50.0f;
            wk->eat[3] = EatMgr.create(&em->pos, &em->ang, v, 580.0f, attr, 0);
            break;
        case 5:
            v[0].x = -wk->width * 2.0f;
            v[0].y = 1300.0f;
            v[0].z = -50.0f;
            v[1].x = -wk->width * 2.0f + 150.0f;
            v[1].y = 1300.0f;
            v[1].z = -50.0f;
            v[2].x = -wk->width * 2.0f + 150.0f;
            v[2].y = 1300.0f;
            v[2].z = 50.0f;
            v[3].x = -wk->width * 2.0f;
            v[3].y = 1300.0f;
            v[3].z = 50.0f;
            wk->eat[3] = EatMgr.create(&em->pos, &em->ang, v, 580.0f, attr, 0);
            break;
        }
    } else {
        wk->eat[3]->flag |= 4;
        wk->eat[3]->setCoord(em->pos, em->ang);
    }
    if (wk->eat[4] == NULL) {
        switch (em->type) {
        case 4:
            v[0].x = -320.0f;
            v[0].y = 1300.0f;
            v[0].z = -50.0f;
            v[1].x = 0.0f;
            v[1].y = 1300.0f;
            v[1].z = -50.0f;
            v[2].x = 0.0f;
            v[2].y = 1300.0f;
            v[2].z = 50.0f;
            v[3].x = -320.0f;
            v[3].y = 1300.0f;
            v[3].z = 50.0f;
            wk->eat[4] = EatMgr.create(&em->pos, &em->ang, v, 580.0f, attr, 0);
            break;
        case 5:
            v[0].x = -150.0f;
            v[0].y = 1300.0f;
            v[0].z = -50.0f;
            v[1].x = 0.0f;
            v[1].y = 1300.0f;
            v[1].z = -50.0f;
            v[2].x = 0.0f;
            v[2].y = 1300.0f;
            v[2].z = 50.0f;
            v[3].x = -150.0f;
            v[3].y = 1300.0f;
            v[3].z = 50.0f;
            wk->eat[4] = EatMgr.create(&em->pos, &em->ang, v, 580.0f, attr, 0);
            break;
        }
    } else {
        wk->eat[4]->flag |= 4;
        wk->eat[4]->setCoord(em->pos, em->ang);
    }
}

static void offSat(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;

    if (wk->sat) {
        wk->sat->flag &= ~4;
    }
    em->atari_info.offOba();
    if (wk->eat[0]) {
        wk->eat[0]->flag &= ~4;
    }
    if (wk->eat[1]) {
        wk->eat[1]->flag &= ~4;
    }
    if (wk->eat[2]) {
        wk->eat[2]->flag &= ~4;
    }
    if (wk->eat[3]) {
        wk->eat[3]->flag &= ~4;
    }
    if (wk->eat[4]) {
        wk->eat[4]->flag &= ~4;
    }
}

static void setLockPos(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    Vec v;
    Vec ang;

    if (wk->lock) {
        v.x = -1160.0f;
        v.y = 1050.0f;
        v.z = 80.0f;
        PSMTXMultVec(em->mat, &v, &v);
        wk->lock->pos = v;
        wk->lock->ang = em->ang;
    }
    if (wk->lock_back) {
        ang = em->ang;
        ang.y += PI;
        ang.y = LIMIT_ANGLE(ang.y);
        v.x = -1160.0f;
        v.y = 1050.0f;
        v.z = -80.0f;
        PSMTXMultVec(em->mat, &v, &v);
        wk->lock_back->pos = v;
        wk->lock_back->ang = ang;
    }
    if (wk->chain) {
        ang = em->ang;
        v.x = -650.0f;
        v.y = 1550.0f;
        v.z = 30.0f;
        PSMTXMultVec(em->mat, &v, &v);
        wk->chain->pos = v;
        wk->chain->ang = ang;
    }
}

/* It shuts again when no one stands in its way. */
static int autoClose(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    Vec v;

    if (em->em_flag & 0x20000000) {
        PSMTXMultVec(wk->inv_mat, &pPL->pos, &v);
        if (isInWay(wk, &v)) {
            return 0;
        }
        if (pSUB) {
            PSMTXMultVec(wk->inv_mat, &pSUB->pos, &v);
            if (isInWay(wk, &v)) {
                return 0;
            }
        }
        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* e = EmMgr.fastAt(i);
            if (!e->isAlive() || !e->checkStatus(EM_STATUS_5)) {
                continue;
            }
            switch (e->id) {
            case 0x50:
            case 0x51:
            case 0x52:
            case 0x53:
            case 0x54:
            case 0x55:
            case 0x56:
            case 0x57:
            case 0x58:
            case 0x59:
            case 0x5A:
                continue;
            }
            if (e == em) {
                continue;
            }
            PSMTXMultVec(wk->inv_mat, &e->pos, &v);
            if (isInWay(wk, &v)) {
                return 0;
            }
        }
        if (em->ckObj()) {
            em->em_flag &= ~0x20000000;
            em->r_no[0] = 1;
            em->r_no[1] = R1_CLOSE;
            em->r_no[3] = 0;
            em->r_no[2] = 0;
            return 1;
        }
    }
    return 0;
}

/* The parts of the frame. */
static void initYarare(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    u16 flag;

    if (em->type == 2 || em->type == 7) {
        return;
    }
    flag = 0x41;
    if (em->type == 0) {
        flag = 0x21;
    }
    switch (em->type) {
    default:
        YarareInitCube(em, -wk->width, 0.0f, 0.0f, wk->width, wk->height, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[0], -wk->width, wk->height - 300.0f, 0.0f, wk->width, 300.0f, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[1], -100.0f, 0.0f, 0.0f, 100.0f, wk->height, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[2], -(wk->width * 2.0f - 100.0f), 0.0f, 0.0f, 100.0f, wk->height, 55.0f, 0, flag);
        break;
    case 4:
        YarareInitCube(em, -wk->width, 0.0f, 0.0f, wk->width, wk->height - 1000.0f, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[0], -wk->width, wk->height - 370.0f, 0.0f, wk->width, 370.0f, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[1], -170.0f, 0.0f, 0.0f, 170.0f, wk->height, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[2], -(wk->width * 2.0f - 170.0f), 0.0f, 0.0f, 170.0f, wk->height, 55.0f, 0, flag);
        break;
    case 5:
        YarareInitCube(em, -wk->width, 0.0f, 0.0f, wk->width, 1350.0f, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[0], -wk->width, wk->height - 600.0f, 0.0f, wk->width, 600.0f, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[1], -75.0f, 0.0f, 0.0f, 75.0f, wk->height, 55.0f, 0, flag);
        YarareAddCube(em, &wk->yarare[2], -(wk->width * 2.0f - 75.0f), 0.0f, 0.0f, 75.0f, wk->height, 55.0f, 0, flag);
        break;
    }
}

/* front: 1 = on its front, 0 = on its back */
void cEmDoor::setLock(u32 model, u32 tpl, u32 front, u32 strong)
{
    EM_DOOR_WORK* p = &wk;
    Mtx mat;
    Vec v;

    u16* flg = GetEtcFlgPtr(p->etc, pG->room_no);
    if (hp <= 0) {
        return;
    }
    if (front) {
        if (flg && *flg & 4) {
            return;
        }
        em_flag |= 0x80000000;
        setTarget(0, -1160.0f, 1050.0f, 150.0f);
        clearStatus(EM_STATUS_1);
        v.x = -1160.0f;
        v.y = 1050.0f;
        v.z = 80.0f;
        RotMatrix(mat, ang);
        TransMatrix(mat, pos);
        ScaleMatrix(mat, sca);
        PSMTXMultVec(mat, &v, &v);
        p->lock = SetObj12(model, tpl, &v, &ang);
        if (p->lock) {
            p->lock->light_info.flag = 0x10;
            p->lock->setNoSuspend(1);
        }
        if (strong) {
            YarareAddCube(this, &p->yarare[12], -1150.0f, 700.0f, 80.0f, 250.0f, 450.0f, 80.0f, 0, 1);
            p->lock_hp = 15;
            wk.flag |= 2;
        } else {
            YarareAddCube(this, &p->yarare[12], -1150.0f, 800.0f, 80.0f, 130.0f, 350.0f, 80.0f, 0, 1);
            p->lock_hp = (Rnd() & 1) + 3;
        }
    } else {
        if (flg && *flg & 2) {
            return;
        }
        em_flag |= 0x40000000;
        setTarget(0, -1160.0f, 1050.0f, -150.0f);
        clearStatus(EM_STATUS_1);
        v.x = -1160.0f;
        v.y = 1050.0f;
        v.z = -80.0f;
        RotMatrix(mat, ang);
        TransMatrix(mat, pos);
        ScaleMatrix(mat, sca);
        PSMTXMultVec(mat, &v, &v);
        Vec rot = ang;
        rot.y += PI;
        rot.y = LIMIT_ANGLE(rot.y);
        p->lock_back = SetObj12(model, tpl, &v, &rot);
        if (p->lock_back) {
            p->lock_back->light_info.flag = 4;
            p->lock_back->setNoSuspend(1);
        }
        if (strong) {
            YarareAddCube(this, &p->yarare[11], -1150.0f, 700.0f, -80.0f, 250.0f, 450.0f, 80.0f, 0, 1);
            p->lock_back_hp = 15;
            wk.flag |= 2;
        } else {
            YarareAddCube(this, &p->yarare[11], -1150.0f, 800.0f, -80.0f, 130.0f, 350.0f, 80.0f, 0, 1);
            p->lock_back_hp = (Rnd() & 1) + 3;
        }
    }
}

int cEmDoor::ckLock()
{
    EM_DOOR_WORK* p = &wk;

    if (p->lock) {
        return 1;
    }
    return p->lock_back != NULL;
}

void cEmDoor::setChain(u32 model, u32 tpl)
{
    EM_DOOR_WORK* p = &wk;
    Mtx mat;
    Vec v;
    cParts* parts;

    if (hp <= 0) {
        return;
    }
    u16* flg = GetEtcFlgPtr(p->etc, pG->room_no);
    v.x = -650.0f;
    v.y = 1550.0f;
    v.z = 30.0f;
    RotMatrix(mat, ang);
    TransMatrix(mat, pos);
    ScaleMatrix(mat, sca);
    PSMTXMultVec(mat, &v, &v);
    p->chain = SetObj12(model, tpl, &v, &ang);
    if (p->chain == NULL) {
        return;
    }
    p->chain->light_info.flag = 0x10;
    p->chain->setNoSuspend(1);
    if (flg == NULL) {
        return;
    }
    if (!(*flg & 0x8)) {
        YarareAddCube(this, &p->yarare[13], -650.0f, 1350.0f, 50.0f, 650.0f, 350.0f, 100.0f, 0, 1);
        p->chain_hp[0] = 2;
    } else {
        parts = p->chain->getPartsPtr(1);
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    }
    if (!(*flg & 0x10)) {
        YarareAddCube(this, &p->yarare[14], -650.0f, 1000.0f, 50.0f, 650.0f, 350.0f, 100.0f, 0, 1);
        p->chain_hp[1] = 2;
    } else {
        parts = p->chain->getPartsPtr(2);
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    }
    if (!(*flg & 0x20)) {
        YarareAddCube(this, &p->yarare[15], -650.0f, 700.0f, 50.0f, 650.0f, 300.0f, 100.0f, 0, 1);
        p->chain_hp[2] = 2;
    } else {
        parts = p->chain->getPartsPtr(3);
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    }
}

void cEmDoor::setEff(u8 no)
{
    wk.eff = no;
}

/* The boards. */
void cEmDoor::setYarare()
{
    EM_DOOR_WORK* p = &wk;
    cParts* parts;
    u16 flag;

    if (type == 0 || type == 4) {
        flag = 0x21;
    } else {
        flag = 0x41;
    }
    if (type != 4) {
        u32 bit = 0x8000;
        yarare.h = 500.0f;
        if (!(em_flag & bit)) {
            YarareAddCube(this, &p->yarare[3], 0.0f, -300.0f, 0.0f, 300.0f, 600.0f, 65.0f, 2, flag);
        } else {
            parts = getPartsPtr(1);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
        bit >>= 1;
        if (!(em_flag & bit)) {
            YarareAddCube(this, &p->yarare[4], 0.0f, -300.0f, 0.0f, 300.0f, 600.0f, 65.0f, 3, flag);
        } else {
            parts = getPartsPtr(2);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
        bit >>= 1;
        if (!(em_flag & bit)) {
            YarareAddCube(this, &p->yarare[5], 0.0f, -300.0f, 0.0f, 300.0f, 600.0f, 65.0f, 4, flag);
        } else {
            parts = getPartsPtr(3);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
        bit >>= 1;
        if (!(em_flag & bit)) {
            YarareAddCube(this, &p->yarare[6], 0.0f, -300.0f, 0.0f, 300.0f, 600.0f, 65.0f, 5, flag);
        } else {
            parts = getPartsPtr(4);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
        bit >>= 1;
        if (!(em_flag & bit)) {
            YarareAddCube(this, &p->yarare[7], 0.0f, -300.0f, 0.0f, 300.0f, 600.0f, 65.0f, 6, flag);
        } else {
            parts = getPartsPtr(5);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
        bit >>= 1;
        if (!(em_flag & bit)) {
            YarareAddCube(this, &p->yarare[8], 0.0f, -300.0f, 0.0f, 300.0f, 600.0f, 65.0f, 7, flag);
        } else {
            parts = getPartsPtr(6);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
        bit >>= 1;
        if (!(em_flag & bit)) {
            YarareAddCube(this, &p->yarare[9], 0.0f, -300.0f, 0.0f, 300.0f, 600.0f, 65.0f, 8, flag);
        } else {
            parts = getPartsPtr(7);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
        bit >>= 1;
        if (!(em_flag & bit)) {
            YarareAddCube(this, &p->yarare[10], 0.0f, -300.0f, 0.0f, 300.0f, 600.0f, 65.0f, 9, flag);
        } else {
            parts = getPartsPtr(8);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
    } else {
        u16* flg = GetEtcFlgPtr(p->etc, pG->room_no);
        parts = getPartsPtr(1);
        YarareAddCube(this, &p->yarare[3], 0.0f, -350.0f, 0.0f, 350.0f, 700.0f, 65.0f, 2, flag);
        parts->sca.x = 1.0f;
        parts->sca.y = 1.0f;
        parts->sca.z = 1.0f;
        if (flg && *flg & 8) {
            p->yarare[3].flag &= ~1;
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
            em_flag |= 0xFFC0;
        }
    }
}

/* 0 = it can be opened, 1 = it is open or gone, 2 = something stands in front of it, 3 = it is locked */
u32 cEmDoor::ckOpen()
{
    EM_DOOR_WORK* p = &wk;

    if (hp <= 0) {
        return 1;
    }
    if (wk.flag & 1) {
        return 3;
    }
    if (em_flag & 0x20000000) {
        return 1;
    }
    if (p->lock_hp > 0) {
        return 3;
    }
    if (p->lock_back_hp > 0) {
        return 3;
    }
    if (p->chain_hp[0] > 0) {
        return 3;
    }
    if (p->chain_hp[1] > 0) {
        return 3;
    }
    if (p->chain_hp[2] > 0) {
        return 3;
    }
    if (!ckObj()) {
        return 2;
    }
    if (p->key != KEY_FLAG_NONE && !Flg_ck(pG->door_flag, p->key)) {
        return 3;
    }
    return 0;
}

/* Does one more kick open it? */
int cEmDoor::ckKick(tagVec*)
{
    EM_DOOR_WORK* p = &wk;
    Mtx mat;
    Vec v;

    if (p->key != KEY_FLAG_NONE && !Flg_ck(pG->door_flag, p->key)) {
        return 0;
    }
    if (p->lock_hp >= 2) {
        return 0;
    }
    if (p->lock_back_hp >= 2) {
        return 0;
    }
    if (p->chain_hp[0] + p->chain_hp[1] + p->chain_hp[2] >= 2) {
        return 0;
    }
    PSMTXRotRad(mat, 'y', p->base_ang);
    TransMatrix(mat, pos);
    v.x = -1000.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    PSMTXMultVec(mat, &v, &v);
    return 1;
}

/* from: where who opens it stands; down: it falls down */
void cEmDoor::setOpen(tagVec* from, u32 kick, u32 no_se, u32 down)
{
    if (hp <= 0) {
        return;
    }
    wk.open_pos = *(Vec*)from;
    switch (type) {
    case 2:
    case 3:
        if (kick) {
            setRno(1, R1_DOWN, 0, 1);
        } else {
            setRno(1, R1_DOWN, 0, 0);
        }
        break;
    default:
        if (down) {
            if (kick) {
                setRno(1, R1_DOWN, 0, 1);
            } else {
                setRno(1, R1_DOWN, 0, 0);
            }
        } else {
            if (kick) {
                setRno(1, R1_OPEN, 0, 1);
            } else {
                setRno(1, R1_OPEN, 0, 0);
            }
        }
        break;
    }
    em_flag |= 0x20000000;
    breakAll(this);
    if (no_se) {
        return;
    }
    switch (type) {
    case 0:
    case 6:
    default:
        if (kick) {
            SndCall(1, 0x1E, &pos, 0, 0, this);
        } else {
            SndCall(1, 0x19, &pos, 0, 0, this);
        }
        break;
    case 1:
    case 4:
    case 5:
    case 7:
        if (kick) {
            SndCall(1, 0x20, &pos, 0, 0, this);
        } else {
            SndCall(1, 0x1C, &pos, 0, 0, this);
        }
        break;
    case 2:
        if (kick) {
            SndCall(6, 0x17, &pos, 0, 0, this);
        } else {
            SndCall(1, 0x1C, &pos, 0, 0, this);
        }
        break;
    case 3:
        if (kick) {
            SndCall(6, 0x2C, &pos, 0, 0, this);
        } else {
            SndCall(6, 0x2C, &pos, 0, 0, this);
        }
        break;
    }
}

/* The same by hand; faster when the partner is near. */
void cEmDoor::setOpen2(u32 back)
{
    if (hp <= 0) {
        return;
    }
    int near = 0;
    if (pSUB && pSUB->pl_dist < 25000000.0f) {
        near = 1;
    }
    if (near) {
        if (back) {
            setRno(1, R1_OPEN_MOTION, 0, 3);
        } else {
            setRno(1, R1_OPEN_MOTION, 0, 2);
        }
    } else {
        if (back) {
            setRno(1, R1_OPEN_MOTION, 0, 1);
        } else {
            setRno(1, R1_OPEN_MOTION, 0, 0);
        }
    }
    em_flag |= 0x20000000;
    breakAll(this);
}

/* kind: 0 = a blow, 1 = a kick, 2 = its echo, which breaks nothing */
void cEmDoor::setShock(u32 kind, tagVec* from, u32 no_se)
{
    EM_DOOR_WORK* p = &wk;

    if (hp <= 0) {
        return;
    }
    float ang = ABSF(Muku(&pos, from, p->base_ang, PI));
    if (ang < PI / 2) {
        if (p->lock) {
            EstSet(p->lock, -1, NULL, NULL, 0xCD, 1, 0, 0, p->lock, NULL);
            p->lock_ang = -PI / 2;
        }
    } else {
        if (p->lock_back) {
            EstSet(p->lock_back, -1, NULL, NULL, 0xCD, 1, 0, 0, p->lock_back, NULL);
            p->lock_back_ang = -PI / 2;
        }
    }
    if (p->chain) {
        for (u32 i = 0; i < 3; i++) {
            if (p->chain_hp[i] > 0) {
                switch (i) {
                case 0:
                    EstSet(p->chain, -1, NULL, NULL, 0xCF, 4, 0, 0, p->chain, NULL);
                    break;
                case 1:
                    EstSet(p->chain, -1, NULL, NULL, 0xCF, 5, 0, 0, p->chain, NULL);
                    break;
                case 2:
                    EstSet(p->chain, -1, NULL, NULL, 0xCF, 6, 0, 0, p->chain, NULL);
                    break;
                }
                break;
            }
        }
        p->chain_ang = -PI / 2;
        if (kind != 2) {
            SndCall(6, 0x15, &pos, 0, 0, this);
        }
    }
    if (kind == 2) {
        return;
    }
    if (ang < PI / 2) {
        if (p->lock) {
            if (p->lock_hp >= 2) {
                p->lock_hp--;
                if (Rnd() & 1 && !(p->flag & 2) && p->lock_hp >= 2) {
                    p->lock_hp--;
                }
            }
            EstSet(p->lock, -1, NULL, NULL, 0xCD, 1, 0, 0, p->lock, NULL);
            p->lock_ang = -PI / 2;
        }
    } else {
        if (p->lock_back) {
            if (p->lock_back_hp >= 2) {
                p->lock_back_hp--;
                if (Rnd() & 1 && !(p->flag & 2) && p->lock_back_hp >= 2) {
                    p->lock_back_hp--;
                }
            }
            EstSet(p->lock_back, -1, NULL, NULL, 0xCD, 1, 0, 0, p->lock_back, NULL);
            p->lock_back_ang = -PI / 2;
        }
    }
    if (p->chain) {
        for (u32 i = 0; i < 3; i++) {
            if (p->chain_hp[i] > 0) {
                p->chain_hp[i]--;
                if (p->chain_hp[i] <= 0) {
                    p->chain_hp[i] = 1;
                    breakChain(this, i);
                }
                break;
            }
        }
    }
    if (!no_se) {
        switch (type) {
        case 0:
        case 6:
        default:
            if (kind) {
                SndCall(1, 0x1D, &pos, 0, 0, this);
            } else {
                SndCall(1, 0x18, &pos, 0, 0, this);
            }
            break;
        case 1:
        case 2:
        case 4:
        case 5:
        case 7:
            if (kind) {
                SndCall(1, 0x1F, &pos, 0, 0, this);
            } else {
                SndCall(1, 0x1B, &pos, 0, 0, this);
            }
            break;
        case 3:
            if (kind) {
                SndCall(6, 0x2B, &pos, 0, 0, this);
            } else {
                SndCall(6, 0x2B, &pos, 0, 0, this);
            }
            break;
        }
        if (p->lock_back || p->lock) {
            SndCall(6, 0x5D, &pos, 0, 0, this);
        }
    }
    setRno(1, R1_SHOCK, 0, 0);
}

void cEmDoor::setBreak(tagVec* from)
{
    EM_DOOR_WORK* p = &wk;

    if (hp <= 0) {
        return;
    }
    breakAll(this);
    switch (type) {
    case 2:
    case 3:
        setOpen(from, 0, 0, 0);
        return;
    }
    EstSet(this, -1, NULL, NULL, p->eff, 6, 0, 0, this, NULL);
    SndCall(6, 0x37, &pos, 0, 0, this);
    hp = 0;
    setRno(1, R1_BROKEN, 0, 0);
}

/* The player can open it when he stands in front of it and looks at it. */
static void setActBtn(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    Vec v;

    if (em->em_flag & 0x20000000) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    if (em->wk.flag & 1) {
        return;
    }
    if (wk->key != KEY_FLAG_NONE && !Flg_ck(pG->door_flag, wk->key)) {
        return;
    }
    float ang = ABSF(Muku2(wk->base_ang, pPL->ang.y, PI));
    if (ang > PI / 4 && ang < PI * 3.0f / 4.0f) {
        return;
    }
    PSMTXMultVec(wk->inv_mat, &pPL->pos, &v);
    if (ang < PI / 2) {
        if (v.z > 0.0f) {
            return;
        }
        if (v.z < -800.0f) {
            return;
        }
        if (v.x > wk->width) {
            return;
        }
        if (wk->pair) {
            if (v.x < -(wk->width + 250.0f)) {
                return;
            }
        } else {
            if (v.x < -wk->width) {
                return;
            }
        }
    } else {
        if (v.z < 0.0f) {
            return;
        }
        if (v.z > 800.0f) {
            return;
        }
        if (wk->pair) {
            if (v.x > wk->width + 250.0f) {
                return;
            }
        } else {
            if (v.x > wk->width) {
                return;
            }
        }
        if (v.x < -wk->width) {
            return;
        }
    }
    if (v.y > 500.0f) {
        return;
    }
    if (v.y < -500.0f) {
        return;
    }
    if (wk->pair && v.x < -250.0f && wk->pair->ckOpen() == 0) {
        ActBtn.set(ACTION_TYPE_OPEN, SCE_PRIORITY_5, (void*)pushButtonPair, em, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    } else {
        ActBtn.set(ACTION_TYPE_OPEN, SCE_PRIORITY_5, (void*)pushButton, em, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    }
}

static void pushButton(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    int kick = 0;

    if (em->ckOpen()) {
        kick = 1;
    }
    if (wk->pair && wk->pair->ckOpen() >= 2) {
        kick = 1;
    }
    switch (em->type) {
    case 2:
        kick = 1;
        break;
    case 3:
        kick = 1;
        break;
    }
    if (kick) {
        SetPlDamage(em, plKick);
    } else {
        SetPlDamage(em, plOpen);
    }
}

/* Both wings. */
static void pushButtonPair(cEmDoor* em)
{
    EM_DOOR_WORK* wk = &em->wk;
    int kick = 0;

    if (em->ckOpen()) {
        kick = 1;
    }
    if (wk->pair && wk->pair->ckOpen() >= 2) {
        kick = 1;
    }
    switch (em->type) {
    case 2:
        kick = 1;
        break;
    case 3:
        kick = 1;
        break;
    }
    if (kick) {
        SetPlDamage(em, plKick);
        pPL->r_no[3] = 1;
    } else {
        SetPlDamage(em, plOpen);
        pPL->r_no[3] = 1;
    }
}

/* The player kicks at it, or kicks it open. */
static void plKick(cPlayer* pl)
{
    EM_DOOR_WORK* wk = &((cEmDoor*)pPL->catch_em)->wk;
    cEmDoor* em = (cEmDoor*)pl->catch_em;
    u8 hokan;

    pl->motion_data = pPL->catch_em->motion_data;
    if (pl->r_no[2] == 0 || pl->r_no[2] == 4) {
        if (em->ckKick(&pPL->pos) && (wk->pair == NULL || wk->pair->ckKick(&pPL->pos))) {
            if (pl->r_no[2] == 0) {
                pl->r_no[2] = 2;
            }
            if (pl->r_no[2] == 4) {
                pl->r_no[2] = 6;
            }
        }
    }
    hokan = 0;
    if (pl->r_no[2] == 4) {
        pl->r_no[2] = 0;
        hokan = 6;
    }
    if (pl->r_no[2] == 6) {
        pl->r_no[2] = 2;
        hokan = 6;
    }
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)PlData(29), NULL, 5, 1, hokan);
        pl->r_no[2]++;
    case 1:
        if (pl->motion.seq_frame > 13.7f && pl->motion.seq_frame < 14.3f) {
            em->setShock(1, &pl->pos, 0);
            if (pl->r_no[3]) {
                if (wk->pair && !(wk->pair->em_flag & 0x10000000)) {
                    wk->pair->setShock(1, &pl->pos, 1);
                }
            }
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = pl->pos;
            pG->sound_kind = 0;
        }
        if (pl->motion.seq_frame > 16.7f && pl->motion.seq_frame < 17.3f) {
            em->setShock(2, &pl->pos, 0);
            if (pl->r_no[3]) {
                if (wk->pair && !(wk->pair->em_flag & 0x10000000)) {
                    wk->pair->setShock(2, &pl->pos, 1);
                }
            }
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, (void*)PlData(28), NULL, 5, 1, hokan);
        pl->r_no[2]++;
    case 3:
        if (pl->motion.seq_frame > 13.7f && pl->motion.seq_frame < 14.3f) {
            Vec v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -500.0f;
            PSMTXMultVec(pl->mat, &v, &v);
            em->setOpen(&v, 1, 0, 0);
            if (pl->r_no[3]) {
                if (wk->pair && !(wk->pair->em_flag & 0x10000000)) {
                    wk->pair->setOpen(&v, 1, 0, 0);
                    wk->pair->setSeCancel();
                }
            }
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = pl->pos;
            pG->sound_kind = 0;
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* The player opens it by hand. */
static void plOpen(cPlayer* pl)
{
    EM_DOOR_WORK* wk = &((cEmDoor*)pPL->catch_em)->wk;
    cEmDoor* em = (cEmDoor*)pl->catch_em;
    Vec v;

    pl->motion_data = pPL->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        if (ABSF(Muku2(pl->ang.y, em->ang.y, PI)) > PI / 2) {
            v.x = -638.54f;
            v.y = 0.0f;
            v.z = 440.4f;
            PSMTXMultVec(pl->catch_em->mat, &v, &v);
            PSVECSubtract(&v, &pPL->pos, &pl->work_vec);
            pl->work_vec.y = 0.0f;
            pl->work_f = pl->catch_em->ang.y + PI;
            pl->work_f = LIMIT_ANGLE(pl->work_f);
            MotionSetCore(pl, &pl->motion, (void*)PlData(30), NULL, 5, 1, 0);
            em->setOpen2(0);
            if (pl->r_no[3]) {
                if (wk->pair && !(wk->pair->em_flag & 0x10000000)) {
                    wk->pair->setOpen2(1);
                    wk->pair->setSeCancel();
                }
            }
        } else {
            v.x = -638.54f;
            v.y = 0.0f;
            v.z = -440.4f;
            PSMTXMultVec(pl->catch_em->mat, &v, &v);
            PSVECSubtract(&v, &pPL->pos, &pl->work_vec);
            pl->work_vec.y = 0.0f;
            pl->work_f = pl->catch_em->ang.y;
            MotionSetCore(pl, &pl->motion, (void*)PlData(30), NULL, 5, 1, 0);
            em->setOpen2(1);
            if (pl->r_no[3]) {
                if (wk->pair && !(wk->pair->em_flag & 0x10000000)) {
                    wk->pair->setOpen2(0);
                    wk->pair->setSeCancel();
                }
            }
        }
        pl->dmg_info.set(0, 38);
        pl->atari_info.offOba();
        pl->work0 = 45;
        pl->r_no[2]++;
    case 1:
        pl->ang.y += Muku2(pl->ang.y, pl->work_f, PI / 16);
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        if (pl->r_no[3] == 0) {
            PSVECScale(&pl->work_vec, &v, 0.1f);
            PSVECAdd(&pl->pos, &v, &pl->pos);
            PSVECSubtract(&pl->work_vec, &v, &pl->work_vec);
        }
        if (MotionMove(pl, NULL)) {
            pl->atari_info.onOba();
            EndPlDamage();
            pl->dmg_info.set(0, 10);
            break;
        }
        if (pl->work0) {
            pl->work0--;
            if (Key.trg & 0x400) {
                u8 both = pl->r_no[3];
                SetPlDamage(pl->catch_em, plKick);
                pl->r_no[3] = both;
                pl->r_no[2] = 4;
                em->r_no[0] = 1;
                em->r_no[1] = R1_STAND;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                if (pl->r_no[3] && wk->pair) {
                    wk->pair->r_no[0] = 1;
                    wk->pair->r_no[1] = 0;
                    wk->pair->r_no[2] = 0;
                    wk->pair->r_no[3] = 0;
                }
            }
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* Is the point of the rack, in the matrix of the door, in front of it? */
#define RACK_POINT_CHECK(px, pz)                                                                   \
    v.x = px;                                                                                      \
    v.y = 0.0f;                                                                                    \
    v.z = pz;                                                                                      \
    PSMTXMultVec(rack->mat, &v, &v);                                                        \
    PSMTXMultVec(p->inv_mat, &v, &v);                                                              \
    if (v.x < w && v.x > -w && v.z < 600.0f && v.z > -600.0f && v.y < 1000.0f && v.y > -1000.0f) { \
        return 0;                                                                                  \
    }

/* 0 = a rack stands in front of it */
int cEmDoor::ckObj()
{
    EM_DOOR_WORK* p = &wk;
    float w = p->width;
    Vec v;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmRack* rack = (cEmRack*)EmMgr.fastAt(i);
        if (!rack->isAlive() || rack->id != EM_ID_RACK || rack->hp <= 0) {
            continue;
        }
        if (SQ_DIST_XZ(&pos, &rack->pos) > 16000000.0f) {
            continue;
        }
        EM_RACK_WORK* rack_wk = &rack->wk;
        RACK_POINT_CHECK(rack_wk->w, rack_wk->d)
        RACK_POINT_CHECK(rack_wk->w, -rack_wk->d)
        RACK_POINT_CHECK(-rack_wk->w, rack_wk->d)
        RACK_POINT_CHECK(-rack_wk->w, -rack_wk->d)
        RACK_POINT_CHECK(0.0f, rack_wk->d)
        RACK_POINT_CHECK(0.0f, -rack_wk->d)
        RACK_POINT_CHECK(rack_wk->w, 0.0f)
        RACK_POINT_CHECK(-rack_wk->w, 0.0f)
    }
    return 1;
}

/* It stays open until setNormal. */
void cEmDoor::setOpenLock(u8 back)
{
    setRno(1, R1_OPEN_LOCK, 0, back);
    em_flag |= 0x20000000;
    wk.flag |= 1;
}

/* It stays shut until setNormal. */
void cEmDoor::setCloseLock()
{
    setRno(1, R1_CLOSE_LOCK, 0, 0);
    em_flag &= ~0x20000000;
    wk.flag |= 1;
}

void cEmDoor::setClose()
{
    setRno(1, R1_STAND, 0, 0);
    ang.y = wk.base_ang;
    calcMatrix(this);
}

void cEmDoor::setDowned(u8 dir)
{
    EM_DOOR_WORK* p = &wk;

    p->dir = dir;
    u16* flg = GetEtcFlgPtr(p->etc, pG->room_no);
    if (flg) {
        *flg |= 1;
        if (p->dir == 0) {
            *flg |= 0x40;
        } else {
            *flg |= 0x80;
        }
    }
    setRno(1, R1_DOWNED, 0, 0);
}

void cEmDoor::setNormal()
{
    wk.flag &= ~1;
}

void cEmDoor::setKey(KEY_FLAG no)
{
    wk.key = no;
}

/* The shut door that em stands in front of. */
cEmDoor* DoorOpenCk(cEm* em)
{
    Vec v;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmDoor* door = (cEmDoor*)EmMgr.fastAt(i);
        if (!door->isAlive() || door->id != EM_ID_DOOR || door->hp <= 0) {
            continue;
        }
        if (SQ_DIST(&em->pos, &door->pos) > 4000000.0f) {
            continue;
        }
        EM_DOOR_WORK* wk = &door->wk;
        float ang = ABSF(Muku2(wk->base_ang, em->ang.y, PI));
        if (ang > PI / 4 && ang < PI * 3.0f / 4.0f) {
            continue;
        }
        PSMTXMultVec(wk->inv_mat, &em->pos, &v);
        if (ang < PI / 2) {
            if (v.z > 0.0f) {
                continue;
            }
            if (v.z < -800.0f) {
                continue;
            }
        } else {
            if (v.z < 0.0f) {
                continue;
            }
            if (v.z > 800.0f) {
                continue;
            }
        }
        if (v.x > wk->width) {
            continue;
        }
        if (v.x < -wk->width) {
            continue;
        }
        if (v.y > 500.0f) {
            continue;
        }
        if (v.y < -500.0f) {
            continue;
        }
        switch (door->ckOpen()) {
        case 1:
            break;
        case 0:
            return door;
        case 2:
            return door;
        case 3:
            return door;
        default:
            return door;
        }
    }
    return NULL;
}

void SubOpenDoorSet(cEmDoor* em)
{
    SetSubDamage(em, subKick);
}

/* The partner kicks it open. */
static void subKick()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cEmDoor* em = (cEmDoor*)sub->catch_em;

    if (sub->r_no[2] == 0 && em->ckKick(&sub->pos)) {
        sub->r_no[2] = 2;
    }
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 46), NULL, 5, 1, 0);
        sub->work0 = 14;
        sub->r_no[2]++;
    case 1:
        if (sub->work0 && --sub->work0 == 0) {
            em->setShock(1, &sub->pos, 0);
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = sub->pos;
            pG->sound_kind = 0;
        }
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
            sub->dmg_info.set(0, 30);
        }
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 45), NULL, 5, 1, 0);
        sub->work0 = 14;
        sub->r_no[2]++;
    case 3:
        if (sub->work0 && --sub->work0 == 0) {
            em->setOpen(&sub->pos, 1, 0, 0);
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = sub->pos;
            pG->sound_kind = 0;
        }
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
        }
        break;
    }
}

/* The weapons that stick in it fall down. */
static void dropArrows(cEmDoor* em)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmWep* wep = (cEmWep*)EmMgr.fastAt(i);
        if (!wep->isAlive() || wep->id != EM_ID_WEP) {
            continue;
        }
        if (SQ_DIST(&wep->pos, &em->pos) > 25000000.0f) {
            continue;
        }
        wep->setWaitDrop();
    }
}

/* The other wing. */
void cEmDoor::setDoor(cEmDoor* em)
{
    EM_DOOR_WORK* p = &wk;

    if (em) {
        p->pair = em;
        em->wk.pair = this;
    }
}

void cEmDoor::setSeCancel()
{
    wk.se_cancel = 1;
}
