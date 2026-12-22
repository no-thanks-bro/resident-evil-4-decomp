/* late load. 80%: the game loads p->data behind the store to EmInitFunc, ours before it. */
u32* EmReadSearch(u8 no, void* addr, u32 size)
{
    no = getEmNo(no);
    MODULE_DAT* p = SearchEmModule(no);
    if (p) {
        EmInitFunc = p->init;
        return p->data;
    }
    return readEm(no, addr, size);
}
