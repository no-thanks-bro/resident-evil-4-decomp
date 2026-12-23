#ifndef EM_WRAP_H
#define EM_WRAP_H

#include "em.h"

class cCoord;
class cEmSwitch;

/* The numbers of a room's enemies: in its table of cEmWrap, and in the list of the stage. Each room has its own. */
enum EM_WRAP_NO { EM_WRAP_NO_NONE = -1, EM_WRAP_NO_0 };
enum EM_LIST_NO { EM_LIST_NO_NONE = -1, EM_LIST_NO_0 };

/* An enemy as the rooms use it: every method checks first whether he is still there. */
class cEmWrap {
public:
    cEm* em;        /* 0x00 */
    s16 no;         /* 0x04: line in the list of the stage, -1 = unknown */
    s8 list_no;     /* 0x06: number of the list, -1 = unknown */
    u8 is_set;      /* 0x07 */
    bool field_0x8; /* 0x08 */

    cEmWrap();
    ~cEmWrap() {}
    void initWork();
    void err(const char* msg, int no);
    bool setEm(u32 no, int list_no, bool, bool, bool);
    bool setPtr(u32 no, int list_no, bool);
    bool setPtr(cEm* em, bool);
    cEm* getPtr();
    bool isAlive();
    bool isActive();
    void destroy();
    void setTrans(bool on);
    bool isTrans();
    void setMove(bool on);
    bool isMove();
    void setBeFlag(u32 flag, bool on);
    bool isBeFlag(u32 flag);
    int isDamage();
    void setNoSuspend(bool on);
    bool isNoSuspend();
    void setRno(u8 no0, u8 no1, u8 no2, u8 no3);
    bool ckRno01(u8 no0, u8 no1);
    void setHp(s16 hp);
    s16 getHp();
    s16 getHpMax();
    u8 getType();
    u8 getCharacter();
    void setCharacter(u8 character);
    float getGuard_r();
    void setGuard_r(float r);
    bool checkStatus(EM_STATUS status);
    void setPos(const Vec& pos);
    void setAng(const Vec& ang);
    void setPos(float x, float y, float z)
    {
        Vec v;

        v.x = x;
        v.y = y;
        v.z = z;
        setPos(v);
    }
    void setAng(float x, float y, float z)
    {
        Vec v;

        v.x = x;
        v.y = y;
        v.z = z;
        setAng(v);
    }
    void setSca(const Vec& sca);
    void setFlag(u32 flag);
    bool ckFlag(u32 flag);
    void getPos(Vec& pos);
    float getPosX();
    float getPosY();
    float getPosZ();
    void getAng(Vec& ang);
    float getAngX();
    float getAngY();
    float getAngZ();
    void motionSet(u32, u8, u16, u16, u32);
    void motionMove();
    void motionPause();
    void addModel(cModelInfo* info);
    void setParent(cCoord* parent, Vec& pos, Vec& ang);
    void setParent(cModel* parent, u32 parts, Vec& pos, Vec& ang);
    void beginEvent();
    void endEvent();
    void matCalc();
    bool isNormalGanade();
    void setGotoSwitch(cEmSwitch* sw, u32 mode, Vec* pos);
    void setGoto(Vec* pos, u32 mode);
    int ckGoto();
    int ckResetEnable();
    void setReset();
    void setReset(Vec* pos, Vec* ang);
    int ckFindPL();
    void setFindPL();
    float get_l_pl();
    void clearFindPL();
    int ckBowgunFire();
    int ckParasite();
    /* size 0xC */
};

cEm* setEm(u32 no, int list_no, bool, bool, bool);
bool SceCkFindPL(float* dis);
void EmSetSub(EM_WRAP_NO no, EM_LIST_NO list, u32 mode, cEmWrap* wrap);
u32 EmFarDelete(int num, EM_WRAP_NO max, u32 mode, cEmWrap* wrap);
u32 EmFarDeleteNoWrap(int num, u32 mode);

#endif
