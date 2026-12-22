/* checkDamage__FP7cEmItem: late load of pG, again behind each store to pl_pos: 95.03%, everything else fits. */
static void checkDamage(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;
    Vec hit;
    Vec ang;

    if (em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, &hit)) {
        case 1:
        case 4:
        case 5:
        case 7:
            switch (em->field_0x11d) {
            case 0:
            default:
                em->hp = 0;
                em->setRno(1, 3, 0, 0);
                break;
            case 1:
                em->hp = 0;
                em->setRno(1, 4, 0, 0);
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff, 0, 0, 0, em, NULL);
                break;
            }
            return;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == 0x14 || em->dmg_info.kind == 0x16 || em->dmg_info.kind == 0x17
        || em->dmg_info.kind == 0x2A || em->dmg_info.kind == 0xE || em->dmg_info.kind == 0x19
        || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
        return;
    }
    wk->status = 3;
    switch (em->field_0x11d) {
    case 0:
    default:
        em->hp = 0;
        if (!EmGetDmPos(em, &hit, &ang)) {
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
        }
        EstSet(NULL, 0xFFFFFFFF, &em->getPartsPtr(0)->world, &ang, 0u, 0x57, 0, 0, NULL, NULL);
        em->setRno(1, 3, 0, 0);
        break;
    case 1:
        em->hp = 0;
        em->setRno(1, 4, 0, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff, 0, 0, 0, em, NULL);
        break;
    }
    if (em->field_0x11d == 1) {
        SndCall(6, 0x2E, &em->pos, 0, 0, em);
    }
    pG->pl_pos.x = em->field_0x10[3][0];
    pG->pl_pos.y = em->field_0x10[3][1];
    pG->pl_pos.z = em->field_0x10[3][2];
}
