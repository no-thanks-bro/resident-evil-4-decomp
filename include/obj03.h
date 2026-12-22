#ifndef OBJ03_H
#define OBJ03_H

#include "types.h"
#include "obj.h"

struct tagPATH_HEADER;

class cObj03 : public cObj {
public:
    u8 field_0x3f0;          /* 0x3F0 */
    u8 field_0x3f1;          /* 0x3F1 */
    u8 field_0x3f2;          /* 0x3F2 */
    u8 field_0x3f3;          /* 0x3F3 */
    float length;            /* 0x3F4: of the path */
    float path_pos;          /* 0x3F8 */
    float speed;             /* 0x3FC */
    int field_0x400;         /* 0x400 */
    cModel* path_model;      /* 0x404 */
    tagPATH_HEADER* path;    /* 0x408 */

    cObj03();
    virtual void move();
};

#endif
