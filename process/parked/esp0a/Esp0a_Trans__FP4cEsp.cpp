/* Esp0a_Trans: late load of pEffParentWorld (p->parent != pEffParentWorld behind p->flag2 |= 0x80). Best 98.83% [order].
   Test with the compiler without the alias rule: MATCH, 171 of 171. Nothing else to do here. */
void Esp0a_Trans(cEsp* esp)
{
    ESP0A_WORK* wk = &((cEsp0a*)esp)->work;
    cEsp* moved;
    cEsp* p;
    u32 i;

    switch (wk->type) {
    case 0:
        break;
    case 1:
        i = 0;
        if (!PullEsp(&moved, 0)) {
            break;
        }
        *moved = *esp;
        moved->id = 0;
        for (; i < 50; i++) {
            if (PullEsp(&p, 0)) {
                Vec world;
                u16 no;

                *p = *moved;
                p->speed.x = p->speed.y = p->speed.z = 0.0f;
                p->scale_speed = 0.0f;
                p->r_rate = 1.0f;
                p->g_rate = 1.0f;
                p->b_rate = 1.0f;
                p->a_rate = 1.0f;
                p->fade_in_time = 0;
                p->keep_time = 0;
                p->move_start = 0;
                p->scale_start = 0;
                p->life = 1;
                p->time = 0;
                p->flag2 |= 0x1000;
                p->flag2 |= 0x80;
                if (p->parent != pEffParentWorld) {
                    PSMTXMultVec(p->parent->field_0x10, &p->pos, &world);
                } else {
                    world = p->pos;
                }
                p->ot_type = OT_TYPE_0B;
                EspOtSort(&world, p->field_0xd8, 0.0f, p->ot_type, no);
                if (no != 0xFFFF) {
                    void (*func)(cEsp*);
                    if (!DPF_CK(DISP_FLAG_16)) {
                        func = EspCommonTransVu1;
                    } else {
                        func = EspCommonTrans;
                    }
                    p->otw.Append(p, (void (*)(void*))func, p->ot_type, no);
                }
            }
            if (!moved->CommonMove()) {
                break;
            }
        }
        if (moved->be_flag & 1) {
            PushEsp(moved);
        }
        break;
    }
}
