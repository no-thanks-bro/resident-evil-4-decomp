/* The models of the map screen. */
#include "map_obj.h"

cMapMgr MapMgr;

static int map_flag = 0;

cMapMgr::cMapMgr() : cManager<cMap>(sizeof(cMap), 0)
{
}

int cMapMgr::construct(cMap* map, u32 id)
{
    u8 count = 0;

    for (u32 i = 0; i < getArrayNum(); i++) {
        cMap* p = fastAt(i);
        if (p->isAlive() && id == p->id) {
            count++;
        }
    }
    map = new (map) cMap;
    map->id = id;
    map->no = count;
    return 1;
}

cMap* cMapMgr::room(u32 id, u8 no)
{
    for (u32 i = 0; i < getArrayNum(); i++) {
        cMap* p = fastAt(i);
        if (p->isAlive() && id == p->id && no == p->no) {
            return p;
        }
    }
    return NULL;
}

void cMapMgr::move()
{
    for (u32 i = 0; i < getArrayNum(); i++) {
        cMap* p = fastAt(i);
        if (p->isAlive() && p->be_flag & BE_MOVE) {
            dieCheck();
            p->move();
        }
    }
}

cMap::cMap()
{
    be_flag |= BE_ALIVE | BE_TRANS | BE_NO_CLIP;
    model_type = 1;
    be_flag |= BE_MOVE;
}

void cMap::move()
{
    if (r_no[0] == 0) {
        map_flag = 0;
        r_no[0]++;
    }
}
