#ifndef PS2VIF1_H
#define PS2VIF1_H

#include "types.h"

/* The programs of the vector unit 1 */
enum MPGTYPE {
    MPGTYPE_NORMAL,
    MPGTYPE_PARA2,
    MPGTYPE_PARA1,
    MPGTYPE_PNT4,
    MPGTYPE_PNT3,
    MPGTYPE_PNT4_2,
    MPGTYPE_PNT3_2,
    MPGTYPE_PARA1PNT1,
    MPGTYPE_PARA2S,
    MPGTYPE_PARA1S,
    MPGTYPE_SPECULAR_PARA1S,
    MPGTYPE_SPECULAR_PARA2S,
    MPGTYPE_SPECULAR_PR1PN1,
    MPGTYPE_SSCRN,
    MPGTYPE_R20EORG,
    MPGTYPE_NONE
};

enum MPGSETTING {
    MPGSETTING_SET,
    MPGSETTING_KEEP, /* takes no other program until MPGSETTING_BACK */
    MPGSETTING_BACK  /* the program before MPGSETTING_KEEP */
};

/* The packets for the vector unit 1. */
class PS2VIF1 {
public:
    PS2VIF1();
    virtual ~PS2VIF1();

    static void VIF1Init();
    static void VIF1Flip();
    static void VIF1Vu1SetEnv(u32 base, u32 offset);
    static void VIF1Vu1SetMpg(MPGTYPE type, MPGSETTING setting);
    static void VIF1Resize(u32 size);
    u128* GetVIF1Buff();
    void SetVIF1Buff(u128* p);
    static void build_model_trans_packet();

    static MPGTYPE current_type;
    static u32 gs_setting;
    static MPGSETTING pre;
    static u128* nose_vif1;
    static int specular;
    static u128* vif1_packet_buff[2];
    static u128* tail_vif1;
    static MPGTYPE back;
    static u128* packet_buff;
    static u32 current_size;
};

#endif
