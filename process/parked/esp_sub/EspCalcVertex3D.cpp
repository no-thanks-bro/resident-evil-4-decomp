/* EspCalcVertex3D: MATCH with the helper below, which needs the user's yes: it holds ordinary instructions beside those of the vector unit
   (`addiu, add, and, addi` x4, `bnez` x2). The helper belongs in include/vu0esp.h. Checked with tools/try.py; plain C++ around the
   vector block cannot give it: the loop counts down with `addi` in $t2, a register of the block, and leaves it in the middle with `bnez; nop; vnop`. */
/* The same with their places in the picture, which are divided by the depth too. Points: divided by their depth, in 1/16 of a pixel. Stops at the first one that lies beside the
   screen and returns the sides it is beyond. */
inline u32 ScreenPoints(const Vec *view, Vec *st, int (*scr)[4], int num, const Mtx clip, const Mtx proj)
{
    register u32 flags;
    asm("lqc2 vf21, 0x00(%8)\n"
        "lqc2 vf22, 0x10(%8)\n"
        "lqc2 vf23, 0x20(%8)\n"
        "lqc2 vf24, 0x30(%8)\n"
        "lqc2 vf25, 0x00(%9)\n"
        "lqc2 vf26, 0x10(%9)\n"
        "lqc2 vf27, 0x20(%9)\n"
        "lqc2 vf28, 0x30(%9)\n"
        "addiu $9, $0, 0x3F\n"
        "add $10, $0, %4\n"
        "0:\n"
        "lqc2 vf20, 0(%1)\n"
        "lqc2 vf29, 0(%2)\n"
        "vmulax.xyzw ACC, vf25, vf20x\n"
        "vmadday.xyzw ACC, vf26, vf20y\n"
        "vmaddaz.xyzw ACC, vf27, vf20z\n"
        "vmaddw.xyzw vf30, vf28, vf20w\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf31, vf24, vf20w\n"
        "vdiv Q, vf0w, vf30w\n"
        "vclipw.xyz vf31, vf31w\n"
        "vwaitq\n"
        "vmulq.xyzw vf30, vf30, Q\n"
        "vmulq.xyzw vf29, vf29, Q\n"
        "vftoi4.xyzw vf30, vf30\n"
        "cfc2.ni $8, vi18\n"
        "and %0, $9, $8\n"
        "sqc2 vf30, 0(%3)\n"
        "sqc2 vf29, 0(%2)\n"
        "addi %1, %1, 0x10\n"
        "addi %3, %3, 0x10\n"
        "addi %2, %2, 0x10\n"
        "bnez %0, 1f\n"
        "vnop\n"
        "addi $10, $10, -1\n"
        "bnez $10, 0b\n"
        "vnop\n"
        "1:"
        : "=&r"(flags), "=r"(view), "=r"(st), "=r"(scr) : "r"(num), "1"(view), "2"(st), "3"(scr), "r"(clip), "r"(proj) : "$8", "$9", "$10", "memory");
    return flags;
}

int EspCalcVertex3D(int (*scr)[4], tagVec* poly, tagVec* st, float ((*m)[4])[4], int num)
{
    Vec view[4];

    if (num > 4) {
        num = 4;
    }
    EspCalcViewPos(poly, view, m, num);
    return ScreenPoints(view, (Vec*)st, scr, num, ps2gl.clip, ps2gl.proj) == 0;
}
