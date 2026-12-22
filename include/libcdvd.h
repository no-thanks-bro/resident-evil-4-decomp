/* The disc drive (Sony's libcdvd). */
#ifndef LIBCDVD_H
#define LIBCDVD_H

#include "types.h"

enum {
    SCECdINIT = 0, /* sceCdInit() */

    SCECdCD = 1, /* sceCdMmode() */
    SCECdDVD = 2
};

extern "C" {
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdDiskReady(int mode);
}

#endif
