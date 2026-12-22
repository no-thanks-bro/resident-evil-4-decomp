/* EmSetFromList__Fv: late load of pPL: 86.84%. MATCH (188 instructions) when SetPlDist reads the pointer with `cPlayer* pl = pPL.p;` instead of `pPL`:
   the address that `cPtr::operator T*` takes is moved in front of the loop. */
void EmSetFromList()
{
    for (u32 i = 0; i < 256; i++) {
        EM_LIST* list = &pG->em_list[i];
        if (!(list->flag & 1)) {
            continue;
        }
        if (list->flag & 2) {
            continue;
        }
        if (CkEmDie(i)) {
            continue;
        }
        if (pG->stage != list->room_no >> 8 || pG->room != (list->room_no & 0xFF)) {
            continue;
        }
        if (!ckListNo(i)) {
            continue;
        }
        if (list->id == 0) {
            continue;
        }
        cEm* em = CreateEm(list->id);
        if (em == NULL) {
            continue;
        }
        SetEmData(em, list);
        em->list_no = i;
        SetListFlag(list);
        SetPlDist(em);
        em->move();
    }
}
