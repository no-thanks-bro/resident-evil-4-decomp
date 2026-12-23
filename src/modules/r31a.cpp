/* Room 31a: the lift that comes from r318 */
#include "new.h"
#include "flag_rsf.h"
#include "espgen42.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

struct R31A_WORK {
};

static R31A_WORK* pWork;

/* The lift comes from r318 and goes back there. */
static ElevatorParam lift_arrive = {
    2, 0, { 0 }, { 3250.0f, -578.0f, 0.0f }, { 3085.0f, 0.0f, -100.0f }, { 0.0f, 1.35f, 0.0f }, 1, 2, { 0 }, 1, { 0 },
    { 27850.0f, 826.0f, 4380.0f }, { 0.0f, -1.48f, 0.0f }, 0x318
};
static ElevatorParam lift_leave = {
    3, 0, { 0 }, { 3250.0f, -578.0f, 0.0f }, { 3085.0f, 0.0f, -100.0f }, { 0.0f, 1.35f, 0.0f }, 1, 0, { 0 }, 1, { 0 },
    { 27850.0f, 826.0f, 4380.0f }, { 0.0f, -1.48f, 0.0f }, 0x318
};

void R31aInit()
{
    pWork = (R31A_WORK*)mem_calloc(sizeof(R31A_WORK), NULL, 0, true, 13, 16);
    Espgen42SetNoWater(1);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)SceElevator, &lift_leave, 1);
    SceAtSetActColor(0, SCEAT_ACT_COL_GREEN);
    if (!SYS_CK(SYSTEM_FLAG_17) && pG->room_no_old == 0x318) {
        SceExec(SCE_TASK_ANY, (void*)SceElevator, &lift_arrive, 0, SCE_PRIORITY_2, NULL);
    }
    SCF_ON(SCENARIO_FLAG_50);
}

void R31aMain()
{
}
