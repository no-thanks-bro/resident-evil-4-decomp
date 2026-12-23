/* The functions of the GameCube's video library that the game still calls. */
#include "ps2vi.h"
#include "eekernel.h"
#include "global.h"
#include "new.h"
#include "ps2gif.h"
#include "ps2vif1.h"

extern "C" {

void VIWaitForRetrace()
{
}

void VIInit()
{
    PS2GIF::GIFInit();
    PS2VIF1::VIF1Init();
    pG->packet_buff_no = 0;
    FlushCache(0);
    PS2VIF1::build_model_trans_packet();
}

void VIFlush()
{
}

void VIConfigure(void*)
{
}

void VISetBlack(int)
{
}

}
