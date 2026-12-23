/* set_disp_env: best 26.7%, 135 of 176 instructions, class flow. All values are right (they were decoded from the constants).
   Left:
   - the copy of the 56 bytes disp[1] = disp[0] is ldl/ldr/sdl/sdr in the game (as for a Vec); ours is ld/sd, or the values are stored
     a second time without a load. Tried: memcpy, operator=, a cast to structs of u8, s16, u32, u64, bit fields, packed (these load bytes),
     typedefs aligned to 4, 16, 32, a base class.
   - magh is a division by a variable (its check for 0 is left: `beql a1, zero; break 7`, 0x200 in mode 0, 0x1C0 in mode 1). For mode 0
     2560 / disp_w - 1 gives it; mode 1 divides by 0x1C0 (7 * 64 = fbw * 64?) and gets 5 without the - 1.
   - fbp 0x38 of the second frame is put together from fbw and psm of the class (dsll 9, dsll 15).
   Next idea: the two frames as separate members, or the type of Sony's sceGsDispEnv for them. */
/* What the television shows, by the mode */
void PS2SET::set_disp_env()
{
    switch (mode) {
    case DISP_MODE_INTERLACE:
        disp_w = 512;
        disp_h = 448;
        fbw = 8;
        psm = 0;
        disp[0].pmode = 0x8067;
        disp[0].smode2 = 1;
        disp[0].dispfb1 = SCE_GS_SET_DISPFB(0, 8, 0, 0, 0);
        disp[0].display2 = SCE_GS_SET_DISPLAY(636, 50, (2560 + w - 1) / w - 1, 0, 2559, 447);
        disp[0].display1 = SCE_GS_SET_DISPLAY(636, 51, (2560 + w - 1) / w - 1, 0, 2559, 446);
        disp[0].dispfb2 = disp[0].dispfb1;
        disp[0].bgcolor = 0;
        disp[1] = disp[0];
        break;
    case DISP_MODE_NO_COPY:
        psm = 10;
        disp_w = 427;
        disp_h = 512;
        fbw = 7;
        disp[0].pmode = 0x8067;
        disp[0].smode2 = 1;
        disp[0].dispfb1 = SCE_GS_SET_DISPFB(0, 7, 10, 0, 0);
        disp[0].display2 = SCE_GS_SET_DISPLAY(656, 72, (2560 + w - 1) / w - 1, 0, 2561, 511);
        disp[0].display1 = SCE_GS_SET_DISPLAY(656, 73, (2560 + w - 1) / w - 1, 0, 2561, 510);
        disp[0].dispfb2 = disp[0].dispfb1;
        disp[0].bgcolor = 0;
        disp[1] = disp[0];
        disp[1].dispfb2 = disp[1].dispfb1 = SCE_GS_SET_DISPFB(0x38, fbw, psm, 0, 0);
        break;
    case DISP_MODE_PROGRESSIVE:
        psm = 10;
        disp_w = 640;
        disp_h = 448;
        fbw = 10;
        disp[0].pmode = 0x8067;
        disp[0].smode2 = 2;
        disp[0].dispfb1 = SCE_GS_SET_DISPFB(0, 10, 10, 0, 0);
        disp[0].display2 = SCE_GS_SET_DISPLAY(316, 52, 1, 0, 1279, 447);
        disp[0].display1 = SCE_GS_SET_DISPLAY(316, 53, 1, 0, 1279, 446);
        disp[0].dispfb2 = disp[0].dispfb1;
        disp[0].bgcolor = 0;
        disp[1] = disp[0];
        break;
    }
}
