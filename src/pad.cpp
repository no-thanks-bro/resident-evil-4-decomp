#include "pad.h"
#include "global.h"
#include "include_asm.h"
#include "libc.h"
#include "main.h"
#include "ps2mtx.h"
#include "ps2pad.h"
#include "rnd.h"

enum {
    JOY_NUM = 4,
    JOY_BIT_NUM = 32,
    KEY_NUM = 64,
    VIB_NUM = 10
};

/* The times in frames until a button that is held down counts as pressed again, and from then on. */
enum {
    REP_START = 24,
    REP_NEXT = 6,
    REP2_START = 18,
    REP2_NEXT = 3
};

/* The directions of the two sticks as buttons */
enum {
    JOY_STICK_LEFT = 0x10000,
    JOY_STICK_RIGHT = 0x20000,
    JOY_STICK_DOWN = 0x40000,
    JOY_STICK_UP = 0x80000,
    JOY_SUBSTICK_LEFT = 0x100000,
    JOY_SUBSTICK_RIGHT = 0x200000,
    JOY_SUBSTICK_DOWN = 0x400000,
    JOY_SUBSTICK_UP = 0x800000
};

#define KEY(no) ((u64)1 << (no))
#define RAD(deg) ((deg) * (3.14159265f / 180.0f))

/* The buttons for each key, for both ways to use the controller. */
u32 Key_type_tbl[2][KEY_NUM] = {
    {
        0x00080008, 0x00040004, 0x00020002, 0x00010001,
        0x00000020, 0x00000040, 0x00000900, 0x00000200,
        0x00000000, 0x00008000, 0x00000200, 0x00000040,
        0x00001000, 0x00000010, 0x00800000, 0x00400000,
        0x00000800, 0x00000400, 0x00000200, 0x00000100,
        0x00001000, 0x00000400, 0x00000040, 0x00000020,
        0x00080008, 0x00040004, 0x00020002, 0x00010001,
        0x00000010, 0x00000010, 0x00000900, 0x00000200,
        0x00000001, 0x00000002, 0x00000004, 0x00000008,
        0x00200000, 0x00100000, 0x00000400, 0x00008000,
        0x00000200, 0x00000900, 0x00000900,
    },
    {
        0x00080008, 0x00040004, 0x00020002, 0x00010001,
        0x00000020, 0x00000040, 0x00000800, 0x00000200,
        0x00000000, 0x00000100, 0x00000200, 0x00000040,
        0x00001000, 0x00000010, 0x00800000, 0x00400000,
        0x00000800, 0x00000400, 0x00000200, 0x00000100,
        0x00000400, 0x00001000, 0x00000040, 0x00000020,
        0x00080008, 0x00040004, 0x00020002, 0x00010001,
        0x00000010, 0x00000010, 0x00000800, 0x00000200,
        0x00000001, 0x00000002, 0x00000004, 0x00000008,
        0x00200000, 0x00100000, 0x00000100, 0x00008000,
        0x00000200, 0x00000800, 0x00000800,
    },
};

static int vib_count = 0;
static u64 key_mask = 0;

JOY Joy[JOY_NUM];
KEY_WORK Key;

static u32 joy_reset;
static u32 joy_connect;
static PADStatus pad_status[JOY_NUM];

void PadInit()
{
    PADInit();
    PADReset(0xF0000000);
    PADSetAnalogMode(3);
    vib_count = 0;
    Key.old = 0;
}

INCLUDE_ASM(PadRead__Fv);

/* From now on only the keys of the mask count. */
void KeyStop(u64 mask)
{
    SPF_ON(STOP_FLAG_00);
    KeyClear(mask);
}

void KeyClear(u64 mask)
{
    if (mask) {
        key_mask = mask;
    }
    Key.on &= key_mask;
    Key.trg &= key_mask;
    Key.rel &= key_mask;
    Key.rep &= key_mask;
    Key.rep2 &= key_mask;
    Key.trigger_l = 0;
    Key.trigger_r = 0;
    STA_OFF(STATUS_FLAG_11);
    STA_OFF(STATUS_FLAG_01);
    STA_OFF(STATUS_FLAG_02);
}

/* The motor only knows on and off: it runs in as many frames as the strength asks for. */
void VibControl()
{
    u8 motor = Joy[0].motor;
    VIB_WORK* vib = Joy[0].vib;
    int max = 0;

    for (int i = 0; i < VIB_NUM; i++, vib++) {
        if (vib->time) {
            if (vib->wait) {
                vib->wait--;
            } else {
                vib->time--;
                vib->power += vib->add;
                int power = vib->power;
                if (vib->type & VIB_RANDOM) {
                    power = (u32)((Rnd() << 8) + Rnd()) % (power + 1);
                }
                if (power > max) {
                    max = power;
                }
            }
        }
    }
    vib_count += max;
    if (vib_count >= 0x7F80) {
        vib_count -= 0x7F80;
        Joy[0].motor = 1;
    } else {
        Joy[0].motor = 0;
    }
    if (SPF_CK(STOP_FLAG_10)) {
        VibSetClear();
    } else if (Joy[0].motor != motor) {
        PADControlMotor(0, Joy[0].motor);
    }
}

static VIB_WORK* getVibWork()
{
    VIB_WORK* vib = Joy[0].vib;
    if (!(pSys->field_0x00 & 0x8000000)) {
        return NULL;
    }
    int i = VIB_NUM;
    while (i--) {
        if (vib->time == 0) {
            return vib;
        }
        vib++;
    }
    return NULL;
}

void VibSet(u32 time, u32 power, u32 wait, u32 type)
{
    VIB_WORK* vib = getVibWork();

    if (vib) {
        if (time > 0xFF) {
            time = 0xFF;
        }
        vib->type = type;
        vib->time = time;
        vib->wait = wait;
        vib->power = power << 7;
        vib->add = 0;
    }
}

void VibSetDataCore(VIB_INFO* info, u32 type)
{
    for (u32 i = 0; i < info->num; i++) {
        VIB_WORK* vib = getVibWork();
        if (!vib) {
            return;
        }
        VIB_DATA* data = info->data;
        data += i;
        int power = data->start << 12;
        int add = ((data->end - data->start) << 12) / data->time;
        vib->type = data->type | type;
        vib->time = data->time;
        vib->wait = data->wait;
        vib->power = power;
        vib->add = add;
    }
}

/* The file begins with the number of its entries and a table of their offsets. */
void VibSetData(u32 file, u32 no, u32 type)
{
    u32* data = (u32*)file;
    u32* ofs = data + 1;

    if (no < data[0]) {
        if (ofs[no]) {
            VibSetDataCore((VIB_INFO*)(ofs[no] + file), type);
        }
    }
}

void VibSetClear()
{
    VIB_WORK* vib = Joy[0].vib;

    int i = VIB_NUM;
    while (i--) {
        vib->time = 0;
        vib++;
    }
    Joy[0].motor = 2;
    PADControlMotor(0, 2);
    vib_count = 0;
}

void VibSetClearType(u32 type)
{
    VIB_WORK* vib = Joy[0].vib;

    type &= 0xF;
    int i = VIB_NUM;
    while (i--) {
        if (vib->type & type) {
            vib->time = 0;
        }
        vib++;
    }
}
