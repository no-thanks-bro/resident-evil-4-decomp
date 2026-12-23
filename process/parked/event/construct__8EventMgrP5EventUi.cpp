/* 84.85%, 33 instructions, the game 32, class [flow]: one `sw no, 0x14` in the slot of `beql` for the found unit, -1 in the same
 * register $v1. Tried: cManager::getNo inline with int and u32 counter, `break`, `goto`, the store inside the loop.
 * With the function `int i; for (...) { if (fastAt(i) == evt) goto found; } i = -1; found: evt->no = i;` 32 instructions, 65.62%:
 * only the register of evt ($a0, not $a1) is wrong. Next idea: an inline setNo(Event*, int) around that. */
template <class T> int cManager<T>::getNo(T* unit)
{
    for (int i = 0; i < num; i++) {
        if (fastAt(i) == unit) {
            return i;
        }
    }
    return -1;
}

int EventMgr::construct(Event* event, u32 id)
{
    Event* evt = new (event) Event(id);

    if (evt) {
        evt->no = getNo(evt);
    }
    return 1;
}
