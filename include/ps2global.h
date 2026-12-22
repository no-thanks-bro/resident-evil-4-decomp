#ifndef PS2GLOBAL_H
#define PS2GLOBAL_H

#include "types.h"

class PS2GLOBAL {
public:
    PS2GLOBAL();

    ~PS2GLOBAL();
};


extern "C" {
void PS2TEXGet();
void MIXQuit();
void SEQQuit();
void SYNQuit();
}

#endif
