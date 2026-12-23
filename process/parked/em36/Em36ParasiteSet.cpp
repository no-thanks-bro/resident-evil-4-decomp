/* 97.5%, flow: the game has a branch (beqz, li 3 in its slot, li 2) at 'no0 = 2 or 3', ours a movz.
   Tried: else, ?:, switch, u8 s16 int u32, the test turned round. Everything else is equal. Next: a reason why the compiler cannot use movz there */

void Em36ParasiteSet(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    int hp = 0;
    u8 no0;
    u8 no1;
    u32 i;

    no0 = Rnd() & 3;
    no1 = Rnd() & 3;
    if (Rnd() % 10 >= 5 || pG->rank >= 8) {
        no1 = no0;
    }
    if (pG->rank < 3) {
        no0 = 3;
        if (Rnd() % 10 < 5) {
            no0 = 2;
        }
    }
    if (em->field_0x4ac & 0x04000000) {
        if (!(em->field_0x4ac & 0xF8000000)) {
            em->field_0x4ac |= 0x08000000;
        }
    }
    for (i = 0; i < 5; i++) {
        EM36_PARASITE* parasite = &wk->parasite[i];
        u32 bit = 0x80000000 >> i;
        if (em->field_0x4ac & 0x04000000) {
            if (!(em->field_0x4ac & bit)) {
                continue;
            }
        } else {
            em->field_0x4ac &= ~bit;
            switch (em->field_0x11d) {
            case 0:
            case 1:
                if (i != no0 && i != no1 && (pG->rank >= 10 || i != 4)) {
                    break;
                }
                continue;
            }
        }
        parasite->obj = SetObj00(DataAdr(em->field_0x480, 129), DataAdr(em->field_0x480, 130), &Em36_parasite_pos[i], &Em36_parasite_ang[i]);
        if (parasite->obj) {
            parasite->obj->light_info.flag = 0x80;
            OyaSetObj00(parasite->obj, em, Em36_parasite_parts[i]);
            MotSetObj00(parasite->obj, DataAdr(em->field_0x480, 131), 4, 0);
            parasite->obj->atari_info.off();
        }
        parasite->hp = 1000;
        switch (i) {
        case 0:
        default:
            parasite->yarare = 0;
            break;
        case 1:
            parasite->yarare = 1;
            break;
        case 2:
            parasite->yarare = 2;
            break;
        case 3:
            parasite->yarare = 3;
            break;
        case 4:
            parasite->yarare = 4;
            break;
        }
        wk->yarare[parasite->yarare].field_0x2c |= 1;
        hp += 1000;
        em->field_0x4ac |= bit;
    }
    em->field_0x4ac |= 0x04000000;
    list->field_0x04 = em->field_0x4ac;
    em->hp = hp;
    em->max_hp = hp;
}
