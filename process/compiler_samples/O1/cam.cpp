//@ SetAreaAttr__13CameraControlScScUc endPushObject__13CameraControl
#include "sample.h"
struct AREA { u8 b0; s8 room; s8 no; u8 attr; };
struct AREA_ENT { u32 pad[2]; AREA *area; u32 pad2; };
struct AREA_FILE { u8 pad[5]; u8 num; u8 pad2[10]; AREA_ENT ent[1]; };
class CameraPushObject { public: u8 pad[0x140]; virtual ~CameraPushObject(); };
class CameraControl {
public:
    u8 pad0[0x74]; AREA_FILE *area; u8 pad1[0x870 - 0x78]; CameraPushObject *push;
    void SetAreaAttr(s8 room, s8 no, u8 attr);
    void endPushObject();
    void Comeback(u32);
};
void CameraControl::SetAreaAttr(s8 room, s8 no, u8 attr)
{
    AREA_FILE *file = area;
    AREA_ENT *ent = file->ent;
    for (s8 i = 0; i < file->num; i++, ent++) {
        AREA *a = ent->area;
        if (room == a->room && no == a->no) {
            a->attr |= attr;
            break;
        }
    }
}
void CameraControl::endPushObject()
{
    delete push;
    Comeback(0);
}
