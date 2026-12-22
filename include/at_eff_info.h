#ifndef AT_EFF_INFO_H
#define AT_EFF_INFO_H

#include "types.h"

class AtEffInfo {
public:
    int getWepEff(u8, u32&, u32&) const;
};

#endif
