/* A cupboard or a shelf: it can be pushed, knocked over and broken. */
#include "new.h"
#include "em_rack.h"
#include "EtcModel.h"
#include "atari.h"
#include "dmg.h"
#include "em_atck.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

static void checkDamage(cEmRack* em);
static void r0_init(cEmRack* em);
static void r0_move(cEmRack* em);
static void r1_stand(cEmRack* em);
static void r1_down(cEmRack* em);
static void r1_broken(cEmRack* em);
static void r1_shock(cEmRack* em);
static void setAt(cEmRack* em);
static void clearAt(cEmRack* em);
static void initYarare(cEmRack* em);

static void (*rack_r0_tbl[5])(cEmRack*) = { r0_init, r0_move, NULL, NULL, (void (*)(cEmRack*))Em_R0_Scenario };
/* r_no[1]: what it does */
enum { R1_STAND, R1_DOWN, R1_BROKEN, R1_SHOCK };

static void (*rack_r1_tbl[4])(cEmRack*) = { r1_stand, r1_down, r1_broken, r1_shock };

cEmRack* SetRack(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 no)
{
    cEmRack* em = (cEmRack*)EmMgr.create(EM_ID_RACK);
    if (em == NULL) {
        return NULL;
    }
    EM_RACK_WORK* wk = &em->wk;
    wk->no = no;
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
    EtcSetAddAmb(em, ETC_AMB_KIND_RACK);
    wk->eff = 0xFF;
    em->type = type;
    switch (em->type) {
    case 0:
    default:
        wk->w = 700.0f;
        wk->h = 1000.0f;
        wk->d = 400.0f;
        break;
    case 1:
        wk->w = 700.0f;
        wk->h = 2000.0f;
        wk->d = 400.0f;
        break;
    case 2:
        wk->w = 750.0f;
        wk->h = 1500.0f;
        wk->d = 750.0f;
        break;
    case 3:
        wk->w = 600.0f;
        wk->h = 4100.0f;
        wk->d = 600.0f;
        break;
    case 5:
        wk->w = 600.0f;
        wk->h = 2400.0f;
        wk->d = 600.0f;
        break;
    case 4:
        wk->w = 1650.0f;
        wk->h = 2250.0f;
        wk->d = 1400.0f;
        break;
    }
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 0x10);
    em->target_kind = 0;
    em->target.x = 0.0f;
    em->target.y = 0.0f;
    em->target.z = 0.0f;
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    em->range_flag = 0;
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~BE_FOOT_SHADOW;
    em->atari_info.init(0.0f, wk->h * 0.5f, 0.0f, wk->w - 100.0f, wk->d - 100.0f, wk->d - 100.0f, wk->h * 0.5f);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    em->atari_info.offSca();
    wk->field_0x124 = 0;
    wk->eat[2] = NULL;
    wk->eat[1] = NULL;
    wk->eat[0] = NULL;
    initYarare(em);
    wk->flag = 0;
    wk->glass = 0.0f;
    if (em->type == 1) {
        wk->glass = 1.0f;
    }
    wk->no = no;
    u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
    if (flg && *flg & 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->setRno(1, R1_BROKEN, 0, 4);
    } else {
        em->setRno(1, R1_STAND, 0, 0);
    }
    setAt(em);
    return em;
}

static void checkDamage(cEmRack* em)
{
    EM_RACK_WORK* wk = &em->wk;
    Vec pos;

    if (em->hp > 0 && (s32)em->em_flag >= 0) {
        switch (em->type) {
        case 0:
        case 1:
            switch (DmgMgr.hitCheck(&em->pos, &pos)) {
            case DMG_TYPE_FIRE:
            case DMG_TYPE_FIRE_4:
            case DMG_TYPE_FIRE_5:
            case DMG_TYPE_FIRE_7:
                em->hp = 0;
                em->setRno(1, R1_BROKEN, 0, 0);
                return;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            break;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if ((s32)em->em_flag < 0) {
        return;
    }
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
    }
    switch (em->type) {
    case 2:
    case 3:
    case 5:
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 1, 0, 0, 0);
        }
        return;
    }
    YARARE_INFO* yarare = em->dmg_info.yarare;
    switch (em->dmg_info.kind) {
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 1, 0, 0, 0);
        }
        em->hp -= 100;
        if (em->hp <= 0) {
            em->hp = 0;
            em->setRno(1, R1_BROKEN, 0, 0);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (yarare->dist2 < 36000000.0f) {
            if (wk->glass <= 0.0f) {
                em->setRno(1, R1_BROKEN, 0, 3);
                break;
            }
            if (yarare->parts_no != 0) {
                if (wk->eff != 0xFF) {
                    EstSet(em, -1, NULL, NULL, wk->eff, 6, 0, 0, em, NULL);
                }
                SndCall(6, 0x36, &em->pos, 0, 0, em);
                cParts* parts = em->getPartsPtr(1);
                parts->sca.x = 0.0f;
                parts->sca.y = 0.0f;
                parts->sca.z = 0.0f;
                yarare->flag &= ~1;
                break;
            }
            wk->glass = 0.0f;
        }
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 2, 0, 0, 0);
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_TOMPSON:
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_SPEAR:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        em->setRno(1, R1_BROKEN, 0, 2);
        break;
    case WEP_NONE:
    case WEP_KICK:
        em->setDown(&em->dmg_info.pos);
        break;
    }
}

void cEmRack::move()
{
    checkDamage(this);
    rack_r0_tbl[r_no[0]](this);
    if (hp > 0) {
        EmAtCheck(this);
        atari_info.move();
    }
    setAt(this);
}

static void r0_init(cEmRack* em)
{
    em->setRno(1, R1_STAND, 0, 0);
}

static void r0_move(cEmRack* em)
{
    rack_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmRack* em)
{
    EM_RACK_WORK* wk = &em->wk;

    if (MotionCheckCrossFrame(&em->motion, 2.0f) && wk->eff != 0xFF) {
        if (em->type == 1) {
            EstSet(em, -1, NULL, NULL, wk->eff, 7, 0, 0, em, NULL);
        } else {
            EstSet(em, -1, NULL, NULL, wk->eff, 5, 0, 0, em, NULL);
        }
    }
    em->matUpdate();
}

/* It falls over: r_no[3] = to which side. */
static void r1_down(cEmRack* em)
{
    EM_RACK_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->down_speed = 0.0f;
        em->hp = 0;
        em->r_no[2]++;
    case 1:
        cParts* parts = em->getPartsPtr(0);
        int end = 0;
        switch (em->r_no[3]) {
        case 0:
        default:
            parts->ang.x += wk->down_speed;
            if (parts->ang.x > PI * 0.4f) {
                end = 1;
            }
            break;
        case 1:
            parts->ang.x -= wk->down_speed;
            if (parts->ang.x < -PI * 0.4f) {
                end = 1;
            }
            break;
        case 2:
            parts->ang.z += wk->down_speed;
            if (parts->ang.z > PI * 0.4f) {
                end = 1;
            }
            break;
        case 3:
            parts->ang.z -= wk->down_speed;
            if (parts->ang.z < -PI * 0.4f) {
                end = 1;
            }
            break;
        }
        wk->down_speed += 0.01f;
        if (end) {
            em->setRno(1, R1_BROKEN, 0, 1);
        }
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* r_no[3]: how it broke, 4 = it was already broken when the room began */
static void r1_broken(cEmRack* em)
{
    EM_RACK_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        switch (em->type) {
        default:
            if (wk->eff != 0xFF) {
                switch (em->r_no[3]) {
                case 0:
                default:
                    EstSet(em, -1, NULL, NULL, wk->eff, 3, 0, 0, em, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                case 1:
                    EstSet(em, -1, NULL, NULL, wk->eff, 5, 0, 0, em, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                case 2:
                    EstSet(em, -1, NULL, NULL, wk->eff, 0, 0, 0, em, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                case 3:
                    EstSet(em, -1, NULL, NULL, wk->eff, 4, 0, 0, em, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                case 4:
                    break;
                }
            }
            break;
        case 4:
            if (wk->eff != 0xFF) {
                switch (em->r_no[3]) {
                case 0:
                default:
                    EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                case 1:
                    EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 5, 0, 0, NULL, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                case 2:
                    EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 0, 0, 0, NULL, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                case 3:
                    EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 4, 0, 0, NULL, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                case 4:
                    break;
                case 5:
                    EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0x33, &em->pos, 0, 0, em);
                    break;
                }
            }
            break;
        case 2:
        case 3:
        case 5:
            break;
        }
        clearAt(em);
        em->r_no[2]++;
    }
}

/* It shakes for a moment. */
static void r1_shock(cEmRack* em)
{
    EM_RACK_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 7;
        em->hp -= 50;
        if (em->hp <= 0) {
            em->hp = 1;
        }
        SndCall(6, 0x5F, &em->pos, 0, 0, em);
        em->r_no[2]++;
    case 1:
        cParts* parts;
        if (em->type == 0) {
            parts = em->getPartsPtr(1);
        } else {
            parts = em->getPartsPtr(0);
        }
        if (wk->timer) {
            wk->timer--;
            parts->ang.x = 0.0f;
            if (pG->frame_cnt[0] & 1) {
                parts->ang.x = fRand0_1() * (PI / 128) + PI / 128;
            }
        } else {
            parts->ang.y = 0.0f;
            em->setRno(1, R1_STAND, 0, 0);
        }
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* Its sides as a wall for shots, only while the player is near. */
static void setAt(cEmRack* em)
{
    EM_RACK_WORK* wk = &em->wk;
    Vec v[4];

    clearAt(em);
    if (em->hp <= 0) {
        return;
    }
    em->atari_info.onOba();
    if (wk->eat[0] && em->pl_dist > 225000000.0f) {
        return;
    }
    float w = wk->w - 100.0f;
    float d = wk->d - 100.0f;
    v[0].x = -w;
    v[0].y = 0.0f;
    v[0].z = -d;
    v[1].x = w;
    v[1].y = 0.0f;
    v[1].z = -d;
    v[2].x = w;
    v[2].y = 0.0f;
    v[2].z = d;
    v[3].x = -w;
    v[3].y = 0.0f;
    v[3].z = d;
    float h = em->type == 1 ? 1000.0f : wk->h;
    if (wk->eat[0] == NULL) {
        wk->eat[0] = EatMgr.create(&em->pos, &em->ang, v, h, 0x400000, 0);
    } else {
        wk->eat[0]->flag |= 4;
        wk->eat[0]->setCoord(em->pos, em->ang);
    }
    if (em->type == 1) {
        v[0].y = 1000.0f;
        v[1].y = 1000.0f;
        v[2].y = 1000.0f;
        v[3].y = 1000.0f;
        h = 500.0f;
        if (wk->eat[1] == NULL) {
            wk->eat[1] = EatMgr.create(&em->pos, &em->ang, v, h, 0x400000, 0);
        } else {
            wk->eat[1]->flag |= 4;
            wk->eat[1]->setCoord(em->pos, em->ang);
        }
        v[0].y = 1500.0f;
        v[1].y = 1500.0f;
        v[2].y = 1500.0f;
        v[3].y = 1500.0f;
        h = 500.0f;
        if (wk->eat[2] == NULL) {
            wk->eat[2] = EatMgr.create(&em->pos, &em->ang, v, h, 0x400000, 0);
        } else {
            wk->eat[2]->flag |= 4;
            wk->eat[2]->setCoord(em->pos, em->ang);
        }
    }
}

static void clearAt(cEmRack* em)
{
    EM_RACK_WORK* wk = &em->wk;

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
}

static void initYarare(cEmRack* em)
{
    EM_RACK_WORK* wk = &em->wk;

    switch (em->type) {
    case 0:
    default:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, wk->w, wk->h, wk->d, 0, 1);
        break;
    case 1:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, wk->w, wk->h, wk->d, 0, 1);
        YarareAddCube(em, &wk->yarare[0], 0.0f, 1800.0f, 0.0f, 700.0f, 200.0f, 400.0f, 0, 1);
        YarareAddCube(em, &wk->yarare[1], -600.0f, 0.0f, 0.0f, 100.0f, wk->h, 400.0f, 0, 1);
        YarareAddCube(em, &wk->yarare[2], 600.0f, 0.0f, 0.0f, 100.0f, wk->h, 400.0f, 0, 1);
        YarareAddCube(em, &wk->yarare[3], 0.0f, 1000.0f, 0.0f, 500.0f, 800.0f, 450.0f, 2, 1);
        break;
    case 2:
    case 3:
    case 5:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, wk->w, wk->h, wk->d, 0, 0x41);
        break;
    case 4:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, wk->w, wk->h, wk->d, 0, 0x41);
        break;
    }
}

void cEmRack::setBreak(tagVec*)
{
    if (type == 4) {
        setRno(1, R1_BROKEN, 0, 5);
    } else {
        setRno(1, R1_BROKEN, 0, 0);
    }
}

/* from: where the blow comes from, it falls to the other side */
void cEmRack::setDown(tagVec* from)
{
    if (hp <= 0) {
        return;
    }
    float dir = Muku(&pos, from, ang.y, PI);
    float diff = ABSF(dir);
    r_no[3] = dir < 0.0f ? 3 : 2;
    if (diff < PI / 4) {
        r_no[3] = 1;
    }
    if (diff > PI * 3 / 4) {
        r_no[3] = 0;
    }

    if (r_no[3] == 0 && type == 1) {
        setRno(1, R1_DOWN, 0);
    } else {
        setRno(1, R1_BROKEN, 0, 0);
    }
}

void cEmRack::setShock()
{
    setRno(1, R1_SHOCK, 0, 0);
}

void cEmRack::setEff(u8 no)
{
    wk.eff = no;
}

/* How far it can be pushed from here, to each side. */
void cEmRack::setRange(float back, float right, float front, float left)
{
    RotMatrix(range_mat, ang);
    TransMatrix(range_mat, pos);
    PSMTXInverse(range_mat, range_inv);
    range[0] = back > 0.0f ? back : 0.0f;
    range[1] = right > 0.0f ? right : 0.0f;
    range[2] = front > 0.0f ? front : 0.0f;
    range[3] = left > 0.0f ? left : 0.0f;
    range_flag |= 0x10;
}

/* Puts it back when it was pushed over the end of its range; dir = the side. */
int cEmRack::adjustRange(u8 dir)
{
    Vec v;
    int ret;

    if (!(range_flag & 0x10)) {
        return 0;
    }
    PSMTXMultVec(range_inv, &pos, &v);
    ret = 0;
    switch (dir) {
    case 0:
        if (v.z < -range[2]) {
            v.z = -range[2];
            ret = 1;
        }
        break;
    case 1:
        if (v.x > range[1]) {
            v.x = range[1];
            ret = 1;
        }
        break;
    case 2:
        if (v.z > range[0]) {
            v.z = range[0];
            ret = 1;
        }
        break;
    case 3:
        if (v.x < -range[3]) {
            v.x = -range[3];
            ret = 1;
        }
        break;
    }
    if (ret == 1) {
        PSMTXMultVec(range_mat, &v, &pos);
    }
    return ret;
}
