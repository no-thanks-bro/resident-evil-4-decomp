/* Room 10e: a store of the merchant on the way in and out of the fight of r119; which enemies are there depends on the
   part the player came to */
#include "em_set.h"
#include "flag_rsf.h"
#include "global.h"
#include "main_mem.h"
#include "sce_at.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R10E_SAVE_FLAG {
    RSF_PART_1 = 0                   /* the player has come to part 1, not to part 2 */
};

struct R10E_WORK {
    u8 field_0x00[0x4];              /* 0x00 */
};

static R10E_WORK* pWork;

static void openDoor();

void R10eInit()
{
    pWork = (R10E_WORK*)mem_calloc(sizeof(R10E_WORK), NULL, 0, true, 13, 16);
    if (SCF_CK(SCENARIO_FLAG_27) == 0) {
        SceAtSetEnable(1, false);
    } else {
        SceAtSetEnable(0, false);
        if (pG->room_no_old == 0x10E && SYS_CK(SYSTEM_FLAG_17) == 0) {
            SceAtSetEnable(4, false);
            SceAtSetEnable(5, false);
            SceExec(SCE_TASK_ANY, (void*)openDoor, NULL, 0, SCE_PRIORITY_2, NULL);
            if (pG->part == 2) {
                RSF_OFF(pG->room_no, RSF_PART_1);
                EmSetFromList2(0x10, 1);
            } else if (pG->part == 1) {
                RSF_ON(pG->room_no, RSF_PART_1);
                EmSetFromList2(0xE, 1);
            } else {
                EmSetFromList2(0xF, 1);
            }
        } else {
            if (RSF_CK(pG->room_no, RSF_PART_1)) {
                EmSetFromList2(0xD, 1);
            }
            if (RSF_CK(pG->room_no, RSF_PART_1) == 0) {
                EmSetFromList2(0xF, 1);
            }
        }
        pG->room_no_old = 0x119;
    }
}

void R10eMain()
{
}

/* Lets the player leave only a while after he came. */
static void openDoor()
{
    SceSleep(120);
    SceAtSetEnable(4, true);
    SceAtSetEnable(5, true);
    SceExit();
}
