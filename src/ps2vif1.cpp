#include "ps2vif1.h"
#include "global.h"
#include "libdma.h"
#include "new.h"
#include "ps2_dma.h"
#include "ps2global.h"
#include "ps2scheduler.h"
#include "include_asm.h"

/* Where the packets of both frames are, and how many quadwords they have */
#define PACKET_BUFF 0x8E0800
#define PACKET_SIZE 0x30000

#define VIF1_CHAN ((sceDmaChan*)0x10009000)

extern u8 ps2_draw_normal_display_list[];
extern u8 ps2_draw_para2_display_list[];
extern u8 ps2_draw_para1_display_list[];
extern u8 ps2_draw_pnt4_display_list[];
extern u8 ps2_draw_pnt3_display_list[];
extern u8 ps2_draw_para1pnt1_display_list[];
extern u8 ps2_draw_para2s_display_list[];
extern u8 ps2_draw_para1s_display_list[];
extern u8 ps2_draw_specular_para1s_display_list[];
extern u8 ps2_draw_specular_para2s_display_list[];
extern u8 ps2_draw_specular_pr1pn1_display_list[];
extern u8 ps2_draw_sscrn_display_list[];
extern u8 ps2_draw_r20eorg_display_list[];

MPGTYPE PS2VIF1::current_type = MPGTYPE_NONE;

static u8* displayList[] = {
    ps2_draw_normal_display_list,
    ps2_draw_para2_display_list,
    ps2_draw_para1_display_list,
    ps2_draw_pnt4_display_list,
    ps2_draw_pnt3_display_list,
    ps2_draw_pnt4_display_list,
    ps2_draw_pnt3_display_list,
    ps2_draw_para1pnt1_display_list,
    ps2_draw_para2s_display_list,
    ps2_draw_para1s_display_list,
    ps2_draw_specular_para1s_display_list,
    ps2_draw_specular_para2s_display_list,
    ps2_draw_specular_pr1pn1_display_list,
    ps2_draw_sscrn_display_list,
    ps2_draw_r20eorg_display_list,
};

u32 PS2VIF1::gs_setting;
MPGSETTING PS2VIF1::pre;
u128* PS2VIF1::nose_vif1;
int PS2VIF1::specular;
u128* PS2VIF1::vif1_packet_buff[2];
u128* PS2VIF1::tail_vif1;
MPGTYPE PS2VIF1::back;
u128* PS2VIF1::packet_buff;
u32 PS2VIF1::current_size;

PS2VIF1::PS2VIF1()
{
}

PS2VIF1::~PS2VIF1()
{
}

void PS2VIF1::VIF1Init()
{
    VIF1Resize(PACKET_SIZE);
    sceDmaSend(VIF1_CHAN, ps2_draw_normal_display_list);
    sceDmaSync(VIF1_CHAN, 0, 0);
}

void PS2VIF1::VIF1Flip()
{
    nose_vif1 = tail_vif1 = vif1_packet_buff[pG->field_0x1c];
}

INCLUDE_ASM(VIF1Vu1SetEnv__7PS2VIF1UiUi);

/* Loads a program into the vector unit 1. */
void PS2VIF1::VIF1Vu1SetMpg(MPGTYPE no, MPGSETTING setting)
{
    if (no >= MPGTYPE_NONE) {
        no = MPGTYPE_NORMAL;
    }
    MPGTYPE type = no;
    if (setting != MPGSETTING_BACK && type == current_type) {
        return;
    }
    if (pre == MPGSETTING_KEEP && setting != MPGSETTING_BACK) {
        return;
    }
    if (current_type != MPGTYPE_NONE && type == MPGTYPE_NORMAL) {
        return;
    }
    switch (setting) {
    case MPGSETTING_KEEP:
        back = current_type;
        current_type = type;
        break;
    case MPGSETTING_BACK:
        current_type = back;
        break;
    case MPGSETTING_SET:
        current_type = type;
        break;
    }
    pre = setting;
    if (current_type >= MPGTYPE_SPECULAR_PARA1S && current_type <= MPGTYPE_SSCRN) {
        specular = 1;
    } else {
        specular = 0;
    }
    sceDmaSend(VIF1_CHAN, displayList[current_type]);
    sceDmaSync(VIF1_CHAN, 0, 0);
}

void PS2VIF1::VIF1Resize(u32 size)
{
    PPCSync();
    packet_buff = (u128*)PACKET_BUFF;
    vif1_packet_buff[0] = packet_buff;
    vif1_packet_buff[1] = packet_buff + size / 2;
    current_size = size;
    VIF1Flip();
    ps2gl.put_draw_env();
}

u128* PS2VIF1::GetVIF1Buff()
{
    return tail_vif1;
}

void PS2VIF1::SetVIF1Buff(u128* p)
{
    tail_vif1 = p;
}

INCLUDE_ASM(build_model_trans_packet__7PS2VIF1);
