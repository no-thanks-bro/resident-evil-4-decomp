/* getKeySS: 94.12% [regs]: key is copied to t2 in the game, to t1 in ours; nothing else differs.
   Where it comes from (.greg dump): key is wanted by the four multiply-and-add patterns (from * 6 + key), so the allocator first
   puts it in LO; reload throws it out ("Spilling reg 65") and retry_global_alloc gives it the first free register: t1 ("Register
   116 now in 9"). For t2 something must keep t1 away at that moment (another variable that had t1 in the first round and
   conflicts with key, or t1 as a spill register) and leave no instruction. All four sums must stay multiply-and-add patterns.
   A copy that reload_cse finds equal to a lower register and flow2 deletes would do that. Not proven, no such form found.
   Tried, about 200,000 forms compiled (process/notes/mass_forms.py: 400 in 3 seconds): types of the parameters and of the result, a
   sixth parameter, pointers, structs, references, unions, inlines, a switch, goto, the size as a variable, increments, all orders
   of the statements, random walks with tools/cppforms.py and its odd steps; every range of statements standing twice (joined at the end)
   in one half or in both, with 6 to 12 conditions.
   key does go to t2 when: from and to are u8 or u16 (88.9%: `andi`, and `to` sits in t1); a range of the aligned half after the pointers stands
   twice under a test of `to` (93.6% by the text of the assembly, b is in t1 then); b alone or a alone is a pointer and the other sum is written out.
   In all of them t1 stays visible. With (s8)(from * 6) and (u16)(to * 6) in the aligned half t2 comes without t1, but with
   extensions that the game does not have. */
static void getKeySS(u32 key, int from, int to, f32* value, f32* tangent)
{
    if (key_is_aligned) {
        s16* a = (s16*)(from * 6 + key);
        s16* b = (s16*)(to * 6 + key);
        value[0] = a[0] * 0.0001f;
        value[1] = b[0] * 0.0001f;
        tangent[0] = a[2] * 0.0001f;
        tangent[1] = b[1] * 0.0001f;
    } else {
        u8* a = (u8*)(from * 6 + key);
        u8* b = (u8*)(to * 6 + key);
        READ_SHORT(value[0], a);
        READ_SHORT(value[1], b);
        READ_SHORT(tangent[0], a + 4);
        READ_SHORT(tangent[1], b + 2);
    }
}
