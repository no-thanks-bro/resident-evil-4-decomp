/* roomInit__Fv, 99.88%, class flow, 802 instructions as the original. One word is left: the test of SYSTEM_FLAG_0C in front of DoorSeCall(1)
   jumps two instructions too far. The original's goes to the `lw` of pG behind the call; ours skips the two loads that the slots of the first two
   tests have already done (reorg.c, redundant_insn), so something in the original keeps reorg from seeing that.
   Tried without any change: 30 forms of the condition (nested, else, goto, switch, inline functions, ?:, ||, result variables, loops).
   Also without change (50 more forms): over several lines, do/while(0), goto, a variable for each test, up to eight inline functions in each
   other, so the number of notes between the tests does not matter either.
   Read again, no new form compiled: the third test keeps its target at `lw a2, pG` and has an empty slot, so its slot was looked for when that load
   did not yet count as done. redundant_insn (reorg.c) gives up at a label: probably one stood between the second and the third test that is gone
   in the finished code. Next idea: `tools/permute.py` with --odd on this function only.
   Fourth session, about 170 forms by hand more and 9 minutes of `permute.py --odd`, all 99.88% or worse: 120 dead variables between the tests (not the 100 insns that redundant_insn looks back), a variable
   for the result (also one that only ever gets 1), and blocks that stand twice: the call, the third test, or the first 1 to 20 lines behind the call, in both branches
   of a test of any of the three flags or of the flag word itself (it lies in $a0, so the test would cost nothing). The call with its argument alone is
   never joined again (2 insns are too few), the lines behind it are joined but change the registers. Two things must be explained at once: the third
   test does not see the `lw` as done, and it does not take a copy of it into its slot either, though the first test does. Both fit a test that reorg never tried to fill
   (it jumped to something else until relax_delay_slots), or code whose basic block reorg no longer knows (joined by the last jump pass).
   When it matches: take out the 25 `template ... cManager<...>` lines in front of it, this function makes those copies by itself. */
void roomInit()
{
    STA_ON(STATUS_FLAG_72);
    DPF_OFF(DISP_FLAG_12);
    DPF_ON(DISP_FLAG_0F);
    Cckpt.roomInit();
    IdTexDataLoad(DataAdr(pG->option_data, 4), (TEX_OWNER)10);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->option_data, 15), 0xFF, (ID_CLASS)0x2D, 15, 0, 0);
    cMes.roomInit();
    DC.stop = true;
    SndReadAddrInit();
    workInit();
    if (pG->field_0x04) {
        pG->field_0xb3b8 = 0;
        DBG_ON(DEBUG_FLAG_65);
        DBG_ON(DEBUG_FLAG_75);
        DBG_ON(DEBUG_FLAG_60);
        DBG_ON(DEBUG_FLAG_4B);
        DBG_ON(DEBUG_FLAG_76);
        DBG_OFF(DEBUG_FLAG_72);
    }
    STA_ON(STATUS_FLAG_1B);
    ReadPlayerData(pG->pl_type, pG->pl_costume);
    ReadAreaData();
    DC.initDataUnit();
    ActBtn.init();
    RoomData.setDefaultPtr(pG->room_no);
    ConsInitRoom(GetDataExt(pG->room_data, "CNS", 0));

    cSmd* smd = (cSmd*)GetDataExt(pG->room_data, "SMD", 0);
    cSmxData* smx = (cSmxData*)GetDataExt(pG->room_data, "SMX", 0);
    cSmd* smd2 = (cSmd*)GetDataExt(pG->room_data, "SMD", 1);
    SmdInit(smd, smx, smd2);
    ModInfoMgr.roomInit();
    u32 num = ConsGetRoomValue(7) + SmdGetObjNum();
    ModInfoMgr.arrayAlloc(num + 40);
    PartsMgr.roomInit();
    num = ConsGetRoomValue(6) + SmdGetObjNum();
    PartsMgr.arrayAlloc(num + 100);
    EmMgr.roomInit();
    num = ConsGetRoomValue(0);
    if (pG->room_no == 0x11F || pG->room_no == 0x332 || pG->room_no == 0x31C || pG->room_no == 0x31B
        || pG->room_no == 0x228 || pG->room_no == 0x221 || pG->room_no == 0x51C) {
        EmMgr.size = 0x1470;
    } else {
        EmMgr.size = 0xED0;
    }
    EmMgr.arrayAlloc(num);
    ObjMgr.roomInit();
    ObjMgr.arrayAlloc(ConsGetRoomValue(1) + 40);
    ScrMgr.roomInit();
    ScrMgr.arrayAlloc(SmdGetObjNum() + 10);
    EspRoomInit();
    EspArrayAlloc(ConsGetRoomValue(2));
    EspgenRoomInit();
    EspgenArrayAlloc(ConsGetRoomValue(3));
    CtrlMgr.roomInit();
    CtrlMgr.arrayAlloc(ConsGetRoomValue(4));
    u32 lit_core = DataAdr(pG->core_data, 11);
    u32 lit = GetDataExt(pG->room_data, "LIT", 0);
    u32 lit2 = GetDataExt(pG->room_data, "LIT", 1);
    LightMgr.roomInit(lit_core, lit, lit2);
    LightMgr.arrayAlloc(ConsGetRoomValue(5));
    DmgMgr.roomInit();
    DmgMgr.arrayAlloc(20);
    FadeOut(2, 0);
    FilterRoomInit();
    TexRenderMgrRoomInit();
    ItemModelRoomInit();
    EtcModelRoomInit();
    LightAreaInit();
    if (SYS_CK(SYSTEM_FLAG_0A)) {
        pG->field_0x7e04 = 0x8000;
    } else {
        pG->field_0x7e04 = ConsGetRoomValue(8);
        pG->field_0x7e04 += 0x8000;
    }
    primInit();

    u32 file = GetDataExt(pG->room_data, "SAT", 0);
    Vec pos;
    Vec ang;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    SatMgr.roomInit();
    SatMgr.arrayAlloc(ConsGetRoomValue(10));
    SatMgr.create(file, 0, &pos, &ang, 0);
    file = GetDataExt(pG->room_data, "EAT", 0);
    EatMgr.roomInit();
    EatMgr.arrayAlloc(ConsGetRoomValue(11));
    EatMgr.create(file, 0, &pos, &ang, 0);
    SatMgr.field_0x1c = 0;
    EatMgr.field_0x1c = 1;
    EatMgr.initEffInfo();
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)2, &eat_eff_water);
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)4, &eat_eff_blood);
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)5, &eat_eff_blood);
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)6, &eat_eff_blood);
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)7, &eat_eff_blood);
    SCE_AT_HEADER* aev = (SCE_AT_HEADER*)GetDataExt(pG->room_data, "AEV", 0);
    SCE_AT_HEADER* ita = (SCE_AT_HEADER*)GetDataExt(pG->room_data, "ITA", 0);
    SceAtInit(aev, ita);
    EvtMgr.roomInit();
    EvtMgr.arrayAlloc(2);
    EvtMgr.myRoomInit();
    if (!SYS_CK(SYSTEM_FLAG_0A)) {
        EmMgr.cManager<cEm>::create(0, 0);
        pPL->construct2();
        PlRegistRoomEff(pl_eff_room);
    }
    SmdSetup(-1);
    GetDataExt(pG->room_data, "SHD", 0);
    file = GetDataExt(pG->room_data, "EFF", 0);
    if (file) {
        EspDataLoad(file, 1, ESP_DATALOAD_FLG_0);
    }
    file = GetDataExt(pG->room_data, "EAR", 0);
    if (file) {
        EffAreaDataLoad(file);
    }
    file = GetDataExt(pG->room_data, "SAR", 0);
    if (file) {
        LightAreaDataLoad(file);
    }
    file = GetDataExt(pG->room_data, "ITM", 0);
    if (file) {
        ItemModelDataLoad(file);
    }
    file = GetDataExt(pG->room_data, "ETM", 0);
    if (file) {
        EtcModelDataLoad(file);
    }
    ClothRoomInit();
    file = GetDataExt(pG->room_data, "ETS", 0);
    if (file) {
        EtcModelListSet(file);
    }
    LightMgr.update(0, -1);
    FlrAtInit();
    SeAtInit();
    CameraRoomInit();
    file = GetDataExt(pG->room_data, "CAM", 0);
    if (file) {
        CamCtrl.RoomDataRead((u8*)file);
    } else {
        pG->room_camera = NULL;
    }
    CamCtrl.CoreDataRead((u8*)DataAdr(pG->core_data, 12));
    CamCtrl.roomInit();
    View.roomInit();
    file = GetDataExt(pG->room_data, "EVS", 0);
    if (file) {
        EvtMgr.SetEvs(file);
    }
    EmSetRoomInit();
    RoomData.initRoomSet();
    SndRoomStartInit();
    ItemMgr.roomInit();
    SubScreenRoomInit();
    LightMgr.setItemLight();
    SstSet(1, 0xFFFF, (ESP_CORE_KIND)1, 0, 0x2F, 1);
    cMes.roomInit();
    SndRoomBgmLoad();
    pG->disp_flag[0] = 0;
    DPF_ON(DISP_FLAG_0F);
    if (SYS_CK(SYSTEM_FLAG_0A)) {
        DPF_ON(DISP_FLAG_01);
        SPF_ON(STOP_FLAG_03);
        SPF_ON(STOP_FLAG_09);
    }
    SYS_ON(SYSTEM_FLAG_14);
    MerchantRoomInit();
    FadeIn(1, 0);
    ScenarioRoomInit();
    SndRoomBgmStartCheck(0);
    SndRoomStrStartCheck();
    RoomData.setPassed(pG->room_no, pG->field_0x7ed0);
    if (!SYS_CK(SYSTEM_FLAG_12) && !SYS_CK(SYSTEM_FLAG_17) && !SYS_CK(SYSTEM_FLAG_0C)) {
        DoorSeCall(1);
    }
    STA_OFF(STATUS_FLAG_72);
    DPF_OFF(DISP_FLAG_0F);
    IdTexRelease((TEX_OWNER)10);
    IdSys.kill(0xFF, (ID_CLASS)0x2D);
    SYS_OFF(SYSTEM_FLAG_12);
    SYS_OFF(SYSTEM_FLAG_17);
    SYS_OFF(SYSTEM_FLAG_0C);
    SYS_OFF(SYSTEM_FLAG_09);
    DBG_OFF(DEBUG_FLAG_40);
    Filter09SetbUse(0, 1);
    FadeIn(2, 0);
    FadeIn(0, 20);
    SubScreenWait(15);
    SYS_OFF(SYSTEM_FLAG_0B);
    DC.stop = false;
    pG->r_no = GAME_MAIN;
    pl_type_old = pG->pl_type;
    pG->field_0xb3b0 = 0;
    DBG_ON(DEBUG_FLAG_1C);
}
