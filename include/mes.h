#ifndef MES_H
#define MES_H

#include "types.h"

class MessageFont;
struct OSFontHeader;

class RomFont {
public:
    RomFont(OSFontHeader*);

    void setup(void*);
    void draw(int, int, int, int);
};

class MessageFont {
public:
    int getSize(short, s8&, s8&);
    void create(short, short, void*, s8*);
};

class MessageData {
public:
    int getAddr(int, int);
    int getMesNum(int);
    int getSpaceWidth();
};

class MessageControl {
public:
    enum LAYOUT_TYPE { LAYOUT_TYPE_0 };
    enum STATE_FLAG { STATE_FLAG_0 };

    virtual ~MessageControl();    // inline

    void setLayout(int, LAYOUT_TYPE);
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
    void WaitEnd(int);
};

class Message {
public:
    virtual ~Message();    // inline

    void init(u32, int, int, u32, u8, MessageFont*);
    void move();
    void WidthCk();
    void QueSet(u16, MessageFont*);
    void setNumber(u32, u16, u32);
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

#endif
