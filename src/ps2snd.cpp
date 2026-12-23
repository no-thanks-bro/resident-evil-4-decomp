#include "ps2snd.h"
#include "include_asm.h"

INCLUDE_ASM(CseBH4CheckVoiceStatusByGUID);

INCLUDE_ASM(SndGetBgmVol__FUsUs);

INCLUDE_ASM(Snd_get_sit_adrs);

INCLUDE_ASM(Snd_rnd);

INCLUDE_ASM(SndSeqVolCalc__FScSci);

INCLUDE_ASM(func_0016CC10);

INCLUDE_ASM(SndInit__Fv);

INCLUDE_ASM(SndInit2__Fv);

INCLUDE_ASM(SndBgmTblInit__Fv);

INCLUDE_ASM(SndDriverInit__Fv);

INCLUDE_ASM(SndSystemReset__Fv);

INCLUDE_ASM(func_0016CFE8);

INCLUDE_ASM(func_0016D0A8);

INCLUDE_ASM(func_0016D0F8);

INCLUDE_ASM(func_0016D168);

INCLUDE_ASM(func_0016D260);

INCLUDE_ASM(func_0016D2C0);

INCLUDE_ASM(func_0016D3A8);

INCLUDE_ASM(func_0016D3E0);

INCLUDE_ASM(func_0016D500);

INCLUDE_ASM(func_0016D590);

INCLUDE_ASM(func_0016D628);

INCLUDE_ASM(func_0016D758);

INCLUDE_ASM(func_0016D8A8);

INCLUDE_ASM(func_0016DAF8);

INCLUDE_ASM(func_0016DB70);

INCLUDE_ASM(EmSeCall__FUsP6tagVecUcUcUiP6cModel);

INCLUDE_ASM(RoomSeCall__FUsP6tagVecUcUiP6cModel);

INCLUDE_ASM(PlSeCall__FUsP6tagVecUcUiP6cModel);

INCLUDE_ASM(CoreSeCall__FUsP6tagVecUcUiP6cModel);

INCLUDE_ASM(FootSeCall__FUsP6tagVecUcUi);

INCLUDE_ASM(DoorSeCall__FUs);

INCLUDE_ASM(SndCall__FUsUsP6tagVecUcUiP6cModel);

INCLUDE_ASM(SndSetDopPitch__FUis);

INCLUDE_ASM(SndStop__FUii);

INCLUDE_ASM(SndSeStopDoor__Fv);

INCLUDE_ASM(SndBlkStop__FUs);

INCLUDE_ASM(SndEndCheck__FUi);

INCLUDE_ASM(SndStrReq__FiiUiiif);

INCLUDE_ASM(SndAdxStrReq__FUiUiUiiii);

INCLUDE_ASM(SndAdxSetVol__Fi);

INCLUDE_ASM(SndStrReq__FUiiii);

INCLUDE_ASM(SndStrStatusCk__FiiUi);

INCLUDE_ASM(SndStrStatusCk__FUiUi);

INCLUDE_ASM(func_0016F3A0);

INCLUDE_ASM(func_0016F418);

INCLUDE_ASM(func_0016F478);

INCLUDE_ASM(SndStrVolSet__Fiiii);

INCLUDE_ASM(SndStrVolReset__Fiii);

INCLUDE_ASM(SndWatcher__Fv);

INCLUDE_ASM(func_0016F980);

INCLUDE_ASM(nextRoomBgmCheck__FUs);

INCLUDE_ASM(nextRoomBgmPreCheck__FUs);

INCLUDE_ASM(SndNextRoomInit__Fv);

INCLUDE_ASM(SndReadAddrInit__Fv);

INCLUDE_ASM(SndRoomStartInit__Fv);

INCLUDE_ASM(SndRoomBgmLoad__Fv);

INCLUDE_ASM(SndRoomBgmStartCheck__FUi);

INCLUDE_ASM(SndRoomBgmStart__FUcSc);

INCLUDE_ASM(SndRoomBgmStop__FUci);

INCLUDE_ASM(SndRoomBgmVolSet__FUcii);

INCLUDE_ASM(SndRoomBgmVolReset__FUci);

INCLUDE_ASM(SndRoomBgmMute__FUcbSc);

INCLUDE_ASM(SndRoomBgmMuteAll__FbSc);

INCLUDE_ASM(SndRoomStrStartCheck__Fv);

INCLUDE_ASM(SndRoomStrStart__FUcUib);

INCLUDE_ASM(SndRoomStrStop__Fi);

INCLUDE_ASM(SndRoomStrVolSet__Fii);

INCLUDE_ASM(SndRoomStrVolReset__Fi);

INCLUDE_ASM(SndVolCalc__FUcUc);

INCLUDE_ASM(SndSetMasterVol__FUiUc);

INCLUDE_ASM(SndSetOutputMode__FUiUc);

INCLUDE_ASM(func_00170CB8);

INCLUDE_ASM(func_00170E80);

INCLUDE_ASM(SndAllStop__Fv);

INCLUDE_ASM(SndAllStopMovie__Fv);

INCLUDE_ASM(SndAllFadeOut__Fi);

INCLUDE_ASM(SndAllFadeOutDead__Fv);

INCLUDE_ASM(Snd_se_pause_on2__Fv);

INCLUDE_ASM(Snd_se_pause_off2__Fv);

INCLUDE_ASM(SndSePause__FUis);

INCLUDE_ASM(SndSeAbsPause__Fv);

INCLUDE_ASM(SndSePauseAll__FUi);

INCLUDE_ASM(SndBgmTblSet__FUsUc);

INCLUDE_ASM(SndBgmTblSet2__FUsUc);

INCLUDE_ASM(SndBgmTblSetEnable__FUib);

INCLUDE_ASM(SndBgmTblSetDisable__FUib);

INCLUDE_ASM(SndSubScreenInit__Fv);

INCLUDE_ASM(SndSubScreenExit__Fv);

INCLUDE_ASM(SndEventStrStop__FUi);

INCLUDE_ASM(SndEventInit__Fv);

INCLUDE_ASM(SndEventEnd__Fv);

INCLUDE_ASM(SndEmDataReadCheck__FUi);

INCLUDE_ASM(SndBlkInit__FUiUiUi);

INCLUDE_ASM(SndSetSBL__FUi);

INCLUDE_ASM(SndBgmLoad2__FUsUi);

INCLUDE_ASM(SndBgmDataReadCheck__FUi);

INCLUDE_ASM(SndSetReverb__Fv);

INCLUDE_ASM(SndCseInit__Fv);

INCLUDE_ASM(SndCseHdAddrInit__FUiUiUi);

INCLUDE_ASM(SndCseBdAddrInit__FUi);

INCLUDE_ASM(SndCseBdInit__FUiUi);

INCLUDE_ASM(SndCseBdInitReq__FUiUiUi);

INCLUDE_ASM(func_00172AA8);

INCLUDE_ASM(func_00172BC8);

INCLUDE_ASM(SndAdxInit__Fv);

INCLUDE_ASM(SndReadcheck__Fv);

/* inline functions */
INCLUDE_ASM(SndSeqFadeOutAll_sec__FUcUc);
