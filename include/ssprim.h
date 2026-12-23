#ifndef SSPRIM_H
#define SSPRIM_H

#include "types.h"

/* The memory for the primitives of the screens: two halves, one for each frame in turn. */
class SsPrim {
public:
    u8* top;       /* 0x00 */
    u8* ptr;       /* 0x04: the free part begins here */
    u8 side;       /* 0x08: 0 or 1 */
    int buff_size; /* 0x0C: of one half */

    void init(int size);
    void quit();
    void setBuff();
    void* getBuff(int size);
};

extern SsPrim ssPrim;

#endif
