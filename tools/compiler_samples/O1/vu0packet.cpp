//@ filter07_init__8FILTER07P3OTW func_0012CFB0__FRP9TEXHeaderP3OTW@main:0x12cfb0 InsEND__3OTW
#include "vu0packet.h"
class OTW { public: u32 p0[3]; u128 *ptr; void InsEND(); };
void OTW::InsEND()
{
    PutQuad(ptr, 0x70000019, 0, 0);
    for (int i = 0; i < 24; i++) PutQuad(ptr, 0);
    PutQuad(ptr, 0, 0, 0, 0x06000000);
}
class FILTER07 { void filter07_init(OTW *); };
void FILTER07::filter07_init(OTW *otw)
{
    PutQuad(otw->ptr, 0x1310000e0, 0x4f);
    PutQuad(otw->ptr, 0x30000, 0x48);
}
struct TEXHeader { u8 p[0x28]; u64 tex0; };
class PS2TEX { public: static u32 tex_nose; static void DivBuild(TEXHeader *&, OTW *, u8, u32); };
void func_0012CFB0(TEXHeader *&tex, OTW *otw)
{
    PS2TEX::DivBuild(tex, otw, 1, PS2TEX::tex_nose);
    u64 zero = 0;
    PutQuad(otw->ptr, 0x10000002, 0x11000000, 0x50000002);
    PutQuad(otw->ptr, 0x1000000000008001, 0xe);
    PutQuad(otw->ptr, zero, 0x7f);
    PutQuad(otw->ptr, 0x10000004, 0x13000000, 0x50000004);
    PutQuad(otw->ptr, 0x1000000000008003, 0xe);
    PutQuad(otw->ptr, 0x3f0003f00, 0x8);
    PutQuad(otw->ptr, zero, 0x3f);
    PutQuad(otw->ptr, tex->tex0, 6);
}
