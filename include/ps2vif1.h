#ifndef PS2VIF1_H
#define PS2VIF1_H

#include "types.h"

enum MPGSETTING { MPGSETTING_0 };

enum MPGTYPE { MPGTYPE_0 };

class PS2VIF1 {
public:
    PS2VIF1();
    virtual ~PS2VIF1();

    void VIF1Init();
    void VIF1Flip();
    void VIF1Vu1SetEnv(u32, u32);
    void VIF1Vu1SetMpg(MPGTYPE, MPGSETTING);
    void VIF1Resize(u32);
    int GetVIF1Buff();
    void SetVIF1Buff(u64*);
    void build_model_trans_packet();

    // static variable: current_type
    // static variable: gs_setting
    // static variable: pre
    // static variable: nose_vif1
    // static variable: specular
    // static variable: vif1_packet_buff
    // static variable: tail_vif1
    // static variable: back
    // static variable: packet_buff
    // static variable: current_size
};

#endif
