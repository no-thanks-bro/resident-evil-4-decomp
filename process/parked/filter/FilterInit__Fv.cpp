/* FilterInit: 85.6%, but all 180 instructions are right; only the stack frame is 16 bytes larger in the game (0xA0, here 0x90):
   an unused slot at 0(sp) before the one of the Alloc() temporary of `new vector`, so all offsets are moved by 16. Tried without
   success, in include/vector.h: a destructor of vector with __true_type by value, by reference, as a local; the allocator by value
   in vector, _Vector_base, _STLP_alloc_proxy, one and two of them at once; cAllocator with constructor, copy constructor,
   template copy, destructor (the last two of these give the frame, but 2 instructions more or less); an unused local allocator.
   The line at 0x2A4 (`lui v0, 0x3C`) is the switch table, not a difference. */
int FilterInit()
{
    FILTER::mEnv.Setting();
    g_filter.init(FILTER_MAX + 1);
    for (u32 i = 0; i < FILTER_MAX; i++) {
        FILTER* filter;
        switch (i) {
        case FILTER_NO_00:
            filter = new FILTER00;
            break;
        case FILTER_NO_03:
            filter = new FILTER03;
            break;
        case FILTER_NO_01:
            filter = new FILTER01;
            break;
        case FILTER_NO_0C:
            filter = new FILTER0C;
            break;
        case FILTER_NO_09:
            filter = new FILTER09;
            break;
        case FILTER_NO_06:
            filter = new FILTER06;
            break;
        case FILTER_NO_ADJUST:
            filter = new ADJUSTSCREEN;
            break;
        case FILTER_NO_07:
            filter = new FILTER07;
            break;
        case FILTER_NO_0A:
            filter = new FILTER0A;
            break;
        case FILTER_NO_0D:
            filter = new FILTER0D;
            break;
        }
        filter->Init();
        g_filter.add(filter);
    }
    return 1;
}
