#ifndef PS2OT_H
#define PS2OT_H

#include "types.h"

/* One entry of an ordering table: a function to call with its data. They are linked. */
struct OT_ENTRY {
    void* data;
    void (*func)(void*); /* 0x4 */
    OT_ENTRY* next;      /* 0x8 */
    u32 field_0x0c;
};

/* An ordering table: the drawing functions of a frame by depth. */
class PS2OT {
public:
    enum { ENTRY_NUM = 0x2000 };

    OT_ENTRY* m_ot;
    u32 m_size; /* 0x4 */

    PS2OT() : m_ot(NULL), m_size(0) {}

    static OT_ENTRY* create(u32 num);
    void reset();
    void append(void* data, void (*func)(void*), u16 no);
    void exec();

    static u32 m_num;
    static OT_ENTRY ot_buff[ENTRY_NUM];
};

#endif
