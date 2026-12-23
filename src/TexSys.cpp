#include "TexSys.h"
#include "new.h"
#include "text_max.h"
#include "libc.h"
#include "main_mem.h"
#include "ps2_dealtim2.h"

void cTexSys::Init(char* sys_name, u32 num)
{
    name = sys_name;
    obj_num = num;
    obj = (TEXHeader**)mem_alloc(obj_num * sizeof(TEXHeader*), NULL, 0, true, 13, 16);
    if (obj == NULL) {
        obj_num = 0;
        return;
    }
    obj_flag = (u8*)mem_alloc((obj_num >> 3) + 1, NULL, 0, true, 13, 16);
    if (obj_flag == NULL) {
        obj_num = 0;
    }
    for (u32 i = 0; i < obj_num; i++) {
        set_tex_obj_flag(i, false);
    }
    Clear();
}

void cTexSys::Clear()
{
    TEX_WORK* w = work;

    for (u32 i = 0; i < 256; i++, w++) {
        w->owner = TEX_OWNER_0;
    }
    field_0x600c = 0;
    for (u32 i = 0; i < obj_num; i++) {
        set_tex_obj_flag(i, false);
    }
}

int cTexSys::GetTexObjFlag(u32 no)
{
    if (no >= obj_num) {
        return 0;
    }
    return (obj_flag[no >> 3] >> (no & 7)) & 1;
}

void cTexSys::set_tex_obj_flag(u32 no, bool on)
{
    u8 bit = 1 << (no & 7);

    if (on == true) {
        obj_flag[no >> 3] |= bit;
    } else {
        obj_flag[no >> 3] &= ~bit;
    }
}

/* Takes the first free entries of the table that lie side by side. */
TEXHeader** cTexSys::create(u32 num)
{
    u32 count = 0;
    u32 top = 0;

    while (count != num) {
        if (GetTexObjFlag(top + count) == 0) {
            count++;
        } else {
            top++;
            count = 0;
        }
        if (top + count >= obj_num) {
            return NULL;
        }
    }
    TEXHeader** p = &obj[top];
    for (count = 0; count < num; count++) {
        set_tex_obj_flag(top + count, true);
    }
    return p;
}

int cTexSys::TexRegist(u32 tpl, u32 anm, u8 no, TEX_OWNER owner, bool, bool)
{
    TEX_WORK* w = &work[no];

    if (w->owner) {
        return 0;
    }
    PS2TEX::Assign((TEXPalette*)tpl);
    w->num = ((TEXPalette*)tpl)->num;
    w->obj = create(w->num);
    if (w->obj == NULL) {
        return 0;
    }
    w->anm = (cAnm*)anm;
    w->owner = owner;
    w->tpl = (TEXPalette*)tpl;

    TEXHeader* header = ((TEXPalette*)tpl)->header;
    for (u32 i = 0; i < w->num; i++, header++) {
        w->obj[i] = header;
    }
    return 1;
}

int cTexSys::GetTexObj(u8 no, u8 pic, TEXHeader*** p)
{
    TEX_WORK* w = &work[no];

    if (w->owner == TEX_OWNER_0) {
        return 0;
    }
    *p = &w->obj[pic];
    return 1;
}

int cTexSys::GetAnmAddr(u8 no, cAnm** p)
{
    TEX_WORK* w = &work[no];

    if (w->owner == TEX_OWNER_0) {
        return 0;
    }
    *p = w->anm;
    return 1;
}

TEX_WORK* cTexSys::GetTexWk(u8 no, bool)
{
    TEX_WORK* w = &work[no];

    if (w->owner == TEX_OWNER_0) {
        return NULL;
    }
    return w;
}

int cTexSys::TexRelease(TEX_OWNER owner)
{
    TEX_WORK* w = work;

    for (u32 i = 0; i < 256; i++, w++) {
        if (w->owner == owner) {
            w->owner = TEX_OWNER_0;
            u32 top = w->obj - obj;
            for (u32 j = top; j < top + w->num; j++) {
                set_tex_obj_flag(j, false);
            }
        }
    }
    return 1;
}
