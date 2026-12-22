#ifndef EYE_OF_ADA_H
#define EYE_OF_ADA_H

#include "types.h"
#include "sce_com.h"

class IDAdaMissionEnd {
public:
    void init(u32*);
    int move();
    void quit();
    void skip(u32);
};

class IDAdaResult {
public:
    void init(u32*);
    int move();
    void quit();
    void omake_init(u32*, bool);
    int omake_move();
};

class AdasReport {
public:
    void read();
    void room_init(u32);
    void init();
    int move();
    void quit();
    void dump();
    void setReportNo(int);
};

class AdaMissionStart {
public:
    void read();
    void dump();
    void init(CHAPTER_NO);
    int move();
    void quit();
};

#endif
