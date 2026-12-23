/* A window: it breaks, and the player can go through some. */
#include "new.h"
#include "em_window.h"
#include "EtcModel.h"
#include "atari.h"
#include "dmg.h"
#include "em_atck.h"
#include "em_rack.h"
#include "esp_call.h"
#include "est.h"
#include "event.h"
#include "flag.h"
#include "global.h"
#include "libc.h"
#include "math.h"
#include "motion.h"
#include "obj13.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "sub.h"
#include "vu0math.h"

struct WINDOW_DATA {
    s32 through;                     /* 0x00: 1 = one can go through it */
    s32 hard;                        /* 0x04: 0 = breaks with the first shot, 1 = with the second, 2 = with the fourth */
    s32 eff;                         /* 0x08: 1 = has an effect as long as it is whole */
    s32 break_eff;                   /* 0x0C: 1 = has an effect when it is broken */
    char break_model[12];            /* 0x10: the broken window, "" = none */
    char break_tpl[12];              /* 0x1C */
    Vec size;                        /* 0x30 */
    s32 center;                      /* 0x40: 1 = its position is its middle, not its lower edge */
    s32 thin;                        /* 0x44 */
    s32 frame;                       /* 0x48: 1 = has a frame around it */
    s32 amb;                         /* 0x4C: ETC_AMB_KIND */
    u8 ot_kind;                      /* 0x50 */
};

WINDOW_DATA WindowData[] = {
    { 1, 1, 0, 0, "et0001.bin", "et0000.tpl", { 1300.0f, 1400.0f, 1.0f }, 0, 1, 1, 6, 1 },
    { 1, 0, 0, 0, "et0701.bin", "et0700.tpl", { 1300.0f, 1400.0f, 1.0f }, 0, 1, 1, 6, 0 },
    { 0, 1, 0, 0, "et1d01.bin", "et1d00.tpl", { 2200.0f, 3800.0f, 1.0f }, 0, 1, 1, 6, 1 },
    { 0, 0, 1, 0, "", "", { 800.0f, 1010.0f, 1.0f }, 1, 1, 1, 6, 1 },
    { 1, 2, 1, 0, "et2901.bin", "et2900.tpl", { 2800.0f, 1400.0f, 1.0f }, 1, 1, 1, 6, 1 },
    { 0, 1, 0, 0, "et2c01.bin", "et2c00.tpl", { 1000.0f, 650.0f, 1.0f }, 0, 1, 1, 6, 1 },
    { 0, 0, 1, 0, "et3501.bin", "et3500.tpl", { 2400.0f, 1500.0f, 1.0f }, 1, 1, 0, 6, 1 },
    { 0, 0, 1, 0, "et3601.bin", "et3600.tpl", { 1400.0f, 1500.0f, 1.0f }, 1, 1, 0, 6, 1 },
    { 0, 0, 0, 0, "et4401.bin", "et4401.tpl", { 2600.0f, 200.0f, 1.0f }, 1, 1, 0, 6, 0 },
    { 0, 0, 1, 0, "", "", { 1500.0f, 700.0f, 1.0f }, 1, 1, 0, 6, 1 },
    { 1, 2, 1, 0, "et4a01.bin", "et4a00.tpl", { 2800.0f, 1400.0f, 1.0f }, 1, 1, 1, 6, 1 },
    { 0, 1, 1, 0, "et5001.bin", "et5000.tpl", { 1100.0f, 1100.0f, 1.0f }, 1, 1, 0, 6, 1 },
    { 0, 1, 1, 0, "et5101.bin", "et5101.tpl", { 800.0f, 900.0f, 1.0f }, 1, 1, 0, 6, 1 },
    { 0, 0, 1, 0, "et5201.bin", "et5201.tpl", { 1000.0f, 1400.0f, 1000.0f }, 1, 0, 0, 6, 1 },
    { 0, 0, 1, 0, "et5301.bin", "et5301.tpl", { 400.0f, 2000.0f, 400.0f }, 1, 0, 0, 6, 1 },
    { 0, 0, 1, 1, "", "", { 570.0f, 480.0f, 1.0f }, 1, 1, 0, 6, 1 },
    { 0, 1, 0, 0, "et5501.bin", "et5501.tpl", { 3600.0f, 2000.0f, 1.0f }, 1, 1, 0, 7, 1 },
    { 0, 1, 0, 0, "et5601.bin", "et5601.tpl", { 1500.0f, 1500.0f, 1.0f }, 1, 1, 0, 7, 1 },
    { 0, 1, 0, 0, "et5701.bin", "et5701.tpl", { 1500.0f, 1500.0f, 1.0f }, 1, 1, 0, 7, 1 },
    { 0, 1, 0, 0, "et5801.bin", "et5801.tpl", { 1200.0f, 1400.0f, 1.0f }, 1, 1, 0, 14, 0 },
    { 0, 1, 0, 0, "et5a01.bin", "et5a01.tpl", { 1200.0f, 1400.0f, 1.0f }, 1, 1, 0, 15, 0 },
    { 0, 1, 0, 0, "et5b01.bin", "et5b01.tpl", { 650.0f, 1100.0f, 1.0f }, 1, 1, 0, 15, 1 },
    { 0, 1, 0, 0, "et5c01.bin", "et5c01.tpl", { 650.0f, 1100.0f, 1.0f }, 1, 1, 0, 15, 1 },
    { 0, 1, 0, 0, "et5d01.bin", "et5d01.tpl", { 1700.0f, 1000.0f, 1.0f }, 1, 1, 0, 16, 0 },
    { 0, 1, 0, 0, "et5e01.bin", "et5e01.tpl", { 1700.0f, 1000.0f, 1.0f }, 1, 1, 0, 16, 0 },
    { 0, 1, 0, 0, "et5f01.bin", "et5f01.tpl", { 2800.0f, 1600.0f, 1.0f }, 1, 1, 0, 15, 0 },
    { 0, 1, 0, 0, "et6001.bin", "et6001.tpl", { 2800.0f, 1600.0f, 1.0f }, 1, 1, 0, 15, 0 },
    { 0, 0, 1, 1, "", "", { 570.0f, 480.0f, 1.0f }, 1, 1, 0, 6, 1 },
    { 0, 0, 1, 1, "", "", { 400.0f, 250.0f, 1.0f }, 1, 1, 0, 6, 1 },
};

static inline int isBreakModel(cEmWindow* em)
{
    return strcmp(WindowData[em->type].break_model, "");
}

cEmWindow* SetWindow(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 etc, u32 no)
{
    cEmWindow* em = (cEmWindow*)EmMgr.create(EM_ID_WINDOW);
    if (em == NULL) {
        return NULL;
    }
    if (!em->init(model, tpl, pos, ang, type, etc, no)) {
        em = NULL;
    }
    return em;
}

int GetWindowSize(tagVec* size, cEmWindow* em)
{
    if (size == NULL) {
        return 0;
    }
    if (em == NULL) {
        return 0;
    }
    if (em->id != EM_ID_WINDOW) {
        return 0;
    }
        size->x = WindowData[em->type].size.x;
        size->y = WindowData[em->type].size.y;
        size->z = WindowData[em->type].size.z;
    return 1;
}

/* Is the model that goes from one point to another in front of a window it can go through? */
int ChkWindow(cModel* model, tagVec* from, tagVec* to, FIELD_ID id, u16* status, tagVec* dir, tagVec* pos, cEmWindow** window)
{
    if (window) {
        *window = NULL;
    }
    if (model == NULL) {
        return 0;
    }
    SCE_AT_DATA_FIELD_INFO* info = SceAtCheckFieldInfo(*to);
    if (info == NULL) {
        return 0;
    }
    if (info->id != id) {
        return 0;
    }
    cEmWindow* em = (cEmWindow*)info->model;
    if (em) {
        if (em->id != EM_ID_WINDOW) {
            return 0;
        }
        if (model->id < 0x10) {
            if (!em->ChkEnableFence(cEmWindow::ENABLE_FENCE_PLAYER)) {
                return 0;
            }
        } else {
            if (!em->ChkEnableFence(cEmWindow::ENABLE_FENCE_ENEMY)) {
                return 0;
            }
        }
        if (model->id == 0 && !(em->ChkStatus() & 1) && em->type == 1) {
            return 0;
        }
        if (model->id != 3 && model->id < 0x10 && !LadderNearCk(&em->pos)) {
            return 0;
        }
        if (Front_check(em, (Vec*)from, PI / 2) == 0 && Front_check(em, (Vec*)to, PI / 2) == 1) {
            dir->x = 0.0f;
            dir->y = 0.0f;
            dir->z = -1.0f;
            RotVector((Vec*)dir, &em->ang, (Vec*)dir);
            pos->x = em->pos.x;
            pos->y = em->pos.y;
            pos->z = em->pos.z;
            if (window) {
                *window = em;
            }
        } else if (Front_check(em, (Vec*)from, PI / 2) == 1 && Front_check(em, (Vec*)to, PI / 2) == 0) {
            dir->x = 0.0f;
            dir->y = 0.0f;
            dir->z = 1.0f;
            RotVector((Vec*)dir, &em->ang, (Vec*)dir);
            pos->x = em->pos.x;
            pos->y = em->pos.y;
            pos->z = em->pos.z;
            if (window) {
                *window = em;
            }
        } else {
            return 0;
        }
        *status = em->ChkStatus();
        return 1;
    }
    return 0;
}

bool cEmWindow::init(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 etc, u32 no)
{
    EM_OBJ_WORK* p = &wk;
    float frame;
    Vec point[4];
    Vec size;
    Vec ofs;
    SCE_AT_DATA_FIELD_INFO* info;
    u32 kind;

    if (!modelInit(model, tpl)) {
        EmMgr.destroy(this);
        return false;
    }
    EmObjInit();
    setEtc(etc);
    p->no = no;
    if (pos) {
        this->pos = *(Vec*)pos;
    }
    if (ang) {
        this->ang = *(Vec*)ang;
    }
    RotMatrix(local_mat, this->ang);
    TransMatrix(local_mat, this->pos);
    ScaleMatrix(local_mat, sca);
    PSMTXCopy(local_mat, mat);
    this->type = type;
    if (WindowData[this->type].through == 0) {
        SetEnableFence(false, ENABLE_FENCE_ALL);
    }
    EtcSetAddAmb(this, (ETC_AMB_KIND)WindowData[this->type].amb);
    switch (this->type) {
    case 13:
    case 14:
        model_info->alpha_type = 2;
        break;
    }
    light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 0x10);
    frame = 0.0f;
    if (WindowData[this->type].frame == 1) {
        frame = 200.0f;
    }
    size.x = (WindowData[this->type].size.x + frame * 2.0f) * 0.5f;
    size.y = WindowData[this->type].size.y + frame * 2.0f;
    size.z = WindowData[this->type].size.z * 0.5f;
    ofs.x = 0.0f;
    ofs.z = 0.0f;
    if (WindowData[this->type].center == 1) {
        ofs.y = -(WindowData[this->type].size.y * 0.5f) - frame;
    } else {
        ofs.y = -frame;
    }
    if (WindowData[this->type].thin == 1) {
        kind = 0;
        if (WindowData[this->type].through == 1) {
            setSat(size.x, size.y, size.z, &ofs, 0x40, 0, kind);
        }
        setEat(size.x, size.y, size.z, &ofs, 0x400000, 0, kind);
    } else {
        kind = 1;
        if (WindowData[this->type].through == 1) {
            setSat(size.x, size.y, size.z, &ofs, 0x40, 0, kind);
        }
        setEat(size.x * 0.7f, size.y, size.z * 0.7f, &ofs, 0, 0, kind);
    }
    size.z = (WindowData[this->type].size.z + 50.0f) * 0.5f;
    setYarare(0, size.x, size.y, size.z, &ofs, 0x21, kind);
    max_hp = hp = 1000;
    be_flag &= ~0x1000000;
    setStatus(EM_STATUS_1);
    setStatus(EM_STATUS_B);
    atari_info.setPriority(cAtariInfo::PRIORITY_3);
    atari_info.off();
    be_flag &= ~BE_FOOT_SHADOW;
    setTarget(0, 0.0f, 0.0f, 0.0f);
    ot_kind = WindowData[this->type].ot_kind;
    setNoSuspend(1);
    if (WindowData[this->type].through == 1) {
        CalFloor();
        point[0].x = 500.0f;
        point[0].y = -2000.0f;
        point[0].z = -1000.0f;
        point[1].x = 500.0f;
        point[1].y = -2000.0f;
        point[1].z = 1000.0f;
        point[2].x = -500.0f;
        point[2].y = -2000.0f;
        point[2].z = 1000.0f;
        point[3].x = -500.0f;
        point[3].y = -2000.0f;
        point[3].z = -1000.0f;
        p->field_at[0] = SceAtCreateFieldAt(this, point, 3000.0f, 3, 0, 0, 5, 0.0f, PI * 80.0f / 180.0f, 0, FIELD_ID_WINDOW, &info);
        point[0].x = 500.0f;
        point[0].y = -2000.0f;
        point[0].z = -1000.0f;
        point[1].x = 500.0f;
        point[1].y = -2000.0f;
        point[1].z = 1000.0f;
        point[2].x = -500.0f;
        point[2].y = -2000.0f;
        point[2].z = 1000.0f;
        point[3].x = -500.0f;
        point[3].y = -2000.0f;
        point[3].z = -1000.0f;
        p->field_at[1] = SceAtCreateFieldAt(this, point, 3000.0f, 3, 0, 0, 5, -PI, PI * 80.0f / 180.0f, 0, FIELD_ID_WINDOW, &info);
    }
    return true;
}

void cEmWindow::move()
{
    EM_OBJ_WORK* p = &wk;
    u8 eff = getEff();

    DmCk();
    EmObjMove();
    switch (r_no[0]) {
    case 0:
        p->ang.x = ang.x;
        p->ang.y = ang.y;
        p->ang.z = ang.z;
        r_no[0] = 1;
        if (!(ChkStatus() & 1)) {
            if (WindowData[type].eff == 1) {
                if (pG->room_no != 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &pos, &ang, eff, 8, 0x801, 0x31, this, NULL);
                } else {
                    EstSet(NULL, 0xFFFFFFFF, &pos, &ang, eff, 8, 0xA01, 0x31, this, NULL);
                }
            } else if (type == 0) {
                if (pG->room_no != 0x11F) {
                    EstSet(NULL, 0xFFFFFFFF, &pos, &ang, eff, 9, 0x801, 0x31, this, NULL);
                }
            }
        }
        break;
    case 1:
        if (p->shake) {
            ang.y = p->ang.y + (s8)Rnd() % 3 * PI / 180.0f;
            p->shake--;
            if (p->shake <= 0) {
                ang.x = p->ang.x;
                ang.y = p->ang.y;
                ang.z = p->ang.z;
            }
        }
        break;
    case 2:
    case 3:
        break;
    case 4:
        MotionMove(this, NULL);
        break;
    }
}

void cEmWindow::DmCk()
{
    int hit = 0;
    int is_hit = 0;
    int type = 0;
    u8 eff = getEff();

    if (hp > 0) {
        hit = DmgMgr.hitCheck(&pos, NULL);
        switch (hit) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            is_hit = 1;
            break;
        }
    }
    if (dmg_info.flag == 0 && is_hit == 0) {
        return;
    }
    dmg_info.flag = 0;
    if (dmg_info.kind == WEP_KICK || dmg_info.kind == WEP_GRE_FIRE || dmg_info.kind == WEP_GRE_LIGHT || dmg_info.kind == WEP_KLAUSER_GRE_LIGHT
        || dmg_info.kind == WEP_MINE) {
        return;
    }
    switch (dmg_info.kind) {
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_VP70:
        dmg_info.time = 0;
        break;
    }
    if (!ChkEnableDamage()) {
        return;
    }
    switch (hit) {
    case 1:
    case 4:
    case 5:
    case 7:
        hp = 0;
        type = 0;
        break;
    }
    switch (GetWepSizeGroup(dmg_info.kind)) {
    case 0:
        if (WindowData[this->type].hard == 0) {
            hp = 0;
        }
        if (WindowData[this->type].hard == 1) {
            hp -= 500;
        }
        if (WindowData[this->type].hard == 2) {
            hp -= 250;
        }
        type = 0;
        break;
    case 1:
        hp = 0;
        type = 1;
        break;
    case 2:
        hp = 0;
        type = 0;
        break;
    default:
        if (is_hit == 0) {
            return;
        }
        break;
    }
    if (hp <= 0) {
        SetBreakAll(&dmg_info.pos, type, EspBreakType_0);
        return;
    }
    if (this->type == 1) {
        if (eff != 0xFF) {
            EmDmBloodSet2(this, eff, 5, 0, 0, 0);
        }
    } else {
        SndCall(6, 0x2E, &pos, 0, 0, this);
        if (eff != 0xFF) {
            EmDmBloodSet3(this, eff, 5, 0, 0x801, 0x31);
        }
    }
}

/* The scene in which the player goes through the window. */
int cEmWindow::ExeWindowEvent(cEmWindow* em)
{
    Vec pos;
    u32 fcv_out;
    u32 fcv_in;
    u32 fcv_fall;
    u32 fcv;
    u32 count;

    if (em == NULL) {
        return 0;
    }
    EM_OBJ_WORK* p = &em->wk;
    fcv_out = GetEtcAddr(p->no, "pl00537.fcv");
    fcv_in = GetEtcAddr(p->no, "pl00538.fcv");
    fcv_fall = GetEtcAddr(p->no, "pl00536.fcv");
    fcv = fcv_out;
    if (pG->stage >= 4 && pG->pl_type == 2) {
        EvtMgr.GetEmWindowFcv(&fcv_out, &fcv_in, &fcv_fall);
    }
    SceEventStart(false);
    em->SetStatus(2);
    LadderEventTrans(false);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pos.x = pPL->pos.x;
    pos.y = pPL->pos.y;
    pos.z = pPL->pos.z;
    pPL->setFace(cPlayer::FACE_TYPE_2);
    p->dir = em->ChkBreakDir(&pPL->pos);
    switch (p->dir) {
    case 0:
        pPL->pos.x = 90.0f;
        pPL->pos.y = -1000.0f;
        pPL->pos.z = -1610.0f;
        pPL->ang.x = 0.0f;
        pPL->ang.y = 0.0f;
        pPL->ang.z = 0.0f;
        fcv = fcv_out;
        break;
    case 1:
        pPL->pos.x = -210.0f;
        pPL->pos.y = -1000.0f;
        pPL->pos.z = 1990.0f;
        pPL->ang.x = 0.0f;
        pPL->ang.y = PI;
        pPL->ang.z = 0.0f;
        fcv = fcv_in;
        break;
    case 2:
        pPL->pos.x = 0.0f;
        pPL->pos.y = -1000.0f;
        pPL->pos.z = -980.0f;
        pPL->ang.x = 0.0f;
        pPL->ang.y = 0.0f;
        pPL->ang.z = 0.0f;
        fcv = fcv_fall;
        break;
    }
    PSMTXMultVec(em->mat, &pPL->pos, &pPL->pos);
    pPL->ang.x += em->ang.x;
    pPL->ang.y += em->ang.y;
    pPL->ang.z += em->ang.z;
    if (fcv) {
        MotionSetCore(pPL, &pPL->motion, (void*)fcv, NULL, 0, 0x201, 0);
    }
    count = 0;
    while (!(pPL->motion.end_state & 4)) {
        switch (p->dir) {
        case 0:
            if (!(em->ChkStatus() & 1) && count == 15) {
                em->SetBreakAll(&pos, 1, EspBreakType_1);
            }
            if (count == 25 && pG->room_no == 0x11F) {
                EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 6, 1, 0, NULL, NULL);
            }
            if (count == 0) {
                EstSet(pPL, 0xFFFFFFFF, NULL, NULL, p->eff, 8, 1, 0, NULL, NULL);
            }
            if (count == 3) {
                SndCall(1, 0x29, &pPL->pos, 0, 0, pPL);
            }
            if (count == 4) {
                SndCall(1, 0x34, &pPL->pos, 0, 0, pPL);
            }
            if (count == 5) {
                SndCall(1, 0x43, &pPL->pos, 0, 0, pPL);
            }
            if (count == 35) {
                SndCall(5, 5, &pPL->pos, 0, 0, pPL);
            }
            if (count == 41) {
                SndCall(5, 0x12, &pPL->pos, 0, 0, pPL);
            }
            if (count == 44) {
                SndCall(5, 0x13, &pPL->pos, 0, 0, pPL);
            }
            break;
        case 1:
            if (!(em->ChkStatus() & 1) && count == 16) {
                em->SetBreakAll(&pos, 1, EspBreakType_1);
            }
            if (count == 0) {
                EstSet(pPL, 0xFFFFFFFF, NULL, NULL, p->eff, 2, 1, 0, NULL, NULL);
            }
            if (count == 3) {
                SndCall(1, 0x29, &pPL->pos, 0, 0, pPL);
            }
            if (count == 4) {
                SndCall(1, 0x34, &pPL->pos, 0, 0, pPL);
            }
            if (count == 5) {
                SndCall(1, 0x43, &pPL->pos, 0, 0, pPL);
            }
            if (count == 45) {
                SndCall(5, 5, &pPL->pos, 0, 0, pPL);
            }
            if (count == 51) {
                SndCall(5, 0x12, &pPL->pos, 0, 0, pPL);
            }
            if (count == 55) {
                SndCall(5, 0x13, &pPL->pos, 0, 0, pPL);
            }
            break;
        case 2:
            if (!(em->ChkStatus() & 1) && count == 13) {
                em->SetBreakAll(&pos, 1, EspBreakType_1);
            }
            if (count == 0) {
                EstSet(pPL, 0xFFFFFFFF, NULL, NULL, p->eff, 4, 1, 0, NULL, NULL);
            }
            if (count == 3) {
                SndCall(1, 0x29, &pPL->pos, 0, 0, pPL);
            }
            if (count == 4) {
                SndCall(1, 0x34, &pPL->pos, 0, 0, pPL);
            }
            if (count == 5) {
                SndCall(1, 0x43, &pPL->pos, 0, 0, pPL);
            }
            if (count == 40) {
                SndCall(5, 5, &pPL->pos, 0, 0, pPL);
            }
            if (count == 55) {
                SndCall(5, 0x12, &pPL->pos, 0, 0, pPL);
            }
            if (count == 57) {
                SndCall(5, 0x13, &pPL->pos, 0, 0, pPL);
            }
            break;
        }
        SceSleep(1);
        count++;
    }
    pPL->setFace(cPlayer::FACE_TYPE_0);
    LadderEventTrans(true);
    SceEventEnd(0);
    SceExit();
    return 1;
}

/* Is there no ground on one of its two sides? */
void cEmWindow::CalFloor()
{
    EM_OBJ_WORK* p = &wk;
    Vec from;
    Vec to;
    Vec hit;

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 2000.0f;
    RotVector(&from, &ang, &from);
    PSVECAdd(&from, &pos, &from);
    to.x = from.x;
    to.y = from.y - 320000.0f;
    to.z = from.z;
    SatMgr.hitCheck(from, to, &hit, NULL, 0, 0);
    if (hit.y < pos.y - 3000.0f) {
        p->floor = 1;
        return;
    }
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = -2000.0f;
    RotVector(&from, &ang, &from);
    PSVECAdd(&from, &pos, &from);
    to.x = from.x;
    to.y = from.y - 320000.0f;
    to.z = from.z;
    SatMgr.hitCheck(from, to, &hit, NULL, 0, 0);
    if (hit.y < pos.y - 3000.0f) {
        p->floor = 1;
        return;
    }
    p->floor = 0;
}

int cEmWindow::GetFloor()
{
    return wk.floor;
}

/* 1 = from its front, 0 = from behind, 2 = from behind, and it is high */
int cEmWindow::ChkBreakDir(tagVec* from)
{
    if (Front_check(this, (Vec*)from, PI / 2) == 0) {
        if (GetFloor() == 1) {
            return 2;
        }
        return 0;
    }
    return 1;
}

int cEmWindow::ChkStatus()
{
    u16* flg = GetEtcFlgPtr(getEtc(), pG->room_no);
    if (flg) {
        return *flg;
    }
    return 0;
}

void cEmWindow::SetStatus(u16 status)
{
    u16* flg = GetEtcFlgPtr(getEtc(), pG->room_no);
    if (flg) {
        *flg |= status;
    }
}

int cEmWindow::SetShake()
{
    EM_OBJ_WORK* p = &wk;

    if (type == 1) {
        SndCall(6, 0x38, &pos, 0, 0, this);
    } else {
        SndCall(6, 0x3A, &pos, 0, 0, this);
    }
    p->shake = 10;
    if (ckObj()) {
        hp -= 50;
    } else {
        hp -= 25;
    }
    if (hp <= 0) {
        hp = 1;
    }
    return 1;
}

/* Is the point of the rack, in the matrix of the window, in front of it? */
#define RACK_POINT_CHECK(px, pz)                                                                           \
    v.x = px;                                                                                              \
    v.y = 0.0f;                                                                                            \
    v.z = pz;                                                                                              \
    PSMTXMultVec(rack->mat, &v, &v);                                                                \
    PSMTXMultVec(mat, &v, &v);                                                                             \
    if (v.x < 800.0f && v.x > -800.0f && v.z < 600.0f && v.z > -600.0f && v.y < 0.0f && v.y > -2000.0f) { \
        return 0;                                                                                          \
    }

/* 0 = a rack stands in front of it */
int cEmWindow::ckObj()
{
    Mtx mat;
    Vec v;

    PSMTXInverse(this->mat, mat);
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

int cEmWindow::SetBreakAll(tagVec* from, int type, EspBreakType esp_type)
{
    if (ChkEtcFlag(ETF_NO_BREAK)) {
        return 1;
    }
    switch (this->type) {
    case 8:
        SndCall(6, 0x38, &pos, 0, 0, this);
        break;
    case 1:
        SndCall(6, 0x39, &pos, 0, 0, this);
        break;
    default:
        SndCall(6, 0x3B, &pos, 0, 0, this);
        break;
    }
    SetBreakEsp(ChkBreakDir(from), type, esp_type);
    SetBreakModel();
    return 1;
}

int cEmWindow::SetBreakModel()
{
    EM_OBJ_WORK* p = &wk;

    if (isBreakModel(this)) {
        u32 model = GetEtcAddr(p->no, WindowData[type].break_model);
        u32 tpl = GetEtcAddr(p->no, WindowData[type].break_tpl);
        SetChangeModel(model, tpl);
    } else {
        be_flag &= ~BE_TRANS;
    }
    if (WindowData[type].break_eff == 1) {
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, p->eff, 9, 1, 0, NULL, NULL);
    }
    SetAtariOff();
    SetStatus(1);
    EffectEspDelete(0, 0x31, this, NULL);
    EffectEspgenDelete(0, 0x31, this);
    EffectEfmDelete(0, 0x31, this);
    return 1;
}

bool cEmWindow::SetChangeModel(u32 model, u32 tpl)
{
    return modelInit(model, tpl) != 0;
}

int cEmWindow::SetAtariOff()
{
    atari_info.flag &= ~0x300;
    clrSat();
    clrEat();
    hp = 0;
    SetEnableDamage(true);
    return 1;
}

/* The pieces that fly away; dir: ChkBreakDir, type: 1 = something big has broken it */
void cEmWindow::SetBreakEsp(int dir, int type, EspBreakType esp_type)
{
    Vec v;
    Vec rot;
    int est_no[4][2] = { { 6, 0 }, { 7, 1 }, { 6, 0 }, { 7, 1 } };
    int est_no2[4][2] = { { 6, 0 }, { 7, 1 }, { 3, 3 }, { 7, 1 } };
    int no;
    u8 eff = getEff();

    if (type >= 2) {
        type = 1;
    }
    if (esp_type == EspBreakType_0) {
        if (dir >= 4) {
            dir = 0;
        }
        no = est_no[dir][type];
    } else {
        if (dir >= 3) {
            dir = 0;
        }
        no = est_no2[dir][type];
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    PSMTXMultVec(mat, &v, &v);
    rot.x += ang.x;
    rot.y += ang.y;
    rot.z += ang.z;
    EstSet(NULL, 0xFFFFFFFF, &v, &rot, eff, no, 0x801, 0, NULL, NULL);
}

void cEmWindow::SetEnableDamage(bool on)
{
    SetEtcFlag(ETF_NO_DAMAGE, on != true);
}

bool cEmWindow::ChkEnableDamage()
{
    return ChkEtcFlag(ETF_NO_DAMAGE) != true;
}

void cEmWindow::SetEtcFlag(EtfWindow no, bool on)
{
    if (on == true) {
        Flg_on(wk.etc_flag, no);
    } else {
        Flg_off(wk.etc_flag, no);
    }
}

bool cEmWindow::ChkEtcFlag(EtfWindow no)
{
    return Flg_ck(wk.etc_flag, no) != 0;
}

int cEmWindow::SetEnableFence(bool on, EnableFenceFlag who)
{
    EM_OBJ_WORK* p = &wk;

    if (who == ENABLE_FENCE_ALL || who == ENABLE_FENCE_PLAYER) {
        if (on == true) {
            Flg_off(wk.etc_flag, ETF_NO_PLAYER);
        } else {
            Flg_on(wk.etc_flag, ETF_NO_PLAYER);
        }
    }
    if (who == ENABLE_FENCE_ALL || who == ENABLE_FENCE_ENEMY) {
        if (on == true) {
            Flg_off(p->etc_flag, ETF_NO_ENEMY);
        } else {
            Flg_on(p->etc_flag, ETF_NO_ENEMY);
        }
    }
    return 1;
}

int cEmWindow::ChkEnableFence(EnableFenceFlag who)
{
    if (who == ENABLE_FENCE_PLAYER) {
        if (Flg_ck(wk.etc_flag, ETF_NO_PLAYER)) {
            return 0;
        }
        return 1;
    }
    if (who == ENABLE_FENCE_ENEMY) {
        if (Flg_ck(wk.etc_flag, ETF_NO_ENEMY)) {
            return 0;
        }
        return 1;
    }
    return 0;
}
