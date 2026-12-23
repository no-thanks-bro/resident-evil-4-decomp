/* Packets for the graphics hardware: each function writes one quadword and moves the pointer on.
   The compiler has no way to join registers to 128 bits, so these are the instructions for it. */
#ifndef VU0PACKET_H
#define VU0PACKET_H

#include "types.h"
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

/* A whole quadword. */
inline void PutQuad(u128 *&p, u128 q)
{
    asm("sq %1, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(q), "0"(p) : "memory");
}

#endif
