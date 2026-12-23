#ifndef TEXT_MAX_H
#define TEXT_MAX_H

#include "types.h"

/* The room for a text.
   GUESS: the game removed this function; known is only the number, 4 bytes in this place of TexSys. */
inline const u32& TextMax()
{
    static const u32 max = 0x100;

    return max;
}

#endif
