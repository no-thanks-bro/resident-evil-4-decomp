/* The screen of a talk by radio. */
#include "fade_white.h"
#include "noname.h"
#include "light.h"
#include "camera.h"
#include "dvd.h"
#include "event.h"
#include "fade.h"
#include "flag.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "libc.h"
#include "main.h"
#include "map_obj.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pad.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "shape.h"
#include "ss_lib.h"
#include "ss_main.h"
#include "ss_model.h"
#include "ss_term.h"
#include "sscrn.h"
#include "ps2scheduler.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ss_term.cpp"

#define KEY_CANCEL 0x40000000
#define KEY_DECIDE 0x80000000
#define KEY_SKIP 0x20000000 /* ends the call */
#define KEY_STOP 0x40000    /* ends the voice, the texts go on by hand */

#define ID_TERM ((ID_CLASS)0x10)
#define ID_TERM_BACK ((ID_CLASS)0x14)

#define OPE_NUM 24
#define TERM_MODEL_NUM 16

/* The places in MapMgr */
#define MODEL_TEL 0
#define MODEL_HUNNIGAN 2

/* The calls: voice, texts with their times */
struct OPE_MES_DAT {
    int str_no;                      /* 0x00 */
    SsTermMain::OpeMesSeq* seq;      /* 0x04 */
    u8* mes;                         /* 0x08 */
    int field_0x0c[2];               /* 0x0C */
};

OPE_MES_DAT OpeMesDat[OPE_NUM] = {
    { 0x8C },
    { 0x8D },
    { 0x8E },
    { 0x8F },
    { 0x90 },
    { 0x91 },
    { 0x92 },
    { 0x93 },
    { 0x94 },
    { 0x95 },
    { 0x96 },
    { 0x97 },
    { 0x98 },
    { 0x99 },
    { 0x9A },
    { 0x9B },
    { 0x9C },
    { 0x9D },
    { 0x9E },
    { 0x9F },
    { 0xA0 },
    { 0xA1 },
    { 0xA2 },
    { 0xA3 },
};

/* When the pictures of a call change */
static int picture_time[4] = { 600, 5, 1215, 444 };

static Vec tel_pos = { 435.0f, -1580.0f, 850.0f };
static Vec hunnigan_pos = { 0.0f, -1600.0f, 950.0f };
/* GUESS: nothing reads these bytes; known is only that two vectors of zeros stand here. */
static Vec unused_0 = { 0.0f, 0.0f, 0.0f };
static Vec unused_1 = { 0.0f, 0.0f, 0.0f };

/* The address of a file in the data of the calls */
static inline u32 OpeDataAdr(SUB_SCREEN* wk, int no)
{
    u32* data = (u32*)(GetOPDataHeaderSize() + wk->op_data);

    return DataAdr(data, no);
}

void SsTermMain::OpeMesTblInit(SUB_SCREEN* wk)
{
    OpeMesDat[0].mes = (u8*)OpeDataAdr(wk, 4);
    OpeMesDat[1].mes = (u8*)OpeDataAdr(wk, 5);
    OpeMesDat[2].mes = (u8*)OpeDataAdr(wk, 6);
    OpeMesDat[3].mes = (u8*)OpeDataAdr(wk, 7);
    OpeMesDat[4].mes = (u8*)OpeDataAdr(wk, 8);
    OpeMesDat[5].mes = (u8*)OpeDataAdr(wk, 9);
    OpeMesDat[6].mes = (u8*)OpeDataAdr(wk, 10);
    OpeMesDat[7].mes = (u8*)OpeDataAdr(wk, 11);
    OpeMesDat[8].mes = (u8*)OpeDataAdr(wk, 12);
    OpeMesDat[9].mes = (u8*)OpeDataAdr(wk, 13);
    OpeMesDat[10].mes = (u8*)OpeDataAdr(wk, 14);
    OpeMesDat[11].mes = (u8*)OpeDataAdr(wk, 15);
    OpeMesDat[12].mes = (u8*)OpeDataAdr(wk, 16);
    OpeMesDat[13].mes = (u8*)OpeDataAdr(wk, 4);
    OpeMesDat[14].mes = (u8*)OpeDataAdr(wk, 5);
    OpeMesDat[15].mes = (u8*)OpeDataAdr(wk, 6);
    OpeMesDat[16].mes = (u8*)OpeDataAdr(wk, 7);
    OpeMesDat[17].mes = (u8*)OpeDataAdr(wk, 8);
    OpeMesDat[18].mes = (u8*)OpeDataAdr(wk, 9);
    OpeMesDat[19].mes = (u8*)OpeDataAdr(wk, 4);
    OpeMesDat[20].mes = (u8*)OpeDataAdr(wk, 5);
    OpeMesDat[21].mes = (u8*)OpeDataAdr(wk, 6);
    OpeMesDat[22].mes = (u8*)OpeDataAdr(wk, 7);
    OpeMesDat[23].mes = (u8*)OpeDataAdr(wk, 8);
    OpeMesDat[0].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 17);
    OpeMesDat[1].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 18);
    OpeMesDat[2].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 19);
    OpeMesDat[3].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 20);
    OpeMesDat[4].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 21);
    OpeMesDat[5].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 22);
    OpeMesDat[6].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 23);
    OpeMesDat[7].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 24);
    OpeMesDat[8].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 25);
    OpeMesDat[9].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 26);
    OpeMesDat[10].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 27);
    OpeMesDat[11].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 28);
    OpeMesDat[12].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 29);
    OpeMesDat[13].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 10);
    OpeMesDat[14].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 11);
    OpeMesDat[15].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 12);
    OpeMesDat[16].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 13);
    OpeMesDat[17].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 14);
    OpeMesDat[18].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 15);
    OpeMesDat[19].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 9);
    OpeMesDat[20].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 10);
    OpeMesDat[21].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 11);
    OpeMesDat[22].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 12);
    OpeMesDat[23].seq = (SsTermMain::OpeMesSeq*)OpeDataAdr(wk, 13);
}

/* One of the calls that has not come yet, by chance; num = all were there. */
int SsTermMain::GetOwNoRnd(int num)
{
    if (pG->ope_ow_flag[0] == 0) {
        Flg_on(pG->ope_ow_flag, 0);
        return 0;
    }

    int no = Rnd() % num;
    for (int i = 0; i < num; i++) {
        if (!Flg_ck(pG->ope_ow_flag, no)) {
            Flg_on(pG->ope_ow_flag, no);
            return no;
        }
        no++;
        if (no >= num) {
            no = 0;
        }
    }
    return num;
}

void SsTermMain::OpeMdtSet()
{
    OpeMdtSetNo((OpeMdtNo)OpeMdtSetInit());
}

void SsTermMain::OpeMdtSetNo(OpeMdtNo no)
{
    if (no < OPE_NUM) {
        OpeMdtSetSub(OpeMesDat[no].str_no, OpeMesDat[no].seq, OpeMesDat[no].mes);
    }
}

void SsTermMain::OpeMdtSetSub(int str_no, OpeMesSeq* seq, u8* mes)
{
    SUB_SCREEN* wk = &SubScreenWk;

    ope.str_no = str_no;
    ope.seq = seq;
    ope.mes = mes;
    MesData.setAddr(DataAdr(wk->cmmn_data, 5), 0, 1);
    MesData.setAddr((u32)ope.mes, 2);
    ope.seq_no = 0;
    ope.disp_time = 0;
    ope.time = 0;
    ope.str_id = 0xFFFFFFFF;
    ope.flagOff(OPE_STR_WAIT);
}

static void callMotionSet(u32* data, int frame);
static void waitMotionSet(u32* data, int frame);

/* One frame of the call; returns 1 when it is over. */
int SsTermMain::OpeMesMove()
{
    if (ope.time == 0 && ope.str_id == 0xFFFFFFFF && ope.str_no) {
        SndStrStopBlock(SubScreenWk.ope_str_id);
        ope.str_id = SndStrReq(1, ope.str_no, 1, 0, 0, 0.0f);
        ope.flagOn(OPE_STR_WAIT);
        return 0;
    }
    if (ope.str_id != 0xFFFFFFFF && ope.flagCk(OPE_STR_WAIT)) {
        if (!SndStrStatusCk(ope.str_id, 2)) {
            return 0;
        }
        SndStrReq(ope.str_id, 2, 0, 0);
        if (!SndStrStatusCk(ope.str_id, 0x10)) {
            return 0;
        }

        ID_UNIT* unit;

        ope.flagOff(OPE_STR_WAIT);
        FadeKillAll();
        callMotionSet(SubScreenWk.call_data, 10);
        is_model = 1;
        unit = IdSub.unitPtr(0x13, ID_TERM);
        IdSub.setTime(unit, 0);
        unit->be_flag |= ID_BE_TRANS;
        unit->stop_flag &= 0xF0;
        unit = IdSub.unitPtr(0x14, ID_TERM);
        IdSub.setTime(unit, 0);
        unit->be_flag |= ID_BE_TRANS;
        unit->stop_flag &= 0xF0;
    }
    if (!ope.flagCk(OPE_SKIP)) {
        OpeMesClear();
        if (Key.trg & KEY_STOP) {
            OpeSndStrStop();
            ope.flagOn(OPE_SKIP);
        }
        for (;;) {
            OpeMesSeq* seq = &ope.seq[ope.seq_no];

            if (seq->time > ope.time) {
                break;
            }
            if (!OpeSeqMove(seq)) {
                return 1;
            }
        }
        ope.time++;

        ID_UNIT* unit;

        switch (SubScreenWk.ope_mdt_no) {
        case 13:
            if (picture_time[0] == ope.time) {
                unit = IdSub.unitPtr(0x12, ID_TERM);
                unit->be_flag |= ID_BE_TRANS;
                unit->stop_flag &= 0xF0;
                IdSub.setTime(unit, 0);
            }
            break;
        case 14:
            if (picture_time[1] == ope.time) {
                IdSub.unitPtr(0x16, ID_TERM)->be_flag &= ~ID_BE_TRANS;
                unit = IdSub.unitPtr(0x15, ID_TERM);
                unit->be_flag |= ID_BE_TRANS;
                unit->stop_flag &= 0xF0;
                IdSub.setTime(unit, 0);
            }
            break;
        case 15:
            if (picture_time[2] == ope.time) {
                unit = IdSub.unitPtr(0x17, ID_TERM);
                unit->be_flag |= ID_BE_TRANS;
                unit->stop_flag &= 0xF0;
                IdSub.setTime(unit, 0);
            }
            break;
        case 17:
            if (picture_time[3] == ope.time) {
                unit = IdSub.unitPtr(0x12, ID_TERM);
                unit->be_flag |= ID_BE_TRANS;
                unit->stop_flag &= 0xF0;
                IdSub.setTime(unit, 0);
            }
            break;
        }
    } else {
        if (Key.trg & (KEY_CANCEL | KEY_DECIDE)) {
            if (!OpeSeqMove(&ope.seq[ope.seq_no])) {
                return 1;
            }
        }
    }
    return 0;
}

/* The next text; returns 0 at the end. */
int SsTermMain::OpeSeqMove(OpeMesSeq* seq)
{
    if (seq->disp_time == -1) {
        OpeSndStrStop();
        cMes.DeleteAll();
        return 0;
    }
    OpeMesSet(seq->mes_no, seq->disp_time);
    ope.seq_no++;
    return 1;
}

void SsTermMain::OpeMesSet(int mes_no, int disp_time)
{
    ope.speaker = -1;
    DPF_OFF(DISP_FLAG_14);
    if (mes_no == -1) {
        cMes.WaitEnd(0);
    } else {
        ID_UNIT* unit = IdSub.unitPtr(0xFE, ID_TERM);
        int x = 0;
        int y = 0;

        if (unit) {
            x = (int)((unit->pos.x + 320.0f) * 0.8f);
            y = (int)((240.0f - unit->pos.y) * 0.8f);
        }
        cMes.DeleteAll();
        cMes.MesSet(mes_no, x, y, 0x3000054, 0, 0, 2);
        cMes.Move();
    }
    ope.mes_no = mes_no;
    ope.disp_time = disp_time;
}

/* The name of the one who speaks */
void SsTermMain::OpeMesName()
{
    ID_UNIT* unit = IdSub.unitPtr(0xFD, ID_TERM);
    int x = 0;
    int y = 0;

    if (unit) {
        x = (int)((unit->pos.x + 320.0f) * 0.8f);
        y = (int)((240.0f - unit->pos.y) * 0.8f);
    }

    int name[4] = { 0x3B, 0x3C, 0x3D, 0x3E };
    int speaker = cMes.getMes(0)->speaker;

    if (speaker != -1 && speaker != ope.speaker) {
        if (speaker < 4) {
            cMes.MesSet(name[speaker], x, y, 0x3020051, 1, 0, 3);
        }
        ope.speaker = speaker;
    }
}

/* Takes the text away when its time is over. */
void SsTermMain::OpeMesClear()
{
    if (ope.disp_time > 0) {
        ope.disp_time--;
        if (ope.disp_time <= 0) {
            ope.disp_time = 0;
            DPF_ON(DISP_FLAG_14);
        }
    }
}

void SsTermMain::OpeSndStrPlay(int no, float time)
{
    u32 id = SndStrReq(1, no, 1, 0, 0, time);

    if (id != 0xFFFFFFFF) {
        do {
            TaskSleep(1);
        } while (SndStrStatusCk(id, 2) != 1);
        SndStrReq(id, 2, 0, 0);
    }
    ope.str_id = id;
}

void SsTermMain::OpeSndStrStop()
{
    if (ope.str_id != 0xFFFFFFFF) {
        SndStrReq(ope.str_id, 8, 0, 0);
        ope.str_id = 0xFFFFFFFF;
    }
}

/* The data file of a call */
static void callFilename(char* path, int no)
{
    const char* name[OPE_NUM] = {
        "101", "102", "103a", "103b", "104", "105", "106", "107",
        "108", "109", "110", "111", "112", "201", "202", "203",
        "204", "205", "206", "301", "302", "303", "304", "305",
    };

    sprintf(path, "SS/cmn/ss_oc%s.dat", name[no]);
}

/* How Hunnigan looks in a call */
static u32 hunniganType(int no)
{
    u32 type[OPE_NUM] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 2, 2, 2, 2, 3,
    };

    return type[no];
}

/* The two speak. */
static void callMotionSet(u32* data, int frame)
{
    cModel* model;

    model = MapMgr.at(MODEL_TEL);
    MotionSetCore(model, &model->motion, (void*)DataAdr(data, 12), NULL, frame, 0x8000, 0);
    ShapeSet(GetModelInfoAddr(model->model_info, 3), 0, DataAdr(data, 13), 2);
    model = MapMgr.at(MODEL_HUNNIGAN);
    MotionSetCore(model, &model->motion, (void*)DataAdr(data, 14), NULL, frame, 0x8000, 0);
    ShapeSet(GetModelInfoAddr(model->model_info, 3), 0, DataAdr(data, 15), 0xA);
}

/* The two wait. */
static void waitMotionSet(u32* data, int frame)
{
    SUB_SCREEN* wk = &SubScreenWk;
    cModel* model;

    model = MapMgr.at(MODEL_TEL);
    MotionSetCore(model, &model->motion, (void*)DataAdr(wk->term_data, 13), NULL, frame, 0x8004, 0);
    model = MapMgr.at(MODEL_HUNNIGAN);
    MotionSetCore(model, &model->motion, (void*)DataAdr(data, 4), NULL, frame, 0x8004, 0);
}

void SsTermInit::init(SUB_SCREEN* wk)
{
    step = 2;
}

void SsTermInit::move(SUB_SCREEN* wk)
{
    static int read_id;

    switch (step) {
    case 0:
    case 1:
    case 2:
        IdSys.dispSw(ID_LIFE_METER, false);
        IdSys.dispSw(ID_WEAPON, false);
        IdSub.dispSw(ID_SS_MONEY, false);
        sscrnModelFree(wk);
        sscrnLightClear(wk);
        wk->term_data = (u32*)(wk->pzzl_ofs + wk->data_adr);
        sscrnDataFilename(wk, "ss_term.dat");
        read_id = DvdReadN(wk->path, 0xBE0800, 0, 0, 0, 1, SOURCE_FILE, 0x4E0);
        IdSubErase();
        IdNumErase();
        IdFreeBuffer();
        step++;
    case 3: {
        u32 adr;
        Dvd.ReadCheck(read_id, NULL, NULL, &adr);
        wk->term_data = (u32*)adr;
        step++;
    }
    case 4: {
        u32 adr;
        ReadOPData(0xC70800, &adr);
        wk->op_data = adr;
        step++;
    }
    case 5: {
        char path[32];
        u32 adr;
        callFilename(path, wk->ope_mdt_no);
        read_id = DvdReadN(path, 0xC80800, 0, 0, 0, 1, SOURCE_FILE, 0x51C);
        Dvd.ReadCheck(read_id, NULL, NULL, &adr);
        wk->call_data = (u32*)adr;
        step++;
    }
    case 6:
        if (wk->open_flag == SS_OPEN_TERM) {
            FadeIn(0, 5);
        }
        change(0, wk);
        break;
    }
}

static void termModelAlloc(SUB_SCREEN* wk)
{
    wk->model_flag |= 1;
    sscrnModInfoMgr.roomInit();
    sscrnModInfoMgr.arrayAlloc(TERM_MODEL_NUM);
    sscrnPartsMgr.roomInit();
    sscrnPartsMgr.arrayAlloc(0x180);
    cModel::mm = &sscrnModInfoMgr;
    cModel::pm = &sscrnPartsMgr;
    MapMgr.roomInit();
    MapMgr.arrayAlloc(TERM_MODEL_NUM);
    for (int i = 0; i < TERM_MODEL_NUM; i++) {
        MapMgr.create(0, i);
    }
}

static void termCameraInit(SUB_SCREEN* wk, CAMERA* camera)
{
    camera->target.x = 0.0f;
    camera->target.y = 0.0f;
    camera->target.z = 0.0f;
    camera->pos.x = 0.0f;
    camera->pos.y = 0.0f;
    camera->pos.z = 2000.0f;
    camera->up.x = 0.0f;
    camera->up.y = -1.0f;
    camera->up.z = 0.0f;
    camera->fovy = 50.0f;
    CameraSetOrientationUp(camera);
    C_MTXPerspective(camera->proj, camera->fovy, 4.0f / 3.0f, ZNEAR, ZFAR);
    camera->distance = PSVECDistance(&camera->pos, &camera->target);
    C_MTXLookAt(camera->view, &camera->pos, &camera->up, &camera->target);
}

void SsTermMain::init(SUB_SCREEN* wk)
{
    ID_UNIT* unit;

    IdTexDataLoad(DataAdr(wk->term_data, 5), TEX_OWNER_SS);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->term_data, 8), 0xFF, ID_TERM_BACK, 5, 5, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->term_data, 9), 0xFF, ID_TERM, 8, 2, 0);
    unit = IdSub.unitPtr(0x12, ID_TERM);
    unit->be_flag &= ~ID_BE_TRANS;
    unit->stop_flag |= 0xF;
    unit = IdSub.unitPtr(0x15, ID_TERM);
    unit->be_flag &= ~ID_BE_TRANS;
    unit->stop_flag |= 0xF;
    if (SubScreenWk.ope_mdt_no != 14) {
        unit = IdSub.unitPtr(0x16, ID_TERM);
        unit->be_flag &= ~ID_BE_TRANS;
        unit->stop_flag |= 0xF;
    }
    unit = IdSub.unitPtr(0x17, ID_TERM);
    unit->be_flag &= ~ID_BE_TRANS;
    unit->stop_flag |= 0xF;
    unit = IdSub.unitPtr(0x13, ID_TERM);
    unit->be_flag &= ~ID_BE_TRANS;
    unit->stop_flag |= 0xF;
    unit = IdSub.unitPtr(0x14, ID_TERM);
    unit->be_flag &= ~ID_BE_TRANS;
    unit->stop_flag |= 0xF;
    SndCall(0, 0x14, NULL, 0, 0, NULL);
    step = 0;
    if (pSys->language == 0) {
        cMes.setupFont(28, 28, (u8*)DataAdr(wk->term_data, 4), 2);
    }
    cMes.setLayout(0, MessageControl::LAYOUT_TYPE_TALK);
    cMes.setLayout(1, MessageControl::LAYOUT_TYPE_TALK);
    memset(&ope, 0, sizeof(ope));
    OpeMesTblInit(wk);
    ope.start_time = 30;
    ope.speaker = -1;
    cMes.setSpeaker(0, -1);
    IdAllocBuffer();
    sscrnLightCreate(wk, DataAdr(wk->cmmn_data, 21));
    termCameraInit(wk, &pG->camera);
    termModelAlloc(wk);
    g_pPl = MapMgr.at(MODEL_TEL);
    g_pWp = MapMgr.at(1);
    g_pl_flag = 0;
    g_wp_flag = 0;
    g_pBl = NULL;
    g_bl_flag = 0;
    tel00ModelInit(MapMgr.at(MODEL_TEL), wk->call_data);
    hunniganModelInit(MapMgr.at(MODEL_HUNNIGAN), wk->call_data, hunniganType(wk->ope_mdt_no));
    is_model = 0;
    is_skip = 0;

    Vec pos;
    Vec ang = { 0.0f, 0.0f, 0.0f };
    Vec dir;

    pos = hunnigan_pos;
    MapMgr.at(MODEL_HUNNIGAN)->pos = pos;
    MapMgr.at(MODEL_HUNNIGAN)->ang = ang;
    MapMgr.at(MODEL_HUNNIGAN)->matUpdate();
    pos = tel_pos;
    PSVECSubtract(&pG->camera.pos, &pos, &dir);

    Vec tel;

    tel.x = 0.0f;
    tel.y = Vu0Atan2f(dir.x, dir.z);
    tel.z = 0.0f;
    MapMgr.at(MODEL_TEL)->pos = pos;
    MapMgr.at(MODEL_TEL)->ang = tel;
    MapMgr.at(MODEL_TEL)->matUpdate();
    waitMotionSet(wk->call_data, 0);
    is_model = 1;
}

void SsTermMain::move(SUB_SCREEN* wk)
{
    if (is_model) {
        if (is_skip == 0 && ope.flagCk(OPE_SKIP)) {
            ID_UNIT* unit;

            waitMotionSet(wk->call_data, 10);
            ClrShape(MapMgr.at(MODEL_TEL));
            ClrShape(MapMgr.at(MODEL_HUNNIGAN));
            is_skip = 1;
            unit = IdSub.unitPtr(0x13, ID_TERM);
            IdSub.setTime(unit, 0);
            unit->be_flag |= ID_BE_TRANS;
            unit->stop_flag &= 0xF0;
            unit = IdSub.unitPtr(0x14, ID_TERM);
            IdSub.setTime(unit, 0);
            unit->be_flag |= ID_BE_TRANS;
            unit->stop_flag &= 0xF0;
        }
        MotionMove(MapMgr.at(MODEL_TEL), NULL);
        ShapeMove(MapMgr.at(MODEL_TEL)->model_info);
        MotionMove(MapMgr.at(MODEL_HUNNIGAN), NULL);
        ShapeMove(MapMgr.at(MODEL_HUNNIGAN)->model_info);
    }
    if (step == 0) {
        if (ope.start_time) {
            ope.start_time--;
            if (ope.start_time <= 0) {
                OpeMdtSet();
            }
        } else {
            int is_end = OpeMesMove();

            OpeMesName();
            if (is_end == 1 || (Key.trg & KEY_SKIP)) {
                OpeSndStrStop();
                wk->exit_flag |= 8;
                cMes.DeleteAll();
                change(0, wk);
            }
        }
    }
}

void SsTermMain::quit(SUB_SCREEN* wk)
{
    SndCall(0, 0x15, NULL, 0, 0, NULL);
    wk->exit_flag |= 8;
}
