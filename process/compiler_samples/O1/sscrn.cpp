//@ func_00001F80@sscrn:0x1f80
#include "sample.h"
extern "C" int func_00001F80(u16 id)
{
    if (id >= 0xac && id <= 0xb7) return id - 0xab;
    if (id >= 0x48 && id <= 0x50) return id - 0x3b;
    if (id >= 0xf4 && id <= 0xfd) return id - 0xde;
    if (id >= 0x106 && id <= 0x10a) return id - 0xe8;
    return 0;
}
