/* The data of ps2_dealtim2: with this in place of INCLUDE_DATA the unit's own data are byte-identical. It cannot land alone, because INCLUDE_DATA
   also covers 0x3c0b60 to 0x3c0bb0 behind it, which are not this unit's: "bad_alloc" | "bad_alloc" "vector" | "bad_alloc" | "bad_alloc", so four
   objects between ps2_dealtim2 and ps2gx, and only ps2_dma and ps2global are known. Both would include new.h; two more are files of which only these
   texts are left (as cstring, but without a leftover in the code). Give them their lines in config/sections.csv, then take INCLUDE_DATA out.
   - The class FILTER moves out of filter.h into a header of its own (filter_base.h: everything in front of ADJUSTSCREEN, without vector.h; filter.h
     includes it), and ps2_dealtim2 includes only that: the game has no "vector" there.
   - There is no 0x70 at +0x30: it is the last letter of the path.
   - 27bd0080 behind BuildTexThermo (the frame of reserve() of a vector) was still missing at the last look. */
u32 VIF1_DMA_REQ = 0;
int DISP_ID = 0;
int DISP_SWAP_REQ = 0;
u8 PS2TEX::tex_flip = 0;
f32 g_zmin = 0.0f;
f32 g_zmax = 524288.0f;

/* Room for a picture file.
   GUESS: the game removed this function; known is only that it uses the name of this file. */
void* tim2_alloc(u32 size)
{
    return mem_alloc(size, "D:/ps2/Bio4/Prog/ps2_dealtim2.cpp", __LINE__, true, 13, 16);
}
