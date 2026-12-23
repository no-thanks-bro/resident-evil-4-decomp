#include "new.h"
#include "mes.h"
#include "cockpit.h"
#include "dvd.h"
#include "global.h"
#include "id_sys.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "pad.h"
#include "ps2_dealtim2.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "ps2snd.h"
#include "sce_sys.h"
#include "vu0math.h"
#include "vu0packet.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/mes.cpp"

/* Message::attr */
#define ATTR_COMMON 0x1          /* where the text is */
#define ATTR_ROOM 0x2
#define ATTR_STAGE 0x4
#define ATTR_ITEM 0x8
#define ATTR_EVENT 0x10          /* the game goes on */
#define ATTR_FRONT 0x20
#define ATTR_AT_ONCE 0x40
#define ATTR_NO_MOVE 0x80        /* it stays for one frame */
#define ATTR_SE_SHOP 0x100
#define ATTR_SE_FILE 0x200
#define ATTR_SE_SAVE 0x400
#define ATTR_LOWER 0x1000
#define ATTR_SE_SYSTEM 0x2000
#define ATTR_CENTER_Y 0x10000
#define ATTR_NO_LAYOUT 0x20000
#define ATTR_RIGHT 0x40000
#define ATTR_CENTER 0x80000
#define ATTR_CANCEL 0x100000
#define ATTR_LAST 0x200000       /* the last choice is the one for the cancel key */
#define ATTR_SEL_LAST 0x400000
#define ATTR_SEL_SIDE 0x800000   /* the choices stand side by side */
#define ATTR_LEAVE 0x1000000
#define ATTR_NO_KEY 0x2000000
#define ATTR_MONEY 0x10000000
#define ATTR_UK 0x20000000      /* the British version has other texts */

#define KEY_OK 0x80000000
#define KEY_CANCEL 0x40000000

/* The size of the characters and the space between them for a kind of text */
struct MES_LAYOUT {
    s8 width;
    s8 height;
    s8 char_space;
    s8 field_0x03;
    s8 line_space;
    s8 field_0x05;
};

MessageFont MesFont[4];
MessageData MesData;
MES_CHAR MsgQueue[3][MES_CHAR_NUM];
int currentStageFont;

u32 mes_col_tbl[12] = {
    0xE5D9CFF0, 0xE5D9CFF0, 0xE5D9CFF0, 0xE5D9CFF0, 0xE5D9CFF0, 0x707070FF,
    0x707070FF, 0x52DF73FF, 0, 0, 0xDBA600FF, 0xD03030FF
};

/* Of the Japanese and of the other versions */
static MES_LAYOUT layout_tbl[2][9] = {
    { { 25, 27, 0, 0, 27, 0 }, { 26, 28, 1, 0, 22, 0 }, { 22, 24, 1, 0, 24, 0 },
      { 20, 22, 0, 0, 22, 0 }, { 24, 24, 0, 0, 25, 0 }, { 23, 23, 2, 0, 28, 0 },
      { 16, 19, 0, 0, 0, 0 }, { 22, 23, 1, 0, 22, 0 }, { 22, 21, 0, 0, 19, 0 } },
    { { 22, 32, -1, -1, 25, 0 }, { 23, 32, 0, 0, 25, 0 }, { 18, 24, -1, -1, 19, 0 },
      { 21, 25, 0, 0, 20, 0 }, { 21, 28, 0, 0, 25, 0 }, { 23, 23, 0, 0, 28, 0 },
      { 16, 21, -1, -1, 0, 0 }, { 20, 25, -1, -1, 21, 0 }, { 20, 25, -1, -1, 21, 0 } }
};

/* The characters come behind the commands. */
static u16 getCode(u16 c)
{
    return c - 0x80;
}

static int isCommand(u16 c)
{
    return c < 0x80;
}

static inline bool isSpace(u16 code)
{
    if (code == 0) {
        return true;
    }
    return false;
}

RomFont::RomFont(OSFontHeader* header)
{
    Mtx proj;
    Mtx mtx;

    C_MTXOrtho(proj, 0.0f, 408.0f, 0.0f, 544.0f, 0.0f, -100.0f);
    GXSetProjection(proj, 1);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXSetZMode(true, 7, true);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 3);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetBlendMode(1, 1, 1, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 13, 1, 3, 0);
    font = header;
}

void RomFont::setup(void* image)
{
    Mtx mtx;
    _GXTexObj obj;

    GXInitTexObj(&obj, image, font->sheetWidth, font->sheetHeight, font->sheetFormat, 0, 0, false);
    GXInitTexObjLOD(&obj, 1, 1, 0.0f, 0.0f, 0.0f, false, false, 0);
    GXLoadTexObj(&obj, 0);
    PSMTXScale(mtx, 1.0f / font->sheetWidth, 1.0f / font->sheetHeight, 1.0f);
    GXLoadTexMtxImm(mtx, 30, 1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(0, 1, 4, 30);
}

void RomFont::draw(int x, int y, int s, int t)
{
    s16 x0 = x;
    s16 x1 = x0 + font->cellWidth;
    s16 y0 = y;
    s16 y1 = y0 + font->cellHeight;
    s16 s0 = s;
    s16 s1 = s + font->cellWidth;
    s16 t0 = t;
    s16 t1 = t + font->cellHeight;

    GXBegin(0x80, 0, 4);
    EmGXPosition3s16(x0, y0, 0);
    EmGXTexCoord2s16(s0, t0);
    EmGXPosition3s16(x1, y0, 0);
    EmGXTexCoord2s16(s1, t0);
    EmGXPosition3s16(x1, y1, 0);
    EmGXTexCoord2s16(s1, t1);
    EmGXPosition3s16(x0, y1, 0);
    EmGXTexCoord2s16(s0, t1);
    GXEnd();
}

s16 MessageFont::getSize(short code, s8& left, s8& right)
{
    int no = 2;

    if (code != 0) {
        no = code * 2;
    }
    left = space[no];
    right = space[no + 1];
    return right - left;
}

void MessageFont::create(short w, short h, void* file, s8* tbl)
{
    TEXHeader* header;

    tex_palette = (TEXPalette*)file;
    PS2TEX::Assign((TEXPalette*)file);
    header = tex_palette->header;
    tex_width = header->field_0x00;
    tex_height = header->field_0x02;
    header->field_0x00 = Unite_size(tex_width);
    header->field_0x02 = Unite_size(tex_height);
    if (tex_palette->num == 1) {
        tex = header;
        field_0x00 = 1;
        space = tbl;
        width = w;
        height = h;
    }
}

u16* MessageData::getAddr(int no, int kind)
{
    u32 data;

    if (field_0x18[kind] == 0) {
        data = adr[kind] + ((u32*)adr[kind])[language + 1];
        if (((s32*)data)[1] - 1 < no) {
            return NULL;
        }
    } else {
        data = adr[kind];
    }

    u32* ofs = (u32*)data + 2;
    return (u16*)(data + ofs[no]);
}

int MessageData::getMesNum(int kind)
{
    u32 data;

    if (field_0x18[kind] == 0) {
        data = adr[kind] + ((u32*)adr[kind])[language + 1];
    } else {
        data = adr[kind];
    }
    return ((u32*)data)[1];
}

int MessageData::getSpaceWidth()
{
    if (language == 0) {
        return 13;
    }
    return 8;
}

void MessageControl::setLayout(int no, LAYOUT_TYPE type)
{
    static MES_LAYOUT* layout;

    layout = &layout_tbl[MesData.language][type];
    if (isJapanese()) {
        layout = &layout_tbl[0][type];
    } else {
        layout = &layout_tbl[1][type];
    }
    setFontSize(no, layout->width, layout->height);
    mes[no].setCharSpace(layout->char_space);
    mes[no].setLineSpace(layout->line_space);
}

void MessageControl::setLanguage(u8 language)
{
    switch (language) {
    case 0:
        MesData.language = 0;
        break;
    case 3:
        MesData.language = 3;
        break;
    case 4:
        MesData.language = 2;
        break;
    case 5:
        MesData.language = 5;
        break;
    case 6:
        MesData.language = 4;
        break;
    default:
        MesData.language = 1;
        break;
    }
}

void MessageControl::setupFont(short w, short h, u8* data, u8 no)
{
    if (data != NULL) {
        font_data[no] = data;

        u32 tex_ofs = ((u32*)data)[0];
        u32 space_ofs = ((u32*)data)[1];

        MesFont[no].create(w, h, data + tex_ofs, (s8*)(data + space_ofs));
    }
}

int MessageControl::loadFont(short w, short h, int file, u8 no)
{
    if (no == 2) {
        if (file != currentStageFont) {
            currentStageFont = file;
        } else {
            return 1;
        }
    }

    int id = DvdRead(file, (u32)font_data[no], 0, 0, 0, DVD_MODE_BLOCK, SOURCE_FILE, 840);

    if (Dvd.ReadCheck(id, NULL, NULL, NULL) != 1) {
        return 0;
    }
    setupFont(w, h, font_data[no], no);
    return 1;
}

void MessageControl::init()
{
    u32 size;
    u32 max = 0;
    int i;

    if (Dvd.FileExistCheck(0x171, &size) != -1) {
        max = size;
    }
    if (max != 0) {
        font_data[0] = (u8*)mem_alloc(max, NULL, 0, true, 13, 64);
    }
    if (Dvd.FileExistCheck(0x472, &size) != -1) {
        max = size;
    }
    if (max != 0) {
        font_data[1] = (u8*)mem_alloc(max, NULL, 0, true, 13, 64);
    }
    loadCommonFont();
    loadSystemFont();
    setLanguage(pSys->field_0x08);
    field_0x1018 = 0;
    state = 0;
    for (i = 0; i < 16; i++) {
        if (i < 3) {
            mes[i].setQueue(MsgQueue[i]);
        } else {
            mes[i].setQueue(NULL);
        }
    }
}

void MessageControl::gameInit()
{
    MesData.setAddr(DataAdr(pG->field_0x50, 10), 0);
    MesData.setAddr(DataAdr(pG->field_0x50, 10), 1);
    MesData.setAddr(DataAdr(pG->field_0x50, 10), 2);
    MesData.setAddr(DataAdr(pG->field_0x50, 21), 3);
    pG->field_0x10 = 1;
    loadCommonFont();
    setLanguage(pSys->field_0x08);
    field_0x1018 = 0;
    state = 0;
}

void MessageControl::roomInit()
{
    DeleteAll();
    MesData.setAddr(DataAdr(pG->field_0x50, 10), 0);
    MesData.setAddr((u32)pG->field_0x7e08, 1);
    setLayout(0, LAYOUT_TYPE_0);
    if (checkState(STATE_FLAG_1)) {
        loadStageFont();
    }
}

void MessageControl::loadCommonFont()
{
    if (pSys->field_0x08 == 0) {
        loadFont(28, 28, 0x171, 0);
    } else {
        loadFont(32, 32, 0x16E, 0);
    }
}

void MessageControl::loadSystemFont()
{
    if (pSys->field_0x08 == 0) {
        loadFont(20, 20, 0x472, 1);
    } else {
        setupFont(32, 32, font_data[0], 1);
    }
}

void MessageControl::stageInit()
{
    u32 size;
    u32 max = 0;

    if (pG->stage != 0) {
        if (Dvd.FileExistCheck(pG->stage + 0x174, &size) != -1 && max < size) {
            max = size;
        }
        if (Dvd.FileExistCheck(pG->stage + 0x17A, &size) != -1 && max < size) {
            max = size;
        }
        if (pG->stage == 5) {
            if (Dvd.FileExistCheck(0x17B, &size) != -1 && max < size) {
                max = size;
            }
        }
    } else {
        if (Dvd.FileExistCheck(0x175, &size) != -1 && max < size) {
            max = size;
        }
    }
    if (max != 0) {
        if (pG->field_0x44 != 0) {
            Mem_free((void*)pG->field_0x44);
        }
        pG->field_0x44 = (u32)mem_alloc(max, NULL, 0, true, 13, 64);
        font_data[2] = (u8*)pG->field_0x44;
    }
    currentStageFont = 0;
    loadStageFont();
}

void MessageControl::loadStageFont()
{
    if (pSys->field_0x08 == 0) {
        s8 stage;

        if (pG->stage == 0) {
            stage = 1;
        } else {
            stage = pG->stage;
        }
        loadFont(28, 28, stage + 0x174, 2);
        unsetState(STATE_FLAG_1);
    }
}

void MessageControl::loadEventFont(int no)
{
    int stage = pG->stage;

    if (no != -1) {
        stage = no;
    }
    if (pSys->field_0x08 == 0 && stage != 0) {
        loadFont(28, 28, stage + 0x17A, 2);
        setState(STATE_FLAG_1);
    }
}

void MessageControl::setState(STATE_FLAG flag)
{
    state |= flag;
}

void MessageControl::unsetState(STATE_FLAG flag)
{
    state &= ~flag;
}

int MessageControl::checkState(STATE_FLAG flag)
{
    return (state & flag) != 0;
}

void MessageControl::Move()
{
    Message* m = mes;

    if (mes[15].isUsed()) {
        mes[15].move();
        return;
    }
    for (int i = 0; i < 16; i++, m++) {
        if (m->isUsed()) {
            m->move();
        }
    }
}

void MessageControl::Move1()
{
    Message* m = mes;

    for (int i = 0; i < 16; i++, m++) {
        if (m->queue != NULL && m->isUsed()) {
            m->move();
        }
    }
}

void MessageControl::Move2()
{
    Message* m = mes;

    if (mes[15].isUsed()) {
        mes[15].move();
        return;
    }
    for (int i = 0; i < 16; i++, m++) {
        if (m->queue == NULL && m->isUsed()) {
            m->move();
        }
    }
}

void MessageControl::Trans()
{
    Message* m = mes;

    if (pG->disp_flag[0] & 0x800) {
        return;
    }
    if (mes[15].isUsed()) {
        mes[15].trans();
        return;
    }
    for (int i = 0; i < 16; i++, m++) {
        if (m->isUsed()) {
            m->trans();
        }
    }
}

void MessageControl::setFontSize(int no, short w, short h)
{
    mes[no].setSize(w, h);
}

void MessageControl::MesSet(u32 mes_no, int x, int y, u32 attr, int no, u8 color, int font_no)
{
    MessageFont* font;

    if (isJapanese() == true) {
        if (font_no == 4) {
            if (attr & ATTR_COMMON) {
                font = &MesFont[0];
            } else if (attr & ATTR_ROOM) {
                font = &MesFont[2];
            } else if (attr & ATTR_STAGE) {
                font = &MesFont[3];
            } else {
                font = &MesFont[0];
            }
        } else {
            font = &MesFont[font_no];
        }
    } else {
        font = &MesFont[0];
    }
    if (no == 15) {
        font = &MesFont[1];
    }
    if (font->field_0x00 & 1) {
        Message* m = &mes[no];

        m->init(mes_no, x, y, attr, color, font);
        m->scale_x = (f32)m->width / (f32)font->width;
        m->scale_y = (f32)m->height / (f32)font->height;
        if (!(attr & ATTR_NO_MOVE)) {
            m->old_stop_flag = pG->stop_flag[0];
            if (!(attr & ATTR_EVENT)) {
                pG->stop_flag[0] = 0xFFFFFFFF;
                SPF_OFF(STOP_FLAG_19);
                KeyStop(0x540EFCF1000);
            }
        }
    }
}

void MessageControl::Delete(int no)
{
    if (no < 16) {
        mes[no].offUse();
        mes[no].flag &= ~1;
    }
}

void MessageControl::WaitEnd(int no)
{
    if (no < 16) {
        mes[no].WaitEnd();
    }
}

void Message::init(u32 no, int px, int py, u32 at, u8 col, MessageFont* f)
{
    state |= 3;
    flag = (flag & ~2) | 1;
    font = f;
    end_step = field_0x09 = field_0x0a = field_0x0b = 0;
    sel_num = result = sel_no = 0;
    for (int i = 0; i < MES_LINE_NUM; i++) {
        line_x[i] = px;
    }
    x = px;
    y = py;
    start_y = py;
    color = mes_col_tbl[col];
    attr = at;
    wait = 0;
    field_0x6e = 0;
    queue_ptr = queue;
    result = 0;
    old_text = NULL;
    old_font = NULL;
    field_0x97 = 0;
    sub_mes_no = 0;
    field_0x71 = -1;
    scale_x = 1.0f;
    scale_y = 1.0f;
    field_0xf4 = -1;
    number_no = 0;
    if (at & ATTR_AT_ONCE) {
        speed = 0;
    } else {
        speed = 1;
    }
    count = 0;
    skip = 0;
    if (at & ATTR_COMMON) {
        text = MesData.getAddr(no, 0);
    } else if (at & ATTR_ROOM) {
        text = MesData.getAddr(no, 1);
    } else if (at & ATTR_STAGE) {
        text = MesData.getAddr(no, 2);
    } else if (at & ATTR_ITEM) {
        text = MesData.getAddr(no, 3);
    } else if (at & ATTR_EVENT) {
        text = MesData.getAddr(no, 4);
    }
    if (text == NULL) {
        text = MesData.getAddr(0, 0);
    }
    ot_type = 15;
    ot_no = 2;
}


void Message::move()
{
    if (!(state & 2) && (attr & ATTR_NO_MOVE)) {
        state &= ~1;
        flag &= ~1;
    }
    state &= ~2;
    if (Key.trg & (KEY_OK | KEY_CANCEL)) {
        skip = 1;
    }
    while (true) {
        if (isCommand(*text)) {
            if (CommandExec() == MES_WAIT && *text != 0xA) {
                return;
            }
        } else {
            if (queue_ptr != NULL && queue_ptr >= queue + MES_CHAR_NUM) {
                return;
            }
            if (!(attr & (ATTR_AT_ONCE | ATTR_NO_MOVE)) && skip == 0) {
                if (MesData.language == 0 || isSpace(getCode(*text))) {
                    if (count++ < speed) {
                        return;
                    }
                }
            }

            u16 code = getCode(*text);

            if (isSpace(code)) {
                x += (s16)(MesData.getSpaceWidth() * scale_x);
            } else {
                QueSet(code, NULL);
            }
            count = 0;
        }
        text++;
    }
}

/* Goes through the text once to know how wide its lines are and where they begin. */
void Message::WidthCk()
{
    u16* start = text;
    int num = 0;
    s8 left;
    s8 right;

    max_width = 0;
    queue_ptr = queue;
    number_width = 0;
    y = start_y;
    flag |= 8;
    for (int i = 0; i < MES_LINE_NUM; i++) {
        line_width[i] = 0;
    }
    while (flag & 8) {
        if (isCommand(*text)) {
            switch (*text) {
            case 3:
                num++;
                break;
            case 1:
            case 4:
                if (line_width[num] > 0) {
                    num++;
                }
                flag &= ~8;
                break;
            case 7:
                CommandExec();
                speed = old_speed;
                break;
            case 0xA:
                if (CommandExec()) {
                    line_width[num] += number_width;
                    number_width = 0;
                }
                break;
            case 0xE:
                if (CommandExec() != MES_WAIT) {
                    break;
                }
                flag &= ~8;
            case 2:
            case 0xF:
            case 0x10:
            case 0x11:
                CommandExec();
                break;
            default:
                text += CommandArg();
                break;
            }
        } else {
            if (queue_ptr != NULL && queue_ptr >= queue + MES_CHAR_NUM) {
                break;
            }

            u16 code = getCode(*text);

            if (code != 0) {
                s16 w = (s16)(font->getSize(code, left, right) * scale_x);
                line_width[num] += w + char_space;
            } else {
                line_width[num] += (s16)(MesData.getSpaceWidth() * scale_x);
            }
        }
        text++;
    }
    max_width = 0;
    for (int i = 0; i < num; i++) {
        if (line_width[i] > max_width) {
            max_width = line_width[i];
        }
    }
    if (!(attr & ATTR_NO_LAYOUT)) {
        for (int i = 0; i < num; i++) {
            if (attr & ATTR_CENTER) {
                line_x[i] = (512 - line_width[i]) >> 1;
            } else if (attr & ATTR_RIGHT) {
                line_x[i] = (s16)(512 - line_width[i]) - (512 - max_width) / 2;
            } else {
                line_x[i] = (512 - max_width) >> 1;
            }
        }
    } else if (attr & ATTR_RIGHT) {
        for (int i = 0; i < num; i++) {
            line_x[i] -= line_width[i];
        }
    }

    /* FAKE: isJapanese() == true gives the same code with another register */
    int japanese = pSys->field_0x08;
    japanese = !japanese;
    if (japanese == 1 && (attr & ATTR_LOWER) && !(pG->system_flag[0] & 0x4000) && SceSys.field_0x04 == 0
        && num == 1) {
        y += line_space;
    }
    if (attr & ATTR_CENTER_Y) {
        y = (384 - num * line_space) >> 1;
    }
    text = start;
    queue_ptr = queue;
    sub_mes_no = 0;
}

static void drawChar(void* p);

void Message::QueSet(u16 code, MessageFont* f)
{
    s8 left;
    s8 right;

    if (f == NULL) {
        f = font;
    }

    s16 w = (s16)(f->getSize(code, left, right) * scale_x);
    s16 h = (s16)(f->height * scale_y);

    if (!(flag & 8)) {
        if (queue_ptr != NULL) {
            queue_ptr->x = x;
            queue_ptr->y = y;
            queue_ptr->color = color;
            queue_ptr->code = code;
            queue_ptr->width = w;
            queue_ptr->height = h;
            queue_ptr->font = f;
            queue_ptr++;
        } else {
            MES_CHAR c;

            c.x = x;
            c.y = y;
            c.color = color;
            c.code = code;
            c.width = w;
            c.height = h;
            c.font = f;
            drawChar(&c);
        }
    }
    x += w + char_space;
}

void Message::setNumber(u32 num, u16 digit_num, u32 no)
{
    if (no < 2) {
        number[no] = start_number[no] = num;
        if (digit_num == 0) {
            while (num != 0) {
                num /= 10;
                digit_num++;
            }
        }
        digit[no] = 1;
        for (s16 i = 1; i < digit_num; i++) {
            digit[no] *= 10;
        }
        start_digit[no] = digit[no];
    }
}

void Message::putSelCursol()
{
    for (int i = 0; i < sel_num; i++) {
        bool on = sel_no == i;

        sel_mark[i]->code = on;
    }
}

void Message::putNextCursol(bool on)
{
    if (!on) {
        blink = 20;
    }
    blink++;
    if (blink > 30) {
        blink = 1;
    }
}

static void setTexture(TEXHeader*& tex, OTW* otw)
{
    PS2TEX::DivBuild(tex, otw, 1, PS2TEX::tex_nose[0]);
    u64 zero = 0;
    AppendQuad(otw, DMA_CNT(2), VIF_FLUSH, VIF_DIRECT(2));
    AppendQuad(otw, SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, zero, SCE_GS_NOP);
    AppendQuad(otw, DMA_CNT(4), VIF_FLUSHA, VIF_DIRECT(4));
    AppendQuad(otw, SCE_GIF_SET_TAG(3, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    AppendQuad(otw, zero, SCE_GS_TEXFLUSH);
    AppendQuad(otw, tex->tex0, SCE_GS_TEX0_1);
}

static void drawSprite(MES_CHAR* c, OTW* otw)
{
    MessageFont* font = c->font;
    f32 y = c->y * 1.17f;
    f32 h = c->height;
    int x = c->x;
    int x0 = (x + 1792) << 4;
    int x1 = x + 1792;
    x1 += c->width;
    x1 <<= 4;
    y -= 224.0f;
    int y0 = (int)(y * 16.0f * (4.0f / 3.0f)) + 0x8000;
    int y1 = (int)((y + h) * 16.0f * (4.0f / 3.0f)) + 0x8000;
    u32 color = c->color;
    u32 a = color & 0xFF;
    u8 b = (color & 0xFF00) >> 9;
    u8 g = ((color >> 16) & 0xFF) >> 1;
    u8 r = (color >> 24) >> 1;
    s8 left;
    s8 right;

    if (a > 0x80) {
        a = 0x80;
    }
    font->getSize(c->code, left, right);

    s16 w = right - left;
    u8 ch = font->height;
    int col = font->tex_width / font->width;
    int cw = font->width;
    int row = font->tex_height / ch;
    s16 u = c->code % col * cw;
    s16 v = c->code / col * ch;

    while (v >= row * font->width) {
        v -= row * font->height;
    }
    u += left;

    u32 nop = 0;
    u64 prim = SCE_GS_PRIM;
    AppendQuad(otw, DMA_CNT(7), nop, VIF_DIRECT(7));
    u64 rgbaq = SCE_GS_RGBAQ;
    AppendQuad(otw, SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0), prim);
    AppendQuad(otw, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000), rgbaq);
    AppendQuad(otw, SCE_GS_SET_UV(u * 16 + 8, v * 16 + 8), SCE_GS_UV);
    AppendQuad(otw, SCE_GS_SET_XYZ(x0, y0, 0xFFFFFF), SCE_GS_XYZ2);
    AppendQuad(otw, SCE_GS_SET_UV((u + w) * 16 + 8, (v + ch) * 16 + 8), SCE_GS_UV);
    AppendQuad(otw, SCE_GS_SET_XYZ(x1, y1, 0xFFFFFF), SCE_GS_XYZ2);
    LightMgr.setFog();
}

static void drawChar(void* p)
{
    MES_CHAR* c = (MES_CHAR*)p;
    OTW otw;

    otw.Open();
    PutQuad(&otw, DMA_CNT(5), VIF_FLUSH, VIF_DIRECT(5));
    PutQuad(&otw, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    PutQuad(&otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);
    PutQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    PutQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    PutQuad(&otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    setTexture(c->font->tex, &otw);
    drawSprite(c, &otw);
    otw.Close();
}

void Message::trans()
{
    for (MES_CHAR* c = queue; c < queue_ptr; c++) {
        OTW otw;

        if (attr & ATTR_FRONT) {
            otw.Append(c, drawChar, (OT_TYPE)ot_type, ot_no);
        } else {
            otw.Append(c, drawChar, (OT_TYPE)ot_type, 0);
        }
    }
}

int Message::CommandExec()
{
    switch (*text) {
    case 0x00:
        return code00();
    case 0x01:
        return code01();
    case 0x02:
        return code02();
    case 0x03:
        return code03();
    case 0x04:
        return code04();
    case 0x05:
        return code05();
    case 0x06:
        return code06();
    case 0x07:
        return code07();
    case 0x08:
        return code08();
    case 0x09:
        return code09();
    case 0x0A:
        return code0a();
    case 0x0B:
        return code0b();
    case 0x0C:
        return code0c();
    case 0x0D:
        return code0d();
    case 0x0E:
        return code0e();
    case 0x0F:
        return code0f();
    case 0x10:
        return code10();
    case 0x11:
        return code11();
    case 0x12:
        return code12();
    }
    return MES_NO_COMMAND;
}

/* How many numbers stand behind a command */
int Message::CommandArg()
{
    static const s16 num[] = { 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1 };

    return num[*text];
}

void Message::WaitEnd()
{
    wait = 1;
}

/* The text begins, or a new page of it */
int Message::code00()
{
    if (queue != NULL) {
        queue_ptr = queue;
        memset(queue, 0, sizeof(MES_CHAR) * MES_CHAR_NUM);
    } else {
        queue_ptr = NULL;
    }
    WidthCk();
    x = line_x[0];
    line = 0;
    count = 0;
    wait = 0;
    sel_num = 0;
    old_speed = 0;
    field_0x70 = 0;
    blink = 0;
    skip = 0;
    number_no = 0;
    return MES_NEXT;
}

/* The end */
int Message::code01()
{
    switch (end_step) {
    case 0:
        end_step++;
        break;
    case 1:
        flag |= 2;
        if (!attrCk(ATTR_LEAVE)) {
            state &= ~1;
            flag &= ~1;
            if (!attrCk(ATTR_EVENT)) {
                pG->stop_flag[0] = old_stop_flag;
            }
        }
        if (IdSys.setCk((ID_CLASS)0x21) && !STA_CK(STATUS_FLAG_0D)) {
            Cckpt.lifeMeterDisp(true);
        }
        break;
    }
    return MES_WAIT;
}

/* Another text is put in here */
int Message::code02()
{
    u16 no = *++text;

    if (no == 0xFFFF) {
        no = sub_mes[sub_mes_no++];
        if (no == 0xFFFF) {
            return MES_NEXT;
        }
    }
    if ((attr & ATTR_UK) && isEnglishUK()) {
        switch (no) {
        case 0x32:
            no = 0x33;
            break;
        case 0x34:
            no = 0x35;
            break;
        }
    }
    old_text = text;
    old_font = font;
    if (attr & ATTR_COMMON) {
        text = MesData.getAddr(no, 0);
    } else if (attr & ATTR_ROOM) {
        text = MesData.getAddr(no, 1);
    } else if (attr & ATTR_STAGE) {
        text = MesData.getAddr(no, 2);
    } else if (attr & ATTR_ITEM) {
        text = MesData.getAddr(no, 3);
    }
    return MES_NEXT;
}

/* A new line */
int Message::code03()
{
    y += line_space;
    line++;
    x = line_x[line];
    return MES_NEXT;
}

/* A new page */
int Message::code04()
{
    if (attr & ATTR_NO_MOVE) {
        return MES_NEXT;
    }
    text++;
    code00();
    return MES_WAIT;
}

int Message::code05()
{
    if (attr & ATTR_NO_MOVE) {
        return MES_NEXT;
    }
    speed = *++text;
    count = 0;
    return MES_NEXT;
}

int Message::code06()
{
    text++;
    color = mes_col_tbl[*text];
    return MES_NEXT;
}

/* A choice begins */
int Message::code07()
{
    if (old_speed == 0) {
        old_speed = speed;
    }
    speed = 0;
    sel_mark[sel_num++] = queue_ptr;
    QueSet(0, NULL);
    return MES_NEXT;
}

/* Waits for a key, or for the answer when there are choices */
int Message::code08()
{
    int ret = MES_WAIT;

    if (attrCk(ATTR_NO_KEY)) {
        return MES_NEXT;
    }
    if (field_0x70 == 0) {
        if (attrCk(ATTR_SEL_LAST)) {
            sel_no = sel_num - 1;
            putSelCursol();
        }
        field_0x70 = 1;
        return MES_WAIT;
    }
    if (field_0x6e != 0) {
        field_0x6e--;
        return MES_WAIT;
    }
    if (sel_num != 0) {
        if (Key.trg & KEY_OK) {
            ret = MES_NEXT;
            result = sel_no + 1;
            if (result == 1) {
                if (attrCk(ATTR_SE_SHOP)) {
                    SndCall(0, 0xF, NULL, 0, 0, NULL);
                }
                if (attrCk(ATTR_SE_FILE)) {
                    SndCall(0, 0x11, NULL, 0, 0, NULL);
                }
                if (attrCk(ATTR_SE_SAVE)) {
                    SndCall(0, 0x13, NULL, 0, 0, NULL);
                }
                if (attrCk(ATTR_SE_SYSTEM)) {
                    SndCall(0, 0, NULL, 0, 0, NULL);
                }
            } else if (result == 3) {
                if (attrCk(ATTR_SE_SAVE)) {
                    SndCall(0, 0x12, NULL, 0, 0, NULL);
                }
            }
        } else if (Key.trg & KEY_CANCEL) {
            if (attrCk(ATTR_CANCEL)) {
                if (attrCk(ATTR_LAST)) {
                    result = sel_num;
                } else {
                    result = -1;
                }
                ret = MES_NEXT;
            } else if (attrCk(ATTR_LAST)) {
                sel_no = sel_num - 1;
            }
        } else if (attrCk(ATTR_SEL_SIDE)) {
            s8 old = sel_no;

            if (Key.trg & 0x1000000) {
                sel_no--;
                if (sel_no < 0) {
                    sel_no = sel_num - 1;
                }
            } else if (Key.trg & 0x2000000) {
                sel_no++;
                if (sel_no >= sel_num) {
                    sel_no = 0;
                }
            }
            if (old != sel_no) {
                if (attrCk(ATTR_SE_SHOP) || attrCk(ATTR_SE_FILE) || attrCk(ATTR_SE_SAVE) || attrCk(ATTR_SE_SYSTEM)) {
                    SndCall(0, 0xE, NULL, 0, 0, NULL);
                } else {
                    SndCall(0, 0xA, NULL, 0, 0, NULL);
                }
            }
        } else {
            s8 old = sel_no;

            if (Key.trg & 0x8000000) {
                sel_no--;
                if (sel_no < 0) {
                    sel_no = sel_num - 1;
                }
            } else if (Key.trg & 0x4000000) {
                sel_no++;
                if (sel_no >= sel_num) {
                    sel_no = 0;
                }
            }
            if (old != sel_no) {
                if (attrCk(ATTR_SE_SHOP) || attrCk(ATTR_SE_FILE) || attrCk(ATTR_SE_SAVE) || attrCk(ATTR_SE_SYSTEM)) {
                    SndCall(0, 0xE, NULL, 0, 0, NULL);
                } else {
                    SndCall(0, 0xA, NULL, 0, 0, NULL);
                }
            }
        }
        putSelCursol();
    } else {
        putNextCursol(true);
        if (Key.trg & (KEY_OK | KEY_CANCEL)) {
            ret = MES_NEXT;
            putNextCursol(false);
        }
    }
    return ret;
}

/* Waits for a time, or with 0xFFFF until WaitEnd */
int Message::code09()
{
    int ret = MES_WAIT;

    if (attr & ATTR_NO_MOVE) {
        return MES_NEXT;
    }
    if (wait == 0) {
        wait = text[1];
    } else {
        if (wait == -1) {
            return ret;
        }
        wait--;
        if (wait == 0) {
            text++;
            ret = MES_NEXT;
        }
    }
    return ret;
}

/* The next digit of a number */
int Message::code0a()
{
    s8 left;
    s8 right;

    if (queue_ptr >= queue + MES_CHAR_NUM) {
        return MES_WAIT;
    }
    if (number[number_no] == 0xFFFFFFFF) {
        return MES_WAIT;
    }
    if (digit[number_no] == 0) {
        return MES_WAIT;
    }

    u32 n = number[number_no] / digit[number_no];
    u16 code;
    MessageFont* f;

    if (n >= 10) {
        n = 0;
    }
    if (MesData.language == 0) {
        if (attrCk(ATTR_MONEY)) {
            code = n + 14;
        } else {
            code = n + 3;
        }
        if (font == &MesFont[1]) {
            f = font;
        } else {
            f = &MesFont[0];
        }
    } else {
        code = n + 3;
        f = font;
    }

    s16 w = (s16)(f->getSize(code, left, right) * scale_x);

    number_width += w + char_space;
    QueSet(code, f);
    number[number_no] -= n * digit[number_no];
    digit[number_no] /= 10;
    if (digit[number_no] == 0) {
        number[number_no] = start_number[number_no];
        digit[number_no] = start_digit[number_no];
        if (attrCk(ATTR_MONEY)) {
            if (MesData.language == 0) {
                code = 13;
            } else {
                code = 172;
            }
            w = (s16)(f->getSize(code, left, right) * scale_x);
            number_width += w + char_space;
            QueSet(code, f);
        }
        number_no++;
        return MES_WAIT;
    }
    text--;
    return MES_NEXT;
}

int Message::code0b()
{
    x = *++text;
    return MES_NEXT;
}

int Message::code0c()
{
    y = *++text;
    return MES_NEXT;
}

int Message::code0d()
{
    field_0x71 = *++text;
    return MES_NEXT;
}

/* The end of a text that was put in */
int Message::code0e()
{
    if (old_text != NULL) {
        text = old_text;
        font = old_font;
        old_text = NULL;
        old_font = NULL;
        return MES_NEXT;
    }
    return MES_WAIT;
}

/* As code02, always from the common texts */
int Message::code0f()
{
    u16 no = *++text;

    if (no == 0xFFFF) {
        no = sub_mes[sub_mes_no++];
        if (no == 0xFFFF) {
            return MES_NEXT;
        }
    }
    old_text = text;
    old_font = font;
    text = MesData.getAddr(no, 0);
    font = &MesFont[0];
    return MES_NEXT;
}

/* The name of an item */
int Message::code10()
{
    old_text = text;
    old_font = font;
    text = MesData.getAddr(item_no, 3);
    return MES_NEXT;
}

/* As code02, from the texts of the items */
int Message::code11()
{
    u16 no = *++text;

    if (no == 0xFFFF) {
        no = sub_mes[sub_mes_no++];
        if (no == 0xFFFF) {
            return MES_NEXT;
        }
    }
    old_text = text;
    old_font = font;
    text = MesData.getAddr(no, 3);
    if (MesData.language == 0) {
        font = &MesFont[0];
    }
    return MES_NEXT;
}

int Message::code12()
{
    field_0xf4 = *++text;
    return MES_NEXT;
}

MessageControl cMes;
