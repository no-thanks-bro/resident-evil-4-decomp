#ifndef TEXT_MAX_H
#define TEXT_MAX_H

#include "types.h"

/* The room for a text. */
inline const u32& TextMax()
{
    static const u32 max = 0x100;

    return max;
}

#endif
