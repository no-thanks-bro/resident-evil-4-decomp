/* 83.33% [flow], 48 instructions, the original 46. Left: the original has one `return NULL` for all three tests, in the middle.
   EspGetPathAddr, the same text, matches. Next idea: nested tests (`file < ESP_FILE_NUM`) or one condition for the tests.
   Needs the headers and helpers of src/eff_sys.cpp. */
cEspSeqHead* EspGetEstAddr(u32 file, u8 id, int)
{
    cEspSystem* sys = g_pEspSys;
    if (file >= ESP_FILE_NUM) {
        return NULL;
    }
    ESP_FILE* p = &sys->est_data[file];
    if (p->tex_no == ESP_FILE_NONE) {
        return NULL;
    }
    u32 no = EspTableSearch((SST_TABLE*)p->sub, id);
    if (no == 0xFFFFFFFF) {
        return NULL;
    }
    return (cEspSeqHead*)EspPartAdr(p->adr, no);
}
