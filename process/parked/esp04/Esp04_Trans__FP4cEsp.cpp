/* Esp04_Trans__FP4cEsp, main:0x286728, 1876 bytes: 98.29% (469 of 469 instructions, same operations) as it stands, and a full MATCH when the
   helper AppendST of vu0packet.h names its operands in another order: "0"(otw->vif1_ptr), "r"(&s), "r"(&t), "r"(reg), so the register number
   last (the six instructions stay the same: lw 0(%2), lw 0(%3), sw, sw, sd %4, addiu). Reason: in the loop both the number 2 and the address of s
   have lost their register and are loaded again for the asm; the compiler does that in the order of the operands, and the game has
   the address in $a0 and the 2 in $a1. Tested: with that order in AddST and AppendST all 12 units that use them match as before.
   The text of the helper is fixed in tools/check_rules.py, so the change needs a yes from the main session and the user.
   Tried in place of it, without gain: the register number as a variable at five places, AddST on the member, on references, a pointer to the OTW.
   What the other places needed: `y += h;` for `y = bottom;`, `inv_w` behind EspTexSet(), `left = x;` behind the first test of the loop. */
/* more includes: "ps2otw.h" "vu0packet.h" */
/* Writes a DMA tag for everything behind it, if there is something, and ends the packet. */
static inline void EndDmaTag(OTW* otw, u64* tag, u64 adr)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)tag) / 16 - 1;
    if (num) {
        AddTag(tag, DMA_TAG(num, 1) | adr, VIF_FLUSHE, VIF_DIRECT(num));
        otw->Close();
    }
}


void Esp04_Trans(cEsp* esp)
{
    ESP04_WORK* wk = &((cEsp04*)esp)->work;
    _GXColor color;
    float px[2], py[2];
    float s[2], t[2];
    cAnm* anm;
    int num_x, num_y;

    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (!esp->ColorSet(color)) {
        return;
    }

    int w = (int)esp->width;
    int h = (int)esp->height;
    float s0 = 0.0f;
    float size = 1.0f;
    s16 x, y;
    if (wk->repeat & 1) {
        num_x = 512 / w + 2;
        x = (int)esp->pos.x;
        if (w) {
            while (x > 0) {
                x -= w;
            }
        }
    } else {
        num_x = 1;
        x = (int)esp->pos.x;
    }
    if (wk->repeat & 2) {
        num_y = 448 / h + 2;
        y = (int)esp->pos.y;
        if (h) {
            while (y > 0) {
                y -= h;
            }
        }
    } else {
        num_y = 1;
        y = (int)esp->pos.y;
    }
    h = (int)(h * (4.0f / 3.0f));
    y = (int)((y - 224) * (4.0f / 3.0f)) + 224;
    int num = 0;

    EspTexSet(esp->tex_id, esp->anm_no, esp);
    float inv_w = size / w;
    esp->otw.Open();
    u64* dma_tag = BeginTag(&esp->otw);
    u64* gif_tag = BeginTag(&esp->otw);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), SCE_GS_RGBAQ);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    float inv_h = size / h;
    for (int j = 0; j < num_y; j++) {
        int bottom = y + h;

        if (bottom < 0 || y > 448) {
            y += h;
            continue;
        }
        s16 left = x;
        py[0] = y + 1824;
        py[1] = bottom + 1824;
        t[0] = s0;
        t[1] = s0 + size;
        if (py[0] < 0.0f) {
            t[0] = s0 - py[0] * inv_h;
            py[0] = 0.0f;
        } else if (py[1] > 4095.0f) {
            t[1] = t[1] - py[1] * inv_h;
            py[1] = 4095.0f;
        }
        for (int i = 0; i < num_x; i++) {
            int right = left + w;

            if (right < 0 || left > 512) {
                left = right;
                continue;
            }
            px[0] = left + 1792;
            px[1] = right + 1792;
            s[0] = s0;
            s[1] = s0 + size;
            if (px[0] < 0.0f) {
                s[0] = s0 - px[0] * inv_w;
                px[0] = 0.0f;
            } else if (px[1] > 4095.0f) {
                s[1] = s[1] - px[1] * inv_w;
                px[1] = 4095.0f;
            }
            num++;
            AppendST(&esp->otw, s[0], t[0]);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u32)px[0] << 4, (u32)py[0] << 4, 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(&esp->otw, s[1], t[1]);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u32)px[1] << 4, (u32)py[1] << 4, 0xFFFFFF), SCE_GS_XYZ2);
            left = right;
        }
        y += h;
    }
    if (num > 0) {
        u64 adr = 0;
        EndGifTag(&esp->otw, gif_tag, 1, 0xE);
        EndDmaTag(&esp->otw, dma_tag, adr);
    }
}
