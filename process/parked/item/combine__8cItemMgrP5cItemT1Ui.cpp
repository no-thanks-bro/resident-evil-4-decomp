/* 87.6%, [regs] only: level/next should be $s3, id1 $s4, id0 $s5 (here $s5, $s3, $s4). With `p0->charge_level + 1` and
   `p1->charge_level + 1` instead of the getter 98.6%: the registers are right, but `srl $s3; addiu $s3, $s3` stands for
   `srl $v0; addiu $s3, $v0`. So the level needs a higher priority without a third use. Tried without effect: scope and
   type of level, next, type and num, order of the ids, getters and setters for the bullets, order of the comparisons.
   Needed for the flow: `goto end`, ret = 1 behind the inner if, `num != 0 ||` in front of get.
   Numbers of .lreg: level 4 uses / 48 long (0.17), id1 10 / 115 (0.26), id0 10 / 119 (0.25); with the raw member 8 / 52. One `u8` variable for level and next
   gives all registers right (97.9%), but two `andi 7` too many in front of `bullet_type = next`. 60 forms of the getter compiled: no difference. */
int cItemMgr::combine(cItem* p0, cItem* p1, u32 reload)
{
    int ret = 0;
    u16 id0; u16 id1;
    u16 id;
    int level;

    if (p0 == NULL || p1 == NULL) { return 0; } if (p0 == p1 && p1->num < 2) { return 0; }
    if (reload) {
        id0 = weaponId(p0);
        id1 = weaponId(p1);
    } else {
        id0 = p0->id;
        id1 = p1->id;
    }
    if (itemType(p0->id) == ITEM_TYPE_WEAPON) {
        level = p0->chargeLevel();
        if (itemType(p1->id) == ITEM_TYPE_BULLET) {
            if (!reload) {
                ret = 0; goto end;
            }
            int type = p0->bulletType();
            if (id1 == WeaponId2BulletId(id0, type)) {
                ret = bulletCharge(p0, p1, WeaponId2ChargeNum(id0, level));
            } else {
                u8 next = type == 0;
                if (id1 == WeaponId2BulletId(id0, next)) {
                    int num = p1->num;
                    p1->id = WeaponId2BulletId(id0, type);
                    p1->num = p0->bullet_num;
                    if (p1->num == 0) {
                        erase(p1);
                    }
                    p0->bullet_type = next;
                    p0->bullet_num = num;
                    if (p0 == equip) {
                        pG->field_0x7ee4 = p0->bulletType();
                    }
                    ret = 1;
                }
            }
        } else if (itemType(p1->id) == ITEM_TYPE_PARTS) {
            ret = partsCombine(p0, p1);
        }
    } else if (itemType(p1->id) == ITEM_TYPE_WEAPON) {
        level = p1->chargeLevel();
        if (itemType(p0->id) == ITEM_TYPE_BULLET) {
            if (!reload) {
                ret = 0; goto end;
            }
            int type = p1->bulletType();
            if (id0 == WeaponId2BulletId(id1, type)) {
                ret = bulletCharge(p1, p0, WeaponId2ChargeNum(id1, level));
            } else {
                u8 next = type == 0;
                if (id0 == WeaponId2BulletId(id1, next)) {
                    int num = p0->num;
                    p0->id = WeaponId2BulletId(id1, type);
                    p0->num = p1->bullet_num;
                    if (p0->num == 0) {
                        erase(p0);
                    }
                    p1->bullet_type = next;
                    p1->bullet_num = num;
                    if (p1 == equip) {
                        pG->field_0x7ee4 = p1->bulletType();
                    }
                    ret = 1;
                }
            }
        } else if (itemType(p0->id) == ITEM_TYPE_PARTS) {
            ret = partsCombine(p1, p0);
        }
    } else if (itemType(p0->id) == ITEM_TYPE_BULLET || itemType(p0->id) == ITEM_TYPE_GRENADE) {
        if (id0 == id1) {
            int num = itemNumMax(p0->id) - p0->num;

            if (num == 0) {
                ret = 0;
            } else {
                if (p1->num < num) {
                    p0->num += p1->num;
                    p1->num = 0;
                } else {
                    p0->num += num;
                    p1->num -= num;
                }
                ret = 1;
            }
        }
    } else {
        ret = itemCombine(id0, id1, &id);
        if (ret) {
            p0->num--;
            p1->num--;
            if (p0->num != 0 || (itemType(id) == ITEM_TYPE_TREASURE && search(id) != NULL)) {
                get(id, 1);
            } else {
                p0->id = id;
                p0->num = 1;
            }
        }
    }
    if (p0->num == 0) {
        erase(p0);
    }
    if (p1->num == 0) {
        erase(p1);
    }
end:
    return ret;
}
