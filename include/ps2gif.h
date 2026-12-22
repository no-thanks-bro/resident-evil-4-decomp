#ifndef PS2GIF_H
#define PS2GIF_H

#include "types.h"

class PS2GIF {
public:
    PS2GIF();
    virtual ~PS2GIF();

    void GIFInit();
    int GetGIFBuff();
    void SetGIFBuff(u64*);

    // static variable: packet_buff
    // static variable: gif_packet_buff
    // static variable: nose_gif
    // static variable: tail_gif
};

#endif
