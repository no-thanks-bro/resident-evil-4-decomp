#ifndef TEXT_VALUE_H
#define TEXT_VALUE_H

#include "types.h"
#include "libc.h"

/* Numbers and truth values as texts, and back.
   GUESS: the game removed these functions; known is only the texts in them and their order. */
inline void NumToText(char* text, int value) { sprintf(text, "%d", value); }
inline const char* BoolToText(bool value) { return value ? "true" : "false"; }
inline bool TextToBool(const char* text)
{
    return strcmp(text, "true") == 0 || strcmp(text, "True") == 0 || strcmp(text, "TRUE") == 0;
}

#endif
