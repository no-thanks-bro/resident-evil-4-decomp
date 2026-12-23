/* 83.33% [flow], 24 instructions, the original 22. Left: the original has one `return 0`, behind the test of `file`, and stores
   file, adr, tpl, motion, data. Tried: without the test of `file` (worse). Next idea: the order of the stores with `file` last,
   as in EspEstDataSet, which matched so.
   Needs the headers and helpers of src/eff_sys.cpp. */
static int EspEfmDataSet(void* adr, void* tpl, u32* motion, u32* data, u8 id, u32 file)
{
    cEspSystem* sys = g_pEspSys;
    if (file >= ESP_FILE_NUM) {
        return 0;
    }
    ESP_EFM* efm = &sys->efm[id];
    if (efm->file != ESP_FILE_NONE) {
        return 0;
    }
    efm->file = file;
    efm->adr = adr;
    efm->tpl = tpl;
    efm->motion = motion;
    efm->field_0x0c = data;
    return 1;
}
