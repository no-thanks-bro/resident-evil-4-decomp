#ifndef EALMIDSEQ_H
#define EALMIDSEQ_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int ealMidSeqInit(int priority);
int ealMidSeqPlay(int seq_no, u8* data);
int ealMidSeqStop(int seq_no);
int ealMidSeqSetSongVol(u32 seq_no, u32 vol);
int ealMidSeqSetSongPan(u32 seq_no, u32 pan);
int ealMidSeqSetTrackVol(u32 seq_no, u32 track_no, u32 vol);
#ifdef __cplusplus
}
#endif

#endif
