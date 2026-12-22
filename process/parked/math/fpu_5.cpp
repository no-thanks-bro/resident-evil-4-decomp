/* Five functions of math, every one a MATCH in src/math.cpp with these helpers. Not in src/ because tools/check_rules.py
   does not allow ordinary instructions in asm. When it does: put the helpers into vu0math.h (this ABSF replaces the one
   there), and the functions in the place of their INCLUDE_ASM lines. */

/* ---- include/vu0math.h. LIMIT_ANGLE__Ff and ABSF__Ff are functions of their own in em40; both match there at -O0 */
/* The angle that is the same direction, from -pi to pi. */
inline f32 LIMIT_ANGLE(register f32 ang)
{
    f32 inv_pi = 0.3183098732f;
    f32 pi = 3.1415926535f;
    register f32 ret;
    asm volatile("lwc1 $f6, 0(%2)\n"
        "mfc1 $8, %1\n"
        "slt $8, $0, $8\n"
        "mul.s $f7, %1, $f6\n"
        "cvt.w.s $f8, $f7\n"
        "lwc1 $f6, 0(%3)\n"
        "mfc1 $9, $f8\n"
        "addi $10, $0, -2\n"
        "add $9, $9, $8\n"
        "and $9, $9, $10\n"
        "mtc1 $9, $f8\n"
        "cvt.s.w $f7, $f8\n"
        "mul.s $f8, $f7, $f6\n"
        "sub.s %0, %1, $f8"
        : "=&f"(ret) : "f"(ang), "r"(&inv_pi), "r"(&pi) : "$8", "$9", "$10", "$f6", "$f7", "$f8");
    return ret;
}

inline f32 ABSF(register f32 x)
{
    asm volatile("abs.s %0, %1" : "=&f"(x) : "f"(x));
    return x;
}

/* sqrt without the test for a negative number that the compiler adds */
inline f32 FpuSqrt(f32 x)
{
    register f32 r;
    asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* ---- src/math.cpp */
void VecRadLimit(f32* ang)
{
    ang[0] = LIMIT_ANGLE(ang[0]);
    ang[1] = LIMIT_ANGLE(ang[1]);
    ang[2] = LIMIT_ANGLE(ang[2]);
}

f32 MtxNNLUDecomposition(int n, f32* a, int* row)
{
    int i, j, k;
    int pivot = 0;
    f32 det, max, v;

    for (i = 0; i < n; i++) {
        row[i] = i;
    }
    det = 1.0f;
    for (k = 0; k < n; k++) {
        max = -1.0f;
        for (i = k; i < n; i++) {
            v = ABSF(a[row[i] * n + k]);
            if (v > max) {
                max = v;
                pivot = i;
            }
        }
        if (pivot != k) {
            j = row[pivot];
            row[pivot] = row[k];
            row[k] = j;
            det = -det;
        }
        max = a[row[k] * n + k];
        det *= max;
        if (max == 0.0f) {
            fprintf(stderr, "Error: Can't calc Inverse Matrix !\n");
            return 0.0f;
        }
        for (i = k + 1; i < n; i++) {
            v = a[row[i] * n + k] /= max;
            for (j = k + 1; j < n; j++) {
                a[row[i] * n + j] -= v * a[row[k] * n + j];
            }
        }
    }
    return det;
}

f32 SQRTF(f32 x)
{
    if (x == 0.0f) {
        return 0.0f;
    }
    return FpuSqrt(x);
}

f32 SINF(f32 x)
{
    return Vu0Sinf(LIMIT_ANGLE(x));
}

f32 COSF(f32 x)
{
    return Vu0Sinf(LIMIT_ANGLE(x + PI / 2));
}
