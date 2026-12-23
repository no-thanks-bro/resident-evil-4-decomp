#include "ps2sofdec.h"
#include "cri_adx.h"
#include "dvd.h"
#include "global.h"
#include "libc.h"
#include "libdma.h"
#include "libgraph.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "pad.h"
#include "ps2dvd.h"
#include "ps2otw.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2vif1.h"
#include "vu0packet.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ps2sofdec.cpp"

/* cSofdec::fno: a movie that is known by its name; those of seamlessList, one behind the other */
#define FNO_NAME 0xFFFF
#define FNO_SEAMLESS 0xFFFE

#define SEAMLESS_NUM 16

/* As much of a movie file as tells its size */
#define HEADER_SIZE 0x5000

/* The memory of the player */
#define MOVIE_WORK ((void*)0x960800)

/* The packets of the vector unit 1, during a movie and else */
#define PACKET_SIZE_MOVIE 0x8000
#define PACKET_SIZE 0x30000

#define HEAP_MOVIE 11

/* Where the picture lies in the texture memory */
#define FRAME_TBP 0x1C00

static MWPLY framePlayer = NULL;

static void errorFunc(void* obj, const char* message);

/* Sets up the movie library. */
void SofdecInit()
{
    MwsfdInitPrm prm;

    memset(&prm, 0, sizeof(prm));
    prm.vhz = 59.94f;
    prm.disp_cycle = 2;
    prm.disp_latency = 1;
    prm.dec_svr = 0;
    ADXM_SetCbErr(errorFunc, NULL);
    mwPlyInitSfdFx(&prm);
}

/* Draws the picture of the movie: sends it to the texture memory in columns of 16 pixels and draws it from there
   in stripes 32 wide, in the middle of the screen. */
static void drawFrame(void* p)
{
    MwsfdFrmObj* frame = &((cSofdec*)p)->wk.frame;

    if (frame->bufadr != NULL) {
        u16 w = frame->width;
        u16 h = frame->height;
        u32 image = (u32)frame->bufadr;
        OTW otw;

        otw.Open();
        for (int i = 0; i < w / 16; i++) {
            int x = i * 16;
            otw.InsIMG(image + x * h * 4, FRAME_TBP, w / 64, 0, x, 0, 16, h);
        }

        u64* dma_tag;
        u64* gif_tag;
        BeginTag(&otw, dma_tag);
        BeginTag(&otw, gif_tag);
        StoreQuad(&otw, 0, SCE_GS_TEXFLUSH);
        int tw = 9;
        int th = 9;
        int tbp = FRAME_TBP;
        StoreQuad(&otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
        StoreQuad(&otw, SCE_GS_SET_TEX0(tbp, w / 64, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
        StoreQuad(&otw, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 0, h - 1), SCE_GS_CLAMP_2);
        StoreQuad(&otw, SCE_GS_SET_TEST(1, 0, 0, 1, 0, 0, 1, 1), SCE_GS_TEST_2);
        StoreQuad(&otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
        StoreQuad(&otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        for (int x = (0x100 - w / 2) & ~0x1F; x < ((w / 2 + 0x11F) & ~0x1F); x += 32) {
            StoreQuad(&otw, SCE_GS_SET_SCISSOR(x, x + 31, 0, 447), SCE_GS_SCISSOR_2);
            StoreQuad(&otw, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
            StoreQuad(&otw, SCE_GS_SET_XYZF((0x800 - w / 2) * 16, (0x800 - h * 448 / 672) * 16, 0xFFFFFF, 0), SCE_GS_XYZF2);
            StoreQuad(&otw, SCE_GS_SET_UV(w * 16 + 8, h * 16 + 8), SCE_GS_UV);
            StoreQuad(&otw, SCE_GS_SET_XYZF((w / 2 + 0x800) * 16, (h * 448 / 672 + 0x800) * 16, 0xFFFFFF, 0), SCE_GS_XYZF2);
        }
        StoreQuad(&otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_2);

        OTW* o = &otw;
        u32 num = (((u32)o->vif1_ptr - (u32)gif_tag) >> 4) - 1;
        u32 qwc = num + 1;
        u32 nop = 0;
        AddTag(dma_tag, DMA_TAG(qwc, ID_CNT), nop, VIF_DIRECT(qwc));
        AddQuad(gif_tag, GifTag(num, 1, 0, 0, 0, 1), 0xE);
        otw.Close();
    }
}

/* Is told of the library's errors. */
static void errorFunc(void*, const char*)
{
}

void cSofdec::initApp()
{
    static MwsfdHdrInf headerInfo;
    void* buf;

    memset(&wk, 0, sizeof(wk));
    wk.ply = NULL;
    wk.field_0xe8 = 1;
    wk.field_0xe4 = 0;
    wk.fno = fno;
    strcpy(wk.name, name);
    if (flag & SOFDEC_READ_SIZE) {
        if (fno == FNO_NAME) {
            buf = mem_alloc(HEADER_SIZE, NULL, 0, true, 13, 16);
            Dvd.ReadCheck(DvdReadN(name, (u32)buf, 0, 0, HEADER_SIZE, 1, SOURCE_FILE, 374), NULL, NULL, NULL);
            mwPlyGetHdrInf(buf, HEADER_SIZE, &headerInfo);
            Mem_free(buf);
        } else {
            buf = mem_alloc(HEADER_SIZE, NULL, 0, true, 13, 16);
            Dvd.ReadCheck(DvdRead(fno, (u32)buf, 0, 0, HEADER_SIZE, 1, SOURCE_FILE, 383), NULL, NULL, NULL);
            mwPlyGetHdrInf(buf, HEADER_SIZE, &headerInfo);
            Mem_free(buf);
        }
        width = headerInfo.width;
        height = headerInfo.height;
    } else {
        width = 512;
        height = 336;
    }
    if (!(flag & SOFDEC_DEMO)) {
        SYS_ON(SYSTEM_FLAG_15);
    } else {
        Flg_set(pG->disp_flag, 0xFFFFFFFF);
        DPF_OFF(DISP_FLAG_0F);
        DPF_OFF(DISP_FLAG_12);
        DPF_OFF(DISP_FLAG_13);
        DPF_OFF(DISP_FLAG_14);
        Flg_set(pG->stop_flag, 0xFFFFFFFF);
        SPF_OFF(STOP_FLAG_01);
        SPF_OFF(STOP_FLAG_08);
        SPF_OFF(STOP_FLAG_11);
        SPF_OFF(STOP_FLAG_15);
        SPF_OFF(STOP_FLAG_17);
        SPF_OFF(STOP_FLAG_19);
    }
    MessageControl* mes = &cMes;
    for (int i = 0; i < 16; i++) {
        mes->Delete(i);
    }
}

int cSofdec::startApp()
{
    MwsfdCrePrm* prm;
    MWPLY ply;

    while (temp_mem_using()) {
        TaskSleep(1);
    }
    prm = &wk.prm;
    memset(prm, 0, sizeof(*prm));
    prm->compo_mode = 0x11;
    wk.prm.ftype = 1;
    prm->max_bps = 4000000;
    prm->nfrm_pool_wk = 3;
    prm->max_width = width;
    prm->max_height = height;
    prm->max_stm = 2;
    work_size = prm->wksize = mwPlyCalcWorkCprmSfd(prm);
    PS2VIF1::VIF1Resize(PACKET_SIZE_MOVIE);
    wk.work = prm->work = MOVIE_WORK;
    ply = mwPlyCreateSofdec(prm);
    if (ply == NULL) {
        errorFunc(NULL, "Can't Create Handle.");
        return 0;
    }
    wk.ply = ply;
    mwPlySetOutVol(ply, SndAdxSetVol(110));
    STA_ON(STATUS_FLAG_03);
    if (fno == FNO_SEAMLESS) {
        for (int i = 0; i < SEAMLESS_NUM && seamlessList[i] != 0; i++) {
            mwPlyEntryAfs(ply, seamlessList[i] >> 12, seamlessList[i] & 0xFFF);
        }
        mwPlyStartSeamless(ply);
        mwPlyReleaseSeamless(ply);
    } else {
        int dir;
        int no;

        if (wk.fno == FNO_NAME) {
            int id = DVDNameToIDPlusNo(wk.name);

            dir = id >> 12;
            no = id & 0xFFF;
        } else {
            dir = wk.fno >> 12;
            no = wk.fno & 0xFFF;
        }
        mwPlyStartAfs(ply, dir, no);
    }
    if (pG->room_no != 0x333 && pG->room_no != 0x317 && pG->room_no != 0x212 && pG->room_no != 0x332
        && pG->room_no != 0x51F && pG->room_no != 0x331 && pG->room_no != 0x119 && pG->room_no != 0x51D
        && pG->room_no != 0x500 && pG->room_no != 0x226) {
        SndRoomStrStop(0);
    }
    return 1;
}

void cSofdec::initSync()
{
    systemVISetBlack(1);
    field_0x264 = 1;
    vcnt = GetSystemVcnt();
    if (Screen.w != 512.0f) {
        resized = 1;
        ScreenReSize(512, 448);
    }
}

/* One picture; returns 0 at the end of the movie. */
int cSofdec::appMain()
{
    MwsfdFrmObj frame;
    int stat;

    if (!(flag & SOFDEC_DEMO) && (Key.trg & 0x20000000)) {
        flag |= SOFDEC_CANCEL;
    }
    if (flag & SOFDEC_CANCEL) {
        flag |= SOFDEC_CANCEL;
        goto end;
    }
    mwPlyGetCurFrm(wk.ply, &frame);
    if (frame.bufadr != NULL) {
        wk.frame = frame;
        frame_no = frame.frmno;
        framePlayer = wk.ply;
    }
    stat = mwPlyGetStat(wk.ply);
    if (stat == MWE_PLY_STAT_PLAYING) {
        STA_ON(STATUS_FLAG_05);
        frame_num = mwPlyGetTotalFrmNum(wk.ply);
        if (!(flag & SOFDEC_DEMO) && wk.frame.frmno >= 2) {
            SYS_OFF(SYSTEM_FLAG_15);
        }
    }
    if (stat == MWE_PLY_STAT_PLAYEND || stat == MWE_PLY_STAT_ERROR) {
    end:
        if (((flag & SOFDEC_DEMO) && !(flag & 0x1000)) || (flag & 0x2000)) {
            SYS_ON(SYSTEM_FLAG_15);
        }
        return 0;
    }
    wk.stat = stat;
    return 1;
}

void cSofdec::finishMovie()
{
    mwPlyDestroy(wk.ply);
    wk.ply = NULL;
    memset(MOVIE_WORK, 0, work_size);
    PS2VIF1::VIF1Resize(PACKET_SIZE);
    if (!(flag & SOFDEC_DEMO)) {
        DispReset();
    }
    STA_OFF(STATUS_FLAG_05);
    fno = 0;
}

int cSofdec::initWork()
{
    Flg_set(&stop_flag, pG->stop_flag[0]);
    if (!(flag & SOFDEC_DEMO)) {
        Flg_set(pG->stop_flag, 0xFFFFFFFF);
    }
    Flg_set(&disp_flag, pG->disp_flag[0]);
    if (!STA_CK(STATUS_FLAG_50)) {
        heap = MemGetCurrentHeap();
        MemSetCurrentHeap(HEAP_MOVIE);
    }
    if (!(flag & SOFDEC_DEMO)) {
        SYS_ON(SYSTEM_FLAG_0B);
    }
    return 1;
}

int cSofdec::Initialize(const char* name, u32 flg)
{
    return initSub(DVDNameToIDPlusNo(name), flg);
}

/* A movie that has no number.
   GUESS: the game removed this function; known are only its text, the size of its stack frame and that its number of
   instructions is odd. */
int cSofdec::InitializeName(const char* path, u32 flg)
{
    sprintf(name, "%s", path);
    return initSub(FNO_NAME, flg);
}

int cSofdec::initSub(u16 no, u32 flg)
{
    fno = no;
    return initSubSub(flg);
}

int cSofdec::initSubSub(u32 flg)
{
    if (STA_CK(STATUS_FLAG_03)) {
        return 0;
    }
    flag = flg | SOFDEC_PLAY;
    if (!(flg & SOFDEC_NO_TASK)) {
        if (!(flag & SOFDEC_DEMO)) {
            TaskExec(1, (void*)ThreadMove, this);
        } else {
            TaskExec(3, (void*)ThreadMove, this);
        }
    } else {
        if (!initWork()) {
            return 0;
        }
        initApp();
        startApp();
        STA_ON(STATUS_FLAG_03);
        initSync();
    }
    SndAllStopMovie();
    return 1;
}

/* Returns 1 at the end of the movie. */
int cSofdec::Move()
{
    int end;

    if (framePlayer != NULL) {
        mwPlyRelCurFrm(framePlayer);
        framePlayer = NULL;
    }
    end = 0;
    if (!appMain()) {
        finishMovie();
        end = 1;
    } else {
        OTW otw;

        otw.Append(this, drawFrame, OT_TYPE_0C, 0);
    }
    return end;
}

/* The task that plays a movie. */
void cSofdec::ThreadMove(cSofdec* sofdec)
{
    if (sofdec->initWork() == 1) {
        sofdec->initApp();
        sofdec->startApp();
        STA_ON(STATUS_FLAG_03);
        sofdec->initSync();
        while (!sofdec->Move()) {
            TaskSleep(1);
        }
    }
    TaskSignal(0);
    TaskExit();
}

void cSofdec::PlayPause(bool sw)
{
    if (sw == true) {
        flag |= SOFDEC_PAUSE;
    } else {
        flag &= ~SOFDEC_PAUSE;
    }
    mwPlyPause(wk.ply, sw);
}

void cSofdec::PlayCancel()
{
    flag |= SOFDEC_CANCEL;
}

void cSofdec::ResetPlayCancel()
{
    if (STA_CK(STATUS_FLAG_03)) {
        flag |= SOFDEC_CANCEL;
        if (wk.ply != NULL) {
            mwPlyDestroy(wk.ply);
        }
        memset(MOVIE_WORK, 0, work_size);
        PS2VIF1::VIF1Resize(PACKET_SIZE);
        STA_OFF(STATUS_FLAG_03);
        STA_OFF(STATUS_FLAG_05);
    }
}

/* Gives the screen back to the game. */
void cSofdec::DispReset()
{
    if (STA_CK(STATUS_FLAG_03)) {
        if (!(flag & SOFDEC_DEMO)) {
            systemVISetBlack(1);
        }
        if (resized) {
            ScreenReSize(640, 448);
        }
        Flg_set(pG->disp_flag, disp_flag);
        Flg_set(pG->stop_flag, stop_flag);
        SetSystemVcnt(vcnt);
        STA_OFF(STATUS_FLAG_03);
        if (!STA_CK(STATUS_FLAG_50)) {
            MemDestroyHeap(HEAP_MOVIE);
            MemSignalHeap(heap);
            MemSetCurrentHeap(heap);
        }
        if (!(flag & SOFDEC_DEMO)) {
            SYS_OFF(SYSTEM_FLAG_0B);
            if (!(flag & 0x2000)) {
                SYS_OFF(SYSTEM_FLAG_15);
            }
        }
        u8 keep = (flag & SOFDEC_KEEP_BLACK) >> 8;
        if (keep == 0) {
            systemVISetBlack(0);
        }
        flag &= ~SOFDEC_PLAY;
    }
}

u16 cSofdec::GetFno()
{
    return fno;
}

cSofdec Sofdec;
u16 seamlessList[24];
