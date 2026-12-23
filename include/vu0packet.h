/* Packets for the graphics hardware: each function writes one quadword and moves the pointer on.
   The compiler has no way to join registers to 128 bits, so these are the instructions for it. */
#ifndef VU0PACKET_H
#define VU0PACKET_H

#include "types.h"
#include "vec.h"
#include "libdma.h"
#include "libgraph.h"
#include "ps2otw.h"

/* Two doublewords, the lower one first: a GIF tag, or a value and its register number. */
inline void PutQuad(u128 *&p, u64 lo, u64 hi)
{
    asm("pcpyld $8, %2, %1\n"
        "sq $8, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(lo), "r"(hi), "0"(p) : "$8", "memory");
}

/* Two doublewords at the end of the packet that is being made. */
inline void PutQuad(OTW* otw, u64 lo, u64 hi)
{
    asm("pcpyld $8, %2, %1\n"
        "sq $8, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(otw->vif1_ptr) : "r"(lo), "r"(hi), "0"(otw->vif1_ptr) : "$8", "memory");
}

/* A doubleword and two words: a DMA tag with its two VIF codes. */
inline void PutQuad(u128 *&p, u64 lo, u32 z, u32 w)
{
    asm("pextlw $8, %3, %2\n"
        "pcpyld $9, $8, %1\n"
        "sq $9, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(lo), "r"(z), "r"(w), "0"(p) : "$8", "$9", "memory");
}

/* The same at the end of the packet that is being made. */
inline void PutQuad(OTW* otw, u64 lo, u32 z, u32 w)
{
    asm("pextlw $8, %3, %2\n"
        "pcpyld $9, $8, %1\n"
        "sq $9, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(otw->vif1_ptr) : "r"(lo), "r"(z), "r"(w), "0"(otw->vif1_ptr) : "$8", "$9", "memory");
}

/* Two doublewords, stored one after the other. */
inline void AddQuad(u64*& p, u64 lo, u64 hi)
{
    asm("sd %1, 0(%0)\n"
        "sd %2, 8(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(lo), "r"(hi), "0"(p) : "memory");
}

/* A doubleword and two words, stored one after the other: a DMA tag with its two VIF codes. */
inline void AddTag(u64*& p, u64 lo, u32 z, u32 w)
{
    asm("sd %1, 0(%0)\n"
        "sw %2, 8(%0)\n"
        "sw %3, 12(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(lo), "r"(z), "r"(w), "0"(p) : "memory");
}

/* Four words, stored one after the other: VIF codes. */
inline void AddWords(u64*& p, u32 x, u32 y, u32 z, u32 w)
{
    asm("sw %1, 0(%0)\n"
        "sw %2, 4(%0)\n"
        "sw %3, 8(%0)\n"
        "sw %4, 12(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(x), "r"(y), "r"(z), "r"(w), "0"(p) : "memory");
}

/* Texture coordinates and the number of their register: two words, copied from where the numbers lie, and a doubleword.
   T is f32, or a reference for numbers that have their place already. */
template <class T>
inline void AddST(u128*& p, T s, T t, u64 reg = SCE_GS_ST)
{
    asm("lw $8, 0(%2)\n"
        "lw $9, 0(%3)\n"
        "sw $8, 0(%0)\n"
        "sw $9, 4(%0)\n"
        "sd %4, 8(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "0"(p), "r"(&s), "r"(&t), "r"(reg) : "$8", "$9", "memory");
}

/* Four words. */
inline void PutQuad(u128 *&p, u32 x, u32 y, u32 z, u32 w)
{
    asm("pextlw $8, %2, %1\n"
        "pextlw $9, %4, %3\n"
        "pcpyld $10, $9, $8\n"
        "sq $10, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(x), "r"(y), "r"(z), "r"(w), "0"(p) : "$8", "$9", "$10", "memory");
}

/* Four words, the third one a number. */
inline void PutQuadF(u128 *&p, u32 x, u32 y, f32 z, u32 w)
{
    asm("pextlw $8, %2, %1\n"
        "pextlw $9, %4, %3\n"
        "pcpyld $10, $9, $8\n"
        "sq $10, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(x), "r"(y), "r"(z), "r"(w), "0"(p) : "$8", "$9", "$10", "memory");
}

/* The same as PutQuad(OTW*, ...). */
inline void AppendQuad(OTW* otw, u64 lo, u64 hi)
{
    PutQuad(otw, lo, hi);
}

/* The same for a value whose register number is 0.
   FAKE: hi stands in the list a second time, nothing reads it there; only so the 0 gets its register before the corners do. */
inline void PutQuadZero(OTW* otw, u64 lo, u64 hi)
{
    asm("pcpyld $8, %2, %1\n"
        "sq $8, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(otw->vif1_ptr) : "r"(lo), "r"(hi), "0"(otw->vif1_ptr), "r"(hi) : "$8", "memory");
}

inline void AppendQuadZero(OTW* otw, u64 lo, u64 hi)
{
    PutQuadZero(otw, lo, hi);
}

/* With the pointer in a variable of its own while the quadword is written. */
inline void AppendQuad(OTW* otw, u64 lo, u32 z, u32 w)
{
    u128* p = otw->vif1_ptr;
    PutQuad(p, lo, z, w);
    otw->vif1_ptr = p;
}

/* Two doublewords, the same way. */
inline void WriteQuad(OTW* otw, u64 lo, u64 hi)
{
    u128* p = otw->vif1_ptr;
    PutQuad(p, lo, hi);
    otw->vif1_ptr = p;
}

/* AddST at the end of the packet: here the pointer of the OTW itself is the operand. */
inline void AppendST(OTW* otw, f32 s, f32 t, u64 reg = SCE_GS_ST)
{
    asm("lw $8, 0(%2)\n"
        "lw $9, 0(%3)\n"
        "sw $8, 0(%0)\n"
        "sw $9, 4(%0)\n"
        "sd %4, 8(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(otw->vif1_ptr) : "0"(otw->vif1_ptr), "r"(&s), "r"(&t), "r"(reg) : "$8", "$9", "memory");
}

inline void AppendQuad(OTW* otw, u32 x, u32 y, u32 z, u32 w)
{
    u128* p = otw->vif1_ptr;
    PutQuad(p, x, y, z, w);
    otw->vif1_ptr = p;
}

/* The 8 quadwords that send 16 x 16 colours: copied to the packet, with the place in the graphics synthesizer's memory
   (third quadword) and the address of the colours (last one) filled in. */
inline void PutClt(u128 *&out, u128* p, const void* clt, u32 cbp, u32 adr)
{
    asm("lq $8, 0(%1)\n"
        "lq $9, 16(%1)\n"
        "lq $10, 32(%1)\n"
        "lq $11, 112(%1)\n"
        "dsll32 $12, %2, 0\n"
        "dsll32 $13, %3, 0\n"
        "sq $8, 0(%0)\n"
        "sq $9, 16(%0)\n"
        "or $10, $10, $12\n"
        "or $11, $11, $13\n"
        "lq $8, 48(%1)\n"
        "lq $9, 64(%1)\n"
        "sq $10, 32(%0)\n"
        "sq $11, 112(%0)\n"
        "lq $12, 80(%1)\n"
        "lq $13, 96(%1)\n"
        "sq $8, 48(%0)\n"
        "sq $9, 64(%0)\n"
        "sq $12, 80(%0)\n"
        "sq $13, 96(%0)\n"
        "addiu %0, %0, 128"
        : "=&r"(out) : "r"(clt), "r"(cbp), "r"(adr), "0"(p)
        : "$8", "$9", "$10", "$11", "$12", "$13", "memory");
}

/* A matrix. */
inline void PutMatrix(u128 *&p, const Mtx m)
{
    asm("lq $8, 0x00(%1)\n"
        "lq $9, 0x10(%1)\n"
        "lq $10, 0x20(%1)\n"
        "lq $11, 0x30(%1)\n"
        "sq $8, 0x00(%0)\n"
        "sq $9, 0x10(%0)\n"
        "sq $10, 0x20(%0)\n"
        "sq $11, 0x30(%0)\n"
        "addiu %0, %0, 64"
        : "=&r"(p) : "r"(m), "0"(p) : "$8", "$9", "$10", "$11", "memory");
}

/* With the pointer in a variable of its own while the matrix is written. */
inline void AppendMatrix(OTW* otw, const Mtx m)
{
    u128* p = otw->vif1_ptr;
    PutMatrix(p, m);
    otw->vif1_ptr = p;
}

inline void AppendQuadF(OTW* otw, u32 x, u32 y, f32 z, u32 w)
{
    u128* p = otw->vif1_ptr;
    PutQuadF(p, x, y, z, w);
    otw->vif1_ptr = p;
}

/* Leaves the place for a tag whose size is not known yet. */
inline u64* BeginTag(OTW* otw)
{
    u64* tag = (u64*)otw->vif1_ptr;
    otw->vif1_ptr++;
    return tag;
}

inline void BeginTag(OTW* otw, u64*& tag)
{
    tag = (u64*)otw->vif1_ptr;
    otw->vif1_ptr++;
}

inline void AppendGifTag(OTW* otw, u32 num, u32 eop, u64 regs)
{
    AppendQuad(otw, SCE_GIF_SET_TAG(num, eop, 0, 0, 0, 1), regs);
}

/* Writes a GIF tag for everything behind it. */
inline void EndGifTag(OTW* otw, u64* tag, u32 eop, u64 regs)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)tag) >> 4;
    num -= 1;
    AddQuad(tag, SCE_GIF_SET_TAG(num, eop, 0, 0, 0, 1), regs);
}

/* A whole quadword. */
inline void PutQuad(u128 *&p, u128 q)
{
    asm("sq %1, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(q), "0"(p) : "memory");
}

inline void AppendQuad(OTW* otw, u128 q)
{
    u128* p = otw->vif1_ptr;
    PutQuad(p, q);
    otw->vif1_ptr = p;
}

/* The place where the next quadword goes. */
struct PACKET_PTR {
    u128* p;
};

/* AppendQuad() with the pointer in a PACKET_PTR. */
inline void StoreQuad(OTW* otw, u64 lo, u64 hi)
{
    PACKET_PTR next;
    next.p = otw->vif1_ptr;
    asm("pcpyld $8, %3, %2\n"
        "sq $8, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(next.p) : "0"(next.p), "r"(lo), "r"(hi) : "$8", "memory");
    otw->vif1_ptr = next.p;
}

inline void StoreQuad(OTW* otw, u64 lo, u32 z, u32 w)
{
    PACKET_PTR next;
    next.p = otw->vif1_ptr;
    asm("pextlw $8, %4, %3\n"
        "pcpyld $9, $8, %2\n"
        "sq $9, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(next.p) : "0"(next.p), "r"(lo), "r"(z), "r"(w) : "$8", "$9", "memory");
    otw->vif1_ptr = next.p;
}

inline void StoreQuad(OTW* otw, u32 x, u32 y, u32 z, u32 w)
{
    PACKET_PTR next;
    next.p = otw->vif1_ptr;
    asm("pextlw $8, %3, %2\n"
        "pextlw $9, %5, %4\n"
        "pcpyld $10, $9, $8\n"
        "sq $10, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(next.p) : "0"(next.p), "r"(x), "r"(y), "r"(z), "r"(w) : "$8", "$9", "$10", "memory");
    otw->vif1_ptr = next.p;
}

inline void StoreQuadF(OTW* otw, u32 x, u32 y, f32 z, f32 w)
{
    PACKET_PTR next;
    next.p = otw->vif1_ptr;
    asm("pextlw $8, %3, %2\n"
        "pextlw $9, %5, %4\n"
        "pcpyld $10, $9, $8\n"
        "sq $10, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(next.p) : "0"(next.p), "r"(x), "r"(y), "r"(z), "r"(w) : "$8", "$9", "$10", "memory");
    otw->vif1_ptr = next.p;
}

inline void StoreQuad(OTW* otw, u128 v)
{
    PACKET_PTR next;
    next.p = otw->vif1_ptr;
    asm("sq %2, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(next.p) : "0"(next.p), "r"(v) : "memory");
    otw->vif1_ptr = next.p;
}

inline void StoreMatrix(OTW* otw, const Mtx m)
{
    PACKET_PTR next;
    next.p = otw->vif1_ptr;
    PutMatrix(next.p, m);
    otw->vif1_ptr = next.p;
}

/* Leaves the place for num quadwords that are written later. */
inline void Reserve(OTW* otw, u128*& p, u32 num)
{
    p = otw->vif1_ptr;
    otw->vif1_ptr += num;
}

#endif
