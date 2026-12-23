/* The matrices of the parts of a model, for the vector unit of the PS2. */
#ifndef VU0MODEL_H
#define VU0MODEL_H

#include "types.h"
#include "model.h"
#include "vec.h"

/* older = old; old = now */
inline void ShiftVec(Vec &older, Vec &old, const Vec &now)
{
    asm("lqc2 vf28, 0(%1)\n"
        "lqc2 vf29, 0(%2)\n"
        "sqc2 vf28, 0(%0)\n"
        "sqc2 vf29, 0(%1)"
        : : "r"(&older), "r"(&old), "r"(&now) : "memory");
}

/* ab = a * t + b * (1 - t) */
inline void LerpVec(const Vec *a, const Vec *b, Vec *ab, register f32 t)
{
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %2\n"
        "qmtc2.ni %3, vf22\n"
        "vsubx.w vf23, vf0, vf22x\n"
        "vmulax.xyz ACC, vf20, vf22x\n"
        "vmaddw.xyz vf20, vf21, vf23w\n"
        "sqc2 vf20, %0"
        : "=m"(*ab) : "m"(*a), "m"(*b), "r"(t));
}

/* The world matrix of a part is made in the registers of the vector unit, by the functions below, one after the other:
   vf1-vf4 the matrix of the parent, vf5-vf8 that of the part in its parent, vf9-vf11 the axes of the result,
   vf13 the scale of the parent, vf15 the own one, vf16 the position in the world, vf31 cosine (x) and sine (y). */
inline void LoadPartsMatrix(const Mtx parent, const Mtx local, const Vec &parent_scale, const Vec &scale, Vec &world)
{
    asm("lqc2 vf1, 0(%0)\n"
        "lqc2 vf2, 0x10(%0)\n"
        "lqc2 vf3, 0x20(%0)\n"
        "lqc2 vf4, %5\n"
        "lqc2 vf5, 0(%1)\n"
        "lqc2 vf6, 0x10(%1)\n"
        "lqc2 vf7, 0x20(%1)\n"
        "lqc2 vf8, 0x30(%1)\n"
        "lqc2 vf13, 0(%2)\n"
        "lqc2 vf15, 0(%3)\n"
        "vmulax.xyzw ACC, vf1, vf8x\n"
        "vmadday.xyzw ACC, vf2, vf8y\n"
        "vmaddaz.xyzw ACC, vf3, vf8z\n"
        "vmaddw.xyzw vf16, vf4, vf0w"
        : : "r"(parent), "r"(local), "r"(&parent_scale), "r"(&scale), "r"(&world),
          "m"(*(const Vec*)parent[3]) : "memory");
}

inline void ConcatPartsMatrix(Mtx m)
{
    asm("vmulax.xyzw ACC, vf1, vf5x\n"
        "vmadday.xyzw ACC, vf2, vf5y\n"
        "vmaddaz.xyzw ACC, vf3, vf5z\n"
        "vmaddw.xyzw vf9, vf4, vf5w\n"
        "vmulax.xyzw ACC, vf1, vf6x\n"
        "vmadday.xyzw ACC, vf2, vf6y\n"
        "vmaddaz.xyzw ACC, vf3, vf6z\n"
        "vmaddw.xyzw vf10, vf4, vf6w\n"
        "vmulax.xyzw ACC, vf1, vf7x\n"
        "vmadday.xyzw ACC, vf2, vf7y\n"
        "vmaddaz.xyzw ACC, vf3, vf7z\n"
        "vmaddw.xyzw vf11, vf4, vf7w"
        : : "r"(m) : "memory");
}

/* For a parent whose scale is not the same on all axes: without the scale first, then with it again. */
inline void ConcatPartsMatrixScale(Mtx m, const Vec &inverse)
{
    asm("lqc2 vf22, %1\n"
        "vmove.w vf16, vf0\n"
        "vmulx.xyzw vf18, vf1, vf22x\n"
        "vmuly.xyzw vf19, vf2, vf22y\n"
        "vmulz.xyzw vf20, vf3, vf22z\n"
        "vmulw.xyzw vf21, vf4, vf0w\n"
        "vmulax.xyzw ACC, vf18, vf5x\n"
        "vmadday.xyzw ACC, vf19, vf5y\n"
        "vmaddaz.xyzw ACC, vf20, vf5z\n"
        "vmaddw.xyzw vf9, vf21, vf5w\n"
        "vmulax.xyzw ACC, vf18, vf6x\n"
        "vmadday.xyzw ACC, vf19, vf6y\n"
        "vmaddaz.xyzw ACC, vf20, vf6z\n"
        "vmaddw.xyzw vf10, vf21, vf6w\n"
        "vmulax.xyzw ACC, vf18, vf7x\n"
        "vmadday.xyzw ACC, vf19, vf7y\n"
        "vmaddaz.xyzw ACC, vf20, vf7z\n"
        "vmaddw.xyzw vf11, vf21, vf7w\n"
        "vmulx.xyzw vf9, vf9, vf13x\n"
        "vmuly.xyzw vf10, vf10, vf13y\n"
        "vmulz.xyzw vf11, vf11, vf13z"
        : : "r"(m), "m"(inverse) : "memory");
}

/* 1 + c.w x^2 + c.z x^4 + c.y x^6 + c.x x^8 */
inline f32 PartsCosSeries(f32 x, const tagVec &c)
{
    register f32 r;
    asm volatile("mfc1 $8, %1\n"
        "qmtc2.ni $8, vf22\n"
        "vaddw.x vf20, vf0, vf0w\n"
        "vmul.x vf22, vf22, vf22\n"
        "lqc2 vf21, %2\n"
        "vmulx.xyzw vf23, vf21, vf22x\n"
        "vaddw.x vf20, vf20, vf23w\n"
        "vmulx.xyz vf23, vf23, vf22x\n"
        "vaddz.x vf20, vf20, vf23z\n"
        "vmulx.xy vf23, vf23, vf22x\n"
        "vaddy.x vf20, vf20, vf23y\n"
        "vmulx.x vf23, vf23, vf22x\n"
        "vaddx.x vf20, vf20, vf23x\n"
        "qmfc2.ni $8, vf20\n"
        "mtc1 $8, %0"
        : "=&f"(r) : "f"(x), "m"(c) : "$8");
    return r;
}

inline void SetPartsCos(f32 c)
{
    asm("mfc1 $8, %0\n"
        "qmtc2.ni $8, vf31"
        : : "f"(c) : "$8");
}

/* The sine of x, a series as in Vu0Sinf */
inline void SetPartsSin(f32 x, const tagVec &c)
{
    asm("mfc1 $8, %0\n"
        "qmtc2.ni $8, vf22\n"
        "lqc2 vf21, %1\n"
        "vmr32.w vf22, vf22\n"
        "vaddx.x vf20, vf0, vf22x\n"
        "vmul.x vf22, vf22, vf22\n"
        "vmulx.yzw vf20, vf20, vf0x\n"
        "vmulw.xyzw vf23, vf21, vf22w\n"
        "vmulx.xyzw vf23, vf23, vf22x\n"
        "vmulx.xyz vf23, vf23, vf22x\n"
        "vaddw.x vf20, vf20, vf23w\n"
        "vmulx.xy vf23, vf23, vf22x\n"
        "vaddz.x vf20, vf20, vf23z\n"
        "vmulx.x vf23, vf23, vf22x\n"
        "vaddy.x vf20, vf20, vf23y\n"
        "vaddx.x vf20, vf20, vf23x\n"
        "vaddx.y vf31, vf0, vf20x"
        : : "f"(x), "m"(c) : "$8");
}

/* Turns the axes y and z about x */
inline void TurnAxesYZ(Mtx m)
{
    asm("vmulax.xyzw ACC, vf10, vf31x\n"
        "vmaddy.xyzw vf22, vf11, vf31y\n"
        "vmulax.xyzw ACC, vf11, vf31x\n"
        "vmsuby.xyzw vf23, vf10, vf31y\n"
        "vmove.xyzw vf10, vf22\n"
        "vmove.xyzw vf11, vf23"
        : : "r"(m) : "memory");
}

/* Turns the axes x and y about z */
inline void TurnAxesXY(Mtx m)
{
    asm("vmulax.xyzw ACC, vf9, vf31x\n"
        "vmaddy.xyzw vf22, vf10, vf31y\n"
        "vmulax.xyzw ACC, vf10, vf31x\n"
        "vmsuby.xyzw vf23, vf9, vf31y\n"
        "vmove.xyzw vf9, vf22\n"
        "vmove.xyzw vf10, vf23"
        : : "r"(m) : "memory");
}

inline void RotPartsMatrix(const Mtx rot)
{
    asm("lqc2 vf18, 0(%0)\n"
        "lqc2 vf19, 0x10(%0)\n"
        "lqc2 vf20, 0x20(%0)\n"
        "lqc2 vf21, 0x30(%0)\n"
        "vmulax.xyzw ACC, vf18, vf9x\n"
        "vmadday.xyzw ACC, vf19, vf9y\n"
        "vmaddaz.xyzw ACC, vf20, vf9z\n"
        "vmaddw.xyzw vf9, vf21, vf9w\n"
        "vmulax.xyzw ACC, vf18, vf10x\n"
        "vmadday.xyzw ACC, vf19, vf10y\n"
        "vmaddaz.xyzw ACC, vf20, vf10z\n"
        "vmaddw.xyzw vf10, vf21, vf10w\n"
        "vmulax.xyzw ACC, vf18, vf11x\n"
        "vmadday.xyzw ACC, vf19, vf11y\n"
        "vmaddaz.xyzw ACC, vf20, vf11z\n"
        "vmaddw.xyzw vf11, vf21, vf11w"
        : : "r"(rot) : "memory");
}

inline void StorePartsMatrix(Mtx m, Vec &world, Vec &scale)
{
    asm("vmove.xyzw vf12, vf16\n"
        "vmul.xyz vf14, vf13, vf15\n"
        "sqc2 vf9, 0(%0)\n"
        "sqc2 vf10, 0x10(%0)\n"
        "sqc2 vf11, 0x20(%0)\n"
        "sqc2 vf12, 0x30(%0)\n"
        "sqc2 vf16, 0(%1)\n"
        "sqc2 vf14, 0(%2)"
        : : "r"(m), "r"(&world), "r"(&scale) : "memory");
}

/* v.xyz *= scale.w */
inline void ScaleByW(Vec &v, const Vec &scale)
{
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %0\n"
        "vmulw.xyz vf21, vf21, vf20w\n"
        "sqc2 vf21, %0"
        : : "m"(v), "m"(scale) : "memory");
}

/* The matrix of the camera stays in vf28-vf31 for ConcatViewMatrix */
inline void LoadViewMatrix(const Mtx view)
{
    asm("lqc2 vf28, 0(%0)\n"
        "lqc2 vf29, 0x10(%0)\n"
        "lqc2 vf30, 0x20(%0)\n"
        "lqc2 vf31, 0x30(%0)"
        : : "r"(view));
}

/* out = view * world * base; base has only its diagonal and the position */
inline void ConcatViewMatrix(const Mtx world, const Mtx base, Mtx out)
{
    asm("lqc2 vf20, 0(%0)\n"
        "lqc2 vf21, 0x10(%0)\n"
        "lqc2 vf22, 0x20(%0)\n"
        "lqc2 vf23, 0x30(%0)\n"
        "lqc2 vf24, 0(%1)\n"
        "lqc2 vf25, 0x10(%1)\n"
        "lqc2 vf26, 0x20(%1)\n"
        "lqc2 vf27, 0x30(%1)\n"
        "vmulx.xyzw vf24, vf20, vf24x\n"
        "vmuly.xyzw vf25, vf21, vf25y\n"
        "vmulz.xyzw vf26, vf22, vf26z\n"
        "vmulax.xyzw ACC, vf20, vf27x\n"
        "vmadday.xyzw ACC, vf21, vf27y\n"
        "vmaddaz.xyzw ACC, vf22, vf27z\n"
        "vmaddw.xyzw vf27, vf23, vf27w\n"
        "vmulax.xyzw ACC, vf28, vf24x\n"
        "vmadday.xyzw ACC, vf29, vf24y\n"
        "vmaddaz.xyzw ACC, vf30, vf24z\n"
        "vmaddw.xyzw vf24, vf31, vf24w\n"
        "vmulax.xyzw ACC, vf28, vf25x\n"
        "vmadday.xyzw ACC, vf29, vf25y\n"
        "vmaddaz.xyzw ACC, vf30, vf25z\n"
        "vmaddw.xyzw vf25, vf31, vf25w\n"
        "vmulax.xyzw ACC, vf28, vf26x\n"
        "vmadday.xyzw ACC, vf29, vf26y\n"
        "vmaddaz.xyzw ACC, vf30, vf26z\n"
        "vmaddw.xyzw vf26, vf31, vf26w\n"
        "vmulax.xyzw ACC, vf28, vf27x\n"
        "vmadday.xyzw ACC, vf29, vf27y\n"
        "vmaddaz.xyzw ACC, vf30, vf27z\n"
        "vmaddw.xyzw vf27, vf31, vf27w\n"
        "sqc2 vf24, 0(%2)\n"
        "sqc2 vf25, 0x10(%2)\n"
        "sqc2 vf26, 0x20(%2)\n"
        "sqc2 vf27, 0x30(%2)"
        : : "r"(world), "r"(base), "r"(out) : "memory");
}

/* Keeps angle, place and size of a part. */
inline void SavePoseM(cParts* p)
{
    asm("lq $8, %3\n"
        "lq $9, %4\n"
        "lq $10, %5\n"
        "sq $8, %0\n"
        "sq $9, %1\n"
        "sq $10, %2"
        : "=m"(p->field_0x220), "=m"(p->field_0x210), "=m"(p->field_0x230) : "m"(p->ang), "m"(p->pos), "m"(p->sca) : "$8", "$9", "$10");
}

/* Sets angle, place and size of a part to zero, to be added up again. */
inline void ClearPose(cParts* p)
{
    asm("sq $0, %0\n"
        "sq $0, %1\n"
        "sq $0, %2"
        : "=m"(p->ang), "=m"(p->pos), "=m"(p->sca));
}

/* Adds the angle, place and size that SavePoseM kept. */
inline void AddPose(cParts* p)
{
    asm("lqc2 vf20, %3\n"
        "lqc2 vf21, %4\n"
        "lqc2 vf22, %5\n"
        "lqc2 vf23, %0\n"
        "lqc2 vf24, %1\n"
        "lqc2 vf25, %2\n"
        "vadd.xyzw vf26, vf20, vf23\n"
        "vadd.xyzw vf27, vf21, vf24\n"
        "vadd.xyzw vf28, vf22, vf25\n"
        "sqc2 vf26, %0\n"
        "sqc2 vf27, %1\n"
        "sqc2 vf28, %2"
        : "=m"(p->ang), "=m"(p->pos), "=m"(p->sca) : "m"(p->field_0x220), "m"(p->field_0x210), "m"(p->field_0x230));
}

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

/* Adds view * world * base, times rate, to a matrix. */
inline void AddWeightMatrix(const Mtx view, const Mtx world, const Mtx base, f32 rate, Mtx out)
{
    asm("lqc2 vf20, 0(%1)\n"
        "lqc2 vf22, 0(%0)\n"
        "lqc2 vf23, 0x10(%0)\n"
        "lqc2 vf24, 0x20(%0)\n"
        "lqc2 vf25, 0x30(%0)\n"
        "lqc2 vf21, 0x10(%1)\n"
        "vmulax.xyzw ACC, vf22, vf20x\n"
        "vmadday.xyzw ACC, vf23, vf20y\n"
        "vmaddaz.xyzw ACC, vf24, vf20z\n"
        "vmaddw.xyzw vf26, vf25, vf20w\n"
        "lqc2 vf20, 0x20(%1)\n"
        "vmulax.xyzw ACC, vf22, vf21x\n"
        "vmadday.xyzw ACC, vf23, vf21y\n"
        "vmaddaz.xyzw ACC, vf24, vf21z\n"
        "vmaddw.xyzw vf27, vf25, vf21w\n"
        "lqc2 vf21, 0x30(%1)\n"
        "vmulax.xyzw ACC, vf22, vf20x\n"
        "vmadday.xyzw ACC, vf23, vf20y\n"
        "vmaddaz.xyzw ACC, vf24, vf20z\n"
        "vmaddw.xyzw vf28, vf25, vf20w\n"
        "lqc2 vf20, 0(%2)\n"
        "vmulax.xyzw ACC, vf22, vf21x\n"
        "vmadday.xyzw ACC, vf23, vf21y\n"
        "vmaddaz.xyzw ACC, vf24, vf21z\n"
        "vmaddw.xyzw vf29, vf25, vf21w\n"
        "lqc2 vf21, 0x10(%2)\n"
        "vmulax.xyzw ACC, vf26, vf20x\n"
        "vmadday.xyzw ACC, vf27, vf20y\n"
        "vmaddaz.xyzw ACC, vf28, vf20z\n"
        "vmaddw.xyzw vf22, vf29, vf20w\n"
        "lqc2 vf20, 0x20(%2)\n"
        "vmulax.xyzw ACC, vf26, vf21x\n"
        "vmadday.xyzw ACC, vf27, vf21y\n"
        "vmaddaz.xyzw ACC, vf28, vf21z\n"
        "vmaddw.xyzw vf23, vf29, vf21w\n"
        "lqc2 vf21, 0x30(%2)\n"
        "vmulax.xyzw ACC, vf26, vf20x\n"
        "vmadday.xyzw ACC, vf27, vf20y\n"
        "vmaddaz.xyzw ACC, vf28, vf20z\n"
        "vmaddw.xyzw vf24, vf29, vf20w\n"
        "mfc1 $8, %3\n"
        "vmulax.xyzw ACC, vf26, vf21x\n"
        "vmadday.xyzw ACC, vf27, vf21y\n"
        "vmaddaz.xyzw ACC, vf28, vf21z\n"
        "vmaddw.xyzw vf25, vf29, vf21w\n"
        "qmtc2.ni $8, vf20\n"
        "vmulx.xyzw vf22, vf22, vf20x\n"
        "vmulx.xyzw vf23, vf23, vf20x\n"
        "vmulx.xyzw vf24, vf24, vf20x\n"
        "vmulx.xyzw vf25, vf25, vf20x\n"
        "lqc2 vf26, 0(%4)\n"
        "lqc2 vf27, 0x10(%4)\n"
        "lqc2 vf28, 0x20(%4)\n"
        "lqc2 vf29, 0x30(%4)\n"
        "vadd.xyzw vf26, vf26, vf22\n"
        "vadd.xyzw vf27, vf27, vf23\n"
        "vadd.xyzw vf28, vf28, vf24\n"
        "vadd.xyzw vf29, vf29, vf25\n"
        "sqc2 vf26, 0(%4)\n"
        "sqc2 vf27, 0x10(%4)\n"
        "sqc2 vf28, 0x20(%4)\n"
        "sqc2 vf29, 0x30(%4)"
        : : "r"(view), "r"(world), "r"(base), "f"(rate), "r"(out) : "$8", "memory");
}

/* The four matrices of a model go to the program of the vector unit that joins them, and it starts; the program leaves the result in vf17-vf24. */
inline void ClipModel(const Mtx world, const Mtx base, const Mtx clip, const Mtx view)
{
    asm("lqc2 vf1, 0(%0)\n"
        "lqc2 vf2, 0x10(%0)\n"
        "lqc2 vf3, 0x20(%0)\n"
        "lqc2 vf4, 0x30(%0)\n"
        "lqc2 vf5, 0(%1)\n"
        "lqc2 vf6, 0x10(%1)\n"
        "lqc2 vf7, 0x20(%1)\n"
        "lqc2 vf8, 0x30(%1)\n"
        "lqc2 vf9, 0(%2)\n"
        "lqc2 vf10, 0x10(%2)\n"
        "lqc2 vf11, 0x20(%2)\n"
        "lqc2 vf12, 0x30(%2)\n"
        "lqc2 vf13, 0(%3)\n"
        "lqc2 vf14, 0x10(%3)\n"
        "lqc2 vf15, 0x20(%3)\n"
        "lqc2 vf16, 0x30(%3)\n"
        "vcallms 0"
        : : "r"(world), "r"(base), "r"(clip), "r"(view));
}

/* The result of ClipModel(). */
inline void StoreClip(u128* p)
{
    asm("sqc2 vf17, 0(%0)\n"
        "sqc2 vf18, 0x10(%0)\n"
        "sqc2 vf19, 0x20(%0)\n"
        "sqc2 vf20, 0x30(%0)\n"
        "sqc2 vf21, 0x40(%0)\n"
        "sqc2 vf22, 0x50(%0)\n"
        "sqc2 vf23, 0x60(%0)\n"
        "sqc2 vf24, 0x70(%0)"
        : : "r"(p) : "memory");
}

#endif
