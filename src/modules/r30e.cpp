/* Room 30e: the enemies are others on the way back than the first time */
#include "flag_rsf.h"
#include "em_set.h"
#include "em_wrap.h"
#include "global.h"
#include "main_mem.h"
#include "ps2snd.h"
#include "sce_com.h"
#include "sce_sys.h"

struct R30E_WORK {
};

static R30E_WORK* pWork;

static void setEnemies();
static void bgmTask();
static void emTask();

void R30eInit()
{
    pWork = (R30E_WORK*)mem_calloc(sizeof(R30E_WORK), NULL, 0, true, 13, 16);
    setEnemies();
    if (!SCF_CK(SCENARIO_FLAG_4D)) {
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceExec(SCE_TASK_ANY, (void*)emTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

void R30eMain()
{
}

/* On the way back there are other enemies than the first time. */
static void setEnemies()
{
    u8 first[] = { 0x70, 0x71, 0x72, 0x73, 0x74, 0x75 };
    u8 second[] = { 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B };

    if (SCF_CK(SCENARIO_FLAG_4D)) {
        for (u32 i = 0; i < 6; i++) {
            EmListSetAlive(first[i], false);
        }
        for (u32 i = 0; i < 6; i++) {
            setEm(second[i], -1, false, true, true);
        }
    }
}

static void bgmTask()
{
    SndRoomStrStart(1, 3, true);
    SceExit();
}

static void emTask()
{
    SceSleep(30);
    while (!SceCkFindPL(NULL)) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 3, true);
    while (SceCountEmAlive(0x10, 0x20)) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}
