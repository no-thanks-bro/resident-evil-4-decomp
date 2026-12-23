#ifndef ET_H
#define ET_H

#include "types.h"

struct ETS_DATA;

/* The effect data of model N is number EFF_ET00 + N; the others belong to parts of doors. */
enum { EFF_ET00 = 0x58, EFF_OBM2B = 0xCD, EFF_OBM4C = 0xCF };

int EtXX_init(u32, ETS_DATA*, void**, u8, char*, char*, char*, u32);
int Et00_init(u32, ETS_DATA*, void**, u8);
int Et07_init(u32, ETS_DATA*, void**, u8);
int Et1d_init(u32, ETS_DATA*, void**, u8);
int Et25_init(u32, ETS_DATA*, void**, u8);
int Et29_init(u32, ETS_DATA*, void**, u8);
int Et2c_init(u32, ETS_DATA*, void**, u8);
int Et35_init(u32, ETS_DATA*, void**, u8);
int Et36_init(u32, ETS_DATA*, void**, u8);
int Et44_init(u32, ETS_DATA*, void**, u8);
int Et48_init(u32, ETS_DATA*, void**, u8);
int Et4a_init(u32, ETS_DATA*, void**, u8);
int Et50_init(u32, ETS_DATA*, void**, u8);
int Et51_init(u32, ETS_DATA*, void**, u8);
int Et52_init(u32, ETS_DATA*, void**, u8);
int Et53_init(u32, ETS_DATA*, void**, u8);
int Et54_init(u32, ETS_DATA*, void**, u8);
int Et55_init(u32, ETS_DATA*, void**, u8);
int Et56_init(u32, ETS_DATA*, void**, u8);
int Et57_init(u32, ETS_DATA*, void**, u8);
int Et58_init(u32, ETS_DATA*, void**, u8);
int Et5a_init(u32, ETS_DATA*, void**, u8);
int Et5b_init(u32, ETS_DATA*, void**, u8);
int Et5c_init(u32, ETS_DATA*, void**, u8);
int Et5d_init(u32, ETS_DATA*, void**, u8);
int Et5e_init(u32, ETS_DATA*, void**, u8);
int Et5f_init(u32, ETS_DATA*, void**, u8);
int Et60_init(u32, ETS_DATA*, void**, u8);
int Et64_init(u32, ETS_DATA*, void**, u8);
int Et65_init(u32, ETS_DATA*, void**, u8);

#endif
