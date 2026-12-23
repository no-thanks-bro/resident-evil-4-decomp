#include "pad.h"
#include "eprintf.h"
#include "global.h"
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

void PadRead()
{
    int margin;
    int i, j;
    u32 bit;
    u64 key_bit;

    PADRead(pad_status);
    PADClamp(pad_status);
    i = 0;
    /* FAKE: both ways give the same margin; with a plain "margin = 10" the compiler puts the constant into the comparisons */
    if (joy_reset) {
        margin = 10;
    } else {
        margin = 10;
    }
    for (; i < JOY_NUM; i++) {
        u32 flag = 0x80000000 >> i;
        switch (pad_status[i].err) {
        case PAD_ERR_NONE:
            joy_connect |= flag;
            break;
        case PAD_ERR_NO_CONTROLLER:
            joy_reset |= flag;
            break;
        case PAD_ERR_NOT_READY:
            break;
        }
    }
    if (joy_reset) {
        if (PADReset(joy_reset)) {
            joy_reset = 0;
        }
    }

    for (i = 0; i < JOY_NUM; i++) {
        PADStatus* status = &pad_status[i];
        JOY* joy = &Joy[i];

        joy->err = status->err;
        if (joy->err != PAD_ERR_NONE) {
            memset(joy, 0, sizeof(JOY));
            joy->err = status->err;
            continue;
        }
        joy->old = joy->on;
        joy->on = status->button;
        joy->stick_x = status->stickX;
        joy->stick_y = status->stickY;
        joy->substick_x = status->substickX;
        joy->substick_y = status->substickY;
        joy->trigger_l = status->triggerL;
        joy->trigger_r = status->triggerR;
        joy->analog_a = status->analogA;
        joy->analog_b = status->analogB;
        if (joy->trigger_l) {
            joy->on |= PAD_TRIGGER_L;
        }
        if (joy->trigger_r) {
            joy->on |= PAD_TRIGGER_R;
        }

        float x = joy->stick_x;
        float y = joy->stick_y;
        float ang = -Vu0Atan2f(x, y);
        if (x * x + y * y > 900.0f) {
            if (ang < 0.0f) {
                if (ang > RAD(-70.0f)) {
                    joy->on |= JOY_STICK_UP;
                }
                if (ang < RAD(-110.0f)) {
                    joy->on |= JOY_STICK_DOWN;
                }
                if (ang < RAD(-10.0f) && ang > RAD(-150.0f)) {
                    joy->on |= JOY_STICK_RIGHT;
                }
            } else {
                if (ang < RAD(70.0f)) {
                    joy->on |= JOY_STICK_UP;
                }
                if (ang > RAD(110.0f)) {
                    joy->on |= JOY_STICK_DOWN;
                }
                if (ang > RAD(10.0f) && ang < RAD(150.0f)) {
                    joy->on |= JOY_STICK_LEFT;
                }
            }
        }
        if (joy->substick_x < -10) {
            joy->on |= JOY_SUBSTICK_LEFT;
        } else if (joy->substick_x > margin) {
            joy->on |= JOY_SUBSTICK_RIGHT;
        } else {
            joy->substick_x = 0;
        }
        if (joy->substick_y < -10) {
            joy->on |= JOY_SUBSTICK_DOWN;
        } else if (joy->substick_y > margin) {
            joy->on |= JOY_SUBSTICK_UP;
        } else {
            joy->substick_y = 0;
        }

        joy->trg = (joy->old ^ joy->on) & joy->on;
        joy->rel = (joy->old ^ joy->on) & joy->old;
        joy->rep = 0;
        joy->rep2 = 0;
        bit = 1;
        for (j = 0; j < JOY_BIT_NUM; j++) {
            if (joy->on & bit) {
                if (joy->trg & bit) {
                    joy->rep |= bit;
                    joy->rep2 |= bit;
                } else {
                    if (joy->rep_time[j] <= 0) {
                        joy->rep |= bit;
                        joy->rep_time[j] = REP_NEXT;
                    }
                    if (joy->rep2_time[j] <= 0) {
                        joy->rep2 |= bit;
                        joy->rep2_time[j] = REP2_NEXT;
                    }
                }
                joy->rep_time[j] -= GetSystemVcnt();
                joy->rep2_time[j] -= GetSystemVcnt();
            } else {
                joy->rep_time[j] = REP_START;
                joy->rep2_time[j] = REP2_START;
            }
            bit <<= 1;
        }
    }

    Key.on = 0;
    key_bit = 1;
    for (i = 0; i < KEY_NUM; i++) {
        if (Joy[0].on & Key_type_tbl[pSys->field_0x0b][i]) {
            Key.on |= key_bit;
        }
        key_bit <<= 1;
    }
    /* Two opposite directions at once are none. */
    if ((Key.on & KEY(0)) && (Key.on & KEY(1))) {
        Key.on &= ~KEY(0);
        Key.on &= ~KEY(1);
    }
    if ((Key.on & KEY(2)) && (Key.on & KEY(3))) {
        Key.on &= ~KEY(2);
        Key.on &= ~KEY(3);
    }
    if ((Key.on & KEY(24)) && (Key.on & KEY(25))) {
        Key.on &= ~KEY(24);
        Key.on &= ~KEY(25);
    }
    if ((Key.on & KEY(27)) && (Key.on & KEY(26))) {
        Key.on &= ~KEY(27);
        Key.on &= ~KEY(26);
    }
    if ((Key.on & KEY(35)) && (Key.on & KEY(34))) {
        Key.on &= ~KEY(35);
        Key.on &= ~KEY(34);
    }
    if ((Key.on & KEY(32)) && (Key.on & KEY(33))) {
        Key.on &= ~KEY(32);
        Key.on &= ~KEY(33);
    }
    if ((Key.on & KEY(14)) && (Key.on & KEY(15))) {
        Key.on &= ~KEY(14);
        Key.on &= ~KEY(15);
    }
    if ((Key.on & KEY(37)) && (Key.on & KEY(36))) {
        Key.on &= ~KEY(37);
        Key.on &= ~KEY(36);
    }
    Key.trg = (Key.old ^ Key.on) & Key.on;
    Key.rel = (Key.old ^ Key.on) & Key.old;
    Key.old = Key.on;
    Key.rep = 0;
    Key.rep2 = 0;
    key_bit = 1;
    for (j = 0; j < KEY_NUM; j++) {
        if (Key.on & key_bit) {
            if (Key.trg & key_bit) {
                Key.rep |= key_bit;
                Key.rep2 |= key_bit;
            } else {
                if (Key.rep_time[j] <= 0) {
                    Key.rep |= key_bit;
                    Key.rep_time[j] = REP_NEXT;
                }
                if (Key.rep2_time[j] <= 0) {
                    Key.rep2 |= key_bit;
                    Key.rep2_time[j] = REP2_NEXT;
                }
            }
            Key.rep_time[j] -= GetSystemVcnt();
            Key.rep2_time[j] -= GetSystemVcnt();
        } else {
            Key.rep_time[j] = REP_START;
            Key.rep2_time[j] = REP2_START;
        }
        key_bit <<= 1;
    }

    memset(&Joy[2], 0, sizeof(JOY));
    memset(&Joy[3], 0, sizeof(JOY));
    if (!SPF_CK(STOP_FLAG_00)) {
        Key.stick_x = Joy[0].stick_x;
        Key.stick_y = Joy[0].stick_y;
        Key.substick_x = Joy[0].substick_x;
        Key.substick_y = Joy[0].substick_y;
        Key.trigger_l = Joy[0].trigger_l;
        Key.trigger_r = Joy[0].trigger_r;
    } else {
        Key.substick_x = 0;
        Key.substick_y = 0;
        KeyStop(0);
    }
    Key.analog_a = 0;
    Key.analog_b = 0;
    if (SPF_CK(STOP_FLAG_03)) {
        STA_OFF(STATUS_FLAG_11);
        STA_OFF(STATUS_FLAG_01);
        STA_OFF(STATUS_FLAG_02);
    }
    VibControl();
}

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

/* Shows what is held down and how far the sticks and triggers are moved.
   GUESS: the game removed this function; known are only its texts, the size of its stack frame and that
   its number of instructions is odd. */
void PadDisp(int x, int y)
{
    eprintf(x, y, 0, 0, "ON   %08x %08x %08x %08x", Joy[0].on, Joy[1].on, Joy[2].on, Joy[3].on);
    y += 16;
    eprintf(x, y, 0, 0, "TRG  %08x %08x %08x %08x", Joy[0].trg, Joy[1].trg, Joy[2].trg, Joy[3].trg);
    y += 16;
    eprintf(x, y, 0, 0, "REL  %08x %08x %08x %08x", Joy[0].rel, Joy[1].rel, Joy[2].rel, Joy[3].rel);
    y += 16;
    eprintf(x, y, 0, 0, "REP  %08x %08x %08x %08x", Joy[0].rep, Joy[1].rep, Joy[2].rep, Joy[3].rep);
    y += 16;
    eprintf(x, y, 0, 0, "REP2 %08x %08x %08x %08x", Joy[0].rep2, Joy[1].rep2, Joy[2].rep2, Joy[3].rep2);
    y += 16;
    eprintf(x, y, 0, 0, "STICK_X       %d", Joy[0].stick_x);
    y += 16;
    eprintf(x, y, 0, 0, "STICK_Y       %d", Joy[0].stick_y);
    y += 16;
    eprintf(x, y, 0, 0, "SUB_STICK_X   %d", Joy[0].substick_x);
    y += 16;
    eprintf(x, y, 0, 0, "SUB_STICK_Y   %d", Joy[0].substick_y);
    y += 16;
    eprintf(x, y, 0, 0, "TRIGGER_LEFT  %d", Joy[0].trigger_l);
    y += 16;
    eprintf(x, y, 0, 0, "TRIGGER_RIGHT %d", Joy[0].trigger_r);
}
