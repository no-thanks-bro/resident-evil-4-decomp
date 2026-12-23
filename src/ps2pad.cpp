#include "ps2pad.h"
#include "libpad.h"
#include "ps2os.h"

#define PAD_NUM 2

/* The kinds of controllers */
#define PAD_ID_ANALOG 4
#define PAD_ID_DUALSHOCK2 7

/* Steps to make a controller that was plugged in ready */
enum {
    PAD_PHASE_ID,
    PAD_PHASE_EXID,
    PAD_PHASE_MODE,
    PAD_PHASE_MODE_WAIT,
    PAD_PHASE_ACT,
    PAD_PHASE_ACT_WAIT,
    PAD_PHASE_CHECK,
    PAD_PHASE_PRESS,
    PAD_PHASE_PRESS_WAIT,
    PAD_PHASE_END
};

/* PAD_WORK::flag */
enum {
    PAD_READY = 0x01,
    PAD_CONNECT = 0x02,
    PAD_ANALOG = 0x04,
    PAD_EXID = 0x08,
    PAD_MODE_SET = 0x10,
    PAD_ACT_SET = 0x20,
    PAD_PRESS_SET = 0x40
};

struct PAD_WORK {
    u16 phase;
    u16 id;     /* 0x2 */
    u32 flag;   /* 0x4 */
    u8 act[6];  /* 0x8, which motor each byte of a command goes to */
};

/* What scePadRead() gives */
struct PAD_DATA {
    u8 ok;
    u8 id;
    u8 button[2];
    u8 rx;      /* 0x4 */
    u8 ry;
    u8 lx;
    u8 ly;
    u8 press[12]; /* 0x8 */
    u8 pad[12];
};

static u8 padDma[PAD_NUM][256] __attribute__((aligned(64)));
static int padState[PAD_NUM];
static PAD_DATA padData[PAD_NUM];
static PAD_WORK padWork[PAD_NUM];

static s8 convertStick(u8 vertical, u8 value);

int PADInit()
{
    while (scePadInit(0) == 0) {
    }
    for (int i = 0; i < PAD_NUM; i++) {
        if (scePadPortOpen(i, 0, padDma[i]) == 0) {
            OSReport("ERROR : scePadPortOpen PAD%d\n", i + 1);
        }
        padWork[i].phase = PAD_PHASE_ID;
        padWork[i].flag = 0;
        padWork[i].id = 0;
        padWork[i].act[0] = 0;
        padWork[i].act[1] = padWork[i].act[2] = padWork[i].act[3] = padWork[i].act[4] = padWork[i].act[5] = 0xFF;
    }
    return 1;
}

int PADRead(PADStatus* status)
{
    for (int i = 0; i < PAD_NUM; i++, status++) {
        int state = scePadGetState(i, 0);

        padState[i] = state;
        if (state == scePadStateStable || state == scePadStateFindCTP1) {
            if (padWork[i].flag & PAD_READY) {
                if (padWork[i].id != scePadInfoMode(i, 0, InfoModeCurID, 0)) {
                    padWork[i].flag = 0;
                    padWork[i].phase = PAD_PHASE_ID;
                }
                scePadRead(i, 0, (u8*)&padData[i]);
                status->err = PAD_ERR_NONE;
            } else {
                int id;

                status->err = PAD_ERR_NOT_READY;
                switch (padWork[i].phase) {
                case PAD_PHASE_ID:
                    id = scePadInfoMode(i, 0, InfoModeCurID, 0);
                    if (id == PAD_ID_ANALOG || id == PAD_ID_DUALSHOCK2) {
                        padWork[i].phase = PAD_PHASE_EXID;
                        padWork[i].flag |= PAD_CONNECT;
                        if (id == PAD_ID_DUALSHOCK2) {
                            padWork[i].flag |= PAD_ANALOG;
                        }
                    }
                    break;
                case PAD_PHASE_EXID:
                    if (scePadInfoMode(i, 0, InfoModeCurExID, 0) == PAD_ID_ANALOG) {
                        padWork[i].flag |= PAD_EXID;
                        padWork[i].phase = PAD_PHASE_MODE;
                    } else {
                        padWork[i].phase = PAD_PHASE_ID;
                    }
                    break;
                case PAD_PHASE_MODE:
                    if (scePadSetMainMode(i, 0, 1, 3) == 1) {
                        padWork[i].phase = PAD_PHASE_MODE_WAIT;
                    }
                    break;
                case PAD_PHASE_MODE_WAIT:
                    switch (scePadGetReqState(i, 0)) {
                    case scePadReqStateFaild:
                        padWork[i].phase = PAD_PHASE_MODE;
                        break;
                    case scePadReqStateComplete:
                        padWork[i].phase = PAD_PHASE_ACT;
                        padWork[i].flag |= PAD_MODE_SET;
                        break;
                    }
                    break;
                case PAD_PHASE_ACT:
                    if (scePadSetActAlign(i, 0, padWork[i].act) != 0) {
                        padWork[i].phase = PAD_PHASE_ACT_WAIT;
                    }
                    break;
                case PAD_PHASE_ACT_WAIT:
                    switch (scePadGetReqState(i, 0)) {
                    case scePadReqStateFaild:
                        padWork[i].phase = PAD_PHASE_ACT;
                        break;
                    case scePadReqStateComplete:
                        padWork[i].phase = PAD_PHASE_CHECK;
                        padWork[i].flag |= PAD_ACT_SET;
                        break;
                    }
                    break;
                case PAD_PHASE_CHECK:
                    if (scePadInfoMode(i, 0, InfoModeCurID, 0) == PAD_ID_DUALSHOCK2) {
                        padWork[i].flag |= PAD_ANALOG;
                    }
                    padWork[i].phase = PAD_PHASE_PRESS;
                    break;
                case PAD_PHASE_PRESS:
                    if (scePadInfoPressMode(i, 0) != 0) {
                        if (scePadEnterPressMode(i, 0) != 0) {
                            padWork[i].flag |= PAD_PRESS_SET;
                            padWork[i].phase = PAD_PHASE_PRESS_WAIT;
                        }
                    } else {
                        padWork[i].phase = PAD_PHASE_END;
                    }
                    break;
                case PAD_PHASE_PRESS_WAIT:
                    switch (scePadGetReqState(i, 0)) {
                    case scePadReqStateFaild:
                        padWork[i].phase = PAD_PHASE_PRESS;
                        break;
                    case scePadReqStateComplete:
                        padWork[i].phase = PAD_PHASE_END;
                        break;
                    }
                    break;
                case PAD_PHASE_END:
                    padWork[i].flag |= PAD_READY;
                    padWork[i].id = scePadInfoMode(i, 0, InfoModeCurID, 0);
                    padWork[i].phase = PAD_PHASE_ID;
                    break;
                }
                *(u16*)padData[i].button = 0xFFFF;
            }
        } else {
            *(u16*)padData[i].button = 0xFFFF;
            *(u32*)&padData[i].rx = 0x80808080;
            if (state == scePadStateDiscon) {
                padWork[i].flag = 0;
                padWork[i].phase = PAD_PHASE_ID;
                status->err = PAD_ERR_NO_CONTROLLER;
            }
        }
        if (!(padWork[i].flag & PAD_ANALOG)) {
            *(u32*)&padData[i].rx = 0x80808080;
        }
        *(u16*)padData[i].button = ~*(u16*)padData[i].button;
        *(u32*)&padData[i].rx = ~*(u32*)&padData[i].rx;
        status->stickX = convertStick(0, padData[i].lx);
        status->stickY = convertStick(1, padData[i].ly);
        status->substickX = convertStick(0, padData[i].rx);
        status->substickY = convertStick(1, padData[i].ry);
        status->triggerL = padData[i].press[8];
        status->triggerR = padData[i].press[9];
        status->button = 0;
        if (padData[i].button[0] & 0x80) {
            status->button = PAD_BUTTON_LEFT;
        }
        if (padData[i].button[0] & 0x40) {
            status->button |= PAD_BUTTON_DOWN;
        }
        if (padData[i].button[0] & 0x20) {
            status->button |= PAD_BUTTON_RIGHT;
        }
        if (padData[i].button[0] & 0x10) {
            status->button |= PAD_BUTTON_UP;
        }
        if (padData[i].button[0] & 0x08) {
            status->button |= PAD_BUTTON_START;
        }
        if (padData[i].button[0] & 0x04) {
            status->button |= 0x4000;
        }
        if (padData[i].button[0] & 0x02) {
            status->button |= 0x2000;
        }
        if (padData[i].button[0] & 0x01) {
            status->button |= PAD_TRIGGER_Z;
        }
        if (padData[i].button[1] & 0x80) {
            status->button |= PAD_BUTTON_Y;
        }
        if (padData[i].button[1] & 0x40) {
            status->button |= PAD_BUTTON_B;
        }
        if (padData[i].button[1] & 0x20) {
            status->button |= PAD_BUTTON_A;
        }
        if (padData[i].button[1] & 0x10) {
            status->button |= PAD_BUTTON_X;
        }
        if (padData[i].button[1] & 0x08) {
            status->button |= PAD_TRIGGER_R;
        }
        if (padData[i].button[1] & 0x04) {
            status->button |= PAD_TRIGGER_L;
        }
        if (padData[i].button[1] & 0x02) {
            status->button |= 0x8000;
        }
        if (padData[i].button[1] & 0x01) {
            status->button |= 0x80;
        }
    }
    return 1;
}

/* Takes the dead zone out of a stick's value. */
#define CLAMP_STICK(value)      \
    if ((value) < 0) {          \
        if ((value) < -64) {    \
            (value) += 64;      \
        } else {                \
            (value) = 0;        \
        }                       \
    } else if ((value) > 64) {  \
        (value) -= 64;          \
    } else {                    \
        (value) = 0;            \
    }

void PADClamp(PADStatus* status)
{
    for (int i = 0; i < PAD_NUM; i++, status++) {
        CLAMP_STICK(status->stickX);
        CLAMP_STICK(status->stickY);
        CLAMP_STICK(status->substickX);
        CLAMP_STICK(status->substickY);
    }
}

void PADControlMotor(int chan, u32 command)
{
    u8 act[6];

    *(u32*)act = command;
    scePadSetActDirect(0, 0, act);
}

int PADReset(u32 mask)
{
    return 1;
}

int PADRecalibrate(u32 mask)
{
    return 1;
}

void PADSetAnalogMode(u32 mode)
{
}

/* The value of a stick's axis as the GameCube has it: 0 in the middle, up and right positive. */
static s8 convertStick(u8 vertical, u8 value)
{
    if (value == 0x80) {
        return 0;
    }
    if (vertical) {
        value = ~value;
    }
    if (value < 0x80) {
        value = 0x7F - value;
    } else {
        value = -(value - 0x7F);
    }
    return value;
}
