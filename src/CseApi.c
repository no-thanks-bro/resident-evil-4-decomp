/* The sound library as the game calls it. */
#include "CseApi.h"
#include "CseBase.h"
#include "emlSe.h"
#include "emlSystem.h"

static int sound_mode = CSE_SOUND_STEREO;

int CseSetupThrd(int priority) {
    return cseSetupThrd(priority);
}

int CseInit() {
    cseInitSoundEngine(0);
    mlSysSetMono(0);
    mlSeSetMMIX(0, 0xFC0);
    return mlSeSetMMIX(1, 0xFCF);
}

int CseExecServer() {
    return cseExecServer();
}

void CseSetSoundMode(u32 mode) {
    switch (mode) {
    case CSE_SOUND_MONO:
        sound_mode = CSE_SOUND_MONO;
        mlSysSetMono(1);
        break;
    case CSE_SOUND_STEREO:
        sound_mode = CSE_SOUND_STEREO;
        mlSysSetMono(0);
        break;
    case CSE_SOUND_SURROUND:
        sound_mode = CSE_SOUND_SURROUND;
        mlSysSetMono(0);
        break;
    }
}

int CseSetMasterVolume(int volume) {
    return mlSysSetMasterVolume(volume);
}

int CseRegistMemMap(void* map) {
    return cseMemMapInit(map);
}

int CseChangeMemMapPage(u32 page) {
    return cseMemMapChgPage(page);
}

int CseRegistPhd(u32 bank, void* phd) {
    return cseMemMapSetPhdAddr(bank, phd);
}

int CseRegistTsb(int bank, void* tsb) {
    return cseTsbSetBankAddr(bank, tsb);
}

int CseDownloadBd(u32 bank, void* bd, u32 size, u32 offset) {
    return cseSendBd2Spu(bd, size, bank, offset);
}

int CseCheckDownloadStatus(int mode) {
    return cseCheckVTransStatus(mode);
}

int CseResetMasterFade() {
    return mlSysResetMasterFade();
}

int CseSetBankFade(int bank, int volume, int time) {
    return mlSysSetBankFade(bank, volume, time);
}

int CseResetBankFade(int bank) {
    return mlSysResetBankFade(bank);
}

int CseSetEffect(int core, CSE_EFFECT* effect) {
    return mlSeSetEffect(core, effect->mode, effect->depth, effect->delay, effect->feedback);
}

int CseSeStopAll() {
    return mlSeStopAll();
}

int CseSeStopBankAll(int bank) {
    return mlSeStopBankAll(bank);
}

int CseSeStopGuid(u32 guid) {
    return mlSeStopGuid(guid);
}
