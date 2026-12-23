#include "act_btn.h"
#include "cockpit.h"
#include "global.h"
#include "id_sys.h"
#include "mes.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "sce_at.h"
#include "sce_sys.h"
#include "libgpu.h"

/* ACT_WORK::flag */
enum {
    ACT_FLAG_SET_STATUS = 0x1,
    ACT_FLAG_TRG = 0x2,
    ACT_FLAG_TASK_LEVEL = 0x4,
    ACT_FLAG_NO_DISP = 0x8,
    ACT_FLAG_ON = 0x10,
    ACT_FLAG_OFF = 0x20,
    ACT_FLAG_ONLY = 0x40,
    ACT_FLAG_COLOR_7 = 0x80,
    ACT_FLAG_COLOR_11 = 0x100
};

#define KEY_SUB 0x200UL
#define KEY_L 0x400000UL
#define KEY_R 0x800000UL
#define KEY_A 0x10000000000UL
#define KEY_B 0x40000000000UL
#define KEY_ALL (KEY_A | KEY_B | KEY_L | KEY_R | KEY_SUB)

#define OT_END 0xFFFFFFFF

cActionButton ActBtn;

void cActionButton::init()
{
    ClearOTagR(ot, OT_NUM);
    num = 0;
    STA_OFF(STATUS_FLAG_11);
    STA_OFF(STATUS_FLAG_0A);
    stop = SPF_CK(STOP_FLAG_17) ? 1 : 0;
}

/* Offers the first action of the list that is possible, and calls its function when the button is pressed. */
void cActionButton::move()
{
    Cckpt.action_button.btn = 0;
    active = 0;
    if (SPF_CK(STOP_FLAG_17) || STA_CK(STATUS_FLAG_0B) || stop) {
        init();
        return;
    }
    if (ot[OT_NUM - 1] != OT_END) {
        ACT_WORK* wk = (ACT_WORK*)ot[OT_NUM - 1];
        for (;;) {
            /* a place of the table itself is not an action */
            if ((u32*)wk > &ot[OT_NUM - 1]) {
                if (wk->flag & ACT_FLAG_OFF) {
                    break;
                }
                if (checkPLStatus(wk)) {
                    active = 1;
                    if (!DPF_CK(DISP_FLAG_13) && !(wk->flag & ACT_FLAG_NO_DISP)) {
                        disp(wk);
                    }
                    if (checkButton(wk) == true && wk->func) {
                        u8 level = 1;
                        if (wk->flag & ACT_FLAG_TASK_LEVEL) {
                            level = 2;
                        }
                        switch (wk->func_type) {
                        case ACTION_FUNC_TYPE_CALL:
                            ((void (*)(void*, void*))wk->func)(wk->arg, wk->model);
                            break;
                        case ACTION_FUNC_TYPE_TASK:
                            SceExec(SCE_TASK_ANY, wk->func, wk->arg, level, (SCE_PRIORITY)wk->prio, wk->model);
                            break;
                        case ACTION_FUNC_TYPE_SCE_AT: {
                            SCE_AT_DATA* at = (SCE_AT_DATA*)wk->arg;
                            SceAtSetExecFlg(at->id);
                            ((void (*)(void*, void*))wk->func)(wk->arg, wk->model);
                            if (at->hit_type & 0x80) {
                                SceAtSetEnable(at->id, false);
                            }
                            break;
                        }
                        }
                    }
                    break;
                }
            }
            if (wk->tag == OT_END) {
                break;
            }
            wk = (ACT_WORK*)wk->tag;
        }
    }
    init();
}

void cActionButton::disp(ACT_WORK* wk)
{
    u8 type = wk->type;
    u8 btn = wk->disp_flag;
    u8 color;
    ID_UNIT* unit;
    s16 x, y;

    if (wk->flag & ACT_FLAG_COLOR_7) {
        color = 7;
    } else if (wk->flag & ACT_FLAG_COLOR_11) {
        color = 11;
    } else {
        color = 0;
    }
    cMes.setLayout(1, MessageControl::LAYOUT_TYPE_BUTTON);
    switch (btn) {
    case ActionButton::BTN_A:
    case ActionButton::BTN_SUB:
    case ActionButton::BTN_12:
    case ActionButton::BTN_15:
    case ActionButton::BTN_16: {
        unit = IdSys.unitPtr(1, ID_BUTTON);
        x = (s16)unit->pos.x;
        y = (s16)unit->pos.y;
        s8 h = cMes.getFontHeight(1);
        x = (x + 320.0f) * 0.8f;
        y = (240.0f - y) * 0.8f;
        y -= h / 2;
        cMes.MesSet(type + 0x16, x, y, 0x200F1, 1, color, 4);
        break;
    }
    default: {
        unit = IdSys.unitPtr(0xF0, ID_BUTTON);
        x = (s16)unit->pos.x;
        y = (s16)unit->pos.y;
        s8 h = cMes.getFontHeight(1);
        x = (x + 320.0f) * 0.8f;
        y = (240.0f - y) * 0.8f;
        y -= h / 2;
        cMes.MesSet(type + 0x16, x, y, 0xF1, 1, color, 4);
        break;
    }
    }
    Cckpt.action_button.btn = btn;
}

bool cActionButton::checkButton(ACT_WORK* wk)
{
    u64 on = Key.on & KEY_ALL;
    u64 trg = Key.trg & KEY_ALL;

    switch (wk->disp_flag) {
    case ActionButton::BTN_A:
    case ActionButton::BTN_A_2:
    case ActionButton::BTN_A_14:
        if (!(wk->flag & ACT_FLAG_ONLY)) {
            if (!(wk->flag & ACT_FLAG_TRG)) {
                if (wk->flag & ACT_FLAG_ON) {
                    if (on & KEY_A) {
                        return true;
                    }
                } else if (STA_CK(STATUS_FLAG_11)) {
                    return true;
                }
            } else {
                if (wk->flag & ACT_FLAG_ON) {
                    if (on & KEY_A) {
                        return true;
                    }
                } else if (trg & KEY_A) {
                    return true;
                }
            }
        } else {
            if (!(wk->flag & ACT_FLAG_TRG)) {
                if (wk->flag & ACT_FLAG_ON) {
                    if (on == KEY_A) {
                        return true;
                    }
                } else if (STA_CK(STATUS_FLAG_11) && !(trg & ~KEY_A)) {
                    return true;
                }
            } else {
                if (wk->flag & ACT_FLAG_ON) {
                    if (on == KEY_A) {
                        return true;
                    }
                } else if (trg == KEY_A) {
                    return true;
                }
            }
        }
        break;
    case ActionButton::BTN_L_R:
        if ((trg & (KEY_L | KEY_R)) == (KEY_L | KEY_R) || (on & KEY_L && trg & KEY_R) || (trg & KEY_L && on & KEY_R)) {
            if (wk->flag & ACT_FLAG_ONLY) {
                if ((on & (KEY_A | KEY_B)) != (KEY_A | KEY_B)) {
                    return true;
                }
                return false;
            }
            return true;
        }
        break;
    case ActionButton::BTN_A_B:
        if ((trg & (KEY_A | KEY_B)) == (KEY_A | KEY_B) || (on & KEY_A && trg & KEY_B) || (trg & KEY_A && on & KEY_B)) {
            if (wk->flag & ACT_FLAG_ONLY) {
                if ((on & (KEY_L | KEY_R)) != (KEY_L | KEY_R)) {
                    return true;
                }
                return false;
            }
            return true;
        }
        break;
    case ActionButton::BTN_B:
        if (trg & KEY_B) {
            if (wk->flag & ACT_FLAG_ONLY) {
                if (!(on & ~KEY_B)) {
                    return true;
                }
            } else {
                return true;
            }
        }
        break;
    case ActionButton::BTN_SUB:
        if (trg & KEY_SUB) {
            if (wk->flag & ACT_FLAG_ONLY) {
                if (!(on & ~KEY_SUB)) {
                    return true;
                }
            } else {
                return true;
            }
        }
        break;
    }
    return false;
}

bool cActionButton::checkPLStatus(ACT_WORK* wk)
{
    if (pPL->hp <= 0) {
        return false;
    }
    if (!(wk->flag & ACT_FLAG_TRG) && !pPL->actCheck()) {
        return false;
    }
    switch (wk->disp_flag) {
    case ActionButton::BTN_A:
    case ActionButton::BTN_A_2:
    case ActionButton::BTN_A_B:
    case ActionButton::BTN_A_14:
        if (PlGetStatus() & 0x10) {
            if (wk->flag & ACT_FLAG_SET_STATUS) {
                STA_ON(STATUS_FLAG_0A);
                return true;
            }
            return false;
        }
        break;
    }
    return true;
}

cActionButton::ACT_WORK* cActionButton::pullWork()
{
    if (num >= WORK_NUM) {
        return NULL;
    }
    ACT_WORK* wk = &work[num];
    num++;
    return wk;
}

void cActionButton::set(ACTION_TYPE type, SCE_PRIORITY prio, void* func, void* arg, u32 flag,
                        ActionButton::DISP_FLAG disp_flag, ACTION_FUNC_TYPE func_type, void* model)
{
    ACT_WORK* wk = pullWork();

    if (wk) {
        if (type > ACTION_TYPE_MAX) {
            type = ACTION_TYPE_MAX;
        }
        wk->type = type;
        wk->func = func;
        wk->arg = arg;
        wk->func_type = func_type;
        wk->flag = flag;
        wk->disp_flag = disp_flag;
        wk->prio = prio;
        wk->model = (cModel*)model;
        AddPrim(&ot[prio], &wk->tag);
        switch (wk->disp_flag) {
        case ActionButton::BTN_A:
        case ActionButton::BTN_A_2:
        case ActionButton::BTN_A_B:
        case ActionButton::BTN_A_14:
            if (wk->flag & ACT_FLAG_SET_STATUS) {
                STA_ON(STATUS_FLAG_0A);
            }
            break;
        }
    }
}
