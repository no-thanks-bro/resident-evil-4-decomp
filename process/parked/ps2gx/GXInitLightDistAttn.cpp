/* GXInitLightDistAttn: best 53.33%, class code.
   Tried: order of k0, k1, k2 = 0 (chain or statements), both forms of the products.
   Next: `nop; nop` in front of a division: the game has none in case 1 and 3, so numerator and denominator are statements of their own or the division stands inside a longer one. Read the three cases again from the asm. */
void GXInitLightDistAttn(_GXLightObj* light, f32 dist, f32 brightness, int func)
{
    f32 k0;
    f32 k1;
    f32 k2;

    if (!(brightness > 0.0f && brightness < 1.0f) || dist <= 0.0f || func == 0 || func > 3) {
        light->k0 = 1.0f;
        light->k1 = 0.0f;
        light->k2 = 0.0f;
        return;
    }
    k0 = k1 = k2 = 0.0f;
    switch (func) {
    case 0:
        break;
    case 1:
        k0 = 1.0f;
        k1 = (1.0f - brightness) / (brightness * dist);
        break;
    case 2:
        k0 = 1.0f;
        k1 = (1.0f - brightness) * 0.5f / (brightness * dist);
        k2 = (1.0f - brightness) * 0.5f / (dist * (brightness * dist));
        break;
    case 3:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = (1.0f - brightness) / (brightness * dist * dist);
        break;
    }
    light->k0 = k0;
    light->k1 = k1;
    light->k2 = k2;
}
