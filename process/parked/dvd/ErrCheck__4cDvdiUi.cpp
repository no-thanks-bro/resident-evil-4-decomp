/* ErrCheck__4cDvdiUi, 94.09%, same length. All that is left comes from one place: the original has `addiu $fp, $zero, 1`
   (mode = 1) and right behind it `addiu $s0, $zero, 1`, a second 1 that `black = 1`, isPlay() and the comparison of
   field_0x10 use. With a plain `mode = 1;` (87.80%) the compiler uses mode itself for all of them; the test below keeps
   the two apart but is a `movz`. Tried for the plain form: before SYS_OFF, behind or inside the if (shown == 0),
   do-while (0), a copy of mode, true. Next idea: a variable that is set to 1 in front of the test of shown.
   Goes in front of drawError; drawError and drawErrorRom are static then. Needs in front of it:
   static const _GXColor disc_error_color = { 0, 0, 0, 0 }; and the declarations of both. */
/* Shows what is wrong with the disc or the drive, until it is right again. */
int cDvd::ErrCheck(int id, u32 mode)
{
    int shown = 0;
    int loop = 1;
    int disc = GetDiscNo();
    int black = 0;

    do {
        int error = -1;

        field_0x2dd0 = DVDGetDriveStatus();
        switch (field_0x2dd0) {
        case 1:
            if (mode == 0) {
                loop = 0;
            } else {
                error = 0;
            }
            break;
        case 0:
            if (field_0x2dd8 == 1) {
                field_0x2dd8 = 0;
                loop = 0;
                break;
            }
            loop = 0;
            break;
        case -1:
            error = 1;
            break;
        case 5:
            error = 2;
            break;
        case 4:
            error = 3;
            break;
        case 6:
            error = 4;
            break;
        case 11:
            error = 5;
            break;
        case 7:
            error = 6;
            break;
        }
        if (SYS_CK(SYSTEM_FLAG_10) || SYS_CK(SYSTEM_FLAG_16)) {
            error = -1;
            loop = 0;
        }
        if (error != -1) {
            SYS_OFF(SYSTEM_FLAG_15);
            if (mode == 0) {
                mode = 1;
            }
            if (shown == 0) {
                if (SYS_CK(SYSTEM_FLAG_0D)) {
                    black = 1;
                }
                SndSetMasterVol(0x10001, 0);
                SndSetMasterVol(0x10002, 0);
                PADControlMotor(0, 2);
                if (Sofdec.isPlay()) {
                    Sofdec.PlayPause(true);
                }
                if (pG->field_0x10 == 1) {
                    MesData.adr[4] = DataAdr(pG->field_0x50, 27);
                    MesData.field_0x18[4] = 0;
                    cMes.setLayout(15, (MessageControl::LAYOUT_TYPE)5);
                }
                systemVISetBlack(0);
                GXSetCopyClear(disc_error_color, 0xFFFFFF);
                GXCopyDisp(pCurrent_buff, true);
                SND_STR* str = Snd.str;
                for (u32 i = 0; i < 4; i++, str++) {
                    if (str->used == 1 && str->field_0xa == 1) {
                        if (SndStrStatusCk(str->id, 0x10)) {
                            SndStrReq(str->id, 8, 0, 0);
                        }
                    }
                }
                shown = 1;
            }
            Render_before();
            PadRead();
            if (error != 0) {
                if (pG->field_0x10 == 1) {
                    drawError(error, disc);
                } else {
                    drawErrorRom(error, disc);
                }
            }
            if (Sofdec.isPlay()) {
                ADXM_ExecMain();
            }
            Render_done();
            Render_swap();
            while (vsync_cnt < GetSystemVcnt()) {
            }
            vsync_cnt = 0;
            if (field_0x2dd0 != -1) {
                systemResetCheck();
            }
        }
    } while (loop);
    if (shown) {
        if (black == 1) {
            systemVISetBlack(1);
        }
        Render_before();
        Render_done();
        Render_swap();
        while (vsync_cnt < GetSystemVcnt()) {
        }
        vsync_cnt = 0;
        if (Sofdec.isPlay()) {
            Sofdec.PlayPause(false);
        }
        SndSetMasterVol(0x10001, 0x7F);
        SndSetMasterVol(0x10002, 0x7F);
    }
    return 1;
}
