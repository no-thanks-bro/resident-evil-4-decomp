//@ PSMTXCopy PSMTXConcat PSMTXMultVec PSMTX44MultVec PSMTXMultVecSR PSVECNormalize PSMTXTranspose PSMTXInverse RootSumSquare3__FP6tagVec GetDistance3__FP6tagVecT0 ScaleMatrix__FPA3_fRC6tagVec EspCalcViewPos__FP6tagVecT0PA3_A3_fi
/* functions that are as a whole vector unit code (config/vector_functions.csv), and one with helpers of its own */
#include "types.h"
#include "vec.h"
extern "C" {
void PSMTXCopy(const Mtx src, Mtx dst)
{
    asm("lq $8, 0x00(%0)\n"
        "lq $9, 0x10(%0)\n"
        "lq $10, 0x20(%0)\n"
        "lq $11, 0x30(%0)\n"
        "sq $8, 0x00(%1)\n"
        "sq $9, 0x10(%1)\n"
        "sq $10, 0x20(%1)\n"
        "sq $11, 0x30(%1)"
        : : "r"(src), "r"(dst) : "$8", "$9", "$10", "$11", "memory");
}

void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab)
{
    asm("lqc2 vf20, 0x00(%0)\n"
        "lqc2 vf21, 0x10(%0)\n"
        "lqc2 vf22, 0x20(%0)\n"
        "lqc2 vf23, 0x30(%0)\n"
        "lqc2 vf24, 0x00(%1)\n"
        "lqc2 vf25, 0x10(%1)\n"
        "lqc2 vf26, 0x20(%1)\n"
        "lqc2 vf27, 0x30(%1)\n"
        "vmulax.xyzw ACC, vf20, vf24x\n"
        "vmadday.xyzw ACC, vf21, vf24y\n"
        "vmaddaz.xyzw ACC, vf22, vf24z\n"
        "vmaddw.xyzw vf28, vf23, vf24w\n"
        "vmulax.xyzw ACC, vf20, vf25x\n"
        "vmadday.xyzw ACC, vf21, vf25y\n"
        "vmaddaz.xyzw ACC, vf22, vf25z\n"
        "vmaddw.xyzw vf29, vf23, vf25w\n"
        "vmulax.xyzw ACC, vf20, vf26x\n"
        "vmadday.xyzw ACC, vf21, vf26y\n"
        "vmaddaz.xyzw ACC, vf22, vf26z\n"
        "vmaddw.xyzw vf30, vf23, vf26w\n"
        "vmulax.xyzw ACC, vf20, vf27x\n"
        "vmadday.xyzw ACC, vf21, vf27y\n"
        "vmaddaz.xyzw ACC, vf22, vf27z\n"
        "vmaddw.xyzw vf31, vf23, vf27w\n"
        "sqc2 vf28, 0x00(%2)\n"
        "sqc2 vf29, 0x10(%2)\n"
        "sqc2 vf30, 0x20(%2)\n"
        "sqc2 vf31, 0x30(%2)"
        : : "r"(a), "r"(b), "r"(ab) : "memory");
}

void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst)
{
    asm("lqc2 vf20, 0(%1)\n"
        "vmove.w vf20, vf0\n"
        "lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "lqc2 vf24, 0x30(%0)\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf25, vf24, vf20w\n"
        "sqc2 vf25, 0(%2)"
        : : "r"(m), "r"(src), "r"(dst) : "memory");
}

void PSMTX44MultVec(const Mtx m, const Vec *src, Vec *dst)
{
    asm("lqc2 vf20, 0(%1)\n"
        "vmove.w vf20, vf0\n"
        "lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "lqc2 vf24, 0x30(%0)\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf25, vf24, vf20w\n"
        "sqc2 vf25, 0(%2)"
        : : "r"(m), "r"(src), "r"(dst) : "memory");
}

void PSMTXMultVecSR(const Mtx m, const Vec *src, Vec *dst)
{
    asm("lqc2 vf20, 0(%1)\n"
        "lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "vmulax.xyz ACC, vf21, vf20x\n"
        "vmadday.xyz ACC, vf22, vf20y\n"
        "vmaddz.xyz vf24, vf23, vf20z\n"
        "vmove.w vf24, vf0\n"
        "sqc2 vf24, 0(%2)"
        : : "r"(m), "r"(src), "r"(dst) : "memory");
}

void PSVECNormalize(const Vec *src, Vec *unit)
{
    asm("lqc2 vf20, 0(%0)\n"
        "vmul.xyz vf21, vf20, vf20\n"
        "vaddy.x vf21, vf21, vf21y\n"
        "vaddz.x vf21, vf21, vf21z\n"
        "vrsqrt Q, vf0w, vf21x\n"
        "vmove.xyzw vf22, vf0\n"
        "vwaitq\n"
        "vmulq.xyz vf22, vf20, Q\n"
        "sqc2 vf22, 0(%1)"
        : : "r"(src), "r"(unit) : "memory");
}

void PSMTXTranspose(const Mtx src, Mtx xPose)
{
    asm("lq $8, 0x00(%0)\n"
        "lq $9, 0x10(%0)\n"
        "lq $10, 0x20(%0)\n"
        "lq $11, 0x30(%0)\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "pcpyud $11, $13, $15\n"
        "sq $8, 0x00(%1)\n"
        "sq $9, 0x10(%1)\n"
        "sq $10, 0x20(%1)\n"
        "sq $11, 0x30(%1)"
        : : "r"(src), "r"(xPose) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

u32 PSMTXInverse(const Mtx src, Mtx inv)
{
    asm("lq $8, 0x00(%0)\n"
        "lq $9, 0x10(%0)\n"
        "lq $10, 0x20(%0)\n"
        "lqc2 vf20, 0x30(%0)\n"
        "vmove.xyzw vf21, vf20\n"
        "vsub.xyz vf20, vf20, vf20\n"
        "vmove.xyzw vf25, vf20\n"
        "qmfc2.ni $11, vf20\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "qmtc2.ni $8, vf22\n"
        "qmtc2.ni $9, vf23\n"
        "qmtc2.ni $10, vf24\n"
        "vmulax.xyz ACC, vf22, vf21x\n"
        "vmadday.xyz ACC, vf23, vf21y\n"
        "vmaddz.xyz vf20, vf24, vf21z\n"
        "vsub.xyz vf20, vf25, vf20\n"
        "sq $8, 0x00(%1)\n"
        "sq $9, 0x10(%1)\n"
        "sq $10, 0x20(%1)\n"
        "sqc2 vf20, 0x30(%1)"
        : : "r"(src), "r"(inv) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    return 1;
}

}
f32 RootSumSquare3(Vec *v)
{
    register f32 len;
    asm("lqc2 vf20, 0(%1)\n"
        "vaddw.x vf31, vf0, vf0w\n"
        "vmul.xyz vf20, vf20, vf20\n"
        "vadday.x ACC, vf20, vf20y\n"
        "vmaddz.x vf20, vf31, vf20z\n"
        "vsqrt Q, vf20x\n"
        "vwaitq\n"
        "cfc2.ni %0, vi22"
        : "=r"(len) : "r"(v));
    return len;
}

f32 GetDistance3(Vec *a, Vec *b)
{
    register f32 dist;
    asm("lqc2 vf20, 0(%1)\n"
        "lqc2 vf21, 0(%2)\n"
        "vaddw.x vf31, vf0, vf0w\n"
        "vsub.xyz vf22, vf20, vf21\n"
        "vmul.xyz vf22, vf22, vf22\n"
        "vadday.x ACC, vf22, vf22y\n"
        "vmaddz.x vf22, vf31, vf22z\n"
        "vsqrt Q, vf22x\n"
        "vwaitq\n"
        "cfc2.ni %0, vi22"
        : "=r"(dist) : "r"(a), "r"(b));
    return dist;
}

void ScaleMatrix(Mtx m, const Vec &scale)
{
    asm("lqc2 vf28, 0(%0)\n"
        "lqc2 vf29, 0x10(%0)\n"
        "lqc2 vf30, 0x20(%0)\n"
        "lqc2 vf31, 0(%1)\n"
        "vmulx.xyz vf28, vf28, vf31x\n"
        "vmuly.xyz vf29, vf29, vf31y\n"
        "vmulz.xyz vf30, vf30, vf31z\n"
        "sqc2 vf28, 0(%0)\n"
        "sqc2 vf29, 0x10(%0)\n"
        "sqc2 vf30, 0x20(%0)"
        : : "r"(m), "r"(&scale) : "memory");
}


inline void LoadMatrix(const Mtx m) { asm("lqc2 vf21, 0x00(%0)\n lqc2 vf22, 0x10(%0)\n lqc2 vf23, 0x20(%0)\n lqc2 vf24, 0x30(%0)\n vnop" : : "r"(m)); }
inline void MultLoaded(const Vec *s, Vec *d) { asm("lqc2 vf20, 0(%0)\n vmulax.xyzw ACC, vf21, vf20x\n vmadday.xyzw ACC, vf22, vf20y\n vmaddaz.xyzw ACC, vf23, vf20z\n vmaddw.xyzw vf25, vf24, vf20w\n sqc2 vf25, 0(%1)\n vnop" : : "r"(s), "r"(d) : "memory"); }
extern "C" void *memcpy(void *, const void *, unsigned int);
void EspCalcViewPos(Vec *src, Vec *dst, Mtx *m, int n)
{
    if (m) {
        LoadMatrix(*m);
        for (int i = 0; i < n; i++) MultLoaded(&src[i], &dst[i]);
    } else memcpy(dst, src, n * sizeof(Vec));
}
