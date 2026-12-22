#ifndef PS2OT_H
#define PS2OT_H

#include "types.h"

class PS2OT {
public:
    int create(u32);
    void reset();
    void append(void*, void (*)(void*), u16);
    void exec();

    // static variable: m_num
    // static variable: ot_buff
};

#endif
