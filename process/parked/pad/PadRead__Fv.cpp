/* 94.75% as here, 589 of 591 instructions: only `margin`. In the game it is a variable on the stack whose value the compiler
   does not know to be 10 for the two `> margin`, but `< -10` is a constant. It is set between PADRead and PADClamp.
   99.32% (one instruction group, 7 places) with a second, senseless `margin = 10` after PADRead:
   `if (x) { margin = 10; } else { margin = 10; }`; the `li 10` is then still in front of PADRead.
   Tried: about 90 forms (types, volatile, array, struct, reference, inline, reuse of the variable in the key loops, several
   places of the set, do-while around it). Next idea: what holds the set behind the first call (a loop note does,
   but changes registers: 97.8%); a natural second set of the variable.
   Newer: it is a variable without a register, not memory: an array or structure on the stack gives the same instructions but moves the scratch registers
   behind it (95.1%), a reference to a constant loads its address (98.8%). Its `li 10` depends on something behind PADRead: `lui joy_reset` and `i = 0`
   go in front of that call, the `li` does not. A copy of another variable that lives only between the two calls would do that; an inline function with
   two `return 10;`, small types and empty loops were tried (60 forms): the copy is always joined. */
void PadRead()
{
    int margin;
    int i, j;
    u32 bit;
    u64 key_bit;

    PADRead(pad_status);
    margin = 10;
    PADClamp(pad_status);
    for (i = 0; i < JOY_NUM; i++) {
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
