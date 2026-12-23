//@ setNumber__7MessageUiUsUi
#include "sample.h"
class Message { public: u8 pad[0xa4]; u32 num[2]; int keta[2]; u32 n2[2]; int k2[2]; void setNumber(u32, u16, u32); };
void Message::setNumber(u32 n, u16 k, u32 i)
{
    if (i < 2) {
        num[i] = n2[i] = n;
        if (k == 0) {
            while (n) { n /= 10; k++; }
        }
        keta[i] = 1;
        for (s16 j = 1; j < k; j++) keta[i] *= 10;
        k2[i] = keta[i];
    }
}
