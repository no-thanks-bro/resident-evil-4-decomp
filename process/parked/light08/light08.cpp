/* COMPLETE: all 4 functions, .rodata and the leftovers are identical with the default profile (the whole
   boot ELF kept its hash with this file as src/light08.cpp). It waits only for the shared headers: move
   cUnit, cModel, cLight, cEmMgr to include/ and put it into src/. One removed function of the game with an
   odd number of instructions and a 0x10 frame is unknown behind the constructor, one behind Light08_Move. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct tagVec { float x, y, z, w; };

class cUnit {
public:
    u32 be_flag;
    cUnit* next;
    virtual ~cUnit() { be_flag &= ~0x601; }
    virtual void beginEvent(u32) {}
    virtual void endEvent(u32) {}
    void operator delete(void*, u32) {}
};

class cModel : public cUnit {
public:
    cModel* getPartsPtr(int no) const;
};
class cEm : public cModel {};
class cParts { public: u8 pad[0x90]; tagVec world; };

struct LIGHT08_WORK { u8 type; u8 em_id; u8 parts_no; };

class cLight : public cUnit {
public:
    u8 pad0c[0x64 - 0xC];
    u8 work[0x88 - 0x64];
    u16 parent;
    cLight();
    void setSpotTarget(tagVec& target);
};

class cEmMgr { public: cEm* getEmPtr(u8 id, cEm* em); };
extern cEmMgr EmMgr;

class cLight08 : public cLight {
public:
    cLight08();
};

cLight08::cLight08() {}

void Light08_Move(cLight* light)
{
    LIGHT08_WORK* w = (LIGHT08_WORK*)light->work;
    if (w->type == 0) {
        cEm* em = EmMgr.getEmPtr(w->em_id, 0);
        if (em) {
            cParts* parts = (cParts*)em->getPartsPtr(w->parts_no);
            if (parts) {
                light->setSpotTarget(parts->world);
            }
        }
    }
}
