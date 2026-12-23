/* InsCLT and InsCLTNonTexture (ps2otw): MATCH in a try, 34 of 34 and 79 of 79 instructions, 452 bytes, with the asm helper PutClt below.
   NOT in the build and not in tools/check_rules.py: the helper has ordinary instructions (dsll32, or, addiu) and needs the user's yes.
   What it is: the 8 quadwords of `clt_packet` copied behind the packet, two values put in, the packet pointer moved on: 21 instructions,
   `lq` x4, `dsll32` x2, `sq` x2, `or` x2, `lq` x2, `sq` x2, `lq` x2, `sq` x4, `addiu 0x80`, the same in both functions on the same registers $t0-$t5.
   Why it was asm in the original: `or` changes the lower half of $t2 and $t3 while their upper half still holds the quadword from `lq`, and
   `sq` writes both back. The compiler does not mix 64 and 128 bits like that; the block's registers and order are the same in both functions.
   The `&` in "=&r"(out) and the four locals in front are needed (without `&` one `daddu` is missing).
   The helper goes to include/vu0packet.h, the functions to src/ps2otw.cpp in place of their INCLUDE_ASM lines. */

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

/* Sends the colours of a picture. */
void OTW::InsCLT(const TEXHeader* tex)
{
    u128* p = vif1_ptr;
    const void* clt = clt_packet;
    u32 cbp = (u32)(tex->tex0 >> 37) & 0x3FFF;
    u32 adr = (u32)tex->field_0x24;

    PutClt(vif1_ptr, p, clt, cbp, adr);
}

/* Sends other colours in place of the picture's own; a picture of 8 bits whose first 16 colours have little green keeps its own. */
void OTW::InsCLTNonTexture(const TEXHeader* tex, int type)
{
    const u8* col = (const u8*)tex->field_0x24;
    u32 sum = 0;
    u32 ofs;
    int i;

    switch (type) {
    case 4:
        if (tex->field_0x04 == 8) {
            for (i = 0; i < 8; i++) {
                sum += col[1];
                col += 4;
            }
            col += 32;
            for (i = 0; i < 8; i++) {
                sum += col[1];
                col += 4;
            }
            if (sum < 0x400) {
                InsCLT(tex);
                return;
            }
            ofs = 0x810;
        } else {
            ofs = 0x410;
        }
        break;
    case 2:
        ofs = 0x410;
        break;
    default:
        ofs = 0x10;
        break;
    }

    u128* p = vif1_ptr;
    const void* clt = clt_packet;
    u32 cbp = (u32)(tex->tex0 >> 37) & 0x3FFF;
    u32 adr = (u32)DataAdr(pG->field_0x50, 18) + ofs;

    PutClt(vif1_ptr, p, clt, cbp, adr);
}
