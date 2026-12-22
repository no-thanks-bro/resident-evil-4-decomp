/* draw_laser (static, main 0x291540; name ours): best 84.89% [code] +daddu -lw with this text, all operations there.
   What is settled: the locals and the stack, the macro that takes the pointer out of the OTW and puts it back for each quadword,
   0 (PRIM) and 1 (RGBAQ) in variables that are set before Open (s1, s2 live over GetBlendMode).
   What is left: after GetBlendMode the game loads otw->vif1_ptr again, ours keeps the pointer of the 4th quadword in s0; the game has
   ztest in s3 where ours has it in s0, so there one more value lives over the call, and the pointer gets no register.
   With an inline function instead of the macro the lw is there and everything up to GetBlendMode is equal, but
   the order after it is not (74.56%).
   Tried: type of ztest, its place, set macros, constants as int / in the call, blend mode in a variable.
   Next idea: Esp18 or the other line effects with the same packet; what the value is that lives over GetBlendMode. */
#define PUT(o, a...) { u128* p = (o)->vif1_ptr; PutQuad(p, a); (o)->vif1_ptr = p; }

static void draw_laser(tagVec* start, tagVec* end, Mtx view, u32 color, float range, cEsp* esp)
{
    Vec line[2];
    Vec dir;
    int vtx[2][4];
    Mtx mat;
    Vec side;
    u8 r = color >> 16;
    u8 g = color >> 8;
    u8 b = color;
    u8 a = 0xFF;
    float len, rate;
    int ztest;
    OTW* otw;

    line[0] = *start;
    line[1] = *end;
    PSVECSubtract(end, start, &dir);
    len = PSVECMag(&dir);
    if (len > range) {
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, range);
        PSVECAdd(start, &dir, &line[1]);
        len = range;
    }
    rate = 1.0f - len / range;
    CameraCurrentProjection();
    PSMTXCopy(view, mat);
    if (!EspCalcVertex2D(vtx, line, &mat, 2)) {
        return;
    }
    side.x = -(float)(((vtx[1][1] & 0xFFFF) >> 4) - ((vtx[0][1] & 0xFFFF) >> 4));
    side.y = ((vtx[1][0] & 0xFFFF) >> 4) - ((vtx[0][0] & 0xFFFF) >> 4);
    side.z = 0.0f;
    ztest = (color >> 24) == 0xFE ? 1 : 2;
    if (side.x != 0.0f || side.y != 0.0f) {
        VECNormalize(&side, &side);
    }
    side.x *= 8.0f;
    side.y *= 8.0f;
    u64 prim = 0;
    u64 rgbaq = 1;
    otw = &esp->otw;
    otw->Open();
    PUT(otw, 0x10000000, 0, 0x11000000)
    PUT(otw, 0x1000000B, 0, 0x5000000B)
    PUT(otw, 0x100000000000800A, 0xE)
    PUT(otw, 0x1100D | (u64)ztest << 17, 0x47)
    PUT(otw, GetBlendMode(esp->blend), 0x42)
    PUT(otw, 0x4C, prim)
    PUT(otw, 0xFF00000000080070, 0x4C)
    PUT(otw, (u64)r | (u64)g << 8 | (u64)b << 16 | (u64)a << 24 | (u64)0x3F800000 << 32, rgbaq)
    PUT(otw, (u64)(u16)(vtx[0][0] + (int)side.x) | (u64)(u16)(vtx[0][1] + (int)side.y) << 16 | (u64)vtx[0][2] << 32, 0xD)
    PUT(otw, (u64)(u16)(vtx[0][0] - (int)side.x) | (u64)(u16)(vtx[0][1] - (int)side.y) << 16 | (u64)vtx[0][2] << 32, 0xD)
    PUT(otw, (u64)(u8)(r * rate) | (u64)(u8)(g * rate) << 8 | (u64)(u8)(b * rate) << 16 | (u64)(u8)(a * rate) << 24 | (u64)0x3F800000 << 32, rgbaq)
    PUT(otw, (u64)(u16)(vtx[1][0] + (int)side.x) | (u64)(u16)(vtx[1][1] + (int)side.y) << 16 | (u64)vtx[1][2] << 32, 5)
    PUT(otw, (u64)(u16)(vtx[1][0] - (int)side.x) | (u64)(u16)(vtx[1][1] - (int)side.y) << 16 | (u64)vtx[1][2] << 32, 5)
    otw->Close();
}
