/* Memory for other effects: a sprite that is not drawn, with more of them behind it. */
#include "esp3f.h"
#include "light.h"
#include "new.h"

cEsp* Esp3f_Create()
{
    return new cEsp3f;
}

void cEsp3f::move()
{
}

void cEsp3f::Destruct()
{
    if (r_no == 0) {
        ESP3F_WORK* wk = &work;
        for (u32 i = 0; i < wk->child_num; i++) {
            if (wk->child[i] && wk->child[i]->be_flag & ESP_BE_ALIVE) {
                PushEsp(wk->child[i]);
            }
        }
    }
}

/* Memory for num pieces of "size" bytes each. */
int Esp3f_Alloc(u32 size, u32 num, cEsp** out, cEffectCore* core)
{
    cEsp* esp;

    *out = EspGetDmyPtr();
    u32 piece_num = ESP3F_MEMORY / size;
    u32 child_num = num / piece_num + 1;
    *out = NULL;
    if (child_num > ESP3F_CHILD_MAX) {
        return 0;
    }
    if (!PullEsp(&esp, 0x3F)) {
        return 0;
    }
    ESP3F_WORK* wk = &((cEsp3f*)esp)->work;
    esp->core = *core;
    wk->child_num = child_num;
    wk->num = piece_num;
    for (u32 i = 0; i < wk->child_num; i++) {
        cEsp* child;
        if (PullEsp(&child, 0x3F)) {
            child->r_no = 1;
            child->core = *core;
            wk->child[i] = child;
        } else {
            for (u32 j = 0; j < wk->child_num; j++) {
                if (wk->child[j]) {
                    PushEsp(wk->child[j]);
                }
            }
            PushEsp(esp);
            return 0;
        }
    }
    *out = esp;
    return 1;
}

Vec* Esp3f_GetVecPtr(cEsp* esp, u32 no)
{
    ESP3F_WORK* wk = &((cEsp3f*)esp)->work;
    u32 i = no / wk->num;

    if (!(i < wk->child_num)) {
        return NULL;
    } else {
        Vec* vec = (Vec*)&((cEsp3f*)((cEsp3f*)esp)->work.child[i])->work;
        return &vec[no - i * wk->num];
    }
}

int cEsp3f::SetFreeWork(cEspSeqTbl*, u32*)
{
    return 1;
}
