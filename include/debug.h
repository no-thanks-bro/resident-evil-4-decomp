#ifndef DEBUG_H
#define DEBUG_H

#include "types.h"
#include "ps2os.h"

/* Stops the game with a message. SOURCE_FILE is the path that the file had, and the line is the one it had there. */
#define HALT(line) HALT_IN(SOURCE_FILE, line)

/* The same in a header, which has its own path. */
#define HALT_IN(file, line)                      \
    {                                            \
        OSReport("HALT %s(%d)\n", file, line);   \
        *(int*)0x11111111 = 0;                   \
    }

/* Does nothing in the finished game. */
inline void LogErr(...) {}

#endif
