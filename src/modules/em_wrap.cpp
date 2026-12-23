/* The enemies as the rooms use them: every call checks first whether the enemy is still there. */
#include "em_wrap.h"
#include "camera.h"
#include "em10.h"
#include "em2d.h"
#include "em36.h"
#include "em_set.h"
#include "geometry.h"
#include "global.h"
#include "math.h"
#include "player.h"
#include "sce_com.h"
#include "vu0math.h"

cEmWrap::cEmWrap()
{
    initWork();
}

void cEmWrap::initWork()
{
    em = NULL;
    no = 0;
    list_no = 0;
    is_set = false;
}

void cEmWrap::err(const char* msg, int no)
{
}

/* Makes the enemy of a line of the list, or takes him when he was made before. */
bool cEmWrap::setEm(u32 no, int list_no, bool a, bool b, bool alive)
{
    this->no = no;
    this->list_no = list_no;
    field_0x8 = a;
    if (list_no >= 0 && pG->em_list_no != list_no) {
        em = NULL;
        err("EM_SET_NO(%d) cEmWrap::setEm list No. difference", this->no);
        return false;
    }
    if (pG->em_list[no].flag & 2) {
        em = GetEmPtrFromList(no);
    } else {
        em = EmSetFromList2(no, b == true);
    }
    if (em == NULL) {
        return false;
    }
    is_set = true;
    if (alive == true) {
        EmListSetAlive(no, true);
    }
    return true;
}

cEm* setEm(u32 no, int list_no, bool a, bool b, bool alive)
{
    cEmWrap wrap;

    if (wrap.setEm(no, list_no, a, b, alive) == true) {
        return wrap.getPtr();
    }
    return NULL;
}

bool cEmWrap::setPtr(u32 no, int list_no, bool a)
{
    if (list_no >= 0 && pG->em_list_no != list_no) {
        em = NULL;
        err("EM_SET_NO(%d) cEmWrap::setEm list No. difference", no);
        return false;
    }
    cEm* p = GetEmPtrFromList(no);
    if (p != NULL) {
        return setPtr(p, a);
    }
    return setEm(no, list_no, a, true, true);
}

bool cEmWrap::setPtr(cEm* p, bool a)
{
    field_0x8 = a;
    if (p != NULL && p->isAlive() == true) {
        no = -1;
        list_no = -1;
        em = p;
        is_set = true;
        return true;
    }
    err("EM_SET_NO(%d) cEmWrap::setPtr failed", no);
    return false;
}

cEm* cEmWrap::getPtr()
{
    if (isAlive() == true) {
        return em;
    }
    err("EM_SET_NO(%d) cEmWrap::getPtr error", no);
    return NULL;
}

bool cEmWrap::isAlive()
{
    if (is_set != true) {
        return false;
    }
    if (em == NULL) {
        return false;
    }
    return em->isAlive();
}

bool cEmWrap::isActive()
{
    if (isAlive() == true) {
        if (em->checkStatus(EM_STATUS_5) == true) {
            return true;
        }
    }
    return false;
}

/* Takes him away for good: he does not come back with the room. */
void cEmWrap::destroy()
{
    if (isAlive() == true) {
        EM_LIST* list = GetListPtrFromEm(em);
        if (list != NULL) {
            list->flag &= ~1;
        }
        EmMgr.destroy(em);
    } else {
        err("EM_SET_NO(%d) cEmWrap::destroy error", no);
    }
    initWork();
}

void cEmWrap::setTrans(bool on)
{
    if (isAlive() == true) {
        em->setTrans(on);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setTrans error", no);
    }
}

bool cEmWrap::isTrans()
{
    if (isAlive() == true) {
        return em->isTrans() != false;
    }
    err("EM_SET_NO(%d) cEmWrap::isTrans error", no);
    return 0;
}

void cEmWrap::setMove(bool on)
{
    if (isAlive() == true) {
        em->setMove(on);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setMove error", no);
    }
}

bool cEmWrap::isMove()
{
    if (isAlive() == true) {
        return em->isMove();
    }
    err("EM_SET_NO(%d) cEmWrap::isMove error", no);
    return 0;
}

void cEmWrap::setBeFlag(u32 flag, bool on)
{
    if (isAlive() == true) {
        if (on == true) {
            em->be_flag |= flag;
        } else {
            em->be_flag &= ~flag;
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::setBeFlag error", no);
    }
}

bool cEmWrap::isBeFlag(u32 flag)
{
    if (isAlive() == true) {
        return (em->be_flag & flag) != 0;
    }
    err("EM_SET_NO(%d) cEmWrap::isBeFlag error", no);
    return 0;
}

int cEmWrap::isDamage()
{
    if (isAlive() == true) {
        return em->dmg_info.isDamage() != false;
    }
    err("EM_SET_NO(%d) cEmWrap::isDamage error", no);
    return 0;
}

void cEmWrap::setNoSuspend(bool on)
{
    if (isAlive() == true) {
        em->setNoSuspend(on);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setNoSuspend error", no);
    }
}

bool cEmWrap::isNoSuspend()
{
    if (isAlive() == true) {
        u32 flag = em->be_flag & BE_NO_SUSPEND;
        return flag != 0;
    }
    err("EM_SET_NO(%d) cEmWrap::isNoSuspend error", no);
    return 0;
}

void cEmWrap::setRno(u8 no0, u8 no1, u8 no2, u8 no3)
{
    if (isAlive() == true) {
        em->setRno(no0, no1, no2, no3);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setRno error", no);
    }
}

bool cEmWrap::ckRno01(u8 no0, u8 no1)
{
    if (isAlive() == true) {
        if (em->r_no[0] == no0 && em->r_no[1] == no1) {
            return true;
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::ckRno01 error", no);
    }
    return false;
}

void cEmWrap::setHp(s16 hp)
{
    if (isAlive() == true) {
        em->hp = hp;
    } else {
        err("EM_SET_NO(%d) cEmWrap::setHp error", no);
    }
}

s16 cEmWrap::getHp()
{
    if (isAlive() == true) {
        return em->hp;
    }
    err("EM_SET_NO(%d) cEmWrap::getHp error", no);
    return 0;
}

s16 cEmWrap::getHpMax()
{
    if (isAlive() == true) {
        return em->max_hp;
    }
    err("EM_SET_NO(%d) cEmWrap::getHpMax error", no);
    return 0;
}

u8 cEmWrap::getType()
{
    if (isAlive() == true) {
        return em->type;
    }
    err("EM_SET_NO(%d) cEmWrap::getType error", no);
    return 0;
}

u8 cEmWrap::getCharacter()
{
    if (isAlive() == true) {
        return em->character;
    }
    err("EM_SET_NO(%d) cEmWrap::Character error", no);
    return 0;
}

void cEmWrap::setCharacter(u8 character)
{
    if (isAlive() == true) {
        em->character = character;
    } else {
        err("EM_SET_NO(%d) cEmWrap::setCharacter error", no);
    }
}

float cEmWrap::getGuard_r()
{
    if (isAlive() == true) {
        return em->guard_r;
    }
    err("EM_SET_NO(%d) cEmWrap::Guard_r error", no);
    return 0.0f;
}

void cEmWrap::setGuard_r(float r)
{
    if (isAlive() == true) {
        em->guard_r = r;
    } else {
        err("EM_SET_NO(%d) cEmWrap::setGuard_r error", no);
    }
}

bool cEmWrap::checkStatus(EM_STATUS status)
{
    if (isAlive() == true) {
        return em->checkStatus(status) != false;
    }
    err("EM_SET_NO(%d) cEmWrap::checkStatus error", no);
    return 0;
}

void cEmWrap::setPos(const Vec& pos)
{
    if (isAlive() == true) {
        em->setPos(pos);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setPos error", no);
    }
}

void cEmWrap::setAng(const Vec& ang)
{
    if (isAlive() == true) {
        em->setAng(ang);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setAng error", no);
    }
}

void cEmWrap::setSca(const Vec& sca)
{
    if (isAlive() == true) {
        em->setSca(sca);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setSca error", no);
    }
}

void cEmWrap::setFlag(u32 flag)
{
    if (isAlive() == true) {
        em->em_flag |= flag;
    } else {
        err("EM_SET_NO(%d) cEmWrap::setFlag error", no);
    }
}

bool cEmWrap::ckFlag(u32 flag)
{
    if (isAlive() == true) {
        return (em->em_flag & flag) != 0;
    }
    err("EM_SET_NO(%d) cEmWrap::setFlag error", no);
    return 0;
}

void cEmWrap::getPos(Vec& pos)
{
    if (isAlive() == true) {
        pos = em->pos;
    } else {
        err("EM_SET_NO(%d) cEmWrap::getPos error", no);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
    }
}

float cEmWrap::getPosX()
{
    if (isAlive() == true) {
        return em->pos.x;
    }
    err("EM_SET_NO(%d) cEmWrap::getPosX error", no);
    return 0.0f;
}

float cEmWrap::getPosY()
{
    if (isAlive() == true) {
        return em->pos.y;
    }
    err("EM_SET_NO(%d) cEmWrap::getPosY error", no);
    return 0.0f;
}

float cEmWrap::getPosZ()
{
    if (isAlive() == true) {
        return em->pos.z;
    }
    err("EM_SET_NO(%d) cEmWrap::getPosZ error", no);
    return 0.0f;
}

void cEmWrap::getAng(Vec& ang)
{
    if (isAlive() == true) {
        ang = em->ang;
    } else {
        err("EM_SET_NO(%d) cEmWrap::getAng error", no);
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
    }
}

float cEmWrap::getAngX()
{
    if (isAlive() == true) {
        return em->ang.x;
    }
    err("EM_SET_NO(%d) cEmWrap::getAngX error", no);
    return 0.0f;
}

float cEmWrap::getAngY()
{
    if (isAlive() == true) {
        return em->ang.y;
    }
    err("EM_SET_NO(%d) cEmWrap::getAngY error", no);
    return 0.0f;
}

float cEmWrap::getAngZ()
{
    if (isAlive() == true) {
        return em->ang.z;
    }
    err("EM_SET_NO(%d) cEmWrap::getAngZ error", no);
    return 0.0f;
}

void cEmWrap::motionSet(u32 a, u8 b, u16 c, u16 d, u32 e)
{
    if (isAlive() == true) {
        em->motionSet(a, b, c, d, e);
    } else {
        err("EM_SET_NO(%d) cEmWrap::motionSet error", no);
    }
}

void cEmWrap::motionMove()
{
    if (isAlive() == true) {
        em->motionMove();
    } else {
        err("EM_SET_NO(%d) cEmWrap::motionMove error", no);
    }
}

void cEmWrap::motionPause()
{
    if (isAlive() == true) {
        em->motionPause();
    } else {
        err("EM_SET_NO(%d) cEmWrap::motionPause error", no);
    }
}

void cEmWrap::addModel(cModelInfo* info)
{
    if (isAlive() == true) {
        em->addModel(info);
    } else {
        err("EM_SET_NO(%d) cEmWrap::addModel error", no);
    }
}

void cEmWrap::setParent(cCoord* parent, Vec& pos, Vec& ang)
{
    if (isAlive() == true) {
        em->setParent(parent, pos, ang);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setParent error", no);
    }
}

void cEmWrap::setParent(cModel* parent, u32 parts, Vec& pos, Vec& ang)
{
    if (isAlive() == true) {
        em->setParent(parent, parts, pos, ang);
    } else {
        err("EM_SET_NO(%d) cEmWrap::setParent error", no);
    }
}

void cEmWrap::beginEvent()
{
    if (isAlive() == true) {
        em->beginEvent(0);
    } else {
        err("EM_SET_NO(%d) cEmWrap::beginEvent error", no);
    }
}

void cEmWrap::endEvent()
{
    if (isAlive() == true) {
        em->endEvent(0);
    } else {
        err("EM_SET_NO(%d) cEmWrap::endEvent error", no);
    }
}

void cEmWrap::matCalc()
{
    if (isAlive() == true) {
        em->cCoord::matUpdate();
    } else {
        err("EM_SET_NO(%d) cEmWrap::matCalc error", no);
    }
}

/* Is it one of the villagers and soldiers that share cEm10? */
bool cEmWrap::isNormalGanade()
{
    if (isAlive() == true) {
        if (IsGanado(em->id)) {
            return em->id != 0x18;
        }
    }
    return false;
}

void cEmWrap::setGotoSwitch(cEmSwitch* sw, u32 mode, Vec* pos)
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            p->setGotoSwitch(sw, mode, pos);
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::setGotoSwitch() error", no);
    }
}

void cEmWrap::setGoto(Vec* pos, u32 mode)
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            p->setGoto(pos, mode);
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::setGoto() error", no);
    }
}

int cEmWrap::ckGoto()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            return p->ckGoto();
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::ckGoto() error", no);
    }
    return false;
}

int cEmWrap::ckResetEnable()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            return p->ckResetEnable();
        }
        if (em->id == 0x2D) {
            cEm2d* p = (cEm2d*)em;
            return p->ckReset();
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::ckResetEnable() error", no);
    }
    return false;
}

void cEmWrap::setReset()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            p->setReset();
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::setReset() error", no);
    }
}

void cEmWrap::setReset(Vec* pos, Vec* ang)
{
    if (isAlive() == true) {
        if (em->id == 0x2D) {
            cEm2d* p = (cEm2d*)em;
            p->setReset(pos, ang);
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::setReset() error", no);
    }
}

int cEmWrap::ckFindPL()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            return p->ckFindPL();
        }
        if (em->id == 0x2D) {
            cEm2d* p = (cEm2d*)em;
            return p->ckFindPL();
        }
        if (em->id == 0x36) {
            cEm36* p = (cEm36*)em;
            return p->ckFindPL();
        }
        err("EM_SET_NO(%d) id[%2x] invalid.[ckFindPL]", em->id);
    } else {
        err("EM_SET_NO(%d) cEmWrap::ckFindPL() error", no);
    }
    return false;
}

void cEmWrap::setFindPL()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            p->setFindPL();
        } else if (em->id == 0x36) {
            cEm36* p = (cEm36*)em;
            p->setFindPL();
        } else {
            err("EM_SET_NO(%d) id[%2x] invalid.[setFindPL]", em->id);
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::setFindPL() error", no);
    }
}

/* The distance to the player, squared. */
float cEmWrap::get_l_pl()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            return em->pl_dist;
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::get_l_pl() error", no);
    }
    return -1.0f;
}

void cEmWrap::clearFindPL()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            p->clearFindPL();
        } else {
            err("EM_SET_NO(%d) id[%2x] invalid.[clearFindPL]", em->id);
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::clearFindPL() error", no);
    }
}

int cEmWrap::ckBowgunFire()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            return p->ckBowgunFire();
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::ckBowgunFire() error", no);
    }
    return false;
}

int cEmWrap::ckParasite()
{
    if (isAlive() == true) {
        if (isNormalGanade() == true) {
            cEm10* p = (cEm10*)em;
            return p->ckParasite();
        }
    } else {
        err("EM_SET_NO(%d) cEmWrap::ckParasite() error", no);
    }
    return false;
}

/* Has one of the enemies found the player? dis: how far the nearest of those is. */
bool SceCkFindPL(float* dis)
{
    float min = 1.0e14f;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        cEmWrap wrap;
        wrap.setPtr(em, false);
        if (wrap.ckFindPL() == true) {
            if (dis == NULL) {
                return true;
            }
            Vec pos;
            wrap.getPos(pos);
            float d = PSVECSquareDistance(&pos, &pPL->pos);
            if (d < min) {
                min = d;
            }
        }
    }
    if (dis != NULL) {
        if (min < 1.0e14f) {
            *dis = SQRTF(min);
            return true;
        }
        *dis = 0.0f;
    }
    return false;
}

void EmSetSub(EM_WRAP_NO no, EM_LIST_NO list, u32 mode, cEmWrap* wrap)
{
    cEm* em = EmSetFromList2(list, 1);

    if (em != errEm) {
        wrap[no].setPtr(em, true);
        if (mode != 0) {
            wrap[no].setFlag(1);
            if (mode == 0x10) {
                wrap[no].setFindPL();
            } else {
                wrap[no].setGoto(&pPL->pos, mode);
            }
        }
    }
}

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
            if (em != NULL && (em->em_flag & 0x10000000)) {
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
                    if (collision_sphere_hexahedron(&ball, view) == true) {
                        continue;
                    }
                }
                far_dis = dis;
                far = j;
            }
        }
        if (far == 0xFFFFFFFF) {
            return i;
        }
        wrap[far].destroy();
    }
    return i;
}

/* FAKE: the address of far has to be taken somewhere in EmFarDeleteNoWrap for its register; EmFarDelete does without. */
inline void keepFar(float& far_dis, u32& far, float dis, u32 no)
{
    far_dis = dis;
    far = no;
}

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
            if (em->type == 0x16 || em->type == 2 || em->type == 5 || em->type == 6 ||
                em->type == 0xA || em->type == 0xD) {
                continue;
            }
            if (em->em_flag & 0x10000000) {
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
                    if (collision_sphere_hexahedron(&ball, view) == true) {
                        continue;
                    }
                }
                keepFar(far_dis, far, dis, j);
                far_em = em;
            }
        }
        if (far == 0xFFFFFFFF) {
            return i;
        }
        if (far_em == NULL) {
            return i;
        }
        EM_LIST* list = GetListPtrFromEm(far_em);
        if (list != NULL) {
            list->flag &= ~1;
        }
        EmMgr.destroy(far_em);
    }
    return i;
}
