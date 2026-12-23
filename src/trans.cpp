#include "trans.h"
#include "TexRender.h"
#include "cloth.h"
#include "em.h"
#include "esp_array.h"
#include "espgen.h"
#include "light.h"
#include "filter.h"
#include "global.h"
#include "obj.h"
#include "player.h"
#include "ps2_dealtim2.h"
#include "ps2global.h"
#include "ps2trans.h"
#include "ps2vif1.h"

/* Puts everything that is seen into the lists for drawing. */
void Trans()
{
    ps2gl.vu_buf = 0;
    Trans_before();
    PreTexRender();
    if (!DPF_CK(DISP_FLAG_05)) {
        EspTrans();
    }
    if (!DPF_CK(DISP_FLAG_07)) {
        EspgenTrans();
    }
    if (!DPF_CK(DISP_FLAG_0E)) {
        ClothDraw();
    }
    if (!DPF_CK(DISP_FLAG_0B)) {
        FilterTrans();
    }
    for (cObj* obj = ScrMgr.getActiveWork(); obj != NULL; obj = ScrMgr.getNext(obj)) {
        if (DPF_CK(DISP_FLAG_04)) {
            continue;
        }
        if (STA_CK(STATUS_FLAG_23) && !(obj->be_flag & BE_NO_SUSPEND)) {
            continue;
        }
        if (~obj->be_flag & (BE_TRANS | BE_MODEL)) {
            continue;
        }
        AppendModelOt(obj);
        if (obj->model_type == 5) {
            LightMgr.setModel2(obj);
        }
    }
    for (cObj* obj = ObjMgr.getActiveWork(); obj != NULL; obj = ObjMgr.getNext(obj)) {
        if (DPF_CK(DISP_FLAG_03)) {
            continue;
        }
        if (STA_CK(STATUS_FLAG_23) && !(obj->be_flag & BE_NO_SUSPEND)) {
            continue;
        }
        if (~obj->be_flag & (BE_TRANS | BE_MODEL)) {
            continue;
        }
        AppendModelOt(obj);
        if (obj->ot_no != 0xFFFF) {
            LightMgr.setModel2(obj);
        }
    }
    for (cEm* em = EmMgr.getActiveWork(); em != NULL; em = EmMgr.getNext(em)) {
        if (em == pPL) {
            if (DPF_CK(DISP_FLAG_01)) {
                continue;
            }
        } else if (em == pSUB) {
            if (DPF_CK(DISP_FLAG_02)) {
                continue;
            }
        } else {
            if (DPF_CK(DISP_FLAG_00)) {
                continue;
            }
        }
        if (STA_CK(STATUS_FLAG_23) && !(em->be_flag & BE_NO_SUSPEND)) {
            continue;
        }
        if (~em->be_flag & (BE_TRANS | BE_MODEL)) {
            continue;
        }
        AppendModelOt(em);
        if (em->ot_no != 0xFFFF) {
            LightMgr.setModel2(em);
        }
    }
}

void Render()
{
}

/* Changes to the other buffer for packets. */
void SetPrimBuffPtr()
{
    pG->packet_buff_no ^= 1;
    PS2VIF1::VIF1Flip();
    PS2TEX::TEXReset();
}
