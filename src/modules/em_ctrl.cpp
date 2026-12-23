/* Ways of leading an enemy: over a list of places, on patrol, on guard. */
#include "em_ctrl.h"
#include "libc.h"
#include "math.h"
#include "player.h"
#include "ps2mtx.h"
#include "sce_sys.h"
#include "vu0math.h"

bool cEmControl::SetControl(int no, tagVec* pos, int num, bool flag)
{
    if (!em.setPtr(no, -1, flag)) {
        return false;
    }
    on = 1;
    SetTargetPos(pos, num);
    return true;
}

bool cEmControl::SetControl(int no, TarWork* tbl, int num, bool flag)
{
    if (!em.setPtr(no, -1, flag)) {
        return false;
    }
    on = 1;
    SetTargetTbl(tbl, num);
    return true;
}

void cEmControl::SetTargetPos(tagVec* pos, int num)
{
    old = 0;
    now = 0;
    memset(target, 0, sizeof(TarWork));
    this->num = num;
    if (num >= 16) {
        this->num = 15;
    }
    for (int i = 0; i < this->num; i++) {
        *(tagVec*)&target[i].pos = pos[i];
    }
}

void cEmControl::SetTargetTbl(TarWork* tbl, int num)
{
    old = 0;
    now = 0;
    memset(target, 0, sizeof(TarWork));
    this->num = num;
    if (num >= 16) {
        this->num = 15;
    }
    for (int i = 0; i < this->num; i++) {
        target[i] = tbl[i];
    }
}

/* The enemy is free again and goes for the player. */
void cEmControl::EndControl()
{
    cEmWrap* wrap = &em;

    on = 0;
    if (wrap->isActive()) {
        wrap->setGoto(&pPL->pos, 0);
        wrap->setCharacter(0);
        cEm* ptr = wrap->getPtr();
        if (ptr) {
            ptr->setRno(1, 0, 0, 0);
        }
    }
}

bool cEmPatrol::SetPatrol(int no, tagVec* pos, int num, u8 level, bool flag)
{
    if (!SetControl(no, pos, num, flag)) {
        return false;
    }
    SceExec(SCE_TASK_ANY, (void*)TaskMove, this, level, SCE_PRIORITY_2, NULL);
    return true;
}

void cEmPatrol::TaskMove(cEmPatrol* patrol)
{
    cEmWrap* wrap = &patrol->em;

    for (;;) {
        if (patrol->on && wrap->ckFindPL() != true && wrap->isActive()) {
            if (wrap->ckGoto() != 6) {
                wrap->setGoto(&patrol->target[patrol->now].pos, 6);
                patrol->old = patrol->now;
                patrol->now++;
                patrol->now = ROUND_LIMIT(patrol->now, 0, patrol->num - 1);
            }
            SceSleep(1);
        } else {
            break;
        }
    }
    SceExit();
}

bool cEmRouteRun::SetRouteRun(int no, tagVec* pos, int num, u8 level, bool flag)
{
    if (!SetControl(no, pos, num, flag)) {
        return false;
    }
    SceExec(SCE_TASK_ANY, (void*)TaskMove, this, level, SCE_PRIORITY_2, NULL);
    return true;
}

bool cEmRouteRun::SetRouteRun2(int no, tagVec* pos, int num, u8 level, bool flag)
{
    if (!SetControl(no, pos, num, flag)) {
        return false;
    }
    SceExec(SCE_TASK_ANY, (void*)TaskMove2, this, level, SCE_PRIORITY_2, NULL);
    return true;
}

void cEmRouteRun::TaskMove(cEmRouteRun* run)
{
    cEmWrap* wrap = &run->em;

    for (;;) {
        if (!run->on || !wrap->isActive()) {
            break;
        }
        if (wrap->ckGoto() != 1) {
            Vec* pos = &run->target[run->now].pos;
            wrap->setGoto(pos, 1);
            run->old = run->now;
            run->now++;
            bool next = true;
            if (run->now >= run->num) {
                next = false;
            }
            if (!next) {
                wrap->setGoto(pos, 0xB);
                break;
            }
        }
        SceSleep(1);
    }
    SceExit();
}

void cEmRouteRun::TaskMove2(cEmRouteRun* run)
{
    cEmWrap* wrap = &run->em;

    for (;;) {
        if (!run->on || !wrap->isActive()) {
            break;
        }
        if (wrap->ckGoto() != 0xD) {
            Vec* pos = &run->target[run->now].pos;
            wrap->setGoto(pos, 0xD);
            run->old = run->now;
            run->now++;
            if (run->now >= run->num) {
                wrap->setGoto(pos, 0xD);
                break;
            }
        }
        SceSleep(1);
    }
    SceExit();
}

bool cEmGuard::SetGuard(int no, tagVec* pos, int num, float ang, bool (*func)(cEmWrap*), u8 level, bool flag)
{
    if (!SetControl(no, pos, num, flag)) {
        return false;
    }
    SceExec(SCE_TASK_ANY, (void*)TaskMove, this, level, SCE_PRIORITY_2, NULL);
    this->ang = ang;
    guard_r = em.getGuard_r();
    this->func = func;
    field_0x234 = 0;
    return true;
}

void cEmGuard::TaskMove(cEmGuard* guard)
{
    cEmWrap* wrap = &guard->em;

    wrap->setGoto(&pPL->pos, 0xB);
    for (;;) {
        if (!guard->on || !wrap->isActive()) {
            break;
        }
        if (guard->func && guard->func(wrap)) {
            if (guard->attack) {
                guard->attack = 0;
                guard->step = 0;
            }
            switch (guard->step) {
            case 0:
                wrap->setGoto(&guard->target[guard->now].pos, 1);
                guard->step++;
                break;
            case 1:
                if (wrap->ckGoto() != 1) {
                    /* he is there: a point in front of him turns him round */
                    Vec pos;
                    Vec ang;
                    Mtx mtx;
                    ang.x = 0.0f;
                    ang.y = guard->ang;
                    ang.z = 0.0f;
                    RotMatrix(mtx, ang);
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 1000.0f;
                    PSMTXMultVec(mtx, &pos, &pos);
                    Vec* target = &guard->target[guard->now].pos;
                    PSVECAdd(target, &pos, &pos);
                    wrap->setGoto(&pos, 1);
                    wrap->setCharacter(1);
                    wrap->setGuard_r(100.0f);
                    guard->step++;
                }
                break;
            case 2:
                if (wrap->ckGoto() != 1 && !wrap->ckRno01(1, 1)) {
                    guard->step = 0;
                }
                break;
            }
        } else if (guard->attack != 1) {
            guard->attack = 1;
            guard->step = 0;
            wrap->setGoto(&pPL->pos, 0);
            wrap->setCharacter(0);
            wrap->setGuard_r(guard->guard_r);
        }
        SceSleep(1);
    }
    SceExit();
}

bool cEmRouteExec::SetRouteExec(int no, TarWork* tbl, int num, u8 level, bool flag)
{
    if (!SetControl(no, tbl, num, flag)) {
        return false;
    }
    SceExec(SCE_TASK_ANY, (void*)TaskMove, this, level, SCE_PRIORITY_2, NULL);
    return true;
}

void cEmRouteExec::TaskMove(cEmRouteExec* route)
{
    cEmWrap* wrap = &route->em;

    while (1) {
        if (route->on && wrap->isActive()) {
            if (wrap->ckGoto() != route->target[route->old].mode) {
                wrap->setGoto(&route->target[route->now].pos, route->target[route->now].mode);
                route->old = route->now;
                route->now++;
                if (route->now >= route->num) {
                    break;
                }
            }
            SceSleep(1);
        } else {
            break;
        }
    }
    SceExit();
}
