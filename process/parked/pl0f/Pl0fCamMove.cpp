/* Pl0fCamMove, pl0f:0x3468, 602 instructions, 99.67%: one difference.
 * The original does not put `s0 = em + 0x4D0` (wk) into the delay slot of the first `bnez` (field_0x524 & 4), it takes
 * `lw v1,0x10(s0)` from behind the branch. Ours moves s0 there.
 * Tried (runs 1 to 13): both orders of wk and cam, the test in an inline function, negated around the whole function,
 * goto end, switch, do/while, the player in a variable. Next: what stops the search of reorg.c at that place.
 */
/* The camera while the boat moves; aim: he stands and holds the spear. */
static void Pl0fCamMove(cPl0f* em, int aim)
{
    static Vec tow_pos = { -1200.0f, 1400.0f, 0.0f };
    static float tow_target_y = -500.0f;
    static float tow_min_y = 1400.0f;
    static float tow_dist = 5000.0f;
    static float aim_target_y = -1000.0f;
    static float aim_y = 1600.0f;
    static float aim_dist = 1800.0f;
    static Vec aim_pos = { -400.0f, 0.0f, 0.0f };
    static Vec move_pos = { -1000.0f, 1500.0f, -5000.0f };
    static Vec move_target = { 0.0f, 1000.0f, 5000.0f };
    static Vec stand_pos = { -500.0f, 1900.0f, -1500.0f };
    static Vec stand_target = { 0.0f, 1500.0f, 5000.0f };
    PL0F_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec boss_pos;
    Vec pos;
    Vec target;
    Vec v;
    Vec ang;

    if (pPL->field_0x524 & 4) {
        return;
    }
    if (wk->boss && wk->towed) {
        if (aim) {
            boss_pos = wk->boss->pos;
            boss_pos.y = em->pos.y + 1300.0f;
            pos = aim_pos;
            PSMTXMultVec(em->field_0x10, &pos, &pos);
            PSVECSubtract(&boss_pos, &pos, &v);
            ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
            ang.y = Vu0Atan2f(v.x, v.z);
            ang.z = 0.0f;
            ang.y = Muku2(em->ang.y, ang.y, PI / 4.0f) + em->ang.y;
            RotMatrix(mat, ang);
            TransMatrix(mat, pos);
            float len = SQRTF(v.x * v.x + v.y * v.y + v.z * v.z);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = len;
            PSMTXMultVec(mat, &v, &boss_pos);
            pos.y += aim_y;
            PSVECSubtract(&pos, &boss_pos, &v);
            NORMALIZE(v);
            PSVECScale(&v, &v, aim_dist);
            PSVECAdd(&pos, &v, &v);
            if (v.y < em->pos.y + aim_y) {
                v.y = em->pos.y + aim_y;
            }
            pos = v;
            target = boss_pos;
            if (target.y < em->pos.y + aim_target_y) {
                target.y = em->pos.y + aim_target_y;
            }
            PSVECSubtract(&target, &pos, &v);
            ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
            ang.y = Vu0Atan2f(v.x, v.z);
            ang.z = 0.0f;
            if (ang.x > PI / 12.0f) {
                ang.x = PI / 12.0f;
            }
            if (ang.x < -PI / 12.0f) {
                ang.x = -PI / 12.0f;
            }
            RotMatrix(mat, ang);
            TransMatrix(mat, pos);
            len = SQRTF(v.x * v.x + v.y * v.y + v.z * v.z);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = len;
            PSMTXMultVec(mat, &v, &target);
            boat_cam.fovy = boat_cam.fovy * 0.9f + 3.0f;
        } else {
            PSMTXRotRad(mat, 'y', em->ang.y);
            TransMatrix(mat, em->pos);
            PSMTXMultVec(mat, &tow_pos, &pos);
            boss_pos = wk->boss_pos[wk->boss_pos_no];
            boss_pos.y = em->pos.y + tow_target_y;
            PSVECSubtract(&pos, &boss_pos, &v);
            NORMALIZE(v);
            PSVECScale(&v, &v, tow_dist);
            PSVECAdd(&pos, &v, &v);
            if (v.y < em->pos.y + tow_min_y) {
                v.y = em->pos.y + tow_min_y;
            }
            pos = v;
            PSVECAdd(&em->pos, &boss_pos, &v);
            PSVECScale(&v, &v, 0.5f);
            target = v;
            boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
            PSVECSubtract(&target, &pos, &v);
            ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
            ang.y = Vu0Atan2f(v.x, v.z);
            ang.z = 0.0f;
            if (ang.x > PI / 12.0f) {
                ang.x = PI / 12.0f;
            }
            if (ang.x < -PI / 12.0f) {
                ang.x = -PI / 12.0f;
            }
            RotMatrix(mat, ang);
            TransMatrix(mat, pos);
            float len = SQRTF(v.x * v.x + v.y * v.y + v.z * v.z);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = len;
            PSMTXMultVec(mat, &v, &target);
        }
        PosToPos(&cam->target, &target, &boat_cam.target, 0.1f);
        PosToPos(&cam->pos, &pos, &boat_cam.pos, 0.5f);
    } else {
        Vec dir;

        PSMTXRotRad(mat, 'y', em->ang.y);
        TransMatrix(mat, em->pos);
        if (aim) {
            PSMTXMultVec(mat, &stand_pos, &pos);
            PSMTXMultVec(mat, &stand_target, &target);
        } else {
            PSMTXMultVec(mat, &move_pos, &pos);
            PSMTXMultVec(mat, &move_target, &target);
        }
        boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
        PosToPos(&cam->target, &target, &boat_cam.target, 0.3f);
        PosToPos(&cam->pos, &pos, &boat_cam.pos, 0.5f);
        PSVECSubtract(&boat_cam.target, &boat_cam.pos, &dir);
        NORMALIZE(dir);
        PSVECScale(&dir, &dir, 1500.0f);
        PSVECAdd(&boat_cam.pos, &dir, &dir);
        EatMgr.adjust(NULL, &dir, &boat_cam.pos, 500.0f, 0x2001, 0);
    }
    CAM_CALC(boat_cam);
    CamCtrl.extra = &boat_cam;
}
