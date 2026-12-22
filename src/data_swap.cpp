#include "data_swap.h"
#include "eff_sys.h"
#include "new.h"
#include "read.h"

#define EFF_NONE 0xFFFFFFFF

/* The number of the effect data that belongs to an enemy. */
static u32 getEmEffNo(u8 em_id)
{
    u32 eff_no = EFF_NONE;

    switch (em_id) {
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
        eff_no = 0x10;
        break;
    case 0x2B:
        eff_no = 0x23;
        break;
    case 0x2F:
        eff_no = 0x27;
        break;
    case 0x03:
        eff_no = 0x04;
        break;
    case 0x04:
        eff_no = 0x07;
        break;
    case 0x22:
        eff_no = 0x1A;
        break;
    case 0x2C:
        eff_no = 0x24;
        break;
    case 0x2D:
        eff_no = 0x25;
        break;
    case 0x36:
        eff_no = 0x2D;
        break;
    case 0x30:
        eff_no = 0x28;
        break;
    case 0x31:
        eff_no = 0x29;
        break;
    case 0x32:
        eff_no = 0x2A;
        break;
    case 0x39:
        eff_no = 0x2F;
        break;
    case 0x35:
        eff_no = 0x2C;
        break;
    case 0x3F:
        eff_no = 0x34;
        break;
    }
    return eff_no;
}

/* Gives the effect data of an enemy free. */
void EspEmDataSwapPush(u8 em_id)
{
    u32 eff_no = getEmEffNo(em_id);

    if (eff_no != EFF_NONE) {
        EspDataRelease(eff_no, 1, 0);
    }
}

/* Loads it again, from the module of the enemy. */
void EspEmDataSwapPop(u8 em_id)
{
    u32 eff_no = getEmEffNo(em_id);

    if (eff_no != EFF_NONE) {
        u32 eff = GetDataExt(SearchEmModule(em_id)->data, "EFF", 0);
        if (eff) {
            EspDataLoad(eff, eff_no, ESP_DATALOAD_FLG_0);
        }
    }
}
