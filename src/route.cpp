#include "route.h"
#include "atari.h"
#include "em.h"
#include "global.h"
#include "libc.h"
#include "math.h"
#include "player.h"
#include "sub.h"
#include "vu0math.h"

#define PI 3.1415927f

/* The enemy whose turn it is to look for a way */
cEm* pEm10Rck = NULL;

static int hitCheck(tagVec* from, tagVec* to, u32 atari, u32 flag);
static int getNearPointEm(cEm* em, int no_hit, u32 atari);
static int getNearPoint(tagVec* pos, int no_hit, u32 atari);

/* Each time the next one of the enemies that look for a way gets its turn. */
void RouteCk()
{
    cEm* first = NULL;
    cEm* next = NULL;
    u32 num = EmMgr.getArrayNum();

    for (u32 i = 0; i < num; i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive()) {
            em->field_0x4c2 = 0;
            if (em->field_0x4c7) {
                if (next == NULL) {
                    if (em > pEm10Rck) {
                        next = em;
                    }
                }
                if (first == NULL) {
                    first = em;
                }
            }
        }
    }
    pPL->field_0x4c2 = 0;
    if (next) {
        pEm10Rck = next;
    } else {
        pEm10Rck = first;
    }
}

int RouteCkTiming(cEm* em)
{
    return em != pEm10Rck;
}

/* The place to go to next on the way to another one. Returns 1 when the way is straight. */
int RouteCkToEm(cEm* em, cEm* target, tagVec* pos, u32 flag)
{
    Vec from, to;
    u32 atari = em->atari_info.flag;

    from = em->pos;
    from.y += 500.0f;
    if (em->id == 3) {
        flag |= 4;
    }
    to = target->pos;
    to.y += 500.0f;
    if (!(flag & 1)) {
        if (pG->route == NULL) {
            *pos = target->pos;
            return 1;
        }
        if (hitCheck(&from, &to, atari, flag) == 0) {
            Vec mid;
            PosToPos(&from, &to, &mid, 0.33f);
            if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                PosToPos(&from, &to, &mid, 0.66f);
                if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                    *pos = target->pos;
                    return 1;
                }
            }
        }
    }
    em->field_0x4c3 = em->field_0x4c5 = getNearPointEm(em, 0, atari);
    em->field_0x4c4 = target->field_0x4c5 = getNearPointEm(target, 0, atari);
    if (em->field_0x4c3 == -1 || em->field_0x4c4 == -1) {
        *pos = target->pos;
        return 1;
    }
    int next = ROUTE_NEXT(em->field_0x4c3, em->field_0x4c4);
    if (next == -1) {
        *pos = target->pos;
        return 1;
    }
    if (flag & 1) {
        if (next == em->field_0x4c4) {
            if (2000.0f > ABSF(from.y - to.y)) {
                if (pG->route == NULL || hitCheck(&from, &to, atari, flag) == 0) {
                    *pos = target->pos;
                    return 1;
                }
            }
        }
    }
    ROUTE_POINT* p = ROUTE_POINTS();
    f32 dx = em->pos.x - p[em->field_0x4c3].pos.x;
    f32 dz = em->pos.z - p[em->field_0x4c3].pos.z;
    atari |= 0x80;
    if (dx * dx + dz * dz < 62500.0f || (next != em->field_0x4c3 && hitCheck(&from, &p[next].pos, atari, flag) == 0)) {
        em->field_0x4c3 = next;
    }
    *pos = ROUTE_POINTS()[em->field_0x4c3].pos;
    return 0;
}

/* The place to go to next on the way from another one. */
void RouteCkEscEm(cEm* em, cEm* target, tagVec* pos)
{
    u32 atari = em->atari_info.flag;

    PSVECSubtract(&em->pos, &target->pos, (Vec*)pos);
    PSVECAdd((Vec*)pos, &em->pos, (Vec*)pos);
    em->field_0x4c5 = getNearPointEm(em, 0, atari);
    if (em->field_0x4c5 == -1) {
        return;
    }
    ROUTE_POINT* p = &ROUTE_POINTS()[em->field_0x4c5];
    *pos = p->pos;
    if (p->link_num == 0) {
        return;
    }
    f32 ang = GetXZAngle(&em->pos, &target->pos);
    f32 max = 0.0f;
    for (u32 i = 0; i < p->link_num; i++) {
        ROUTE_LINK* link = &ROUTE_LINKS()[p->link + i];
        ROUTE_POINT* q = &ROUTE_POINTS()[link->point];
        f32 d = ABSF(Muku(&em->pos, &q->pos, ang, PI));
        if (d < max) {
            continue;
        }
        if (ABSF(q->pos.y - em->pos.y) > 1000.0f) {
            continue;
        }
        max = d;
        *pos = q->pos;
    }
}

/* RouteCkToEm for a place. height gets the largest difference in height on the way. */
int RouteCkToPos(cEm* em, tagVec* target, tagVec* pos, u32 flag, float* height)
{
    Vec from, to;
    u32 atari = em->atari_info.flag;

    from = em->pos;
    from.y += 500.0f;
    if (em->id == 3) {
        flag |= 4;
    }
    to = *target;
    to.y += 500.0f;
    if (!(flag & 1)) {
        if (pG->route == NULL) {
            *pos = *target;
            if (height) {
                *height = from.y - to.y;
                *height = ABSF(*height);
            }
            return 1;
        }
        if (hitCheck(&from, &to, atari, flag) == 0) {
            Vec mid;
            PosToPos(&from, &to, &mid, 0.33f);
            if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                PosToPos(&from, &to, &mid, 0.66f);
                if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                    *pos = *target;
                    if (height) {
                        *height = from.y - to.y;
                        *height = ABSF(*height);
                    }
                    return 1;
                }
            }
        }
    }
    em->field_0x4c3 = em->field_0x4c5 = getNearPointEm(em, 0, atari);
    em->field_0x4c4 = getNearPoint(&to, 0, atari);
    if (em->field_0x4c3 == -1 || em->field_0x4c4 == -1) {
        *pos = *target;
        if (height) {
            *height = from.y - to.y;
            *height = ABSF(*height);
        }
        return 1;
    }
    s8* table = ROUTE_TABLE();
    int next = table[pG->route->point_num * em->field_0x4c3 + em->field_0x4c4];
    if (next == -1) {
        *pos = *target;
        if (height) {
            *height = from.y - to.y;
            *height = ABSF(*height);
        }
        return 1;
    }
    if (flag & 1) {
        if (next == em->field_0x4c4) {
            if (2000.0f > ABSF(from.y - to.y)) {
                if (pG->route == NULL || hitCheck(&from, &to, atari, flag) == 0) {
                    *pos = *target;
                    if (height) {
                        *height = from.y - to.y;
                        *height = ABSF(*height);
                    }
                    return 1;
                }
            }
        }
    }
    ROUTE_POINT* p = ROUTE_POINTS();
    f32 dx = em->pos.x - p[em->field_0x4c3].pos.x;
    f32 dz = em->pos.z - p[em->field_0x4c3].pos.z;
    atari |= 0x80;
    if (dx * dx + dz * dz < 62500.0f || (next != em->field_0x4c3 && hitCheck(&from, &p[next].pos, atari, flag) == 0)) {
        em->field_0x4c3 = next;
    }
    *pos = ROUTE_POINTS()[em->field_0x4c3].pos;
    if (height) {
        f32 max = from.y - to.y;
        max = ABSF(max);
        next = em->field_0x4c3;
        next = table[pG->route->point_num * next + em->field_0x4c4];
        while (next != -1) {
            f32 d = from.y - ROUTE_POINTS()[next].pos.y;
            d = ABSF(d);
            if (max < d) {
                max = d;
            }
            if (next == em->field_0x4c4) {
                break;
            }
            next = table[pG->route->point_num * next + em->field_0x4c4];
        }
        *height = max;
    }
    return 0;
}

/* The place to go to next on the way from one place to another. Returns 1 when the way is straight. */
int RouteCkPosToPos(tagVec* start, tagVec* target, tagVec* pos)
{
    Vec from, to;

    from = *start;
    to = *target;
    from.y += 500.0f;
    to.y += 500.0f;
    if (pG->route == NULL) {
        *pos = *target;
        return 1;
    }
    if (hitCheck(&from, &to, 0, 0) == 0) {
        Vec mid;
        PosToPos(&from, &to, &mid, 0.33f);
        if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
            PosToPos(&from, &to, &mid, 0.66f);
            if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                *pos = *target;
                return 1;
            }
        }
    }
    int no = getNearPoint(&from, 0, 0);
    if (no == -1) {
        *pos = *target;
        return 1;
    }
    int end = getNearPoint(&to, 0, 0);
    if (end == -1) {
        *pos = *target;
        return 1;
    }
    int next = ROUTE_NEXT(no, end);
    if (next == -1) {
        *pos = *target;
        return 1;
    }
    ROUTE_POINT* p = ROUTE_POINTS();
    f32 dx = from.x - p[no].pos.x;
    f32 dz = from.z - p[no].pos.z;
    if (dx * dx + dz * dz < 62500.0f) {
        *pos = p[next].pos;
        return 0;
    }
    if (hitCheck(&from, &p[next].pos, 0, 0) == 0) {
        *pos = ROUTE_POINTS()[next].pos;
        return 0;
    }
    *pos = ROUTE_POINTS()[no].pos;
    return 0;
}

static inline int getNearPoint(tagVec* pos)
{
    return getNearPoint(pos, 0, 0);
}

/* Is there a way between two places? */
int RouteCkConnectPosCk(tagVec* a, tagVec* b)
{
    int from = getNearPoint(a);
    if (from == -1) {
        return 0;
    }
    int to = getNearPoint(b);
    if (to == -1) {
        return 0;
    }
    return ROUTE_NEXT(from, to) != -1;
}

inline f32 getDistance(tagVec* a, tagVec* b)
{
    return SQRTF((a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z));
}

/* The length of the way between two places. */
float RouteCkPosToPosDis(tagVec* a, tagVec* b)
{
    if (pG->room_no != 0x11C) {
        Vec from, to;
        from = *a;
        to = *b;
        from.y += 500.0f;
        to.y += 500.0f;
        if (pG->route) {
            if (hitCheck(a, b, 0, 0) == 0) {
                Vec mid;
                PosToPos(&from, &to, &mid, 0.33f);
                if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                    PosToPos(&from, &to, &mid, 0.66f);
                    if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                        return getDistance(a, b);
                    }
                }
            }
            int start = getNearPoint(a, 0, 0);
            if (start == -1) {
                return getDistance(a, b);
            }
            int end = getNearPoint(b, 0, 0);
            if (end == -1) {
                return getDistance(a, b);
            }
            return RouteCkGetDist(start, end);
        }
    }
    return getDistance(a, b);
}

void RouteCkGetPoint(int no, tagVec* pos)
{
    *pos = pG->route ? ROUTE_POINTS()[no].pos : (Vec){ 0.0f, 0.0f, 0.0f };
}

int RouteCkGetPointNumber()
{
    int num = -1;

    if (pG->route) {
        num = pG->route->point_num;
    }
    return num;
}

/* The length of the way between two points. */
float RouteCkGetDist(int from, int to)
{
    Vec d;
    f32 dist = 0.0f;

    if (from == to) {
        return dist;
    }
    s8* table = ROUTE_TABLE();
    ROUTE_POINT* p = &ROUTE_POINTS()[from];
    ROUTE_POINT* q;
    do {
        Vec a = { p->pos.x, p->pos.y, p->pos.z, 1.0f };
        int next = table[pG->route->point_num * from + to];
        if (next == -1) {
            p = &ROUTE_POINTS()[from];
            q = &ROUTE_POINTS()[to];
            Vec c = { p->pos.x, p->pos.y, p->pos.z, 1.0f };
            Vec e = { q->pos.x, q->pos.y, q->pos.z, 1.0f };
            PSVECSubtract(&c, &e, &d);
            return PSVECMag(&d);
        }
        q = &ROUTE_POINTS()[next];
        from = next;
        Vec b = { q->pos.x, q->pos.y, q->pos.z, 1.0f };
        p = q;
        PSVECSubtract(&a, &b, &d);
        dist += PSVECMag(&d);
    } while (from != to);
    return dist;
}

int RouteCkGetNearPoint(tagVec* pos)
{
    return getNearPoint(pos, 0, 0);
}

/* Is there anything between two places? */
static int hitCheck(tagVec* from, tagVec* to, u32 atari, u32 flag)
{
    Vec a, b;
    u32 mask = 0x383070;

    atari |= 0x4000;
    a = *from;
    if (flag & 2) {
        mask = 0x383078;
    }
    b = *to;
    if (!(flag & 4)) {
        mask |= 0x40000;
    }
    return SatMgr.hitCheck(a, b, NULL, NULL, atari, mask);
}

/* The nearest point of an enemy, looked for once in a round. */
static int getNearPointEm(cEm* em, int no_hit, u32 atari)
{
    if (em->field_0x4c2 & 1) {
        return em->field_0x4c5;
    }
    em->field_0x4c2 |= 1;
    return getNearPoint(&em->pos, no_hit, atari);
}

/* The nearest point that can be reached straight from a place, out of the ten nearest ones. */
static int getNearPoint(tagVec* pos, int no_hit, u32 atari)
{
    f32 dist[10];
    int no[10];
    int i, j, k;

    memset(no, 0, sizeof(no));
    if (pG->route == NULL) {
        return -1;
    }
    int point_num = pG->route->point_num;
    if (point_num == 0) {
        return -1;
    }
    int num = point_num;
    if (num > 10) {
        num = 10;
    }
    for (i = 0; i < num; i++) {
        dist[i] = 1e16f;
    }
    ROUTE_POINT* p = ROUTE_POINTS();
    for (i = 0; i < point_num; i++, p++) {
        f32 d = (pos->x - p->pos.x) * (pos->x - p->pos.x) + (pos->y - p->pos.y) * (pos->y - p->pos.y) +
                (pos->z - p->pos.z) * (pos->z - p->pos.z);
        for (j = num; j > 0; j--) {
            if (dist[j - 1] < d) {
                break;
            }
        }
        if (j < num) {
            for (k = num - 1; k > j; k--) {
                no[k] = no[k - 1];
                dist[k] = dist[k - 1];
            }
            no[j] = i;
            dist[j] = d;
        }
    }
    if (no_hit) {
        return (s8)no[0];
    }
    Vec from;
    p = ROUTE_POINTS();
    from = *pos;
    from.y += 500.0f;
    int* n = no;
    for (i = 0; i < num; i++, n++) {
        if (hitCheck(&from, &p[*n].pos, atari, 0) == 0) {
            return (s8)*n;
        }
    }
    return -1;
}
