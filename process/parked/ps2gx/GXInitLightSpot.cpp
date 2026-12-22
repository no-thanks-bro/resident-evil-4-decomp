/* GXInitLightSpot: best 49.62%, class regs / code.
   Tried: order of a0, a1, a2 = 0, a common variable for the reciprocal.
   Next: The same as GXInitLightDistAttn; the switch has a case 0 (table of 7). The first constants match. */
void GXInitLightSpot(_GXLightObj* light, f32 cutoff, int func)
{
    f32 a0;
    f32 a1;
    f32 a2;
    f32 d;

    if (!(cutoff > 0.0f && cutoff <= 90.0f) || func == 0 || func > 6) {
        light->a0 = 1.0f;
        light->a1 = 0.0f;
        light->a2 = 0.0f;
        return;
    }
    f32 cr = Vu0Cosf(cutoff * 0.017453293f);
    a0 = 0.0f;
    a1 = 0.0f;
    a2 = 0.0f;
    switch (func) {
    case 0:
        break;
    case 1:
        a0 = cr * -1000.0f;
        a1 = 1000.0f;
        a2 = 0.0f;
        break;
    case 2:
        a1 = 1.0f / (1.0f - cr);
        a0 = -cr * a1;
        a2 = 0.0f;
        break;
    case 3:
        a2 = 1.0f / (1.0f - cr);
        a0 = 0.0f;
        a1 = -cr * a2;
        break;
    case 4:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = d * ((cr - 2.0f) * cr);
        a1 = d * 2.0f;
        a2 = -d;
        break;
    case 5:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a2 = d * -4.0f;
        a0 = a2 * cr;
        a1 = d * ((cr + 1.0f) * 4.0f);
        break;
    case 6:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = 1.0f - cr * (cr * 2.0f) * d;
        a1 = cr * 4.0f * d;
        a2 = d * -2.0f;
        break;
    }
    light->a0 = a0;
    light->a1 = a1;
    light->a2 = a2;
}
