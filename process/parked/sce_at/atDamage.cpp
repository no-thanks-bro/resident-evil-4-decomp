/* 82.19% [flow], 144 instructions, the game 146. The game sets the third number with `movz` for the player and with a plain `andi 1` for Ashley. `? 1 : 0` gave 86.30%. */
static int atDamage(SCE_AT_DATA* at, cModel* model)
{
    u32 time = at->damage.time;

    if (time == 0) {
        time = 1;
    }
    if (at->who & 1) {
        if (!pPL->dmg_info.isDamage() && pG->pl_life > 0) {
            u8 no_hit = 0xFF;
            u32 kind = (at->damage.flag & 1) != 0;
            if (at->damage.time) {
                no_hit = at->damage.time;
            }
            if (at->damage.flag & 2) {
                pPL->setDamage(at->damage.type, at->damage.point, kind, no_hit, at->damage.ang);
            } else {
                pPL->setDamage(at->damage.type, at->damage.point, kind, no_hit, 123.0f);
            }
        }
    }
    if (at->who & 8) {
        if (pSUB && pSUB->id != 2 && !pSUB->dmg_info.isDamage() && pG->sub_life > 0 && pG->field_0x7eed != 2) {
            u8 no_hit = 0xFF;
            u32 kind = at->damage.flag & 1;
            if (at->damage.time) {
                no_hit = at->damage.time;
            }
            if (at->damage.flag & 2) {
                ((cSubChar*)pSUB)->setDamage(at->damage.type, at->damage.point, kind, no_hit, at->damage.ang);
            } else {
                ((cSubChar*)pSUB)->setDamage(at->damage.type, at->damage.point, kind, no_hit, 123.0f);
            }
        }
    }
    if (at->who & 2) {
        switch (at->area.type) {
        case AREA_TYPE_SQUARE: {
            Vec point[4];
            point[0].x = at->area.square.corner[0][0];
            point[0].y = at->area.square.y;
            point[0].z = at->area.square.corner[0][1];
            point[1].x = at->area.square.corner[3][0];
            point[1].y = at->area.square.y;
            point[1].z = at->area.square.corner[3][1];
            point[2].x = at->area.square.corner[2][0];
            point[2].y = at->area.square.y;
            point[2].z = at->area.square.corner[2][1];
            point[3].x = at->area.square.corner[1][0];
            point[3].y = at->area.square.y;
            point[3].z = at->area.square.corner[1][1];
            DmgMgr.set((DMG_TYPE)at->damage.type, time, point, at->area.square.height);
            break;
        }
        case AREA_TYPE_CIRCLE: {
            Vec pos;
            pos.x = at->area.square.corner[0][0];
            pos.y = at->area.square.y;
            pos.z = at->area.square.corner[0][1];
            DmgMgr.set((DMG_TYPE)at->damage.type, time, &pos, at->area.square.r, at->area.square.height);
            break;
        }
        }
    }
    return 0;
}
