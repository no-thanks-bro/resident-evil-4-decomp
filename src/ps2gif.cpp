/* The packets for the graphics synthesizer's own path. */
#include "ps2gif.h"
#include "new.h"

#define PACKET_SIZE 0x40

u128* PS2GIF::packet_buff;
u128* PS2GIF::gif_packet_buff[2];
u128* PS2GIF::nose_gif;
u128* PS2GIF::tail_gif;

PS2GIF::PS2GIF()
{
}

PS2GIF::~PS2GIF()
{
}

void PS2GIF::GIFInit()
{
    packet_buff = new u128[PACKET_SIZE * 2];
    gif_packet_buff[0] = packet_buff;
    gif_packet_buff[1] = packet_buff + PACKET_SIZE;
    nose_gif = tail_gif = gif_packet_buff[0];
}

u128* PS2GIF::GetGIFBuff()
{
    return tail_gif;
}

void PS2GIF::SetGIFBuff(u128* p)
{
    tail_gif = p;
}
