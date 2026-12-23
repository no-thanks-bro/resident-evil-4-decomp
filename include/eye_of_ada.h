#ifndef EYE_OF_ADA_H
#define EYE_OF_ADA_H

#include "types.h"
#include "sce_com.h"

struct _ID_FILE_HEADER;

/* The screen after one of Ada's chapters. */
class IDAdaMissionEnd {
public:
    u32* data;                       /* 0x00 */

    void init(u32*);
    int move();
    void quit();
    void skip(u32);
};

/* The screen after Ada's last chapter. */
class IDAdaResult {
public:
    u32* data;                       /* 0x00 */
    u32 timer;                       /* 0x04 */

    void init(u32*);
    int move();
    void quit();
    void omake_init(u32*, bool);
    int omake_move();
};

/* Ada's reports: a film and a text for each. */
class AdasReport {
public:
    u32* data;                       /* 0x00: the file ada_rep.dat */
    u32 mode;                        /* 0x04 */
    s8 r_no[4];                      /* 0x08: 0 = the choice, 1 = the film, 2 = the text, 3 = the end */
    _ID_FILE_HEADER* select_id;      /* 0x0C */
    _ID_FILE_HEADER* movie_id;       /* 0x10 */
    _ID_FILE_HEADER* text_id;        /* 0x14 */
    _ID_FILE_HEADER* start_id;       /* 0x18 */
    u32 font;                        /* 0x1C */
    u32 mes;                         /* 0x20: the text */
    s8 report_no;                    /* 0x24: 5 = leave */
    u32 timer;                       /* 0x28 */
    s32 first;                       /* 0x2C */
    u32 wait;                        /* 0x30 */

    void read();
    void room_init(u32);
    void init();
    int move();
    void quit();
    void dump();
    void setReportNo(int);
};

/* The picture in front of a chapter. */
class AdaMissionStart {
public:
    u32* data;                       /* 0x00: the file ada_sub.dat */
    u32 timer;                       /* 0x04 */
    u32 r_no;                        /* 0x08 */
    u32 str_id;                      /* 0x0C */

    void read();
    void dump();
    void init(CHAPTER_NO);
    int move();
    void quit();
};

#endif
