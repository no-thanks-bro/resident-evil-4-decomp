/* Room 11a: a way with enemies that come one after the other */
#include "new.h"
#include "at_eff_info.h"
#include "atari.h"
#include "em_wrap.h"
#include "esp_call.h"
#include "est.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "player.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R11A_SAVE_FLAG {
    RSF_EM_16_SET = 0,
    RSF_EM_18_SET = 1,
    RSF_EM_1C_SET = 2,
    RSF_EM_1D_SET = 3
};

struct R11A_WORK {
};

static R11A_WORK* pWork;

static void setEmTask();

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

void R11aInit()
{
    pWork = (R11A_WORK*)mem_calloc(sizeof(R11A_WORK), NULL, 0, true, 13, 16);
    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 3, 2, 0, 0, pPL, NULL);
    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 1, 0, 0, 0, pPL, NULL);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    if (pG->room_no_old == 0x119) {
        setEm(0x1C, -1, false, true, true);
        setEm(0x1D, -1, false, true, true);
    } else {
        setEm(0x16, -1, false, true, true);
        setEm(0x18, -1, false, true, true);
    }
    SceExec(SCE_TASK_ANY, (void*)setEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R11aMain()
{
    setPlWaterOtType();
}

static void setEmTask()
{
    for (;;) {
        if ((u32)SceCountEmAlive(0x10, 0x20) < 9) {
            if (Flg_ck(pG->loop_flag, 1)) {
                if (RSF_CK(pG->room_no, RSF_EM_16_SET) == 0) {
                    RSF_ON(pG->room_no, RSF_EM_16_SET);
                    setEm(0x16, -1, false, true, true);
                } else if (RSF_CK(pG->room_no, RSF_EM_18_SET) == 0) {
                    RSF_ON(pG->room_no, RSF_EM_18_SET);
                    setEm(0x18, -1, false, true, true);
                }
            }
            if (Flg_ck(pG->loop_flag, 0)) {
                if (RSF_CK(pG->room_no, RSF_EM_1C_SET) == 0) {
                    RSF_ON(pG->room_no, RSF_EM_1C_SET);
                    setEm(0x1C, -1, false, true, true);
                } else if (RSF_CK(pG->room_no, RSF_EM_1D_SET) == 0) {
                    RSF_ON(pG->room_no, RSF_EM_1D_SET);
                    setEm(0x1D, -1, false, true, true);
                }
            }
        }
        SceSleep(1);
    }
}
