/* LifeDownSet2__FP3cEmiiUi: 97.2% [regs]. The rest is the same; only in the partner's branch (id < 14) the damage as a
   float is in $f3 and the product in $f0, ours has both in $f1. "rate = 0.5f; rate += rank * 0.1f;" gives 97.8%, but the
   order is then other. Tried: a variable for the damage as float, the operands exchanged, damage *= rate.
   Next: another variable that lives longer than the product. */

/* rnd: how much the damage can be more or less; flag: 1 = the last point of life stays */
int LifeDownSet2(cEm* em, int damage, int rnd, u32 flag)
{
    int r = (Rnd() << 8) | Rnd();
    int life;
    float rate;

    if (rnd != 0) {
        damage += r % (rnd * 2) - rnd;
    }
    if (em->id == 0) {
        if (pG->pl_life <= 0) {
            return 0;
        }
        rate = pG->rank * 0.1f + 0.5f;
        if (PlIsArmor()) {
            rate *= 0.7f;
        }
        if (isJapanese() && SYS_CK(SYSTEM_FLAG_01)) {
            rate *= 0.8f;
        }
        damage = (int)(damage * rate);
        if (pG->field_0x7eea == 1 && pG->field_0x7eed == 2) {
            damage = 0;
        }
        if (damage > 100) {
            if (damage > 500) {
                GameAddPoint(LVADD_3);
            } else {
                GameAddPoint(LVADD_2);
            }
        }
        if (pG->rank < 3 && pG->pl_life > 300) {
            flag |= 1;
        }
        if (pG->pl_life > 300 && (Rnd() & 3) == 0) {
            flag |= 1;
        }
        if (damage > pG->pl_life) {
            damage = pG->pl_life;
        }
        pG->pl_life -= damage;
        if (pG->pl_life <= 0) {
            if (flag & 1) {
                pG->pl_life = 1;
            }
            if (pG->pl_life < 0) {
                pG->pl_life = 0;
            }
        }
        if (pG->field_0x7eea == 1 && pG->field_0x7eed == 2) {
            pG->pl_life = pG->pl_life_max;
        }
        life = pG->pl_life;
    } else if (em->id < 14) {
        if (pG->sub_life <= 0) {
            return 0;
        }
        rate = pG->rank * 0.1f + 0.5f;
        damage = (int)(damage * rate);
        if (em->id == 3 && pG->field_0x7eed == 2) {
            damage = 0;
        }
        if (damage > 100) {
            if (damage > 500) {
                GameAddPoint(LVADD_3);
            } else {
                GameAddPoint(LVADD_2);
            }
        }
        if (damage > pG->sub_life) {
            damage = pG->sub_life;
        }
        pG->sub_life -= damage;
        if (pG->sub_life <= 0) {
            if (flag & 1) {
                pG->sub_life = 1;
            }
            if (pG->sub_life < 0) {
                pG->sub_life = 0;
            }
        }
        if (em->id == 3 && pG->field_0x7eed == 2) {
            pG->sub_life = pG->sub_life_max;
        }
        life = pG->sub_life;
    } else {
        if (em->hp <= 0) {
            return 0;
        }
        switch (em->id) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3A:
        case 0x3C:
        case 0x3F:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
            if (pG->rank >= 6) {
                rate = 1.0f - (pG->rank - 5) * 0.03f;
            } else {
                rate = 2.0f - pG->rank * 0.2f;
            }
            damage = (int)(damage * rate);
            if (em->id >= 0x10 && em->id < 0x50) {
                if (damage > 100) {
                    GameAddPoint(LVADD_12);
                }
            }
            break;
        }
        if (damage > em->hp) {
            damage = em->hp;
        }
        em->hp -= damage;
        if (em->hp <= 0) {
            if (flag & 1) {
                em->hp = 1;
            }
        }
        life = em->hp;
        if (life <= 0) {
            if (em->id >= 0x10 && em->id < 0x50) {
                GameAddPoint(LVADD_13);
            }
        }
    }
    return life;
}
