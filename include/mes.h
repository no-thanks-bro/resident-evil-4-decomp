#ifndef MES_H
#define MES_H

#include "types.h"

class MessageFont;
struct TEXHeader;
struct TEXPalette;
struct OSFontHeader;

class RomFont {
public:
    OSFontHeader* font;              /* 0x00 */
    /* size 0x4 */

    RomFont(OSFontHeader*);

    void setup(void*);
    void draw(int, int, int, int);
};

/* A set of characters: a picture with cells of one size */
class MessageFont {
public:
    s32 state;                       /* 0x00: 1 = ready */
    TEXPalette* tex_palette;         /* 0x04 */
    TEXHeader* tex;                  /* 0x08 */
    u8 field_0x0c[0xc];              /* 0x0C */
    s8* space;                       /* 0x18: of each character, where it begins and ends in its cell */
    u16 tex_width;                   /* 0x1C */
    u16 tex_height;                  /* 0x1E */
    u8 width;                        /* 0x20: of a cell */
    u8 height;                       /* 0x21 */
    u8 field_0x22[0x2];              /* 0x22 */
    /* size 0x24 */

    s16 getSize(short, s8&, s8&);
    void create(short, short, void*, s8*);
};

class MessageData {
public:
    s32 language;                    /* 0x00: which of the texts in a file */
    u32 adr[5];                      /* 0x04: the text data */
    s32 single[5];                   /* 0x18: 1 = the file has only one language */
    s32 field_0x2c;                  /* 0x2C */
    /* size 0x30 */

    u16* getAddr(int, int);
    int getMesNum(int);
    int getSpaceWidth();
    /* single: a file with one language */
    void setAddr(u32 data, int no, int single = 0)
    {
        adr[no] = data;
        this->single[no] = single;
    }
    void setData(int no, u32 data, int type)
    {
        adr[no] = data;
        single[no] = type;
    }
};

/* A character that is to be drawn */
struct MES_CHAR {
    s16 x;                           /* 0x00 */
    s16 y;                           /* 0x02 */
    u16 code;                        /* 0x04 */
    u8 width;                        /* 0x06 */
    u8 height;                       /* 0x07 */
    u32 color;                       /* 0x08 */
    MessageFont* font;               /* 0x0C */
};

enum { MES_CHAR_NUM = 0x200, MES_LINE_NUM = 16 };

/* What the commands in a text return */
enum { MES_NEXT = 0, MES_WAIT = 2, MES_NO_COMMAND = 3 };

class Message {
public:
    s32 old_stop_flag;               /* 0x00: what stood in pG->stop_flag */
    u32 state;                       /* 0x04: 1 = in use, 2 = new */
    u8 end_step;                     /* 0x08 */
    u8 field_0x09;                   /* 0x09 */
    u8 field_0x0a;                   /* 0x0A */
    u8 field_0x0b;                   /* 0x0B */
    u32 flag;                        /* 0x0C: 1 = runs, 2 = at its end, 8 = only the widths are counted */
    float scale_x;                   /* 0x10 */
    float scale_y;                   /* 0x14 */
    s8 width;                        /* 0x18: of a character */
    s8 height;                       /* 0x19 */
    u16 item_no;                     /* 0x1A: the text that command 0x10 puts in */
    u16 ot_type;                     /* 0x1C */
    u16 ot_no;                       /* 0x1E */
    MessageFont* font;               /* 0x20 */
    s16 x;                           /* 0x24 */
    s16 y;                           /* 0x26 */
    s16 line_x[MES_LINE_NUM];        /* 0x28 */
    s16 start_y;                     /* 0x48 */
    s16 line_width[MES_LINE_NUM];    /* 0x4A */
    s16 max_width;                   /* 0x6A */
    u8 field_0x6c[0x2];              /* 0x6C */
    s16 key_wait;                    /* 0x6E: frames until the keys count */
    s8 key_step;                     /* 0x70: of the command that waits for a key: 0 = its first frame */
    s8 field_0x71;                   /* 0x71 */
    s8 line;                         /* 0x72 */
    u8 field_0x73[0x1];              /* 0x73 */
    s16 number_width;                /* 0x74 */
    s16 line_space;                  /* 0x76 */
    s16 char_space;                  /* 0x78 */
    u8 field_0x7a[0x2];              /* 0x7A */
    u32 color;                       /* 0x7C */
    u32 attr;                        /* 0x80 */
    s16 speed;                       /* 0x84: frames for each character */
    s16 count;                       /* 0x86 */
    s16 old_speed;                   /* 0x88 */
    s16 skip;                        /* 0x8A: the rest appears at once */
    u8 field_0x8c[0x2];              /* 0x8C */
    s16 wait;                        /* 0x8E */
    u16 sub_mes[3];                  /* 0x90: the texts that commands 2, 0xF and 0x11 put in */
    s8 sub_mes_no;                   /* 0x96 */
    u8 field_0x97;                   /* 0x97 */
    u16* text;                       /* 0x98 */
    u16* old_text;                   /* 0x9C: where it goes on after a text that was put in */
    MessageFont* old_font;           /* 0xA0 */
    u32 number[2];                   /* 0xA4 */
    u32 digit[2];                    /* 0xAC: 1, 10, 100 ... of the next digit */
    u32 start_number[2];             /* 0xB4 */
    u32 start_digit[2];              /* 0xBC */
    s32 field_0xc4;                  /* 0xC4 */
    MES_CHAR* queue;                 /* 0xC8 */
    MES_CHAR* queue_ptr;             /* 0xCC */
    MES_CHAR* sel_mark[8];           /* 0xD0: the place for the mark in front of each choice */
    s8 sel_num;                      /* 0xF0 */
    s8 result;                       /* 0xF1: the choice, from 1 on */
    s8 sel_no;                       /* 0xF2 */
    s8 blink;                        /* 0xF3 */
    s8 speaker;                      /* 0xF4: who speaks, -1 = nobody */
    s8 number_no;                    /* 0xF5 */
    u8 field_0xf6[0x2];              /* 0xF6 */
    /* 0xF8: virtual table */
    /* size 0xFC */

    virtual ~Message() {}

    u32 attrCk(u32 mask) { return attr & mask; }
    bool isUsed() { return (state & 1) ? true : false; }
    void init(u32, int, int, u32, u8, MessageFont*);
    void move();
    void WidthCk();
    void QueSet(u16, MessageFont*);
    void setNumber(u32, u16, u32);
    void setSize(s8 w, s8 h) { width = w; height = h; }
    void offUse() { state &= ~1; }
    void setQueue(MES_CHAR* q) { queue = q; }
    void setCharSpace(short space) { char_space = space; }
    s8 getHeight() { return height; }
    void setLineSpace(short space) { line_space = space; }
    s8 getLineSpace() { return line_space; }
    s8 getSelect() { return result; }
    s8 getCursor() { return sel_no + 1; }
    void putSelCursol();
    void putNextCursol(bool);
    void trans();
    int CommandExec();
    int CommandArg();
    void WaitEnd();
    int code00();
    int code01();
    int code02();
    int code03();
    int code04();
    int code05();
    int code06();
    int code07();
    int code08();
    int code09();
    int code0a();
    int code0b();
    int code0c();
    int code0d();
    int code0e();
    int code0f();
    int code10();
    int code11();
    int code12();
};

class MessageControl {
public:
    s32 field_0x00;                  /* 0x00 ? */
    Message mes[16];                 /* 0x04 */
    u8* font_data[4];                /* 0xFC4: the files of the fonts */
    s32 state;                       /* 0xFD4 */
    u8 field_0xfd8[0x40];            /* 0xFD8 */
    s32 field_0x1018;                /* 0x1018 ? */
    /* 0x101C: virtual table */
    /* size 0x1020 */

    /* Size and distance of the letters */
    enum LAYOUT_TYPE {
        LAYOUT_TYPE_0,
        LAYOUT_TYPE_BUTTON,          /* the text beside a button */
        LAYOUT_TYPE_SUB_SCREEN,
        LAYOUT_TYPE_SYSTEM,          /* memory card, television */
        LAYOUT_TYPE_TALK,            /* who speaks and what he says */
        LAYOUT_TYPE_DISC_ERROR,
        LAYOUT_TYPE_SHOP,
        LAYOUT_TYPE_FILE_0,          /* a file with this layout */
        LAYOUT_TYPE_FILE_1
    };
    enum STATE_FLAG { STATE_FLAG_1 = 1 /* the font of an event is loaded */ };

    virtual ~MessageControl() {}

    void setLayout(int, LAYOUT_TYPE);
    Message* getMes(int no)
    {
        Message* p = NULL;

        if (no >= 0 && no < 16) {
            p = &mes[no];
        }
        return p;
    }
    void setCharSpace(int no, s8 space) { mes[no].setCharSpace(space); }
    void setLineSpace(int no, s8 space) { mes[no].setLineSpace(space); }
    void setOt(int no, u16 type, u16 ot)
    {
        mes[no].ot_type = type;
        mes[no].ot_no = ot;
    }
    void setQueue(int no, MES_CHAR* queue) { mes[no].setQueue(queue); }
    void setNumber(int no, u32 num, u16 digit, u32 which) { mes[no].setNumber(num, digit, which); }
    int getSelect(int no) { return getMes(no)->getSelect(); }
    /* The choice the cursor stands on, counted from 1 like getSelect() */
    int getCursor(int no) { return getMes(no)->getCursor(); }
    void setCursor(int no, int line) { getMes(no)->sel_no = line; }
    s16 getFontHeight(int no) { return getMes(no)->getHeight(); }
    s16 getLineSpace(int no) { return getMes(no)->getLineSpace(); }
    void setSpeaker(int no, s8 speaker) { getMes(no)->speaker = speaker; }
    void setLanguage(u8);
    void setupFont(short, short, u8*, u8);
    int loadFont(short, short, int, u8);
    void init();
    void gameInit();
    void roomInit();
    void loadCommonFont();
    void loadSystemFont();
    void stageInit();
    void loadStageFont();
    void loadEventFont(int);
    void setState(STATE_FLAG);
    void unsetState(STATE_FLAG);
    int checkState(STATE_FLAG);
    void Move();
    void Move1();
    void Move2();
    void Trans();
    void setFontSize(int, short, short);
    void MesSet(u32, int, int, u32, int, u8, int);
    void Delete(int);
    void DeleteAll()
    {
        for (int i = 0; i < 16; i++) {
            Delete(i);
        }
    }
    void WaitEnd(int);
};

extern u32 mes_col_tbl[12]; /* the colours of the texts */
extern MessageControl cMes;
extern MessageFont MesFont[4];
extern MessageData MesData;

#endif
