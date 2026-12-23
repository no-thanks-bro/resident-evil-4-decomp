/* Best 95.87%, regs only: wrap is in s7 and i in fp, in the game the other way round. */

/* Takes the enemies that are farthest from the player away until num are left; mode 1: only those that nobody sees. */
u32 EmFarDelete(int num, EM_WRAP_NO max, u32 mode, cEmWrap* wrap)
{
    int count = SceCountEmAliveGanado();

    if (num >= count) {
        return 0;
    }
    int rest = count - num;
    int i;
    for (i = 0; i < rest; i++) {
        u32 far = 0xFFFFFFFF;
        float far_dis = 0.0f;
        for (int j = 0; j < max; j++) {
            if (wrap[j].isActive() != true) {
                continue;
            }
            if (wrap[j].getType() == 0x16 || wrap[j].getType() == 2 || wrap[j].getType() == 5 || wrap[j].getType() == 6 ||
                wrap[j].getType() == 0xA || wrap[j].getType() == 0xD || wrap[j].getType() == 0x1A) {
                continue;
            }
            if (wrap[j].getPtr()->id == 0x4B || wrap[j].getPtr()->id == 0x4E) {
                continue;
            }
            cEm* em = wrap[j].getPtr();
            if (em != NULL && (em->field_0x4ac & 0x10000000)) {
                continue;
            }
            float dis = SQ_DIST(&wrap[j].getPtr()->pos, &pPL->pos);
            if (dis > 3000.0f && dis > far_dis) {
                if (mode == 1) {
                    static float radius = 1000.0f;
                    tagGEOM_HEXAHEDRON* view = CameraViewFrustumPtr(&pG->camera);
                    tagGEOM_SPHERE ball;
                    ball.pos = wrap[j].getPtr()->pos;
                    ball.pos.y += radius;
                    ball.radius = radius;
                    if (collision_sphere_hexahedron(&ball, view) == mode) {
                        continue;
                    }
                }
                far_dis = dis;
                far = j;
            }
        }
        if (far == 0xFFFFFFFF) {
            break;
        }
        wrap[far].destroy();
    }
    return i;
}
