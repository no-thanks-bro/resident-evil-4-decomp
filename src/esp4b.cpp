/* An effect that begins with a given picture, or with any. */
#include "esp4b.h"
#include "TexSys.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "light.h"
#include "new.h"
#include "rnd.h"

cEsp* Esp4b_Create()
{
    return new cEsp4b;
}

void cEsp4b::move()
{
    CommonMove();
}

int cEsp4b::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    cAnm* anm;

    if (!EspGetAnmAddr(tex_id, &anm)) {
        return 0;
    }
    u8 no = tbl->prm[0];
    if (no == 0xFF) {
        anm_no = (Rnd() + Rnd()) % anm->num;
    } else {
        if (no >= anm->num) {
            return 0;
        }
        anm_no = no;
    }
    return 1;
}
