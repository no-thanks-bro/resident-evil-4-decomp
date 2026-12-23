#ifndef FLAG_H
#define FLAG_H

#include "types.h"

/* Flags are numbered from the highest bit of the first word. */
inline void Flg_on(u32* flg, u32 no) { flg[no >> 5] |= 0x80000000 >> (no & 31); }
inline void Flg_off(u32* flg, u32 no) { flg[no >> 5] &= ~(0x80000000 >> (no & 31)); }
inline void Flg_rev(u32* flg, u32 no) { flg[no >> 5] ^= 0x80000000 >> (no & 31); }
inline u32 Flg_ck(const u32* flg, u32 no) { return flg[no >> 5] & (0x80000000 >> (no & 31)); }
inline void Flg_set(u32* flg, u32 bits) { *flg = bits; }

#endif
