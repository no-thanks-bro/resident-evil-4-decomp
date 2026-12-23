/* InsertPacketSCR__FP6cModel: 89.7%, 388 of 388 instructions, "other registers at 40 places"; of these about 35 only because the frame is 0x160,
   not 0x140. Two things are left:
   1. The mask 0x0FFFFFFF of DmaTag is spilled into a place for 8 bytes at 0x80, in the game into 4 bytes at 0x74.
      - `int adr` with (u64)(adr & mask) << 32 (as here): the loop's constants and all its registers are right, but the compiler widens the `and`, so
        the mask counts as 64 bits.
      - `u32 adr`, all fields: frame right, 388 instructions, but the zero extension costs one instruction more for each of the two tags with an
        address, and with 224 instead of 222 instructions in the loop other constants are taken out of it (68.8%).
      - `u32 adr` without spr (or with it inside the upper word): frame and most registers right, the two `or x, zero` missing (386, 89.7%).
      So: `u32 adr` and two instructions less in the loop, or a sign extension that does not widen the mask.
      Compiled together: 65 forms of DmaTag, 12 of the loop's body (next, pkt, adr as u32, while, one MSCAL with ?:, ModelBuffer).
   2. `lbu v0, 0x11F; lui v1, 5; xori v0; movn a2, v1, v0` for `test`: ours has v0 and v1 the other way round. 7 forms tried, no difference.
   Settled:
   - the place for the clip data is a reference, Reserve(&otw, clip, 8), not a function that returns it: this was the cause of the exchanged
     registers behind it.
   - what loop.c takes out of the loop. A constant goes out when T * life >= instructions of the loop; T begins at 64 and falls by 3 for each
     one taken out, and there are two passes. The game needs 222 / 201 instructions (`-dL`, "real insns"): 0x8005 out, 0x3F in. This text has them.
   - ps2gl.field_0x270 is read through a small inline function (the copy of `this` is the one instruction that was missing); probably a member.
   - AddQuad with the pointer in a local, asm on a reference to it, always called with &model->otw.
   - &model->otw is made anew behind vcallms: no "memory" in ClipModel.
   - zbuf: a union with bit fields, set in both arms; every plain form becomes movz, the game has a bne.
   - `gl` in front of Open() gives s0 as in the game; without it `model` gets s0. The real reason is not known.
   InsertPacketSCRThermo is the same function with
   PS2TEX::BuildTexThermo(tex, &model->otw, tex1, mip, poly->field_0x00 & 4 ? 4 : 2) for BuildTex. */
struct GsZbuf { u64 ZBP : 9; u64 pad09 : 15; u64 PSM : 8; u64 ZMSK : 1; u64 pad33 : 31; };
union ZBUF_REG { u64 value; GsZbuf bits; };
struct POLY_PACKET {
    u16 next;      /* 0x0: where its second part is */
    u8 two;        /* 0x2: it has a second part */
    u8 num;        /* 0x3: how many matrices */
    u8 matrix[1];  /* 0x4: their numbers */
};
inline void ClipModel(const Mtx world, const Mtx base, const Mtx clip, const Mtx view)
{
    asm("lqc2 vf1, 0(%0)\n lqc2 vf2, 0x10(%0)\n lqc2 vf3, 0x20(%0)\n lqc2 vf4, 0x30(%0)\n"
        "lqc2 vf5, 0(%1)\n lqc2 vf6, 0x10(%1)\n lqc2 vf7, 0x20(%1)\n lqc2 vf8, 0x30(%1)\n"
        "lqc2 vf9, 0(%2)\n lqc2 vf10, 0x10(%2)\n lqc2 vf11, 0x20(%2)\n lqc2 vf12, 0x30(%2)\n"
        "lqc2 vf13, 0(%3)\n lqc2 vf14, 0x10(%3)\n lqc2 vf15, 0x20(%3)\n lqc2 vf16, 0x30(%3)\n"
        "vcallms 0"
        : : "r"(world), "r"(base), "r"(clip), "r"(view));
}
inline void StoreClip(u128* p)
{
    asm("sqc2 vf17, 0(%0)\n sqc2 vf18, 0x10(%0)\n sqc2 vf19, 0x20(%0)\n sqc2 vf20, 0x30(%0)\n"
        "sqc2 vf21, 0x40(%0)\n sqc2 vf22, 0x50(%0)\n sqc2 vf23, 0x60(%0)\n sqc2 vf24, 0x70(%0)"
        : : "r"(p) : "memory");
}
inline void Reserve(OTW* otw, u128*& p, u32 num) { p = otw->vif1_ptr; otw->vif1_ptr += num; }
inline void AddQuad(OTW* otw, u64 lo, u64 hi)
{
    u128* p = otw->vif1_ptr; u128*& q = p;
    asm("pcpyld $8, %2, %1\n"
        "sq $8, 0(%0)\n" "addiu %0, %0, 16"
        : "=&r"(q) : "r"(lo), "r"(hi), "0"(q) : "$8", "memory");
    otw->vif1_ptr = p;
}
inline void AddQuad(OTW* otw, u64 lo, u32 z, u32 w)
{
    u128* p = otw->vif1_ptr; u128*& q = p;
    asm("pextlw $8, %3, %2\n"
        "pcpyld $9, $8, %1\n"
        "sq $9, 0(%0)\n" "addiu %0, %0, 16"
        : "=&r"(q) : "r"(lo), "r"(z), "r"(w), "0"(q) : "$8", "$9", "memory");
    otw->vif1_ptr = p;
}
inline void AddQuad(OTW* otw, u32 x, u32 y, u32 z, u32 w)
{
    u128* p = otw->vif1_ptr; u128*& q = p;
    asm("pextlw $8, %2, %1\n"
        "pextlw $9, %4, %3\n"
        "pcpyld $10, $9, $8\n"
        "sq $10, 0(%0)\n" "addiu %0, %0, 16"
        : "=&r"(q) : "r"(x), "r"(y), "r"(z), "r"(w), "0"(q) : "$8", "$9", "$10", "memory");
    otw->vif1_ptr = p;
}
inline void AddQuad(OTW* otw, u128 v)
{
    u128* p = otw->vif1_ptr;
    u128*& q = p;
    asm("sq %1, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(q) : "r"(v), "0"(q) : "memory");
    otw->vif1_ptr = p;
}
inline void AddQuadF4(OTW* otw, u32 x, u32 y, f32 z, f32 w)
{
    u128* p = otw->vif1_ptr;
    u128*& q = p;
    asm("pextlw $8, %2, %1\n"
        "pextlw $9, %4, %3\n"
        "pcpyld $10, $9, $8\n"
        "sq $10, 0(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(q) : "r"(x), "r"(y), "r"(z), "r"(w), "0"(q) : "$8", "$9", "$10", "memory");
    otw->vif1_ptr = p;
}
#define VIF_UNPACK(num, adr) (0x6C000000 | ((num) << 16) | (adr))
inline u8 ModelBuffer(PS2GLOBAL* p) { return p->field_0x270; }
inline void Flip(PS2GLOBAL* p) { p->field_0x270 ^= 1; }
inline u64 DmaTag(u32 qwc, u32 id, int adr, u32 pce = 0, u32 irq = 0, u32 spr = 0) { return (u64)qwc | ((u64)pce << 26) | ((u64)id << 28) | ((u64)irq << 31) | ((u64)(adr & 0x0FFFFFFF) << 32) | ((u64)spr << 63); }
static inline void SetDrawEnv(OTW* otw, u64 zbuf, u64 frame, u64 test, u64 alpha, u64 tex1, u64 tex0, u64 miptbp1)
{
    AddQuad(otw, DmaTag(12, 1, 0), VIF_FLUSH, VIF_DIRECT(5));
    AddQuad(otw, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    AddQuad(otw, 0, SCE_GS_NOP);
    AddQuad(otw, zbuf, SCE_GS_ZBUF_1);
    AddQuad(otw, frame, SCE_GS_FRAME_1);
    AddQuad(otw, test, SCE_GS_TEST_1);
    AddQuad(otw, 0, 0, VIF_FLUSHA, VIF_DIRECT(6));
    AddQuad(otw, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
    AddQuad(otw, 0, SCE_GS_TEXFLUSH);
    AddQuad(otw, alpha, SCE_GS_ALPHA_1);
    AddQuad(otw, tex1, SCE_GS_TEX1_1);
    AddQuad(otw, tex0, SCE_GS_TEX0_1);
    AddQuad(otw, miptbp1, SCE_GS_MIPTBP1_1);
}
void InsertPacketSCR(cModel* model)
{
    cModelInfo* info = model->model_info;
    Vec amb = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vec mat = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 scale = calc_src_col(amb, mat, model);
    if (scale == 0.0f) {
        return;
    }
    uv_animate(info);
    ZBUF_REG zb;
    if (model->field_0x154 == 1) { zb.value = 0; zb.bits.ZBP = 0xE0; zb.bits.PSM = SCE_GS_PSMZ24; zb.bits.ZMSK = 1; } else { zb.value = 0; zb.bits.ZBP = 0xE0; zb.bits.PSM = SCE_GS_PSMZ24; zb.bits.ZMSK = 0; }
    u64 zbuf = zb.value;
    u64 test = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2);
    if (model->field_0x11f != 0xFF) {
        test = SCE_GS_SET_TEST(1, 6, 0x40, 0, 0, 0, 1, 2);
    }
    PS2GLOBAL& gl = ps2gl;
    model->otw.Open();
    if (ModelBuffer(&gl)) {
        AddQuad(&model->otw, DmaTag(11, 1, 0), 0x01000404, VIF_UNPACK(11, 0x2E3));
    } else {
        AddQuad(&model->otw, DmaTag(11, 1, 0), 0x01000404, VIF_UNPACK(11, 0x298));
    }
    f32 rate = model->field_0x15c_b[1] == 0 ? 1.0f : 0.0f;
    AddQuadF4(&model->otw, *(u32*)&info->tex_anm.u, *(u32*)&info->tex_anm.v, scale, rate);
    AddQuad(&model->otw, *(u128*)&amb);
    AddQuad(&model->otw, *(u128*)&mat);
    cParts* parts = model->getPartsPtr(0);
    ClipModel(parts->field_0x10, parts->field_0x120, ps2gl.view_proj, ps2gl.view_clip);
    u128* clip; Reserve(&model->otw, clip, 8);
    cModelData* data = info->model_data;
    cPolyHeader* poly = (cPolyHeader*)info->field_0x20;
    u64 tex1 = 0;
    bool mip = false;
    for (u32 i = 0; i < info->field_0x28; i++) {
        TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
        if (info->blend_flag & 0x4) {
            TexBlend(poly, info, tex);
            mip = true;
            tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
        } else {
            PS2TEX::BuildTex(tex, &model->otw, tex1, mip);
        }
        POLY_PACKET* pkt = (POLY_PACKET*)((u32)data + poly->num);
        u32 next = (u32)pkt + pkt->next;
        AddQuad(&model->otw, DmaTag(0, 5, ((u32)pkt + 0x10)), 0);
        SetDrawEnv(&model->otw, zbuf, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
        if (ModelBuffer(&ps2gl)) {
            AddQuad(&model->otw, DmaTag(0, 1, 0), 0, VIF_MSCAL(24));
        } else {
            AddQuad(&model->otw, DmaTag(0, 1, 0), 0, VIF_MSCAL(20));
        }
        if (pkt->two) {
            AddQuad(&model->otw, DmaTag(0, 5, next), 0);
        }
        poly++;
    }
    StoreClip(clip);
    model->otw.Close();
    Flip(&ps2gl);
}
