//@ func_0000CE90@em32:0xce90
#include "sample.h"
struct PT { tagVec pos; u8 p10[4]; u8 id; u8 pad[0x2b]; };
struct PTF { int num; u32 pad[3]; PT pt[1]; };
struct GLOBAL { u8 pad[0x7e18]; PTF *p; };
extern GLOBAL *pG;
struct EMW { u8 pad[0x814]; PT *p; u8 pad2[0xbaf-0x818]; u8 bf; };
struct cEm { u8 pad[0xc0]; tagVec pos; u8 pd0[0x48]; u8 r0, r1, r2, r3; u8 p11c[0x4d0-0x11c]; EMW w; };
inline f32 Square(f32 a) { return a * a; }
extern "C" bool func_0000CE90(cEm *e)
{
    EMW *w = &e->w;
    if (pG->p == 0 || w->bf == 2) return false;
    for (int i = 0; i < pG->p->num; i++) {
        PT *p = &pG->p->pt[i];
        if (p->id == 18) {
            if (!(Square(e->pos.x - p->pos.x) + Square(e->pos.z - p->pos.z) > 2250000.0f)) {
                w->p = p;
                e->r0 = 1; e->r1 = 23; e->r2 = 0; e->r3 = 0;
                return true;
            }
        }
    }
    return false;
}
