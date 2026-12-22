#ifndef CSEAPI_H
#define CSEAPI_H

#include "types.h"

/* The sound library, as the game calls it */

enum { CSE_SOUND_MONO, CSE_SOUND_STEREO, CSE_SOUND_SURROUND };

typedef struct CSE_EFFECT {
    u16 mode;     /* 0x0 */
    s16 depth;    /* 0x2 */
    u8 delay;     /* 0x4 */
    u8 field_0x5; /* 0x5 */
    u8 feedback;  /* 0x6 */
} CSE_EFFECT;

#ifdef __cplusplus
extern "C" {
#endif
int CseSetupThrd(int priority);
int CseInit();
int CseExecServer();
void CseSetSoundMode(u32 mode);
int CseSetMasterVolume(int volume);
int CseRegistMemMap(void* map);
int CseChangeMemMapPage(u32 page);
int CseRegistPhd(u32 bank, void* phd);
int CseRegistTsb(int bank, void* tsb);
int CseDownloadBd(u32 bank, void* bd, u32 size, u32 offset);
int CseCheckDownloadStatus(int mode);
int CseResetMasterFade();
int CseSetBankFade(int bank, int volume, int time);
int CseResetBankFade(int bank);
int CseSetEffect(int core, CSE_EFFECT* effect);
int CseSeStopAll();
int CseSeStopBankAll(int bank);
int CseSeStopGuid(u32 guid);
#ifdef __cplusplus
}
#endif

#endif
