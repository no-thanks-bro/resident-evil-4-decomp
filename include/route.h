#ifndef ROUTE_H
#define ROUTE_H

#include "types.h"

#include "vec.h"

class cEm;

/* A place the ways of a room go through */
struct ROUTE_POINT {
    Vec pos;                         /* 0x00 */
    u16 link;                        /* 0x10: the first of its neighbours in the list of them */
    u16 link_num;                    /* 0x12 */
    u8 field_0x14[0xC];              /* 0x14 */
};

struct ROUTE_LINK {
    s16 point;
    s16 field_0x2;
};

/* The file of the ways of a room. The places in it count from its start. */
struct ROUTE_DATA {
    u8 field_0x00[6];                /* 0x00 */
    u16 point_num;                   /* 0x06 */
    u8 field_0x08[4];                /* 0x08 */
    u32 point;                       /* 0x0C: ROUTE_POINT[point_num] */
    u32 link;                        /* 0x10: ROUTE_LINK[] */
    u32 next;                        /* 0x14: s8[point_num][point_num], the next point on the way from one to another */
};

/* The room's points and the table of the ways between them */
#define ROUTE_POINTS() ((ROUTE_POINT*)(pG->route->point + (u32)pG->route))
#define ROUTE_LINKS() ((ROUTE_LINK*)(pG->route->link + (u32)pG->route))
#define ROUTE_TABLE() ((s8*)(pRouteTbl->next + (u32)pRouteTbl))
#define ROUTE_NEXT(from, to) (ROUTE_TABLE()[pG->route->point_num * (from) + (to)])

extern cEm* pEm10Rck;
extern ROUTE_DATA* pRouteTbl;

void RouteCk();
int RouteCkTiming(cEm*);
int RouteCkToEm(cEm*, cEm*, tagVec*, u32);
void RouteCkEscEm(cEm*, cEm*, tagVec*);
int RouteCkToPos(cEm*, tagVec*, tagVec*, u32, float*);
int RouteCkPosToPos(tagVec*, tagVec*, tagVec*);
int RouteCkConnectPosCk(tagVec*, tagVec*);
float RouteCkPosToPosDis(tagVec*, tagVec*);
void RouteCkGetPoint(int, tagVec*);
int RouteCkGetPointNumber();
float RouteCkGetDist(int, int);
int RouteCkGetNearPoint(tagVec*);

#endif
