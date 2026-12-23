/* 81.05% [order], same length. Left: the original keeps the high half of `EspEvModList` in $fp over the whole function and
   loads that of `move_loop` late, ours the other way round. Tried: `EspGenSetMoveLoop(200)` (stays a call), loops with an
   index (the original walks a pointer and counts beside it, as below). Next idea: another form of the last loop.
   Needs the headers and helpers of src/eff_sys.cpp. */
void EspRoomInit()
{
    EffCrearRoomSeFunc();
    g_pEspSys = (cEspSystem*)mem_alloc(ESP_SYSTEM_SIZE, NULL, 0, true, 13, 16);
    memset(g_pEspSys, 0, ESP_SYSTEM_SIZE);
    cEspSystem* sys = g_pEspSys;
    if (View.zfar == 1000000.0f) {
        _esp_l_box = View.frustum;
    }
    sys->area_state = 0;
    EffSetFinalCol(0xFF, 0xFF, 0xFF, 0xFF);
    g_pEspSys->dmy_esp = &g_DmyEsp;
    pEffParentWorld = &g_EffParentWorld;
    PSMTXIdentity(g_EffParentWorld.field_0x10);
    sys->esp_array = NULL;
    sys->field_0x9b44 = CORE_KIND_SYSTEM;
    EspCoreKindInit();
    for (u32 i = 0; i < CORE_KIND_SYSTEM; i++) {
        EspCoreKindOn(i);
    }
    sys->sst_disp_flag = 0xFFFFFFFF;
    ESP_TEX* tex = sys->tex;
    for (u32 i = 0; i < 256; i++, tex++) {
        tex->file = ESP_FILE_NONE;
    }
    ESP_EFM* efm = sys->efm;
    for (u32 i = 0; i < 256; i++, efm++) {
        efm->file = ESP_FILE_NONE;
    }
    ESP_FILE* est = sys->est_data;
    for (u32 i = 0; i < ESP_FILE_NUM; i++, est++) {
        est->tex_no = ESP_FILE_NONE;
    }
    ESP_FILE* sst = sys->est_file;
    for (u32 i = 0; i < ESP_FILE_NUM; i++, sst++) {
        sst->tex_no = ESP_FILE_NONE;
    }
    ESP_FILE* path = sys->path_file;
    for (u32 i = 0; i < ESP_FILE_NUM; i++, path++) {
        path->tex_no = ESP_FILE_NONE;
    }
    EspDataLoad(DataAdr(pG->field_0x50, 5), EST_COMMON, ESP_DATALOAD_FLG_0);
    EspDataLoad(DataAdr(pG->field_0x50, 20), EST_CORE, ESP_DATALOAD_FLG_0);
    move_loop = 200;
    for (u32 i = 0; i < 128; i++) {
        EspEvModList[i] = NULL;
    }
    if (pG->room_no == 0x316) {
        sys->field_0x9b46 = 1;
    }
}
