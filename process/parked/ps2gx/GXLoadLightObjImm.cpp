/* GXLoadLightObjImm: best 80.65%, class flow.
   Tried: loop as while / for / a variable for the bit; body in the loop (11%); members through a pointer or ps2gl.light[i].
   Next: The rest of the body is right. The game does not turn the loop around: test (beql, found), test 0x100 (return), i++, back to the first test with one `1 << i` in the delay slot. Try the search as an inline function that returns the number, or goto. */
void GXLoadLightObjImm(_GXLightObj* light, u32 id)
{
    u32 i = 0;

    while ((1 << i) != id) {
        if ((1 << i) == 0x100) {
            return;
        }
        i++;
    }
    PS2LIGHT* p = &ps2gl.light[i];
    p->pos[0] = light->pos[0];
    p->pos[1] = light->pos[1];
    p->pos[2] = light->pos[2];
    p->a0 = light->a0;
    if (PS2VIF1::current_type >= MPGTYPE_PARA1S && PS2VIF1::current_type <= MPGTYPE_SPECULAR_PARA2S) {
        p->color[0] = light->color[0] * p->a0;
        p->color[1] = light->color[1] * p->a0;
        p->color[2] = light->color[2] * p->a0;
    } else {
        p->color[0] = light->color[0];
        p->color[1] = light->color[1];
        p->color[2] = light->color[2];
    }
    p->dir[0] = light->dir[0];
    p->dir[1] = light->dir[1];
    p->dir[2] = light->dir[2];
    p->a1 = light->a1;
    p->k2 = light->k2;
    p->k1 = light->k1;
    p->k0 = light->k0;
    p->a2 = light->a2;
}
