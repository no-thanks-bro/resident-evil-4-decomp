/* Best 83.7 % (regs): all 49 instructions in place, only x0 and x3 have each other's register ($f10 / $f9).
   Tried: about 1,500 orders of the declarations, of the subtractions of the second half, and of the comparisons.
   Next idea: x0 with fewer uses or a longer life (area[0].x read again somewhere, a Vec for the second half). */

int HitCheckPoint4(Vec* p, Vec* area)
{
    f32 z0 = area[0].z;
    f32 x0 = area[0].x;
    f32 px = p->x - x0;
    f32 pz = p->z - z0;
    f32 x1 = area[1].x - x0;
    f32 z1 = area[1].z - z0;
    f32 x3 = area[3].x - x0;
    f32 z3 = area[3].z - z0;
    f32 x2, z2;

    if (x1 * pz > z1 * px || x3 * pz < z3 * px) {
        return 0;
    }
    x2 = area[2].x - x0;
    z2 = area[2].z - z0;
    px -= x2;
    pz -= z2;
    x1 -= x2;
    z1 -= z2;
    x3 -= x2;
    z3 -= z2;
    if (x1 * pz < z1 * px || x3 * pz > z3 * px) {
        return 0;
    }
    return 1;
}
