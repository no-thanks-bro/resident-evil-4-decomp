/* 68.42% [flow], 35 instructions, the original 38. Left: the original tests the counter with `bnez; b` and has it in $v0,
   with counter - 1 in $a0. Tried: this form only. Next idea: a pointer to the counter, `--*cnt`, a result variable.
   Needs the headers and helpers of src/eff_sys.cpp. */
/* once = 1: only when no one else has loaded the file too */
int EspDataRelease(u32 file, int once, int)
{
    cEspSystem* sys = g_pEspSys;
    if (sys->file_cnt[file] == 0) {
        return 0;
    }
    if (once == 1) {
        sys->file_cnt[file]--;
        if (sys->file_cnt[file]) {
            return 1;
        }
    } else {
        sys->file_cnt[file] = 0;
    }
    EspTexDataRelease(file);
    EspEstDataRelease(file);
    EspSstDataRelease(file);
    EspPathDataRelease(file);
    EspEfmDataRelease(file);
    return 1;
}
