/* 85.9%, 86.1% with `v.y = 480.0f / Screen.h * v.y;`. The late load is solved by the compiler copy; what is left is only the
   registers of the constants: the game has pi $f2, 180 $f3, 640 $f4, 0.5 $f5, 480 $f6; this form has 180 $f2,
   640 $f3, 480 $f4, pi $f6. With pi as first factor (`3.14159265f * fovy * 0.5f / 180.0f`): 0.5 and 480 are exchanged.
   Tried: about 1100 forms (order of the five statements, `*=` against `=`, order of the factors, x and y themselves
   changed, half in steps, 0.5f against / 2.0f). Also 324 forms with the angle in seven kinds of
   inline functions: none better. The game has a new line in front of the `div.s` by 180 (two nops). */
/* The direction in the world to a point of the screen. */
void CamPos2ScrnVec(float x, float y, Vec& v)
{
    float half = pG->camera.fovy * 0.5f * 3.14159265f / 180.0f;

    v.x = -(x - Screen.w * 0.5f);
    v.y = y - Screen.h * 0.5f;
    v.x = v.x * (640.0f / Screen.w);
    v.y = v.y * (480.0f / Screen.h);
    v.z = -(Vu0Cosf(half) * 240.0f / Vu0Sinf(half));
    PSMTXMultVecSR(pG->camera.mtx, &v, &v);
}
