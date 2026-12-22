#ifndef OPTION_H
#define OPTION_H

#include "types.h"
#include "sce_com.h"

class OptionScreen {
public:
    void init(u32);
    int move();
    void quit();
};

class GameResult {
public:
    void init(u32*);
    int move();
    void quit();
    void omake_init(u32*, bool);
    int omake_move();
};

class ChapterEnd {
public:
    void init(u32*, CHAPTER_NO);
    int move();
    void quit();
    void skip(u32);
};

class omakeGet {
public:
    void init();
    int move(u32);
    void quit();
};

void setLangExt3(char*);
void setEasyExt3(char*);
int OptionOpenCheck();

#endif
