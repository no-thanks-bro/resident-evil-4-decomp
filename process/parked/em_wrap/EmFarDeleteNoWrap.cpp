/* Best 95.76%, regs only: mode is in s5 and far in s6, in the game the other way round. */

/* The same for a room without a table of cEmWrap. */
u32 EmFarDeleteNoWrap(int num, u32 mode)
{
    int count = SceCountEmAliveGanado();

    if (num >= count) {
        return 0;
    }
    int rest = count - num;
    int i;
    for (i = 0; i < rest; i++) {
        cEm* far_em = NULL;
        u32 far = 0xFFFFFFFF;
        float far_dis = 0.0f;
        for (u32 j = 0; j < EmMgr.getArrayNum(); j++) {
            cEm* em = EmMgr.fastAt(j);
            if (em == NULL || IsGanado(em->id) != true || SceCheckEmAlive(em) != true) {
                continue;
            }
            if (em->field_0x11d == 0x16 || em->field_0x11d == 2 || em->field_0x11d == 5 || em->field_0x11d == 6 ||
                em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
                continue;
            }
            if (em->field_0x4ac & 0x10000000) {
                continue;
            }
            float dis = SQ_DIST(&em->pos, &pPL->pos);
            if (dis > 3000.0f && dis > far_dis) {
                if (mode == 1) {
                    static float radius = 1000.0f;
                    tagGEOM_HEXAHEDRON* view = CameraViewFrustumPtr(&pG->camera);
                    tagGEOM_SPHERE ball;
                    ball.pos = em->pos;
                    ball.pos.y += radius;
                    ball.radius = radius;
                    if (collision_sphere_hexahedron(&ball, view) == mode) {
                        continue;
                    }
                }
                far_dis = dis;
                far = j;
                far_em = em;
            }
        }
        if (far == 0xFFFFFFFF) {
            break;
        }
        if (far_em == NULL) {
            break;
        }
        EM_LIST* list = GetListPtrFromEm(far_em);
        if (list != NULL) {
            list->flag &= ~1;
        }
        EmMgr.destroy(far_em);
    }
    return i;
}
