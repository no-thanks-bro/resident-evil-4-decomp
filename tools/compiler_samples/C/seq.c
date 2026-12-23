//@ ealMidSeqStop ealMidSeqPlay CreateGuid ealMidSeqSetSongVol
#include "sample.h"
typedef struct { int st; int no; u8 pad[8]; void *a; void *b; u8 p2[0x135-0x18]; u8 vol; u8 p3[2]; } SEQ;
extern SEQ D_004583E0[];
int ealMidSeqStop(int no)
{
    SEQ *s = &D_004583E0[no];
    DIntr();
    if (s->st == 1) { func_00299D38(no); s->st = 0; }
    EIntr();
    return 0;
}
int ealMidSeqPlay(int no, void *p)
{
    int r = 0; SEQ *s = &D_004583E0[no];
    DIntr();
    if (s->st == 1) ealMidSeqStop(no);
    func_00299AB0(s);
    s->no = no; s->a = p; s->b = p;
    if (r >= 0) { r = func_00299B88(s); if (r >= 0) { r = func_00299CB8(s); if (r >= 0) { s->st = 1; goto end; } } }
    __assert("D:/ps2/Bio4/cselib/src/al/ealMidSeq.c", 299, "false");
end:
    EIntr();
    return r;
}
static u32 guid = 1;
u32 CreateGuid(void) { u32 r; DIntr(); r = guid++; if (r == 0) r = guid++; EIntr(); return r; }
typedef struct { u32 mask; u8 p[15]; u8 vol; u8 p2[12]; } PRM;
int ealMidSeqSetSongVol(u32 no, u32 vol)
{
    PRM prm; int i;
    memset(&prm, 0, 32);
    if (!(no < 4)) __assert("D:/ps2/Bio4/cselib/src/al/ealMidSeq.c", 346, "seq_no<MAX_SEQ_WORK");
    if (!(vol < 128)) __assert("D:/ps2/Bio4/cselib/src/al/ealMidSeq.c", 347, "vol<128");
    D_004583E0[no].vol = vol;
    prm.mask = 0x1000; prm.vol = vol;
    for (i = 0; i < 16; i++) mlSeChgID(0xffffffff, (i | 0x80) | (no << 4), 0xffffffff, &prm);
    return 0;
}
