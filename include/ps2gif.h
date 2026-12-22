#ifndef PS2GIF_H
#define PS2GIF_H

#include "types.h"

/* The packets for the graphics synthesizer's own path. */
class PS2GIF {
public:
    PS2GIF();
    virtual ~PS2GIF();

    static void GIFInit();
    u128* GetGIFBuff();
    void SetGIFBuff(u128* p);

    static u128* packet_buff;
    static u128* gif_packet_buff[2];
    static u128* nose_gif;
    static u128* tail_gif;
};

#endif
