#include "em_atck.h"
#include "at_check.h"
#include "atari.h"
#include "atari_info.h"
#include "em.h"
#include "em_rack.h"
#include "est.h"
#include "esp_sub.h"
#include "espgen42.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "libc.h"
#include "main.h"
#include "math.h"
#include "motion.h"
#include "obj.h"
#include "obj_bull.h"
#include "obj_trolley.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "sce_at.h"
#include "new.h"
#include "sub.h"
#include "vu0math.h"

u32 No_drop_cnt = 0;
u32 No_drop_cnt2 = 0;
Vec adjust_add = { 0.0f, 0.0f, 0.0f };

YARARE_INFO* yarareShotCk(cEm* em, tagVec* box, tagVec* from, u16 wep);
YARARE_INFO* yarareBombCk(cEm* em, tagVec* pos, tagVec* from, float r, float h, u16 wep);

void Em_R0_Scenario(cEm* em)
{
    MotionMove(em, NULL);
}

/* Where he was hit, on the surface of the part of the body, and the direction from there to the attacker. */
int EmGetDmPos(cEm* em, tagVec* pos, tagVec* ang)
{
    Mtx mat;
    Mtx inv;
    Vec d;
    Vec top;
    Vec base;
    Vec center;
    Vec local;
    Vec v;
    u32 axis;
    cCoord* parts;
    YARARE_INFO* yarare = em->dmg_info.yarare;

    if ((u32)yarare < 0x100000 || (u32)yarare > 0x7FFFFFF) {
        return 0;
    }
    if (yarare->field_0x2c & 0x4000) {
        *pos = yarare->field_0x10;
        ang->x = 0.0f;
        ang->y = GetXZAngle((Vec*)pos, &em->dmg_info.pos);
        ang->z = 0.0f;
        return 1;
    }
    if (yarare->field_0x2c & 6) {
        axis = (yarare->field_0x2c & 2) ? 0 : 2;
    } else {
        axis = 1;
    }
    if (yarare->field_0x2e) {
        parts = em->getPartsPtr(yarare->field_0x2e - 1);
    } else {
        parts = em;
    }
    base = yarare->field_0x00;
    top = yarare->field_0x00;
    switch (axis) {
    case 0:
        top.x += yarare->field_0x24;
        break;
    default:
    case 1:
        top.y += yarare->field_0x24;
        break;
    case 2:
        top.z += yarare->field_0x24;
        break;
    }
    PSMTXMultVec(parts->field_0x10, &top, &top);
    PSMTXMultVec(parts->field_0x10, &base, &base);
    PSVECAdd(&top, &base, &center);
    PSVECScale(&center, &center, 0.5f);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = yarare->field_0x20;
    PSMTXMultVecSR(parts->field_0x10, &v, &v);
    float r = PSVECMag(&v);
    PSMTXCopy(parts->field_0x10, mat);
    TransMatrix(mat, base);
    if (!PSMTXInverse(mat, inv)) {
        PSMTXIdentity(inv);
    }
    PSMTXMultVec(inv, &em->dmg_info.pos, &local);
    switch (axis) {
    case 0:
        d.x = 0.0f;
        d.y = local.y;
        d.z = local.z;
        if (d.y == d.x && d.z == d.x) {
            d.y = 1.0f;
        }
        NORMALIZE(d);
        PSVECScale(&d, &d, r);
        d.x = local.x;
        if (local.x < 0.0f) {
            d.x = 0.0f;
        }
        if (local.x > yarare->field_0x24) {
            d.x = yarare->field_0x24;
        }
        PSMTXMultVec(mat, &d, (Vec*)pos);
        break;
    default:
    case 1:
        d.y = 0.0f;
        d.x = local.x;
        d.z = local.z;
        if (d.x == d.y && d.z == d.y) {
            d.x = 1.0f;
        }
        NORMALIZE(d);
        PSVECScale(&d, &d, r);
        d.y = local.y;
        if (local.y < 0.0f) {
            d.y = 0.0f;
        }
        if (local.y > yarare->field_0x24) {
            d.y = yarare->field_0x24;
        }
        PSMTXMultVec(mat, &d, (Vec*)pos);
        break;
    case 2:
        d.z = 0.0f;
        d.x = local.x;
        d.y = local.y;
        if (d.x == d.z && d.y == d.z) {
            d.x = 1.0f;
        }
        NORMALIZE(d);
        PSVECScale(&d, &d, r);
        d.z = local.z;
        if (local.z < 0.0f) {
            d.z = 0.0f;
        }
        if (local.z > yarare->field_0x24) {
            d.z = yarare->field_0x24;
        }
        PSMTXMultVec(mat, &d, (Vec*)pos);
        break;
    }
    ang->x = 0.0f;
    ang->y = GetXZAngle(&center, &em->dmg_info.pos);
    ang->z = 0.0f;
    return 1;
}

void EmDmBloodSet(cEm* em)
{
    Vec pos;
    Vec ang;
    Vec v;

    if (!EmGetDmPos(em, &pos, &ang)) {
        return;
    }
    switch (em->dmg_info.kind) {
    default:
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 1, 0, 0, NULL, NULL);
        v.x = pos.x + fRand1_1() * 200.0f;
        v.y = pos.y + 200.0f + fRand0_1() * 200.0f;
        v.z = pos.z + fRand1_1() * 200.0f;
        EstSet(NULL, 0xFFFFFFFF, &v, &ang, 0U, 2, 0, 0, NULL, NULL);
        v.x = pos.x + fRand1_1() * 250.0f;
        v.y = pos.y - 150.0f + fRand0_1() * 150.0f;
        v.z = pos.z + fRand1_1() * 150.0f;
        EstSet(NULL, 0xFFFFFFFF, &v, &ang, 0U, 2, 0, 0, NULL, NULL);
        v.x = pos.x + fRand1_1() * 150.0f;
        v.y = pos.y - 150.0f + fRand0_1() * 150.0f;
        v.z = pos.z + fRand1_1() * 250.0f;
        EstSet(NULL, 0xFFFFFFFF, &v, &ang, 0U, 2, 0, 0, NULL, NULL);
        break;
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04:
    case 0x0B:
    case 0x0C:
    case 0x10:
    case 0x11:
    case 0x1B:
    case 0x1D:
    case 0x26:
    case 0x27:
    case 0x2B:
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 0, 0, 0, NULL, NULL);
        if (Rnd() & 1) {
            v.x = pos.x + fRand1_1() * 150.0f;
            v.y = pos.y + fRand1_1() * 150.0f;
            v.z = pos.z + fRand1_1() * 150.0f;
            EstSet(NULL, 0xFFFFFFFF, &v, &ang, 0U, 2, 0, 0, NULL, NULL);
        }
        if (Rnd() & 1) {
            v.x = pos.x + fRand1_1() * 150.0f;
            v.y = pos.y + fRand1_1() * 150.0f;
            v.z = pos.z + fRand1_1() * 150.0f;
            EstSet(NULL, 0xFFFFFFFF, &v, &ang, 0U, 2, 0, 0, NULL, NULL);
        }
        break;
    }
}

void EmDmBloodSet2(cEm* em, u32 file, u32 no, u32 rnd, u16 flag, u32 core)
{
    Vec pos;
    Vec ang;

    if (EmGetDmPos(em, &pos, &ang)) {
        if (rnd) {
            pos.x += fRand1_1() * 50.0f;
            pos.y += fRand1_1() * 50.0f;
            pos.z += fRand1_1() * 50.0f;
        }
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, file, no, flag, core, em, NULL);
    }
}

void EmDmBloodSet3(cEm* em, u32 file, u32 no, u32 rnd, u16 flag, u32 core)
{
    Vec pos;
    Vec ang;

    if (EmGetDmPos(em, &pos, &ang)) {
        if (rnd) {
            pos.x += fRand1_1() * 50.0f;
            pos.y += fRand1_1() * 50.0f;
            pos.z += fRand1_1() * 50.0f;
        }
        EstSet(NULL, 0xFFFFFFFF, &pos, &em->ang, file, no, flag, core, em, NULL);
    }
}

void EmPlBloodSet(cEm* em, tagVec* from, u32 kind, u8 file, u8 no)
{
    Mtx mat;
    Vec center;
    Vec pos;
    Vec ang;
    Vec v;
    YARARE_INFO* yarare = &pPL->yarare;
    cParts* parts = pPL->getPartsPtr(0);

    center = parts->world;
    float y = from->y - center.y;
    if (y > yarare->field_0x24 * 0.5f) {
        y = yarare->field_0x24 * 0.5f;
    }
    if (y < -(yarare->field_0x24 * 0.7f)) {
        y = -(yarare->field_0x24 * 0.7f);
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = yarare->field_0x20;
    PSMTXMultVecSR(parts->field_0x10, &v, &v);
    float r = PSVECMag(&v);
    ang.x = 0.0f;
    ang.y = GetXZAngle(&center, (Vec*)from);
    ang.z = 0.0f;
    RotMatrix(mat, ang);
    TransMatrix(mat, center);
    pos.x = 0.0f;
    pos.y = y;
    pos.z = r * 0.5f;
    pos.y += fRand1_1() * 50.0f;
    pos.x += fRand1_1() * 50.0f;
    PSMTXMultVec(mat, &pos, &pos);
    if (file == 0xFF || no == 0xFF) {
        if (kind != 1) {
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 0, 0, 0, NULL, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 1, 0, 0, NULL, NULL);
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 2, 0, 0, NULL, NULL);
        }
    } else {
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, file, no, 0, 0, NULL, NULL);
    }
}

void EmPlBloodSet2(cEm* em, tagVec* from, u32 kind, u8 file, u8 no)
{
    Vec pos;
    Vec ang;

    if (EmGetDmPos(pPL, &pos, &ang)) {
        if (file == 0xFF || no == 0xFF) {
            if (kind != 1) {
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 0, 0, 0, NULL, NULL);
            } else {
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 1, 0, 0, NULL, NULL);
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 2, 0, 0, NULL, NULL);
            }
        } else {
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, file, no, 0, 0, NULL, NULL);
        }
    }
}

void EmSubBloodSet(cEm* em, tagVec* from, u32 kind, u8 file, u8 no)
{
    Mtx mat;
    Vec center;
    Vec pos;
    Vec ang;

    if (pSUB == NULL) {
        return;
    }
    if (pG->field_0x7eed == 2) {
        return;
    }
    YARARE_INFO* yarare = &pSUB->yarare;
    cParts* parts = pSUB->getPartsPtr(0);
    PSMTXMultVec(parts->field_0x10, &yarare->field_0x00, &center);
    float y = from->y - center.y;
    float h = yarare->field_0x24 * 0.7f;
    if (y > h) {
        y = h;
    }
    if (y < -h) {
        y = -h;
    }
    ang.x = 0.0f;
    ang.y = GetXZAngle(&center, (Vec*)from);
    ang.z = 0.0f;
    RotMatrix(mat, ang);
    TransMatrix(mat, center);
    pos.x = 0.0f;
    pos.y = y;
    pos.z = yarare->field_0x20 * 0.5f;
    PSMTXMultVec(mat, &pos, &pos);
    if (file == 0xFF || no == 0xFF) {
        if (kind != 1) {
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 0, 0, 0, NULL, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 1, 0, 0, NULL, NULL);
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0U, 2, 0, 0, NULL, NULL);
        }
    } else {
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, file, no, 0, 0, NULL, NULL);
    }
}

/* The part of the body that is in the box of 8 points before the weapon, the nearest to the line through its middle */
YARARE_INFO* yarareShotCk(cEm* em, tagVec* box, tagVec* from, u16 wep)
{
    Mtx mat;
    Mtx rot;
    Vec top;
    Vec base;
    Vec center;
    Vec dir;
    Vec end;
    Vec v;
    YARARE_INFO* ret;
    cCoord* parts;

    PSVECAdd((Vec*)&box[2], (Vec*)&box[3], &end);
    PSVECAdd((Vec*)&box[6], &end, &end);
    PSVECAdd((Vec*)&box[7], &end, &end);
    PSVECScale(&end, &end, 0.25f);
    PSVECSubtract(&end, (Vec*)from, &dir);
    NORMALIZE(dir);
    PSMTXIdentity(mat);
    v.x = 0.0f;
    v.y = 1.0f;
    v.z = 0.0f;
    float ang = acosf(PSVECDotProduct(&v, &dir));
    if (ang > 0.0f) {
        if (ang < PI) {
            PSVECCrossProduct(&v, &dir, &v);
            PSMTXRotAxisRad(rot, &v, ang);
            PSMTXConcat(rot, mat, mat);
        } else {
            PSMTXRotRad(rot, 'y', PI);
            PSMTXConcat(mat, rot, mat);
        }
    }
    mat[3][0] = from->x;
    mat[3][1] = from->y;
    mat[3][2] = from->z;
    if (!PSMTXInverse(rot, mat)) {
        PSMTXIdentity(mat);
    }
    YARARE_INFO* yarare = &em->yarare;
    float min = 1e16f;
    ret = NULL;
    for (; yarare; yarare = yarare->next) {
        if (!(yarare->field_0x2c & 1) || (yarare->field_0x2c & 0x10 && HandgunCk(wep))) {
            continue;
        }
        base = yarare->field_0x00;
        top = yarare->field_0x00;
        if (yarare->field_0x2c & 6) {
            if (yarare->field_0x2c & 2) {
                top.x += yarare->field_0x24;
            } else {
                top.z += yarare->field_0x24;
            }
        } else {
            top.y += yarare->field_0x24;
        }
        if (yarare->field_0x2e) {
            parts = em->getPartsPtr(yarare->field_0x2e - 1);
        } else {
            parts = em;
        }
        PSMTXMultVec(parts->field_0x10, &top, &top);
        PSMTXMultVec(parts->field_0x10, &base, &base);
        PSVECAdd(&top, &base, &center);
        PSVECScale(&center, &center, 0.5f);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = yarare->field_0x20;
        PSMTXMultVecSR(parts->field_0x10, &v, &v);
        if (!AtBoxCapsuleCk3(box, &top, &base, PSVECMag(&v))) {
            continue;
        }
        PSMTXMultVec(mat, &center, &v);
        float dist = v.x * v.x + v.z * v.z;
        if (dist > min) {
            continue;
        }
        if (EatMgr.hitCheck(*from, center, NULL, NULL, 0, wep != 0x10 ? 0x400000 : 0)) {
            continue;
        }
        PSVECSubtract(&center, (Vec*)from, &v);
        yarare->field_0x30 = v.x * v.x + v.y * v.y + v.z * v.z;
        yarare->field_0x34 = dist;
        min = dist;
        ret = yarare;
    }
    return ret;
}

/* The part of the body that a line hits first; max: how far it goes, as a square */
YARARE_INFO* emLineAtCk(cEm* em, tagVec* from, tagVec* to, float max, u16 wep)
{
    Vec top;
    Vec base;
    Vec center;
    Vec hit;
    Vec v;
    cCoord* parts;
    int cross;
    YARARE_INFO* ret = NULL;

    for (YARARE_INFO* yarare = &em->yarare; yarare; yarare = yarare->next) {
        if (!(yarare->field_0x2c & 1) || (yarare->field_0x2c & 0x10 && HandgunCk(wep))) {
            continue;
        }
        if (yarare->field_0x2e) {
            parts = em->getPartsPtr(yarare->field_0x2e - 1);
        } else {
            parts = em;
        }
        if (yarare->field_0x2c & 8) {
            cross = emLineCubeCrossCk(from, to, parts->field_0x10, &yarare->field_0x00, &hit, yarare->field_0x20,
                                      yarare->field_0x24, yarare->field_0x28);
        } else {
            base = yarare->field_0x00;
            top = yarare->field_0x00;
            if (yarare->field_0x2c & 6) {
                if (yarare->field_0x2c & 2) {
                    top.x += yarare->field_0x24;
                } else {
                    top.z += yarare->field_0x24;
                }
            } else {
                top.y += yarare->field_0x24;
            }
            PSMTXMultVec(parts->field_0x10, &top, &top);
            PSMTXMultVec(parts->field_0x10, &base, &base);
            PSVECAdd(&top, &base, &center);
            PSVECScale(&center, &center, 0.5f);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = yarare->field_0x20;
            PSMTXMultVecSR(parts->field_0x10, &v, &v);
            cross = emLineCapsuleCrossCk(from, to, &top, &base, &hit, PSVECMag(&v));
        }
        if (!cross) {
            continue;
        }
        PSVECSubtract((Vec*)from, &hit, &v);
        float dist = v.x * v.x + v.y * v.y + v.z * v.z;
        if (dist > max) {
            continue;
        }
        PSVECSubtract(&hit, (Vec*)from, &v);
        yarare->field_0x30 = v.x * v.x + v.y * v.y + v.z * v.z;
        yarare->field_0x34 = dist;
        yarare->field_0x10 = hit;
        max = dist;
        ret = yarare;
    }
    return ret;
}

/* The same, but far and near without the height; pos: where the line hits */
YARARE_INFO* emLineAtCk2(cEm* em, tagVec* from, tagVec* to, float max, tagVec* pos, u16 wep)
{
    Vec top;
    Vec base;
    Vec center;
    Vec hit;
    Vec v;
    cCoord* parts;
    int cross;
    YARARE_INFO* ret = NULL;

    for (YARARE_INFO* yarare = &em->yarare; yarare; yarare = yarare->next) {
        if (!(yarare->field_0x2c & 1) || (yarare->field_0x2c & 0x10 && HandgunCk(wep))) {
            continue;
        }
        if (yarare->field_0x2e) {
            parts = em->getPartsPtr(yarare->field_0x2e - 1);
        } else {
            parts = em;
        }
        if (yarare->field_0x2c & 8) {
            cross = emLineCubeCrossCk(from, to, parts->field_0x10, &yarare->field_0x00, &hit, yarare->field_0x20,
                                      yarare->field_0x24, yarare->field_0x28);
        } else {
            base = yarare->field_0x00;
            top = yarare->field_0x00;
            if (yarare->field_0x2c & 6) {
                if (yarare->field_0x2c & 2) {
                    top.x += yarare->field_0x24;
                } else {
                    top.z += yarare->field_0x24;
                }
            } else {
                top.y += yarare->field_0x24;
            }
            PSMTXMultVec(parts->field_0x10, &top, &top);
            PSMTXMultVec(parts->field_0x10, &base, &base);
            PSVECAdd(&top, &base, &center);
            PSVECScale(&center, &center, 0.5f);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = yarare->field_0x20;
            PSMTXMultVecSR(parts->field_0x10, &v, &v);
            cross = emLineCapsuleCrossCk(from, to, &top, &base, &hit, PSVECMag(&v));
        }
        if (!cross) {
            continue;
        }
        PSVECSubtract((Vec*)from, &hit, &v);
        float dist = v.x * v.x + v.z * v.z;
        if (dist > max) {
            continue;
        }
        max = dist;
        ret = yarare;
        *pos = hit;
    }
    return ret;
}

/* Where a line goes into a capsule; top and base: the middles of its two ends */
int emLineCapsuleCrossCk(tagVec* from, tagVec* to, tagVec* top, tagVec* base, tagVec* hit, float r)
{
    Mtx mat;
    Mtx inv;
    Vec v;
    Vec a;
    Vec b;
    Vec cross;
    Vec axis;
    Vec line;
    Vec back;
    Vec foot;

    PSMTXIdentity(mat);
    PSVECSubtract((Vec*)top, (Vec*)base, &v);
    float len = SQRTF(v.x * v.x + v.y * v.y + v.z * v.z);
    if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f) {
        v.y = 1.0f;
    }
    NORMALIZE(v);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    float ang = acosf(PSVECDotProduct(&v, &axis));
    if (ang > 0.01f && ang < PI - 0.01f) {
        PSVECCrossProduct(&axis, &v, &axis);
        PSMTXRotAxisRad(inv, &axis, ang);
        PSMTXConcat(inv, mat, mat);
    }
    TransMatrix(mat, *(Vec*)base);
    if (!PSMTXInverse(mat, inv)) {
        PSMTXIdentity(inv);
    }
    PSMTXMultVec(inv, (Vec*)from, &a);
    PSMTXMultVec(inv, (Vec*)to, &b);
    float dist = SQ_DIST(from, top);
    if (dist < r * r) {
        *hit = *from;
        return 1;
    }
    dist = SQ_DIST(from, base);
    if (dist < r * r) {
        *hit = *from;
        return 1;
    }
    dist = a.x * a.x + a.z * a.z;
    if (a.y > 0.0f && a.y < len && dist < r * r) {
        *hit = *from;
        return 1;
    }
    dist = SQ_DIST(from, to);
    if (dist <= 0.1f) {
        return 0;
    }
    if (LineSphereCrossCk((Vec*)from, (Vec*)to, (Vec*)top, r, &cross)) {
        PSMTXMultVec(inv, &cross, &v);
        if (v.y < 0.0f || v.y > len) {
            *hit = cross;
            return 1;
        }
    }
    if (LineSphereCrossCk((Vec*)from, (Vec*)to, (Vec*)base, r, &cross)) {
        PSMTXMultVec(inv, &cross, &v);
        if (v.y < 0.0f || v.y > len) {
            *hit = cross;
            return 1;
        }
    }
    float ab = SQ_DIST_XZ(&a, &b);
    if (ab <= 0.1f) {
        return 0;
    }
    PSVECSubtract(&b, &a, &line);
    PSVECScale(&a, &back, -1.0f);
    float t = line.x * back.x + line.z * back.z;
    t /= ab;
    PSVECScale(&line, &foot, t);
    PSVECAdd(&foot, &a, &foot);
    dist = foot.x * foot.x + foot.z * foot.z;
    if (dist >= r * r) {
        return 0;
    }
    float h = SQRTF(r * r - dist);
    PSVECSubtract(&a, &foot, &v);
    dist = PSVECMag(&v);
    dist = h / dist;
    PSVECScale(&v, &v, dist);
    PSVECAdd(&v, &foot, &v);
    dist = SQ_DIST(&a, &v);
    ab = SQ_DIST(&a, &b);
    if (dist > ab) {
        return 0;
    }
    if (v.y < 0.0f || v.y > len) {
        return 0;
    }
    PSMTXMultVec(mat, &v, &a);
    PSVECSubtract((Vec*)from, &a, &v);
    PSVECSubtract((Vec*)from, (Vec*)to, &axis);
    if (PSVECDotProduct(&v, &axis) < 0.0f) {
        return 0;
    }
    PSVECSubtract((Vec*)to, &a, &v);
    PSVECSubtract((Vec*)to, (Vec*)from, &axis);
    if (PSVECDotProduct(&v, &axis) < 0.0f) {
        return 0;
    }
    *hit = a;
    return 1;
}

/* Where a line goes into a box; w and d: from its middle to the sides, h: its height */
int emLineCubeCrossCk(tagVec* from, tagVec* to, Mtx m, tagVec* center, tagVec* out, float w, float h, float d)
{
    Mtx mat;
    Vec pos;
    Mtx inv;
    Vec a;
    Vec b;
    Vec v;
    Vec hit;
    float x;
    float y;
    float z;

    PSMTXMultVec(m, (Vec*)center, &pos);
    PSMTXCopy(m, mat);
    TransMatrix(mat, pos);
    EspMTXInverse(&mat, &inv);
    PSMTXMultVec(inv, (Vec*)from, &a);
    PSMTXMultVec(inv, (Vec*)to, &b);
    PSVECSubtract(&b, &a, &v);
    if (v.x != 0.0f) {
        float side;
        if (v.x < 0.0f) {
            side = w;
            if (!(a.x >= side && b.x <= side)) {
                goto next_z;
            }
        } else {
            side = -w;
            if (!(a.x <= side && b.x >= side)) {
                goto next_z;
            }
        }
        x = side;
        float t = a.x - x;
        y = a.y - v.y * t / v.x;
        z = a.z - v.z * t / v.x;
        if (y >= 0.0f && y <= h && z >= -d && z <= d) {
            goto hit;
        }
    }
next_z:
    if (v.z != 0.0f) {
        float side;
        if (v.z < 0.0f) {
            side = d;
            if (!(a.z >= side && b.z <= side)) {
                goto next_y;
            }
        } else {
            side = -d;
            if (!(a.z <= side && b.z >= side)) {
                goto next_y;
            }
        }
        float t = a.z - side;
        x = a.x - v.x * t / v.z;
        y = a.y - v.y * t / v.z;
        z = side;
        if (x >= -w && x <= w && y >= 0.0f && y <= h) {
            goto hit;
        }
    }
next_y:
    if (v.y != 0.0f) {
        float side;
        if (v.y < 0.0f) {
            side = h;
            if (!(a.y >= side && b.y <= side)) {
                return 0;
            }
        } else {
            side = 0.0f;
            if (!(a.y <= side && b.y >= side)) {
                return 0;
            }
        }
        float t = a.y - side;
        x = a.x - t * v.x / v.y;
        z = a.z - t * v.z / v.y;
        y = side;
        if (x >= -w && x <= w && z >= -d && z <= d) {
            goto hit;
        }
    }
    return 0;
hit:
    hit.x = x;
    hit.y = y;
    hit.z = z;
    PSMTXMultVec(mat, &hit, (Vec*)out);
    return 1;
}

/* The part of the body that a sphere of the size r hits; it comes from the point from. h: how far up and down it goes */
YARARE_INFO* yarareBombCk(cEm* em, tagVec* pos, tagVec* from, float r, float h, u16 wep)
{
    Vec top;
    Vec base;
    Vec center;
    Vec dir;
    Vec v;
    cCoord* parts;
    YARARE_INFO* ret;

    float dist = SQ_DIST(pos, from);
    if (dist > 100.0f) {
        PSVECSubtract((Vec*)pos, (Vec*)from, &dir);
        NORMALIZE(dir);
    } else {
        dist = 0.0f;
    }
    YARARE_INFO* yarare = &em->yarare;
    float min = 1e16f;
    float max = -PI;
    ret = NULL;
    for (; yarare; yarare = yarare->next) {
        if (!(yarare->field_0x2c & 1) || (yarare->field_0x2c & 0x10 && HandgunCk(wep))) {
            continue;
        }
        base = yarare->field_0x00;
        top = yarare->field_0x00;
        if (yarare->field_0x2c & 6) {
            if (yarare->field_0x2c & 2) {
                top.x += yarare->field_0x24;
            } else {
                top.z += yarare->field_0x24;
            }
        } else {
            top.y += yarare->field_0x24;
        }
        if (yarare->field_0x2e) {
            parts = em->getPartsPtr(yarare->field_0x2e - 1);
        } else {
            parts = em;
        }
        PSMTXMultVec(parts->field_0x10, &top, &top);
        PSMTXMultVec(parts->field_0x10, &base, &base);
        PSVECAdd(&top, &base, &center);
        PSVECScale(&center, &center, 0.5f);
        if (yarare->field_0x2c & 8) {
            Vec box[8] = {
                { -500.0f, -450.0f, 0.0f },
                { 500.0f, -450.0f, 0.0f },
                { -3000.0f, -800.0f, 15000.0f },
                { 3000.0f, -800.0f, 15000.0f },
                { -500.0f, 450.0f, 0.0f },
                { 500.0f, 450.0f, 0.0f },
                { -3000.0f, 800.0f, 15000.0f },
                { 3000.0f, 800.0f, 15000.0f },
            };
            box[0].x = -yarare->field_0x20;
            box[0].y = 0.0f;
            box[0].z = -yarare->field_0x28;
            box[1].x = yarare->field_0x20;
            box[1].y = 0.0f;
            box[1].z = -yarare->field_0x28;
            box[2].x = -yarare->field_0x20;
            box[2].y = 0.0f;
            box[2].z = yarare->field_0x28;
            box[3].x = yarare->field_0x20;
            box[3].y = 0.0f;
            box[3].z = yarare->field_0x28;
            box[4].x = -yarare->field_0x20;
            box[4].y = yarare->field_0x24;
            box[4].z = -yarare->field_0x28;
            box[5].x = yarare->field_0x20;
            box[5].y = yarare->field_0x24;
            box[5].z = -yarare->field_0x28;
            box[6].x = -yarare->field_0x20;
            box[6].y = yarare->field_0x24;
            box[6].z = yarare->field_0x28;
            box[7].x = yarare->field_0x20;
            box[7].y = yarare->field_0x24;
            box[7].z = yarare->field_0x28;
            PSMTXMultVec(parts->field_0x10, &box[0], &box[0]);
            PSMTXMultVec(parts->field_0x10, &box[1], &box[1]);
            PSMTXMultVec(parts->field_0x10, &box[2], &box[2]);
            PSMTXMultVec(parts->field_0x10, &box[3], &box[3]);
            PSMTXMultVec(parts->field_0x10, &box[4], &box[4]);
            PSMTXMultVec(parts->field_0x10, &box[5], &box[5]);
            PSMTXMultVec(parts->field_0x10, &box[6], &box[6]);
            PSMTXMultVec(parts->field_0x10, &box[7], &box[7]);
            if (!At_box_sphere_ck(box, pos, r)) {
                continue;
            }
        } else {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = yarare->field_0x20;
            PSMTXMultVecSR(parts->field_0x10, &v, &v);
            if (!AtSphereCapsuleCk(pos, r, &top, &base, PSVECMag(&v))) {
                continue;
            }
        }
        PSVECSubtract(&center, (Vec*)pos, &v);
        if (r != h && ABSF(v.y) > h + yarare->field_0x20) {
            continue;
        }
        yarare->field_0x30 = v.x * v.x + v.y * v.y + v.z * v.z;
        if (dist > 0.0f) {
            NORMALIZE(v);
            float dot = PSVECDotProduct(&dir, &v);
            if (dot < max) {
                if (dot < 0.6f) {
                    continue;
                }
                if (yarare->field_0x30 >= min) {
                    continue;
                }
            }
            min = yarare->field_0x30;
            max = dot;
            ret = yarare;
        } else {
            float d = SQ_DIST(pos, &center);
            yarare->field_0x30 = d;
            if (d >= min) {
                continue;
            }
            ret = yarare;
            min = d;
        }
    }
    return ret;
}

/* The enemies in the box before the weapon, not more than max. If there are more, those within 5 m stay, and of them the
   nearest. */
int GetWepTargetList(tagVec* box, tagVec* from, tagTARGET_WK* list, u32 max, u16 wep)
{
    u32 num = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.at(i);
        if (!(em->be_flag & 1)) {
            continue;
        }
        if (!(em->be_flag & 0x20)) {
            continue;
        }
        if (em->id < 0x10 && em->id != 3 && em->id != 4) {
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        if (em->dmg_info.isDamage()) {
            continue;
        }
        if (wep == 0x0E && em->id == 0x5F) {
            continue;
        }
        YARARE_INFO* yarare = yarareShotCk(em, box, from, wep);
        if (yarare == NULL) {
            continue;
        }
        yarare->field_0x2c &= ~0x4000;
        if (num < max) {
            list[num].yarare = yarare;
            list[num].em = em;
            num++;
            continue;
        }
        u32 far = 0;
        float dist = list[0].yarare->field_0x30;
        for (u32 j = 1; j < max; j++) {
            if (list[j].yarare->field_0x34 <= 250000.0f) {
                if (list[far].yarare->field_0x34 > 250000.0f) {
                    continue;
                }
                if (list[j].yarare->field_0x30 < dist) {
                    continue;
                }
                dist = list[j].yarare->field_0x30;
            } else {
                if (list[far].yarare->field_0x34 <= 250000.0f && list[j].yarare->field_0x34 < list[far].yarare->field_0x34) {
                    continue;
                }
                dist = list[j].yarare->field_0x30;
            }
            far = j;
        }
        YARARE_INFO* other = list[far].yarare;
        tagTARGET_WK* wk = &list[far];
        if (other->field_0x34 <= 250000.0f) {
            if (yarare->field_0x34 > 250000.0f) {
                continue;
            }
            if (yarare->field_0x30 > other->field_0x30) {
                continue;
            }
        } else {
            if (yarare->field_0x34 <= 250000.0f && yarare->field_0x34 > other->field_0x34) {
                continue;
            }
        }
        wk->yarare = yarare;
        wk->em = em;
    }
    return num;
}

/* The enemies on a line up to the first wall, the nearest first; hit, normal and wall: where the wall is */
int GetWepTargetList2(tagVec* from, tagVec* to, tagTARGET_WK* list, u32 max, tagVec* hit, tagVec* normal, u32& wall, u16 wep,
                      u32 flag)
{
    Mtx mat;
    Vec v;
    int num = 0;
    float dist;
    cEm* first_em;
    YARARE_INFO* first;
    cEm* em;
    int i;
    int j;
    YARARE_INFO* yarare;
    cParts* parts;

    u32 attr = wep != 0x10 ? 0x400000 : 0;
    wall = EatMgr.hitCheck(*from, *to, hit, normal, 0, attr);
    if (wall) {
        dist = SQ_DIST(from, hit);
    } else {
        dist = 1e16f;
        *hit = *to;
        normal->x = 0.0f;
        normal->y = 0.0f;
        normal->z = 0.0f;
    }
    PSVECSubtract((Vec*)to, (Vec*)from, &v);
    if (v.x == v.z) {
        PSMTXIdentity(mat);
    } else {
        PSMTXRotRad(mat, 'y', Vu0Atan2f(v.x, v.z));
    }
    TransMatrix(mat, *(Vec*)from);
    if (!PSMTXInverse(mat, mat)) {
        PSMTXIdentity(mat);
    }
    first = NULL;
    first_em = NULL;
    for (i = 0; i < (int)EmMgr.getArrayNum(); i++) {
        em = EmMgr.at(i);
        if (wep == 0x2E) {
            break;
        }
        if (!em->isAlive()) {
            continue;
        }
        if (em->id != 0x51 && em->id != 0x5E) {
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        parts = em->getPartsPtr(0);
        switch (em->id) {
        case 0x2B:
        case 0x2F:
        case 0x31:
        case 0x37:
        case 0x38:
        case 0x3B:
        case 0x3E:
        case 0x5D:
            break;
        default:
            PSMTXMultVec(mat, &parts->world, &v);
            if (v.z < -10000.0f || v.x > 10000.0f || v.x < -10000.0f) {
                continue;
            }
            break;
        }
        yarare = emLineAtCk(em, from, to, dist, wep);
        if (yarare == NULL) {
            continue;
        }
        yarare->field_0x2c |= 0x4000;
        if (first && yarare->field_0x30 > first->field_0x30) {
            continue;
        }
        first = yarare;
        first_em = em;
    }
    if (first) {
        if (!(first->field_0x2c & 0x20)) {
            normal->x = 0.0f;
            normal->y = 0.0f;
            normal->z = 0.0f;
            dist = first->field_0x30;
        } else if (max < 20) {
            max++;
        }
    }
    for (i = 0; i < (int)EmMgr.getArrayNum(); i++) {
        em = EmMgr.at(i);
        if (!(em->be_flag & 1)) {
            continue;
        }
        if (!(em->be_flag & 0x20)) {
            continue;
        }
        if (em->id < 0x10 && em->id != 3 && em->id != 4) {
            continue;
        }
        if (wep == 0x2E) {
            switch (em->id) {
            case 0x5D:
                if (em->field_0x11d != 3) {
                    continue;
                }
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x22:
            case 0x25:
            case 0x2B:
            case 0x2C:
            case 0x2D:
            case 0x31:
            case 0x32:
            case 0x35:
            case 0x36:
            case 0x38:
            case 0x39:
            case 0x3C:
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
            case 0x4C:
            case 0x4D:
            case 0x4F:
                if (IsGanado(em->id) == true && em->field_0x11d == 6) {
                    continue;
                }
                break;
            default:
                continue;
            }
        }
        if (flag & 1 && (em->id == 3 || em->id == 4)) {
            continue;
        }
        switch (em->id) {
        case 0x52:
        case 0x5F:
            if (wep == 0x0E) {
                continue;
            }
            break;
        case 0x51:
        case 0x5E:
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        if (em->id != 0x60 && em->dmg_info.isDamage()) {
            continue;
        }
        parts = em->getPartsPtr(0);
        switch (em->id) {
        case 0x2B:
        case 0x2F:
        case 0x31:
        case 0x37:
        case 0x38:
        case 0x3B:
        case 0x3E:
        case 0x5D:
            break;
        default:
            PSMTXMultVec(mat, &parts->world, &v);
            if (v.z < -10000.0f || v.x > 10000.0f || v.x < -10000.0f) {
                continue;
            }
            break;
        }
        float len = dist;
        if (wep == 0x10 && (em->id == 0x53 || em->id == 0x5C)) {
            len = 1e16f;
        }
        yarare = emLineAtCk(em, from, to, len, wep);
        if (yarare == NULL) {
            continue;
        }
        yarare->field_0x2c |= 0x4000;
        if (yarare->field_0x2c & 0x20 && max < 20) {
            max++;
        }
        if (num < (int)max) {
            list[num].yarare = yarare;
            list[num].em = em;
            num++;
            continue;
        }
        int far = 0;
        float dist2 = yarare->field_0x30;
        for (j = 1; j < (int)max; j++) {
            if (list[j].yarare->field_0x30 >= list[far].yarare->field_0x30) {
                far = j;
            }
        }
        if (dist2 < list[far].yarare->field_0x30) {
            list[far].yarare = yarare;
            list[far].em = em;
        }
    }
    for (i = 0; i < num - 1; i++) {
        for (j = i + 1; j < num; j++) {
            if (list[i].yarare->field_0x30 > list[j].yarare->field_0x30) {
                yarare = list[i].yarare;
                list[i].yarare = list[j].yarare;
                em = list[i].em;
                list[i].em = list[j].em;
                list[j].yarare = yarare;
                list[j].em = em;
            }
        }
    }
    if (first && ((int)max - 1 >= num || num == 0)) {
        list[num].yarare = first;
        list[num].em = first_em;
        num++;
    }
    if (num) {
        normal->x = 0.0f;
        normal->y = 0.0f;
        normal->z = 0.0f;
    }
    return num;
}

/* The enemies that an explosion of the size r hits, the nearest first */
int GetWepTargetListBomb(tagVec* pos, float r, tagTARGET_WK* list, u32 max, u16 wep, u32 flag)
{
    Vec center;
    Vec base;
    Vec top;
    int num;
    cEm* em;
    int i;
    int j;

    switch (wep) {
    case 0x0D:
    case 0x12:
    case 0x13:
        PlBombHitCk(pos, r);
        break;
    }
    num = 0;
    for (i = 0; i < (int)EmMgr.getArrayNum(); i++) {
        em = EmMgr.at(i);
        if (!(em->be_flag & 1)) {
            continue;
        }
        if (!(em->be_flag & 0x20)) {
            continue;
        }
        if (em->id < 0x10 && em->id != 3 && em->id != 4) {
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        if (em->dmg_info.isDamage()) {
            continue;
        }
        if (wep == 0x0E && em->id == 0x5F) {
            continue;
        }
        if (flag & 1 && (em->id == 3 || em->id == 4)) {
            continue;
        }
        if ((wep == 0x14 || wep == 0x17) && em->id == 3) {
            continue;
        }
        if (wep == 0x2E) {
            switch (em->id) {
            case 0x5D:
                if (em->field_0x11d != 3) {
                    continue;
                }
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x22:
            case 0x25:
            case 0x2B:
            case 0x2C:
            case 0x2D:
            case 0x31:
            case 0x32:
            case 0x35:
            case 0x36:
            case 0x38:
            case 0x39:
            case 0x3C:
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
            case 0x4C:
            case 0x4D:
            case 0x4F:
                if (IsGanado(em->id) == true && em->field_0x11d == 6) {
                    continue;
                }
                break;
            default:
                continue;
            }
        }
        float size;
        switch (em->id) {
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
            size = r;
            break;
        default:
            size = r;
            break;
        case 3:
            size = r;
            if (size > 3000.0f) {
                size = 3000.0f;
            }
            break;
        case 4:
            size = r;
            if (size > 1500.0f) {
                size = 1500.0f;
            }
            break;
        }
        float h = size;
        switch (wep) {
        case 0x0D:
        case 0x12:
        case 0x13:
        case 0x2D:
            if (h > 2000.0f) {
                h = 2000.0f;
            }
            break;
        }
        YARARE_INFO* yarare = yarareBombCk(em, pos, pos, size, h, wep);
        if (yarare == NULL) {
            continue;
        }
        yarare->field_0x2c &= ~0x4000;
        u32 axis;
        cCoord* parts;
        if (yarare->field_0x2c & 6) {
            axis = (yarare->field_0x2c & 2) ? 0 : 2;
        } else {
            axis = 1;
        }
        if (yarare->field_0x2e) {
            parts = em->getPartsPtr(yarare->field_0x2e - 1);
        } else {
            parts = em;
        }
        base = yarare->field_0x00;
        top = yarare->field_0x00;
        switch (axis) {
        case 0:
            top.x += yarare->field_0x24;
            break;
        default:
        case 1:
            top.y += yarare->field_0x24;
            break;
        case 2:
            top.z += yarare->field_0x24;
            break;
        }
        PSMTXMultVec(parts->field_0x10, &top, &top);
        PSMTXMultVec(parts->field_0x10, &base, &base);
        PSVECAdd(&top, &base, &center);
        PSVECScale(&center, &center, 0.5f);
        if (!(yarare->field_0x2c & 0x80)) {
            u32 attr = wep != 0x10 ? 0x400000 : 0;
            if (SQ_DIST(pos, &center) > (size * 0.3f) * (size * 0.3f) || em->id == 3 || em->id == 4 || em->id == 0x39) {
                if (EatMgr.hitCheck(*pos, center, NULL, NULL, 0, attr)) {
                    continue;
                }
            }
        }
        if (num < (int)max) {
            list[num].yarare = yarare;
            list[num].em = em;
            num++;
            continue;
        }
        int far = 0;
        float dist2 = yarare->field_0x30;
        for (j = 1; j < (int)max; j++) {
            if (list[j].yarare->field_0x30 >= list[far].yarare->field_0x30) {
                far = j;
            }
        }
        if (dist2 < list[far].yarare->field_0x30) {
            list[far].yarare = yarare;
            list[far].em = em;
        }
    }
    for (i = 0; i < num - 1; i++) {
        for (j = i + 1; j < num; j++) {
            if (list[i].yarare->field_0x30 > list[j].yarare->field_0x30) {
                YARARE_INFO* yarare = list[i].yarare;
                list[i].yarare = list[j].yarare;
                em = list[i].em;
                list[i].em = list[j].em;
                list[j].yarare = yarare;
                list[j].em = em;
            }
        }
    }
    return num;
}

/* An explosion hits the player: near it he is thrown, farther away he only falls. */
int PlBombHitCk(tagVec* pos, float r)
{
    float dist;

    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    cParts* parts = pPL->getPartsPtr(0);
    dist = SQ_DIST(pos, &parts->world);
    if (dist > 36000000.0f) {
        return 0;
    }
    if (dist > (r + 300.0f) * (r + 300.0f)) {
        return 0;
    }
    float max;
    if (pG->field_0x7ee2 == 0x0D && pG->field_0x7ee3 == 2) {
        max = 1500.0f;
    } else if (pG->field_0x7ee2 == 0x30) {
        max = 1500.0f;
    } else {
        max = 3000.0f;
    }
    if (dist > max * max) {
        PlSetDamage(9, 0, 0);
        return 1;
    }
    if (EatMgr.hitCheck(*pos, parts->world, NULL, NULL, 0, 0x400000)) {
        return 0;
    }
    LifeDownSet2(pPL, 1200, 0, pG->pl_life > 500);
    PlSetDamage(8, 0, 0);
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
    return 1;
}

/* Moves the end of a line to what it hits. Returns 0 for nothing, 1 for a wall, 2 for an enemy, 3 for a part of him with
   the bit 0x40. */
int GetWepTargetPos(tagVec* from, tagVec* to, u32 pl_only, u32 unused, cEm** target, u32* wall)
{
    Mtx mat;
    Vec hit;
    Vec em_hit;
    Vec v;
    int ret = 0;
    float dist;
    float max;

    if (target) {
        *target = NULL;
    }
    u32 attr = EatMgr.hitCheck(*from, *to, &hit, NULL, 0, 0x400000);
    if (attr) {
        ret = 1;
        if (wall) {
            *wall = attr;
        }
        *to = hit;
    }
    dist = SQ_DIST(from, to);
    max = dist;
    PSVECSubtract((Vec*)to, (Vec*)from, &v);
    if (v.x == v.z) {
        PSMTXIdentity(mat);
    } else {
        PSMTXRotRad(mat, 'y', Vu0Atan2f(v.x, v.z));
    }
    TransMatrix(mat, *(Vec*)from);
    if (!PSMTXInverse(mat, mat)) {
        PSMTXIdentity(mat);
    }
    for (cEm* em = EmMgr.getActiveWork(); em; em = EmMgr.getNext(em)) {
        if (!em->isAlive()) {
            continue;
        }
        if (em->be_flag & 0x10000000) {
            continue;
        }
        if (pl_only) {
            if (em != EmMgr.fastAt(0)) {
                continue;
            }
            if (pG->pl_life <= 0) {
                continue;
            }
        } else {
            if (em == EmMgr.fastAt(0)) {
                continue;
            }
            if (em->hp <= 0) {
                continue;
            }
        }
        cParts* parts = em->getPartsPtr(0);
        switch (em->id) {
        case 0x2B:
        case 0x2F:
        case 0x31:
        case 0x37:
        case 0x38:
        case 0x3B:
        case 0x3E:
        case 0x5D:
            break;
        default:
            PSMTXMultVec(mat, &parts->world, &v);
            if (v.z < -10000.0f || v.x > 10000.0f || v.x < -10000.0f) {
                continue;
            }
            break;
        }
        YARARE_INFO* yarare = emLineAtCk2(em, from, to, max, &em_hit, 0);
        if (yarare == NULL) {
            continue;
        }
        float d = SQ_DIST(from, &em_hit);
        if (d > dist) {
            continue;
        }
        dist = d;
        *to = em_hit;
        if (target) {
            *target = em;
        }
        ret = yarare->field_0x2c & 0x40 ? 3 : 2;
    }
    return ret;
}

/* The part of the body that a sphere touches; hit: the place on the axis of the part */
YARARE_INFO* EmYarareContactCk(cEm* em, tagVec* pos, float r, tagVec* hit)
{
    Vec top;
    Vec base;
    Vec v;
    Vec p;
    cCoord* parts;

    if (em->hp <= 0) {
        return NULL;
    }
    for (YARARE_INFO* yarare = &em->yarare; yarare; yarare = yarare->next) {
        if (!(yarare->field_0x2c & 1)) {
            continue;
        }
        if (yarare->field_0x2c & 8) {
            continue;
        }
        base = yarare->field_0x00;
        top = yarare->field_0x00;
        if (yarare->field_0x2c & 6) {
            if (yarare->field_0x2c & 2) {
                top.x += yarare->field_0x24;
            } else {
                top.z += yarare->field_0x24;
            }
        } else {
            top.y += yarare->field_0x24;
        }
        if (yarare->field_0x2e) {
            parts = em->getPartsPtr(yarare->field_0x2e - 1);
        } else {
            parts = em;
        }
        PSMTXMultVec(parts->field_0x10, &base, &base);
        PSMTXMultVec(parts->field_0x10, &top, &top);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = yarare->field_0x20;
        PSMTXMultVecSR(parts->field_0x10, &v, &v);
        float size = PSVECMag(&v);
        if (SphereHitCk((Vec*)pos, &top, r, size)) {
            if (hit) {
                *hit = top;
            }
            return yarare;
        }
        if (SphereHitCk((Vec*)pos, &base, r, size)) {
            if (hit) {
                *hit = base;
            }
            return yarare;
        }
        PSVECSubtract(&top, &base, &v);
        float len = RootSumSquare3(&v);
        u32 num = (u32)(len / (size + size)) + 2;
        float step = len / num;
        if (step < 0.01f) {
            continue;
        }
        NORMALIZE(v);
        PSVECScale(&v, &v, step);
        p = base;
        num--;
        while (num-- != 0) {
            PSVECAdd(&p, &v, &p);
            if (SphereHitCk((Vec*)pos, &p, r, size)) {
                if (hit) {
                    *hit = p;
                }
                return yarare;
            }
        }
    }
    return NULL;
}

void EmScenario(cEm* em)
{
    if (em->scenario) {
        em->scenario(em);
    }
}

int LifeDownSet(cEm* em, int damage, int rnd)
{
    return LifeDownSet2(em, damage, rnd, 0);
}

/* rnd: how much the damage can be more or less; flag: 1 = the last point of life stays */
int LifeDownSet2(cEm* em, int damage, int rnd, u32 flag)
{
    int r = (Rnd() << 8) | Rnd();
    int life;
    float rate;
    float dmg;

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
        dmg = damage * rate;
        damage = (int)dmg;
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
        dmg = damage * rate;
        damage = (int)dmg;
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
            dmg = damage * rate;
            damage = (int)dmg;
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

/* kind: how he falls; 6, 7 and 8 also when it kills him */
void PlSetDamage(int kind, int damage, u32 flag)
{
    pPL->dmg_info.set(0, 30);
    pPL->field_0x480 = pPL->field_0x484;
    if (damage) {
        LifeDownSet2(pPL, damage, 0, flag);
    }
    if (pG->pl_life <= 0) {
        if (kind == 8) {
            kind = 7;
        }
        if (kind != 6) {
            if (kind != 7) {
                pG->pl_life = 0;
                pPL->dmg_info.time = 0x80;
                pPL->setRno(2, 0, 0, 0);
                return;
            }
        }
    }
    pPL->setDamage(kind, 0, 0, 0xFF, 123.0f);
}

/* The attack is a sphere at pos. Returns 1 when it hit the player, 2 for his partner. */
int EmAtkHitCk(ATK_INFO* atk, tagVec* pos, tagVec* from, u32 pl_only)
{
    int ret = 0;
    int kind = EmAtkHitCk2(atk, pos, from);

    if (kind) {
        u32 flag = atk->field_0x0a & 4;
        LifeDownSet2(pPL, atk->field_0x08, 0, flag != 0);
        if (atk->field_0x0a & 8) {
            pG->pl_life = 0;
        }
        PlSetDamage(kind - 1, 0, 0);
        ret = 1;
    }
    if (pl_only) {
        return ret;
    }
    YARARE_INFO* yarare = EmAtkHitSubCk2(atk, pos, from);
    if (yarare) {
        pSUB->dmg_info.set(0, 10, 0x18, *from, yarare->field_0x30, yarare);
        ret |= 2;
    }
    return ret;
}

/* Returns how the player falls + 1: from the front or the back, and how high it hit him. */
int EmAtkHitCk2(ATK_INFO* atk, tagVec* pos, tagVec* from)
{
    Vec v;
    Vec front;

    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    cParts* parts = pPL->getPartsPtr(0);
    if (EatMgr.hitCheck(parts->world, *pos, NULL, NULL, 0, 0)) {
        return 0;
    }
    YARARE_INFO* yarare = yarareBombCk(pPL, pos, from, atk->field_0x00, atk->field_0x00, 0x18);
    if (yarare == NULL) {
        return 0;
    }
    yarare->field_0x2c &= ~0x4000;
    pPL->dmg_info.yarare = yarare;
    if (SQ_DIST_XZ(pos, from) < 10000.0f) {
        PSVECSubtract(&pPL->pos, pos, &v);
    } else {
        PSVECSubtract(pos, from, &v);
    }
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 1.0f;
    RotVector(&front, &pPL->ang, &front);
    int kind = PSVECDotProduct(&front, &v) >= 0.0f;
    float y = pos->y - pPL->pos.y;
    if (y < 800.0f) {
        kind += 4;
    } else if (y < 1300.0f) {
        kind += 2;
    }
    return kind + 1;
}

/* The attack goes along a line up to the first wall; hit and normal: where the wall is. */
YARARE_INFO* EmAtkLineHitCk(tagVec* from, tagVec* to, tagVec* hit, tagVec* normal, u32* wall)
{
    Mtx mat;
    Vec v;
    float dist;
    u32 ret = EatMgr.hitCheck(*from, *to, hit, normal, 0, 0x400000);

    if (ret) {
        dist = SQ_DIST(from, hit);
    } else {
        *hit = *to;
        dist = 1e16f;
        normal->x = 0.0f;
        normal->y = 0.0f;
        normal->z = 0.0f;
    }
    if (wall) {
        *wall = ret;
    }
    cPlayer* pl = pPL;
    if (!(pl->be_flag & 1)) {
        return NULL;
    }
    if (!(pl->be_flag & 0x20)) {
        return NULL;
    }
    if (pG->pl_life <= 0) {
        return NULL;
    }
    if (pl->dmg_info.isDamage()) {
        return NULL;
    }
    PSVECSubtract(to, from, &v);
    if (v.x == v.z) {
        PSMTXIdentity(mat);
    } else {
        PSMTXRotRad(mat, 'y', Vu0Atan2f(v.x, v.z));
    }
    TransMatrix(mat, *from);
    if (!PSMTXInverse(mat, mat)) {
        PSMTXIdentity(mat);
    }
    PSMTXMultVec(mat, &pl->getPartsPtr(0)->world, &v);
    if (v.z < -10000.0f || v.x > 10000.0f || v.x < -10000.0f) {
        return NULL;
    }
    YARARE_INFO* yarare = emLineAtCk(pl, from, to, dist, 0x18);
    if (yarare == NULL) {
        return NULL;
    }
    yarare->field_0x2c |= 0x4000;
    return yarare;
}

/* The same for his partner. */
YARARE_INFO* EmAtkLineHitCkSub(tagVec* from, tagVec* to, tagVec* hit, tagVec* normal)
{
    Mtx mat;
    Vec v;
    float dist;

    if (pSUB == NULL) {
        return NULL;
    }
    if (EatMgr.hitCheck(*from, *to, hit, normal, 0, 0x400000)) {
        dist = SQ_DIST(from, hit);
    } else {
        *hit = *to;
        dist = 1e16f;
        normal->x = 0.0f;
        normal->y = 0.0f;
        normal->z = 0.0f;
    }
    cPlayer* sub = pSUB;
    if (!(sub->be_flag & 1)) {
        return NULL;
    }
    if (!(sub->be_flag & 0x20)) {
        return NULL;
    }
    if (pG->sub_life <= 0) {
        return NULL;
    }
    if (sub->dmg_info.isDamage()) {
        return NULL;
    }
    PSVECSubtract(to, from, &v);
    if (v.x == v.z) {
        PSMTXIdentity(mat);
    } else {
        PSMTXRotRad(mat, 'y', Vu0Atan2f(v.x, v.z));
    }
    TransMatrix(mat, *from);
    if (!PSMTXInverse(mat, mat)) {
        PSMTXIdentity(mat);
    }
    PSMTXMultVec(mat, &sub->getPartsPtr(0)->world, &v);
    if (v.z < -10000.0f || v.x > 10000.0f || v.x < -10000.0f) {
        return NULL;
    }
    YARARE_INFO* yarare = emLineAtCk(sub, from, to, dist, 0x18);
    if (yarare == NULL) {
        return NULL;
    }
    yarare->field_0x2c |= 0x4000;
    return yarare;
}

void EmAtkSetDamagePL(YARARE_INFO* yarare, ATK_INFO* atk, tagVec* pos, tagVec* from)
{
    Vec v;
    Vec front;
    int kind;

    pPL->dmg_info.yarare = yarare;
    if (SQ_DIST_XZ(pos, from) < 10000.0f) {
        PSVECSubtract(&pPL->pos, pos, &v);
    } else {
        PSVECSubtract(from, pos, &v);
    }
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 1.0f;
    kind = 1;
    RotVector(&front, &pPL->ang, &front);
    if (!(PSVECDotProduct(&front, &v) >= 0.0f)) {
        kind = 0;
    }
    float y = pos->y - pPL->pos.y;
    if (y < 800.0f) {
        kind += 4;
    } else if (y < 1300.0f) {
        kind += 2;
    }
    u32 flag = atk->field_0x0a & 4;
    LifeDownSet2(pPL, atk->field_0x08, 0, flag != 0);
    if (atk->field_0x0a & 8) {
        pG->pl_life = 0;
    }
    PlSetDamage(kind, 0, 0);
}

void EmAtkSetDamageSub(YARARE_INFO* yarare, ATK_INFO* atk, tagVec* pos, tagVec* from)
{
    if (pSUB) {
        pSUB->dmg_info.set(0, 10, 0x18, *pos, yarare->field_0x30, yarare);
    }
}

YARARE_INFO* EmAtkHitSubCk2(ATK_INFO* atk, tagVec* pos, tagVec* from)
{
    if (pSUB == NULL) {
        return NULL;
    }
    if (pSUB->hp <= 0) {
        return NULL;
    }
    if (pSUB->dmg_info.isDamage()) {
        return NULL;
    }
    cParts* parts = pSUB->getPartsPtr(0);
    if (EatMgr.hitCheck(parts->world, *pos, NULL, NULL, 0, 0)) {
        return NULL;
    }
    YARARE_INFO* yarare = yarareBombCk(pSUB, pos, from, atk->field_0x00, atk->field_0x00, 0x18);
    if (yarare == NULL) {
        return NULL;
    }
    yarare->field_0x2c &= ~0x4000;
    return yarare;
}

/* An enemy takes hold of the player: both turn to each other and go to the place x, y, z before the enemy.
   mode: who moves, 0 = the enemy, 1 = the player, 2 = both by half */
void EmCatchPLSet(cEm* em, float ang, u32 mode, float x, float y, float z, void (*func)(cPlayer*))
{
    Mtx mat;
    Vec pos;
    Vec ofs;
    float ang_y;

    ang_y = em->ang.y;
    ang_y += Muku(&em->pos, &pPL->pos, ang_y, PI);
    em->field_0x4a0 = Muku2(em->ang.y, LIMIT_ANGLE(ang_y), PI);
    ang_y = pPL->ang.y;
    ang_y += Muku(&pPL->pos, &em->pos, ang_y, PI);
    ang_y += ang;
    ang_y = LIMIT_ANGLE(ang_y);
    pPL->field_0x4a0 = Muku2(pPL->ang.y, ang_y, PI);
    ang_y = pPL->ang.y + pPL->field_0x4a0;
    PSMTXRotRad(mat, 'y', LIMIT_ANGLE(ang_y));
    TransMatrix(mat, pPL->pos);
    pos.x = x;
    pos.y = y;
    pos.z = z;
    PSMTXMultVec(mat, &pos, &pos);
    PSVECSubtract(&pos, &em->pos, &ofs);
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    switch (mode) {
    default:
    case 0:
        pPL->catch_ofs.x = 0.0f;
        pPL->catch_ofs.y = 0.0f;
        pPL->catch_ofs.z = 0.0f;
        em->catch_ofs = ofs;
        break;
    case 1:
        PSVECScale(&ofs, &pPL->catch_ofs, -1.0f);
        em->catch_ofs.x = 0.0f;
        em->catch_ofs.y = 0.0f;
        em->catch_ofs.z = 0.0f;
        break;
    case 2:
        PSVECScale(&ofs, &ofs, 0.5f);
        PSVECScale(&ofs, &pPL->catch_ofs, -1.0f);
        em->catch_ofs = ofs;
        break;
    }
    em->field_0x460 = em->pos;
    pPL->field_0x460 = pPL->pos;
    em->field_0x490 = pPL;
    pPL->field_0x490 = em;
    pPL->field_0x480 = em->field_0x480;
    SetPlDamage(em, func);
}

/* The same with his partner; here the place is before the partner. */
void EmCatchSubSet(cEm* em, cEm* sub, float ang, u32 mode, float x, float y, float z, void (*func)())
{
    Mtx mat;
    Vec pos;
    Vec ofs;
    float ang_y;

    ang_y = em->ang.y;
    ang_y += Muku(&em->pos, &sub->pos, ang_y, PI);
    em->field_0x4a0 = Muku2(em->ang.y, LIMIT_ANGLE(ang_y), PI);
    ang_y = sub->ang.y;
    ang_y += Muku(&sub->pos, &em->pos, ang_y, PI);
    ang_y += ang;
    sub->field_0x4a0 = Muku2(sub->ang.y, LIMIT_ANGLE(ang_y), PI);
    ang_y = em->ang.y + em->field_0x4a0;
    PSMTXRotRad(mat, 'y', LIMIT_ANGLE(ang_y));
    TransMatrix(mat, em->pos);
    pos.x = x;
    pos.y = y;
    pos.z = z;
    PSMTXMultVec(mat, &pos, &pos);
    PSVECSubtract(&pos, &sub->pos, &ofs);
    PSVECScale(&ofs, &ofs, -1.0f);
    sub->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    switch (mode) {
    default:
    case 0:
        sub->catch_ofs.x = 0.0f;
        sub->catch_ofs.y = 0.0f;
        sub->catch_ofs.z = 0.0f;
        em->catch_ofs = ofs;
        break;
    case 1:
        PSVECScale(&ofs, &sub->catch_ofs, -1.0f);
        em->catch_ofs.x = 0.0f;
        em->catch_ofs.y = 0.0f;
        em->catch_ofs.z = 0.0f;
        break;
    case 2:
        PSVECScale(&ofs, &ofs, 0.5f);
        PSVECScale(&ofs, &sub->catch_ofs, -1.0f);
        em->catch_ofs = ofs;
        break;
    }
    em->field_0x460 = em->pos;
    sub->field_0x460 = sub->pos;
    em->field_0x490 = sub;
    sub->field_0x490 = em;
    sub->field_0x480 = em->field_0x480;
    SetSubDamage(em, func);
}

/* Moves one that holds another: ang_rate and pos_rate of what is left of the turn and the way are done now. */
int EmCatchMotionMove(cEm* em, float ang_rate, float pos_rate)
{
    Vec v;
    cEm* other = em->field_0x490;

    PSVECSubtract(&other->pos, &other->field_0x460, &v);
    v.y = 0.0f;
    PSVECAdd(&em->pos, &v, &em->pos);
    PSVECScale(&em->catch_ofs, &v, pos_rate);
    v.y = 0.0f;
    PSVECAdd(&em->pos, &v, &em->pos);
    PSVECSubtract(&em->catch_ofs, &v, &em->catch_ofs);
    float y = em->ang.y;
    float ang_y = y;
    em->ang.y = ang_y + em->field_0x4a0;
    em->ang.y = LIMIT_ANGLE(em->ang.y);
    int ret = MotionMove(em, NULL);
    y = em->field_0x4a0 * ang_rate;
    em->field_0x4a0 -= y;
    ang_y += y;
    em->ang.y = ang_y;
    em->ang.y = LIMIT_ANGLE(em->ang.y);
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->field_0x460 = em->pos;
    return ret;
}

/* A point of a rack lies in the way. */
#define RACK_POINT_CK(px, pz)                                                                                          \
    v.x = px;                                                                                                          \
    v.y = 0.0f;                                                                                                        \
    v.z = pz;                                                                                                          \
    PSMTXMultVec(rack->field_0x10, &v, &v);                                                                            \
    PSMTXMultVec(mat, &v, &v);                                                                                         \
    if (v.x < 400.0f && v.x > -400.0f && v.z < 2000.0f && v.z > 0.0f && v.y < 1000.0f && v.y > -1000.0f) {             \
        return 0;                                                                                                      \
    }

/* Returns 0 when a rack stands before pos in the direction ang. */
int EmRackCk(cEm* em, tagVec* pos, float ang)
{
    Vec v;
    Mtx mat;

    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, *pos);
    if (!PSMTXInverse(mat, mat)) {
        PSMTXIdentity(mat);
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* rack = EmMgr.fastAt(i);
        if (!rack->isAlive()) {
            continue;
        }
        if (rack->id != 0x55) {
            continue;
        }
        if (rack->hp <= 0) {
            continue;
        }
        if (SQ_DIST(&em->pos, &rack->pos) > 25000000.0f) {
            continue;
        }
        EM_RACK_WORK* wk = &((cEmRack*)rack)->wk;
        float w = wk->w + 50.0f;
        float d = wk->d + 50.0f;
        RACK_POINT_CK(w, d);
        RACK_POINT_CK(w, -d);
        RACK_POINT_CK(-w, d);
        RACK_POINT_CK(-w, -d);
        RACK_POINT_CK(0.0f, -d);
        RACK_POINT_CK(0.0f, d);
    }
    return 1;
}

/* How much the player has to shoot with. */
int GetBulletPoint()
{
    u32 point = 0;
    u32 num;

    num = ItemMgr.bulletNumTotal(4);
    if (num) {
        point = num / 2 + 1;
    }
    num = ItemMgr.bulletNumTotal(0x18);
    if (num) {
        point += num * 4;
    }
    num = ItemMgr.bulletNumTotal(0x20);
    if (num) {
        point += num / 3 + 1;
    }
    num = ItemMgr.bulletNumTotal(0x72);
    if (num) {
        point += 5;
    }
    return point;
}

/* What the player has: a weapon that takes these bullets. */
#define HAVE_SHOTGUN (ItemMgr.num(0x2C) || ItemMgr.num(0x47) || ItemMgr.num(0x2D) || ItemMgr.num(0x94))
#define HAVE_TMP                                                                                                       \
    (ItemMgr.num(0x30) || ItemMgr.num(0x32) || ItemMgr.num(0x32) || ItemMgr.num(0x53) || ItemMgr.num(0x3E))
#define HAVE_RIFLE (ItemMgr.num(0x2E) || ItemMgr.num(0x2F))
#define HAVE_MINE (ItemMgr.num(0x29) || ItemMgr.num(0x2A))
#define HAVE_MAGNUM (ItemMgr.num(0x36) || ItemMgr.num(0xAB))
#define NO_WEAPON                                                                                                      \
    (!ItemMgr.num(0x37) && !ItemMgr.num(0x2C) && !ItemMgr.num(0x47) && !ItemMgr.num(0x53) && !ItemMgr.num(0x10) &&     \
     !ItemMgr.num(0x2D) && !ItemMgr.num(0x94) && !ItemMgr.num(0x2E) && !ItemMgr.num(0x2F) && !ItemMgr.num(0x30) &&     \
     !ItemMgr.num(0x32) && !ItemMgr.num(0x32) && !ItemMgr.num(0x3E) && !ItemMgr.num(0x34) && !ItemMgr.num(0x53) &&     \
     !ItemMgr.num(0x29) && !ItemMgr.num(0x2A) && !ItemMgr.num(0x36) && !ItemMgr.num(0xAB))

#define SET_ITEM(no, n)                                                                                                \
    id = no;                                                                                                           \
    num = n;                                                                                                           \
    return 1

/* a of them, or b if the chance of rate in 10 fails */
#define DROP_ITEM(no, rate, a, b)                                                                                      \
    {                                                                                                                  \
        item = no;                                                                                                     \
        u32 r = Rnd() % 10;                                                                                            \
        n = a;                                                                                                         \
        if (r >= rate) {                                                                                               \
            n = b;                                                                                                     \
        }                                                                                                              \
        SET_ITEM(item, n);                                                                                             \
    }

/* few of 32 times two shells, many of 32 times not more than three */
#define SHELL_NUM(few, many)                                                                                           \
    n = 2;                                                                                                             \
    if (r >= few) {                                                                                                    \
        n = 3;                                                                                                         \
    }                                                                                                                  \
    if (r >= many) {                                                                                                   \
        if (shell <= 9) {                                                                                              \
            n = 5;                                                                                                     \
        }                                                                                                              \
    }

/* Shells: the later in the game, the more. */
#define DROP_SHELL                                                                                                     \
    {                                                                                                                  \
        item = 0x18;                                                                                                   \
        u32 r = Rnd() & 0x1F;                                                                                          \
        switch (level) {                                                                                               \
        default:                                                                                                       \
        case 0:                                                                                                        \
            SHELL_NUM(13, 31)                                                                                          \
            break;                                                                                                     \
        case 1:                                                                                                        \
            SHELL_NUM(8, 26)                                                                                           \
            break;                                                                                                     \
        case 2:                                                                                                        \
            SHELL_NUM(4, 22)                                                                                           \
            break;                                                                                                     \
        }                                                                                                              \
        SET_ITEM(item, n);                                                                                             \
    }

#define DROP_TMP                                                                                                       \
    {                                                                                                                  \
        item = 0x20;                                                                                                   \
        u32 r = Rnd() % 10;                                                                                            \
        n = 30;                                                                                                        \
        if (r >= 5) {                                                                                                  \
            if (tmp <= 149) {                                                                                          \
                n = 50;                                                                                                \
            }                                                                                                          \
        }                                                                                                              \
        SET_ITEM(item, n);                                                                                             \
    }

#define DROP_HANDGUN                                                                                                   \
    {                                                                                                                  \
        id = 4;                                                                                                        \
        if (pG->stage < 2) {                                                                                           \
            num = 10;                                                                                                  \
        } else {                                                                                                       \
            if (Rnd() % 10 >= 5) {                                                                                     \
                num = 10;                                                                                              \
            } else {                                                                                                   \
                num = 15;                                                                                              \
            }                                                                                                          \
            if (no_weapon) {                                                                                           \
                if (Rnd() % 10 >= 5) {                                                                                 \
                    num = 20;                                                                                          \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        return 1;                                                                                                      \
    }

/* Bullets for a weapon that the player has, in room 0x11C. Returns 0 for none. */
int GetDropBulletR11C(u32& id, u32& num)
{
    u32 item;
    u32 n;
    u32 bullet = ItemMgr.bulletNumTotal(4);
    u32 shell = ItemMgr.bulletNumTotal(0x18);
    u32 tmp = ItemMgr.bulletNumTotal(0x20);
    ItemMgr.bulletNumTotal(0x46);
    ItemMgr.bulletNumTotal(0);
    u32 bullet_max;
    u32 shell_max;
    u32 no_weapon;
    u32 level;

    if (pG->field_0x7ec5 != 3) {
        bullet_max = 70;
        shell_max = 25;
    } else {
        bullet_max = 100;
        shell_max = 30;
    }
    no_weapon = 0;
    if (NO_WEAPON) {
        no_weapon = 1;
        bullet_max = 999;
    }
    level = 0;
    if (pG->field_0x7ec5 != 3) {
        if (pG->stage == 2) {
            level = 1;
        }
        if (pG->stage == 3) {
            level = 2;
        }
    }
    u8 rnd = Rnd() % 100;
    if (pG->field_0x7ec5 == 3 && shell < shell_max && HAVE_SHOTGUN) {
        if ((Rnd() & 0xF) >= 12) {
            DROP_SHELL;
        }
    }
    if (bullet < bullet_max / 2 || (bullet < bullet_max && Rnd() % 10 >= 5)) {
        DROP_HANDGUN;
    }
    rnd = Rnd() % 100;
    if ((shell < shell_max || (Rnd() & 0x1F) == 5) && rnd < 40 && shell < shell_max && HAVE_SHOTGUN) {
        DROP_SHELL;
    }
    if (rnd >= 25 && rnd < 33 && HAVE_RIFLE) {
        DROP_ITEM(7, 9, 2, 3);
    }
    if ((tmp < 200 || (Rnd() & 0x1F) == 5) && (rnd >= 35 && rnd < 75) && tmp < 200 && HAVE_TMP) {
        DROP_TMP;
    }
    return 0;
}

/* The same for the rest of the game. */
int GetDropBullet(u32& id, u32& num)
{
    u32 item = 4;
    u32 n;
    u8 rnd;

    if (SYS_CK(SYSTEM_FLAG_00)) {
        rnd = Rnd() % 100;
        if (rnd < 50) {
            id = 4;
            if (Rnd() % 10 >= 7) {
                num = 15;
            } else {
                num = 10;
            }
            return 1;
        }
        if (rnd < 90) {
            DROP_ITEM(0x20, 5, 30, 50);
        }
        if (rnd < 95) {
            DROP_ITEM(7, 8, 2, 3);
        }
        item = 1;
        SET_ITEM(item, 0);
    }
    if (SYS_CK(SYSTEM_FLAG_01)) {
        rnd = Rnd() % 100;
        switch (pG->field_0x7eea) {
        default:
        case 0:
        case 1:
            if (rnd < 55) {
                SET_ITEM(4, 0);
            }
            if (rnd < 90) {
                item = 0x18;
                if ((Rnd() & 0xF) == 5) {
                    n = 0;
                } else {
                    u32 r = Rnd() % 10;
                    n = 5;
                    if (r >= 5) {
                        n = 3;
                    }
                }
                SET_ITEM(item, n);
            }
            item = 1;
            SET_ITEM(item, 0);
        case 2:
            if (rnd < 30) {
                SET_ITEM(4, 0);
            }
            if (rnd < 65) {
                DROP_ITEM(0x20, 5, 30, 50);
            }
            if (rnd < 85) {
                item = 2;
                SET_ITEM(item, 0);
            }
            DROP_ITEM(7, 8, 2, 3);
        case 3:
            if (rnd < 75) {
                DROP_ITEM(0x20, 5, 30, 50);
            }
            item = 1;
            SET_ITEM(item, 0);
        case 4:
            if (rnd < 75) {
                DROP_ITEM(0x72, 6, 5, 10);
            }
            item = 0xE;
            SET_ITEM(item, 0);
        case 5:
            if (rnd < 25) {
                SET_ITEM(4, 0);
            }
            if (rnd < 70) {
                u32 r = Rnd() % 10;
                n = 3;
                if (r >= 8) {
                    n = 5;
                }
                id = 0;
                num = n;
            }
            if (rnd < 80) {
                DROP_ITEM(7, 8, 2, 3);
            }
            if (rnd < 90) {
                item = 1;
                SET_ITEM(item, 0);
            }
            if (rnd < 95) {
                item = 0xE;
                SET_ITEM(item, 0);
            }
            item = 2;
            SET_ITEM(item, 0);
        }
    }

    u32 bullet = ItemMgr.bulletNumTotal(4);
    u32 shell = ItemMgr.bulletNumTotal(0x18);
    u32 tmp = ItemMgr.bulletNumTotal(0x20);
    u32 magnum = ItemMgr.bulletNumTotal(0x46);
    u32 mine = ItemMgr.bulletNumTotal(0);
    u32 bullet_max;
    u32 shell_max;
    u32 no_weapon;
    u32 level;
    u32 rate;

    if (pG->field_0x7ec5 != 3) {
        bullet_max = 70;
        shell_max = 25;
    } else {
        bullet_max = 100;
        shell_max = 30;
    }
    if (SYS_CK(SYSTEM_FLAG_13)) {
        bullet_max = 100;
        shell_max = 30;
    }
    no_weapon = 0;
    if (NO_WEAPON) {
        bullet_max = 999;
        no_weapon = 1;
    }
    level = 0;
    if (pG->field_0x7ec5 != 3) {
        if (pG->stage == 2) {
            level = 1;
        }
        if (pG->stage == 3) {
            level = 2;
        }
        if (pG->stage >= 5) {
            level = 2;
        }
    }
    if (Rnd() % 100 >= 61) {
        if (pG->field_0x7ec5 == 3 && shell < shell_max && HAVE_SHOTGUN) {
            if ((Rnd() & 0xF) >= 12) {
                DROP_SHELL;
            }
        }
        if (bullet < bullet_max / 2 || (bullet < bullet_max && Rnd() % 10 >= 5)) {
            DROP_HANDGUN;
        }
    }
    if (ItemMgr.num(0x37) && Rnd() % 100 >= 80) {
        DROP_ITEM(0x1A, 8, 5, 0);
    }
    rnd = Rnd() % 100;
    if ((shell < shell_max || (Rnd() & 0x1F) == 5) && rnd < 20 && shell < shell_max && HAVE_SHOTGUN) {
        DROP_SHELL;
    }
    if (rnd >= 25 && rnd < 33 && HAVE_RIFLE) {
        DROP_ITEM(7, 9, 2, 3);
    }
    if ((tmp < 200 || (Rnd() & 0x1F) == 5) && (rnd >= 35 && rnd < 55) && tmp < 200 && HAVE_TMP) {
        DROP_TMP;
    }
    if ((mine < 15 || (Rnd() & 0x3F) == 5) && (rnd >= 67 && rnd < 70) && HAVE_MINE) {
        DROP_ITEM(0, 9, 3, 5);
    }
    if ((magnum < 10 || (Rnd() & 0x3F) == 5) && (rnd >= 70 && rnd < 80) && magnum < 10 && HAVE_MAGNUM) {
        DROP_ITEM(0x46, 7, 3, 5);
    }
    if (rnd >= 90 && rnd < 93) {
        u8 kind = Rnd() % 5;
        switch (kind) {
        default:
        case 0:
        case 1:
            item = 1;
            break;
        case 2:
        case 3:
            item = 2;
            break;
        case 4:
            item = 0xE;
            break;
        }
        if (SYS_CK(SYSTEM_FLAG_13)) {
            if (ItemMgr.num(0x10) && Rnd() % 100 < 75) {
                SET_ITEM(0x11, 1);
            }
        }
        SET_ITEM(item, 0);
    }
    rate = pG->field_0x7ec5 == 3 ? 5 : 9;
    if (shell < shell_max && HAVE_SHOTGUN && Rnd() % 10 >= rate) {
        DROP_SHELL;
    }
    rate = pG->field_0x7ec5 == 3 ? 5 : 9;
    if (tmp < 200 && HAVE_TMP && Rnd() % 10 >= rate) {
        DROP_TMP;
    }
    if (ItemMgr.num(0x36) && magnum < 10 && Rnd() % 10 >= 8) {
        DROP_ITEM(0x46, 8, 3, 5);
    }
    if (HAVE_RIFLE && Rnd() % 100 >= 92) {
        DROP_ITEM(7, 9, 2, 3);
    }
    if (HAVE_MINE && Rnd() % 100 >= 97) {
        DROP_ITEM(0, 9, 3, 5);
    }
    if (Rnd() % 100 >= 61) {
        if (pG->field_0x7ec5 == 3 && shell < shell_max && HAVE_SHOTGUN) {
            if ((Rnd() & 0xF) >= 12) {
                DROP_SHELL;
            }
        }
        if (bullet < bullet_max) {
            DROP_HANDGUN;
        }
    }
    return 0;
}

/* How much the player has to heal himself with. */
int GetRecoveryPoint()
{
    int point = ItemMgr.num(6);

    point += ItemMgr.num(5);
    point += ItemMgr.num(0x12);
    point += ItemMgr.num(0x13);
    point += ItemMgr.num(0x15);
    point += ItemMgr.num(0x14);
    point += ItemMgr.num(0x16) * 2;
    return point;
}

/* A dead enemy leaves what it has, or something by chance. */
void EmSetDropItem(cEm* em)
{
    if (em->field_0x4b4 == 0xFFFF) {
        return;
    }
    if (em->be_flag & 0x10000) {
        return;
    }
    em->be_flag |= 0x10000;
    if (em->field_0x4b4) {
        if (SceAtItemFindFlgCk(em->field_0x4b8, em->field_0x4ba)) {
            return;
        }
        SceAtItemFlgOn(em->field_0x4b8, em->field_0x4ba);
        SceAtItemFindFlgOn(em->field_0x4b8, em->field_0x4ba);
        u32 id;
        u32 num;
        Vec ang;
        ang.x = 0.0f;
        ang.y = em->ang.y;
        ang.z = 1.0f;
        if (SceAtCheckSystemItemSet(em->field_0x4b4, id, num, em->pos, ang) != 1) {
            return;
        }
        if (em->field_0x4b4 != id) {
            em->field_0x4b4 = id;
            em->field_0x4b6 = num;
        }
        if (TrolleyItemSetCk(&em->pos, em->field_0x4b4, em->field_0x4b6)) {
            return;
        }
        if (BullItemSetCk(&em->pos, em->field_0x4b4, em->field_0x4b6)) {
            return;
        }
        SceAtCancelItemAt(em);
        SceAtCreateItemAt(em->pos, em->field_0x4b4, em->field_0x4b6, em->field_0x4cb, -1, NULL, -1);
    } else {
        RandomItemSet(em);
    }
}

void EmReserveDropItem(cEm* em)
{
    u32 id;
    u32 num;

    if (em->field_0x4b4 == 0xFFFF) {
        return;
    }
    if (em->be_flag & 0x10000) {
        return;
    }
    if (em->field_0x4b4) {
        if (SceAtCheckSystemItemSet(em->field_0x4b4, id, num, vecZero, vecZero) != 1) {
            return;
        }
        if (em->field_0x4b4 != id) {
            em->field_0x4b4 = id;
            em->field_0x4b6 = num;
        }
        SceAtItemFlgOn(em->field_0x4b8, em->field_0x4ba);
        SceAtReserveItemAt(em, em->pos, em->field_0x4b4, em->field_0x4b6, em->field_0x4cb, -1);
    }
}

void RandomItemSet(cEm* em)
{
    u32 id;
    u32 num;

    if (RandomItemCk(em->id, id, num, 0) != 1) {
        return;
    }
    if (TrolleyItemSetCk(&em->pos, id, num)) {
        return;
    }
    if (BullItemSetCk(&em->pos, id, num)) {
        return;
    }
    SceAtCreateItemAt(em->pos, id, num, -1, -1, NULL, -1);
}

/* Money: base + 4 to base + 24, by 5; now and then much more. */
#define DROP_MONEY(base, more)                                                                                         \
    {                                                                                                                  \
        item = 0x78;                                                                                                   \
        n = base + Rnd() % 6 + Rnd() % 6 + Rnd() % 6 + Rnd() % 6;                                                      \
        n *= 5;                                                                                                        \
        n -= n % 10;                                                                                                   \
        if ((Rnd() & 0x3F) == 30) {                                                                                    \
            n = (Rnd() & 0xF) ? 330 : more;                                                                            \
        }                                                                                                              \
        SET_ITEM(item, n);                                                                                             \
    }

#define DROP_MONEY_EM                                                                                                  \
    if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01)) {                                                            \
        return 0;                                                                                                      \
    }                                                                                                                  \
    switch (em_id) {                                                                                                   \
    case 0x11:                                                                                                         \
    case 0x14:                                                                                                         \
    case 0x19:                                                                                                         \
    case 0x1A:                                                                                                         \
    case 0x1B:                                                                                                         \
    case 0x1C:                                                                                                         \
    case 0x1D:                                                                                                         \
    case 0x1E:                                                                                                         \
    case 0x1F:                                                                                                         \
    case 0x20:                                                                                                         \
    case 0x22:                                                                                                         \
    case 0x36:                                                                                                         \
        DROP_MONEY(20, 1980);                                                                                          \
    default:                                                                                                           \
        DROP_MONEY(10, 990);                                                                                           \
    }

/* What an enemy leaves by chance. flag: 1 = in any case something. Returns 0 for nothing. */
int RandomItemCk(u8 em_id, u32& id, u32& num, u32 flag)
{
    u8 rnd = Rnd() % 100;
    u32 bullet = GetBulletPoint();
    u32 recovery = GetRecoveryPoint();
    u32 limit;
    u32 heal_max;
    u32 item;
    u32 n;

    switch (em_id) {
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
    case 0x22:
    case 0x36:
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
    case 0x4C:
    case 0x4D:
    case 0x4F:
        if (pG->field_0x7ec5 == 3 || pG->stage < 2 || SYS_CK(SYSTEM_FLAG_13)) {
            limit = 17;
        } else {
            limit = 20;
        }
        if (rnd < limit) {
            DROP_MONEY_EM;
        }
    case 0x25:
        if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_13)) {
            if (rnd < 47) {
                No_drop_cnt = 0;
                break;
            }
        } else {
            if (pG->field_0x7ec5 == 3) {
                limit = 47;
            } else if (bullet >= 176) {
                limit = 35;
                if (pG->stage <= 1) {
                    limit = 30;
                }
            } else if (bullet < 125 && pG->stage >= 2) {
                limit = 65;
                if (pG->stage <= 1) {
                    limit = 50;
                }
            } else {
                limit = 50;
                if (pG->stage <= 1) {
                    limit = 40;
                }
            }
            if (rnd < limit) {
                No_drop_cnt = 0;
                break;
            }
            if (em_id == 0x25 && bullet < 100 && rnd < 75) {
                No_drop_cnt = 0;
                break;
            }
        }
        if (No_drop_cnt >= 3 && Rnd() % 10 >= 5) {
            No_drop_cnt = 0;
            break;
        }
        if (No_drop_cnt >= (bullet < 80 ? 4 : 6)) {
            No_drop_cnt = 0;
            break;
        }
        if (flag & 1) {
            No_drop_cnt = 0;
            break;
        }
        No_drop_cnt++;
        return 0;
    case 0x23: {
        item = 0x78;
        n = Rnd() % 3 * 10 + 20;
        if ((Rnd() & 3) == 0) {
            if (Rnd() & 1) {
                n = (Rnd() & 1) * 10 + 10;
            } else {
                n = (Rnd() & 1) * 10 + 40;
            }
        }
        SET_ITEM(item, n);
    }
    case 0x3C:
        if (rnd < 41) {
            break;
        }
        return 0;
    case 0x2D:
        if (rnd < 61) {
            break;
        } else {
            item = 0xB9;
            u8 r = Rnd() % 100;
            if (r <= 49) {
                item = 0xBA;
            }
            if (r <= 12) {
                item = 0xBB;
            }
            n = 1;
            SET_ITEM(item, n);
        }
    case 0x3A:
        break;
    default:
        return 0;
    }

    if (pG->field_0x7eea != 1 && bullet < 30 && Rnd() % 10 >= 5) {
        if (GetDropBullet(id, num)) {
            return 1;
        }
    }
    if (pG->room_no == 0x11C) {
        if (GetDropBulletR11C(id, num)) {
            return 1;
        }
    }
    heal_max = 1;
    if (pG->rank <= 3) {
        heal_max = 3;
    }
    if (pG->rank <= 1) {
        heal_max = 5;
    }
    if (pG->rank >= 7) {
        heal_max = 0;
    }
    if (recovery <= heal_max) {
        if (recovery == 0) {
            No_drop_cnt2++;
        }
        if (Rnd() % 10 >= 8 || No_drop_cnt2 >= 3) {
            if (pG->pl_life <= 500) {
                item = 5;
                if (Rnd() % 100 >= 25) {
                    item = 6;
                }
            } else {
                item = 6;
                if (ItemMgr.num(6) && Rnd() % 100 >= 75) {
                    item = 0x19;
                }
            }
            No_drop_cnt2 = 0;
            SET_ITEM(item, 0);
        }
    }
    if (pG->field_0x7eea == 1) {
        return 0;
    }
    if (GetDropBullet(id, num)) {
        return 1;
    }
    if (SYS_CK(SYSTEM_FLAG_00)) {
        return 0;
    }
    if (SYS_CK(SYSTEM_FLAG_01)) {
        return 0;
    }
    if (em_id == 0x2D) {
        if (Rnd() & 3) {
            item = 0xB9;
        } else {
            if (Rnd() & 3) {
                item = 0xBA;
            } else {
                item = 0xBB;
            }
        }
        n = 1;
        SET_ITEM(item, n);
    }
    if (flag & 1) {
        if (RandomItemCk(em_id, id, num, 0) == 1) {
            return 1;
        }
        DROP_MONEY(20, 990);
    }
    switch (em_id) {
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
    case 0x22:
    case 0x36:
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
    case 0x4C:
    case 0x4D:
    case 0x4F:
        DROP_MONEY_EM;
    }
    return 0;
}

/* parts: with it the water has to be higher than this part, too */
int CheckInWater(cEm* em, u32 parts)
{
    float height;

    if (!GetWaterHeight(em->pos, &height) || em->pos.y > height) {
        return 0;
    }
    if (parts && em->getPartsPtr(parts)->world.y + 300.0f < height) {
        return 0;
    }
    return 1;
}

int HandgunCk(u16 wep)
{
    switch (wep) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x11:
    case 0x26:
    case 0x2B:
        return 1;
    }
    return 0;
}

/* Where the player will be when he goes on for rate frames. */
void GetPlPos(tagVec* pos, float rate, cEm* pl)
{
    Vec v;

    if (pl == NULL) {
        pl = pPL;
    }
    cParts* parts = pl->getPartsPtr(0);
    PSVECSubtract(&parts->world, &parts->field_0xb0, &v);
    PSVECScale(&v, &v, rate);
    PSVECAdd(&pl->pos, &v, pos);
}

/* An item that falls on the trolley goes with it. */
int TrolleyItemSetCk(tagVec* pos, u16 id, u32 num)
{
    Vec local;
    u8 parts;

    if (pG->room_no != 0x21B) {
        return 0;
    }
    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObj* obj = ObjMgr.fastAt(i);
        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != 0x3B) {
            continue;
        }
        if (((cObjTrolley*)obj)->ckTrolleyRide(pos, &parts, &local)) {
            SceAtCreateItemAt(local, id, num, -1, -1, obj, parts);
            return 1;
        }
    }
    return 0;
}

/* The same for the bulldozer. */
int BullItemSetCk(tagVec* pos, u16 id, u32 num)
{
    Vec local;
    u8 parts;

    if (pG->room_no != 0x30F && pG->room_no != 0x334) {
        return 0;
    }
    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObj* obj = ObjMgr.fastAt(i);
        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != 0x3E) {
            continue;
        }
        if (((cObjBull*)obj)->ckBullRide(pos, &parts, &local)) {
            SceAtCreateItemAt(local, id, num, -1, -1, obj, parts);
            return 1;
        }
    }
    return 0;
}

void adjust_add_set(tagVec add)
{
    adjust_add = add;
}

/* Takes a point along with the trolley or the bulldozer it is on. */
int VehicleAdjust(tagVec* pos)
{
    Vec moved;

    if (pG->room_no == 0x21B) {
        for (cObj* obj = ObjMgr.getActiveWork(); obj; obj = ObjMgr.getNext(obj)) {
            if (obj->id == 0x3B && ((cObjTrolley*)obj)->ckTrolleyRideAdjust(pos, &moved)) {
                *pos = moved;
                return 1;
            }
        }
    }
    if (pG->room_no == 0x30F || pG->room_no == 0x334) {
        for (cObj* obj = ObjMgr.getActiveWork(); obj; obj = ObjMgr.getNext(obj)) {
            if (obj->id == 0x3E && ((cObjBull*)obj)->ckBullRideAdjust(pos, &moved)) {
                *pos = moved;
                return 1;
            }
        }
        PSVECAdd(&adjust_add, pos, pos);
    }
    return 0;
}
