#include "event.h"
#include "include_asm.h"

INCLUDE_ASM(__5EventUi);

INCLUDE_ASM(_$_5Event);

INCLUDE_ASM(init__5EventPCcUi);

INCLUDE_ASM(Run__5Event);

INCLUDE_ASM(EspSetModelPtr__5EventP6cModel);

INCLUDE_ASM(RunEvtCancel__5EventUi);

INCLUDE_ASM(CancelSet__5Event);

INCLUDE_ASM(CancelNoSet__5Event);

INCLUDE_ASM(ControlTransFlag__5Event);

INCLUDE_ASM(IsExePacket__5Event);

INCLUDE_ASM(ExePacket__5Event);

INCLUDE_ASM(ExePacket_BeginEvt__5EventP5Event);

INCLUDE_ASM(ExePacket_SetPl__5EventP5Event);

INCLUDE_ASM(ExePacket_SetEm__5EventP5Event);

INCLUDE_ASM(ExePacket_SetOm__5EventP5Event);

INCLUDE_ASM(ExePacket_SetParts__5EventP5Event);

INCLUDE_ASM(ExePacket_SetPartsSub__5EventP5EventPcN32);

INCLUDE_ASM(ExePacket_SetList__5EventP5Event);

INCLUDE_ASM(ExePacket_SetEff__5EventP5Event);

INCLUDE_ASM(ExePacket_SetMdt__5EventP5Event);

INCLUDE_ASM(ExePacket_Cam__5EventP5Event);

INCLUDE_ASM(ExePacket_CamPos__5EventP5Event);

INCLUDE_ASM(ExePacket_CamDammy__5EventP5Event);

INCLUDE_ASM(ExePacket_Pos__5EventP5Event);

INCLUDE_ASM(ExePacket_PosPl__5EventP5Event);

INCLUDE_ASM(ExePacket_Mot__5EventP5Event);

INCLUDE_ASM(ExePacket_Shp__5EventP5Event);

INCLUDE_ASM(ExePacket_Esp__5EventP5Event);

INCLUDE_ASM(ExePacket_Lit__5EventP5Event);

INCLUDE_ASM(ExePacket_Fog__5EventP5Event);

INCLUDE_ASM(ExePacket_Focus__5EventP5Event);

INCLUDE_ASM(ExePacket_Str__5EventP5Event);

INCLUDE_ASM(ExePacket_Se__5EventP5Event);

INCLUDE_ASM(ExePacket_Fade__5EventP5Event);

INCLUDE_ASM(ExePacket_Mes__5EventP5Event);

INCLUDE_ASM(ExePacket_Func__5EventP5Event);

INCLUDE_ASM(ExePacket_ParentOn__5EventP5Event);

INCLUDE_ASM(ExePacket_ParentOff__5EventP5Event);

INCLUDE_ASM(ExePacket_EndPl__5EventP5Event);

INCLUDE_ASM(ExePacket_EndEm__5EventP5Event);

INCLUDE_ASM(ExePacket_EndOm__5EventP5Event);

INCLUDE_ASM(ExePacket_EndParts__5EventP5Event);

INCLUDE_ASM(ExePacket_EndList__5EventP5Event);

INCLUDE_ASM(ExePacket_EndEvt__5EventP5Event);

INCLUDE_ASM(ExePacket_EndPac__5EventP5Event);

INCLUDE_ASM(ExeBeginEvt__5EventP5EventUi);

INCLUDE_ASM(ExeEndEvt__5EventP5EventUi);

INCLUDE_ASM(ExeFunc__5EventQ25Event11EvtFuncTypeUi);

INCLUDE_ASM(CalNextPacket__5Event);

INCLUDE_ASM(CalNextFrame__5Event);

INCLUDE_ASM(ChkCutZero__5Event);

INCLUDE_ASM(CalMaxCut__5EventPi);

INCLUDE_ASM(CalMaxFrame__5EventPii);

INCLUDE_ASM(CalMaxTotalFrame__5EventPiT1);

INCLUDE_ASM(SetDiedemoExec__5Event);

INCLUDE_ASM(BeginActBtn__5Event11ACTION_TYPE);

INCLUDE_ASM(EndActBtn__5Event);

INCLUDE_ASM(GetActBtnCount__5Event);

INCLUDE_ASM(ExecActBtn__5Event);

INCLUDE_ASM(MesSet__5Eventiiii);

INCLUDE_ASM(MesClear__5Event);

INCLUDE_ASM(FogMove__5EventP5EventPQ25Event6DatFog);

INCLUDE_ASM(FocusMove__5EventP5EventPQ25Event8DatFocus);

INCLUDE_ASM(MotClear__5Event);

INCLUDE_ASM(ActBtnInit__5Event);

INCLUDE_ASM(SetMod__5EventPCcUiUcUiUcPi);

INCLUDE_ASM(GetMod__5EventPUiPCcPUcPi);

INCLUDE_ASM(__8EventMgr);

INCLUDE_ASM(_$_8EventMgr);

INCLUDE_ASM(construct__8EventMgrP5EventUi);

INCLUDE_ASM(init__8EventMgr);

INCLUDE_ASM(myRoomInit__8EventMgr);

INCLUDE_ASM(DelAll__8EventMgr);

INCLUDE_ASM(Run__8EventMgr);

INCLUDE_ASM(IsAliveEvt__8EventMgrPCcPP5EventQ28EventMgr12AliveEvtType);

INCLUDE_ASM(EvtReadMram__8EventMgrPCcUcPUiQ28EventMgr16EvtReadBlockTypeUi);

INCLUDE_ASM(NameChange__8EventMgrPCc);

INCLUDE_ASM(EvtReadSub__8EventMgrPCcQ28EventMgr15EvtReadLoadTypeUcPUiQ28EventMgr16EvtReadBlockTypeUi);

INCLUDE_ASM(EvtReadExec__8EventMgrPCcUcUi);

INCLUDE_ASM(EvtFree__8EventMgrPCc);

INCLUDE_ASM(DivEvent__8EventMgrb);

INCLUDE_ASM(SetEvt__8EventMgrUiPP5Event);

INCLUDE_ASM(SetEvt__8EventMgrPCcPP5Event);

INCLUDE_ASM(GetEvt__8EventMgrPCcPP5Event);

INCLUDE_ASM(DelEvt__8EventMgrP5Eventb);

INCLUDE_ASM(SetBin__8EventMgrPCcUiUiSc);

INCLUDE_ASM(GetBin__8EventMgrPUiPCci);

INCLUDE_ASM(DelBin__8EventMgrPCc);

INCLUDE_ASM(SetEvd__8EventMgrPCcUiUiSc);

INCLUDE_ASM(GetEvd__8EventMgrPUiPCci);

INCLUDE_ASM(DelEvd__8EventMgrPCc);

INCLUDE_ASM(SetFunc__8EventMgrPCcUi);

INCLUDE_ASM(GetFunc__8EventMgrPUiPCc);

INCLUDE_ASM(SetRead__8EventMgrPCcPUiUi);

INCLUDE_ASM(GetRead__8EventMgrPUiT1PCc);

INCLUDE_ASM(DelRead__8EventMgrPCc);

INCLUDE_ASM(SetEvs__8EventMgrUi);

INCLUDE_ASM(EvtSndStrStop__8EventMgrPCciQ28EventMgr10EvtTsfFlag);

INCLUDE_ASM(EvtSndStrPlay__8EventMgrPCciiQ28EventMgr10EvtTsfFlagf);

INCLUDE_ASM(GetZeroPartsWorldPos__8EventMgrP6cModelP6tagVecT2);

INCLUDE_ASM(EvtPosSet__8EventMgrffff);

INCLUDE_ASM(ClearEmWindowFcv__8EventMgr);

INCLUDE_ASM(SetEmWindowFcv__8EventMgrUiUiUi);

INCLUDE_ASM(GetEmWindowFcv__8EventMgrPUiN21);

INCLUDE_ASM(__6DatTbl);

INCLUDE_ASM(_$_6DatTbl);

INCLUDE_ASM(init__6DatTbli);

INCLUDE_ASM(end__6DatTbl);

INCLUDE_ASM(SetDat__6DatTblPCcUiUcUiUcPi);

INCLUDE_ASM(GetDat__6DatTblPUiPUcPCcPi);

INCLUDE_ASM(ChkDat__6DatTblPCc);

INCLUDE_ASM(GetWkNo__6DatTblPUiPCc);

INCLUDE_ASM(GetNumDat__6DatTbl);

INCLUDE_ASM(GetDatWkNo__6DatTblPUiPUci);

INCLUDE_ASM(ChkDatWkNoName__6DatTbliPCc);

INCLUDE_ASM(DelDatWkNo__6DatTbli);

INCLUDE_ASM(DelDat__6DatTblPCc);

INCLUDE_ASM(DelAll__6DatTblb);

INCLUDE_ASM(SndStrPlayBlock__Fiif);

INCLUDE_ASM(SndStrStopBlock__FUi);

/* inline functions */
INCLUDE_ASM(__t8cManager1Z5EventUiUc);

INCLUDE_ASM(dieCheck__t8cManager1Z5Event);

INCLUDE_ASM(create__t8cManager1Z5EventUi);

INCLUDE_ASM(destroyNow__t8cManager1Z5EventP5Event);

INCLUDE_ASM(log__t8cManager1Z5EventPce);

INCLUDE_ASM(__static_initialization_and_destruction_0$event);

/* inline functions */
INCLUDE_ASM(__tf5Event);

INCLUDE_ASM(FlgOnStatus__5EventQ25Event13EvtStatusFlag);

INCLUDE_ASM(__tft8cManager1Z5Event);

INCLUDE_ASM(__tf8EventMgr);

INCLUDE_ASM(memAlloc__8EventMgrUi);

INCLUDE_ASM(memFree__8EventMgrPv);

INCLUDE_ASM(memClear__8EventMgrPvUi);

INCLUDE_ASM(_$_t8cManager1Z5Event);

INCLUDE_ASM(destroy__t8cManager1Z5EventP5Event);

INCLUDE_ASM(_GLOBAL_$I$D__ps2_Bio4_Prog_event.cppzUdaaa);

INCLUDE_ASM(_GLOBAL_$D$D__ps2_Bio4_Prog_event.cppYEhaaa);
