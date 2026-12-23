/* getKeyFF__FUiiiPfT3 (80 bytes, 20 instructions): MATCH in a try with the helper below. The helper is of ordinary instructions, so it
   waits for the decision of the main session. Until then nothing of this goes into src/, include/ or tools/check_rules.py.

   What it does: it reads four floats that lie on any address (two of each of two keys) and stores them.
   Why the game's programmers wrote it in assembly themselves:
   1. The compiler reads such a word with `lwl` first and `lwr` second. In the main file 136 places are so; the only four with `lwr`
      first are the four of this function.
   2. The four values are in $t0, $t1, $t2, $t3, and `tangent`, which comes in $t0, is copied to $v1 in front of it: the block has
      fixed registers and names them as destroyed, as the other helpers do ($8, $9, ...).
   3. All four loads stand before all four stores, in the order of the block, and the slot of `jr $ra` is empty.
   Forms in plain C++ that were compiled: 126, the best 13%. Packed members and packed structures of f32, u32, s32, u16, structures of
   bytes, unions with a packed member, types with aligned(1), a packed structure for the whole key; each as a copy of the structure, over
   locals, as a member and through a cast, in two orders; __builtin_memcpy; byte by byte as in getKeyFS. None reads with `lwr` first.

   Only getKeyFF would use it. Its exact text: */

/* The numbers of two keys: value and second tangent of the first, value and first tangent of the second. They lie on any address. */
inline void ReadKeys(const u8* a, const u8* b, f32* value, f32* tangent)
{
    asm("lwr $8, 0(%0)\n"
        "lwl $8, 3(%0)\n"
        "lwr $10, 8(%0)\n"
        "lwl $10, 11(%0)\n"
        "lwr $9, 0(%1)\n"
        "lwl $9, 3(%1)\n"
        "lwr $11, 4(%1)\n"
        "lwl $11, 7(%1)\n"
        "sw $8, 0(%2)\n"
        "sw $9, 4(%2)\n"
        "sw $10, 0(%3)\n"
        "sw $11, 4(%3)"
        : : "r"(a), "r"(b), "r"(value), "r"(tangent) : "$8", "$9", "$10", "$11", "memory");
}

static void getKeyFF(u32 key, int from, int to, f32* value, f32* tangent)
{
    u8* a = (u8*)(from * 12 + key);
    u8* b = (u8*)(to * 12 + key);

    ReadKeys(a, b, value, tangent);
}
