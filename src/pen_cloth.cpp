#include "pen_cloth.h"
#include "em_cloth.h"
#include "em.h"
#include "atari.h"
#include "eeregs.h"
#include "global.h"
#include "libc.h"
#include "math.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

/* The ball or stick in the world */
struct CLOTH_AT_POS {
    Mtx mtx;                         /* 0x00: y goes along the stick */
    Mtx inverse;                     /* 0x40 */
    Vec pos;                         /* 0x80 */
    Vec end;                         /* 0x90 */
    u32 type;                        /* 0xA0 */
    float radius;                    /* 0xA4 */
    float length;                    /* 0xA8 */
    /* size 0xB0 */
};

struct CLOTH_AT_WORK {
    u32 num;                         /* 0x00 */
    CLOTH_AT_POS* at;                /* 0x04 */
    u8 field_0x08[0x8];              /* 0x08 */
    CLOTH_AT_POS buf[1];             /* 0x10: as many as there are */
};

CLOTH_AT_WORK* ClothAtSet(cEm*, CLOTH_AT*, u32);
bool ClothAtCk(tagVec*, tagVec*, CLOTH_AT_WORK*);

Vec GlobalWind = { 0.0f, 0.0f, 20.0f };
float GlobalWindAdd = PI / 3;

inline cParts* getClothParts(cEm* em, CLOTH_INFO* info, u32 no)
{
    if (info->parts) {
        return info->parts[no];
    }
    return em->getPartsPtr(no);
}

inline cParts* getClothPartsAt(cEm* em, CLOTH_INFO* info, u8* no)
{
    if (info->parts) {
        return info->parts[*no];
    }
    return em->getPartsPtr(*no);
}

void PenClothSet(cEm* em, CLOTH_INFO* info, float length)
{
    if (info->num == 0) {
        return;
    }
    u32 i;
    cParts* parts;
    PARTS_CLOTH* wk;
    cParts* to;
    for (i = 0; i < info->num; i++) {
        u32 no = info->parts_no[i];
        if (no == 0xFF) {
            continue;
        }
        parts = em->getPartsPtr(no);
        wk = &parts->cloth;
        parts->flag |= 0x6000000;
        no = info->child_no[i];
        u32 child_no = no;
        if (child_no == 0xFF) {
            no = info->parent_no[i];
            if (no == 0xFF) {
                wk->length = length;
                wk->dir.x = 0.0f;
                wk->dir.y = -length;
                wk->dir.z = 0.0f;
                wk->axis.x = 0.0f;
                wk->axis.y = -1.0f;
                wk->axis.z = 0.0f;
                PSMTXMultVec(parts->mat, &wk->dir, &parts->cloth.pos);
            } else {
                Vec d;
                to = em->getPartsPtr(no);
                wk->length = to->cloth.length;
                parts->cloth.dir = to->cloth.dir;
                parts->cloth.axis = to->cloth.axis;
                parts->cloth.pos = parts->world;
                PSMTXMultVecSR(em->mat, &wk->dir, &d);
                PSVECAdd(&parts->cloth.pos, &d, &parts->cloth.pos);
            }
        } else {
            to = em->getPartsPtr(no);
            parts->cloth.pos = to->world;
            wk->length = GetDistance3(&parts->world, &to->world);
            PSVECSubtract(&to->world, &parts->world, &wk->dir);
            VECNormalize(&wk->dir, &wk->axis);
        }
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
    }
    for (i = 0; i < info->num; i++) {
        u32 no = info->parts_no[i];
        if (no == 0xFF) {
            continue;
        }
        parts = em->getPartsPtr(no);
        wk = &parts->cloth;
        if (info->left) {
            no = info->left[i];
            if (no < 0xFF) {
                to = em->getPartsPtr(no);
                wk->near_len[0] = GetDistance3(&parts->cloth.pos, &to->cloth.pos) * 0.5f;
            }
        }
        if (info->right) {
            no = info->right[i];
            if (no < 0xFF) {
                to = em->getPartsPtr(no);
                wk->near_len[1] = GetDistance3(&wk->pos, &to->cloth.pos) * 0.5f;
            }
        }
        if (info->left2) {
            no = info->left2[i];
            if (no < 0xFF) {
                to = em->getPartsPtr(no);
                wk->near_len[2] = GetDistance3(&wk->pos, &to->cloth.pos) * 0.5f;
            }
        }
        if (info->right2) {
            no = info->right2[i];
            if (no < 0xFF) {
                to = em->getPartsPtr(no);
                wk->near_len[3] = GetDistance3(&wk->pos, &to->cloth.pos) * 0.5f;
            }
        }
    }
}

/* Holds a point at a place. */
void PenClothFixSet(cEm* em, CLOTH_INFO* info, u32 no, tagVec* pos)
{
    u32 parts_no = info->parts_no[no];
    if (parts_no != 0xFF) {
        cParts* parts = em->getPartsPtr(parts_no);
        PARTS_CLOTH* wk = &parts->cloth;
        parts->cloth.fix_pos = *pos;
        wk->flag |= 1;
    }
}

void PenClothFixClear(cEm* em, CLOTH_INFO* info, u32 no)
{
    u32 parts_no = info->parts_no[no];
    if (parts_no != 0xFF) {
        PARTS_CLOTH* wk = &em->getPartsPtr(parts_no)->cloth;
        wk->flag &= ~1;
    }
}

void PenClothMove(cEm* em, CLOTH_INFO* info)
{
    Mtx mtx;
    Vec d;
    Vec wind;
    Vec move;
    Vec dir;
    Vec center;
    u32 i;
    u8* no;
    cParts* parts;
    PARTS_CLOTH* wk;
    cParts* to;
    PARTS_CLOTH* parent;
    float length;
    float limit;
    float scale;

    if (info->num == 0) {
        return;
    }
    parts = em->getPartsPtr(0);
    float floor = -100000.0f;
    if (!(info->flag & 0x100)) {
        floor = SatMgr.getFloor(&parts->world, NULL, 600.0f, 100000.0f, 0) + 30.0f;
    }
    if (em->be_flag & BE_CLOTH_RESET) {
        PenClothReset(em, info);
    }
    bool use_at = !(info->flag & 1);
    if (use_at) {
        ClothAtSet(info->at_em ? info->at_em : em, info->at, info->at_num);
    }
    float rate = 1.0f;
    if (!(info->flag & 0x40)) {
        info->wind_ang += fRand0_1() * GlobalWindAdd;
        info->wind_ang = LIMIT_ANGLE(info->wind_ang);
        rate += Vu0Sinf(info->wind_ang);
        PSVECScale(&GlobalWind, &wind, rate);
    }
    no = info->parts_no;
    for (i = 0; i < info->num; i++, no++) {
        parts = getClothPartsAt(em, info, no);
        parts->cloth.at_flag = 0;
    }
    if (!(info->flag & 0x20)) {
        cParts* root = em->getPartsPtr(0);
        center = root->world;
        PSVECSubtract(&root->world, &root->old_world, &move);
        length = SQRTF(move.x * move.x + move.z * move.z);
        if (length > 100.0f) {
            length = 100.0f;
        }
        length *= 0.01f * 5.0f;
        if (em->be_flag & BE_CARRIED) {
            length = 0.0f;
        } else {
            PSVECScale(&move, &move, info->move_rate);
        }
        if (em->carry_flag & 1) {
            move = em->carry_move;
        }
        no = info->parts_no;
        for (i = 0; i < info->num; i++, no++) {
            parts = getClothPartsAt(em, info, no);
            PSVECAdd(&parts->cloth.pos, &move, &parts->cloth.pos);
            parts->cloth.old_pos = parts->cloth.pos;
            wk = &parts->cloth;
            if (info->gravity_tbl) {
                wk->speed.y -= info->gravity_tbl[i];
            } else {
                wk->speed.y -= info->gravity;
            }
            PSVECAdd(&wk->pos, &wk->speed, &wk->pos);
            if ((info->flag & 0x200) && info->wind_rate) {
                PSVECSubtract(&wk->pos, &center, &d);
                d.y = 0.0f;
                if (d.x != 0.0f && d.z != 0.0f) {
                    rate = 1.0f;
                    PSVECNormalize(&d, &d);
                    PSVECScale(&d, &d, length);
                    if (info->wind_phase) {
                        rate = info->wind_ang + info->wind_phase[i];
                        rate = LIMIT_ANGLE(rate);
                        rate = Vu0Sinf(rate) + 1.0f;
                        PSVECScale(&d, &d, rate);
                    }
                    if (info->wind_rate) {
                        PSVECScale(&d, &d, rate);
                        PSVECScale(&d, &d, info->wind_rate[i]);
                    }
                    PSVECAdd(&wk->pos, &d, &wk->pos);
                }
            }
            if ((pG->status_flag[0] & 0x10) && !(info->flag & 0x40) && info->wind_rate) {
                rate = 0.0f;
                if (info->wind_phase) {
                    rate = info->wind_ang + info->wind_phase[i];
                    rate = LIMIT_ANGLE(rate);
                    rate = Vu0Sinf(rate) + 1.0f;
                    PSVECScale(&GlobalWind, &wind, rate);
                }
                if (info->wind_rate) {
                    PSVECScale(&GlobalWind, &wind, rate);
                    PSVECScale(&wind, &wind, info->wind_rate[i]);
                }
                PSVECAdd(&wk->pos, &wind, &wk->pos);
            }
            if (!(info->flag & 0x100) && wk->pos.y < floor) {
                wk->pos.y = floor;
                u32 no = info->parent_no[i];
                if (no < 0xFF) {
                    PARTS_CLOTH* to = &getClothParts(em, info, no)->cloth;
                    if (wk->pos.x == to->pos.x && wk->pos.z == to->pos.z) {
                        wk->pos.x += fRand1_1();
                        wk->pos.z += fRand1_1();
                    }
                }
            }
            if (wk->flag & 1) {
                wk->pos = wk->fix_pos;
            }
        }
    }
    if (!(info->flag & 0x10) && info->limit_ang) {
        no = info->parts_no;
        for (i = 0; i < info->num; i++, no++) {
            parts = getClothPartsAt(em, info, no);
            wk = &parts->cloth;
            if (wk->flag & 1) {
                continue;
            }
            u32 parent_no = info->parent_no[i];
            if (parent_no < 0xFF) {
                to = getClothParts(em, info, parent_no);
                parts->world = to->cloth.pos;
                PSVECSubtract(&to->cloth.pos, &to->world, &move);
                if (move.x == 0.0f && move.y == 0.0f && move.z == 0.0f) {
                    move = wk->axis;
                } else {
                    VECNormalize(&move, &move);
                }
            } else {
                PSMTXMultVecSR(parts->mat, &parts->cloth.axis, &move);
                VECNormalize(&move, &move);
            }
            PSVECSubtract(&wk->pos, &parts->world, &dir);
            length = SQRTF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                dir = wk->axis;
            } else {
                VECNormalize(&dir, &dir);
            }
            rate = acosf(PSVECDotProduct(&move, &dir));
            limit = info->limit_ang[i];
            if (rate > limit && rate < PI - 0.01f) {
                PSVECCrossProduct(&move, &dir, &d);
                PSMTXRotAxisRad(mtx, &d, rate * 0.2f + limit * 0.8f);
                PSMTXMultVecSR(mtx, &move, &wk->pos);
                PSVECScale(&wk->pos, &wk->pos, length);
                PSVECAdd(&wk->pos, &parts->world, &wk->pos);
            }
        }
    }
    if (!(info->flag & 2)) {
        for (u32 n = 0; n < info->repeat; n++) {
            no = info->parts_no;
            for (i = 0; i < info->num; i++, no++) {
                parts = getClothPartsAt(em, info, no);
                wk = &parts->cloth;
                if (!(info->flag & 4)) {
                    if (info->left) {
                        u32 near_no = info->left[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            scale = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = wk->near_len[0] / scale - 0.5f;
                            PSVECScale(&d, &d, scale);
                            PSVECSubtract(&wk->pos, &d, &wk->pos);
                            PSVECAdd(&to->cloth.pos, &d, &to->cloth.pos);
                        }
                    }
                    if (info->right) {
                        u32 near_no = info->right[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            scale = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = wk->near_len[1] / scale - 0.5f;
                            PSVECScale(&d, &d, scale);
                            PSVECSubtract(&wk->pos, &d, &wk->pos);
                            PSVECAdd(&to->cloth.pos, &d, &to->cloth.pos);
                        }
                    }
                    if (info->left2) {
                        u32 near_no = info->left2[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            scale = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = wk->near_len[2] / scale - 0.5f;
                            PSVECScale(&d, &d, scale);
                            PSVECSubtract(&wk->pos, &d, &wk->pos);
                            PSVECAdd(&to->cloth.pos, &d, &to->cloth.pos);
                        }
                    }
                    if (info->right2) {
                        u32 near_no = info->right2[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            scale = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = wk->near_len[3] / scale - 0.5f;
                            PSVECScale(&d, &d, scale);
                            PSVECSubtract(&wk->pos, &d, &wk->pos);
                            PSVECAdd(&to->cloth.pos, &d, &to->cloth.pos);
                        }
                    }
                }
                u32 parent_no = info->parent_no[i];
                if (parent_no < 0xFF) {
                    to = getClothParts(em, info, parent_no);
                    parent = &to->cloth;
                    PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                    length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                    scale = 0.5f / length * (wk->length - length);
                    PSVECScale(&d, &d, scale);
                    PSVECAdd(&to->cloth.pos, &d, &to->cloth.pos);
                    PSVECSubtract(&wk->pos, &d, &wk->pos);
                    if (!(info->flag & 0x100) && wk->pos.y < floor) {
                        wk->pos.y = floor;
                        u32 no = info->parent_no[i];
                        if (no < 0xFF) {
                            PARTS_CLOTH* to = &getClothParts(em, info, no)->cloth;
                            if (wk->pos.x == to->pos.x && wk->pos.z == to->pos.z) {
                                wk->pos.x += fRand1_1();
                                wk->pos.z += fRand1_1();
                            }
                        }
                    }
                    if (wk->flag & 1) {
                        wk->pos = wk->fix_pos;
                    }
                    if (parent->flag & 1) {
                        parent->pos = parent->fix_pos;
                    }
                } else {
                    PSVECSubtract(&parts->world, &wk->pos, &d);
                    length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                    scale = 0.5f / length * (wk->length - length);
                    PSVECScale(&d, &d, scale);
                    PSVECSubtract(&wk->pos, &d, &wk->pos);
                    if (!(info->flag & 0x100) && wk->pos.y < floor) {
                        wk->pos.y = floor;
                        u32 no = info->parent_no[i];
                        if (no < 0xFF) {
                            PARTS_CLOTH* to = &getClothParts(em, info, no)->cloth;
                            if (wk->pos.x == to->pos.x && wk->pos.z == to->pos.z) {
                                wk->pos.x += fRand1_1();
                                wk->pos.z += fRand1_1();
                            }
                        }
                    }
                    if (wk->flag & 1) {
                        wk->pos = wk->fix_pos;
                    }
                }
            }
        }
    }
    no = info->parts_no;
    for (i = 0; i < info->num; i++, no++) {
        parts = getClothPartsAt(em, info, no);
        wk = &parts->cloth;
        parent = NULL;
        u32 parent_no = info->parent_no[i];
        if (parent_no < 0xFF) {
            to = getClothParts(em, info, parent_no);
            parts->world = to->cloth.pos;
            parent = &to->cloth;
        }
        if (!(info->flag & 8)) {
            PSVECSubtract(&wk->pos, &parts->world, &d);
            if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
                d = wk->axis;
            } else {
                VECNormalize(&d, &d);
            }
            PSVECScale(&d, &d, wk->length);
            PSVECAdd(&parts->world, &d, &wk->pos);
        }
        if (!(info->flag & 0x100) && wk->pos.y < floor) {
            wk->pos.y = floor;
            if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                wk->pos.x += fRand1_1();
                wk->pos.z += fRand1_1();
            }
        }
        if (wk->flag & 1) {
            wk->pos = wk->fix_pos;
        }
        if (info->resist_tbl) {
            limit = info->resist_tbl[i];
        } else {
            limit = info->resist;
        }
        if (wk->at_flag & 1) {
            limit *= 0.3f;
        }
        PSVECSubtract(&wk->pos, &wk->old_pos, &wk->speed);
        PSVECScale(&wk->speed, &wk->speed, limit);
        PSMTXMultVecSR(parts->mat, &wk->axis, &move);
        PSVECSubtract(&wk->pos, &parts->world, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir = wk->axis;
        } else {
            VECNormalize(&dir, &dir);
        }
        rate = acosf(PSVECDotProduct(&move, &dir));
        if (rate > 0.01f && rate < PI - 0.01f) {
            PSVECCrossProduct(&move, &dir, &move);
            PSMTXRotAxisRad(mtx, &move, rate);
            PSMTXConcat(mtx, parts->mat, parts->mat);
        }
        TransMatrix(parts->mat, parts->world);
    }
}

void PenClothMove2(cEm* em, CLOTH_INFO* info)
{
    Mtx mtx;
    Vec d;
    Vec wind;
    Vec move;
    Vec dir;
    u32 i;
    u8* no;
    cParts* parts;
    PARTS_CLOTH* wk;
    cParts* to;
    PARTS_CLOTH* parent;
    float length;
    float limit;
    float scale;

    if (info->num == 0) {
        return;
    }
    parts = em->getPartsPtr(0);
    float floor = -100000.0f;
    if (!(info->flag & 0x100)) {
        floor = SatMgr.getFloor(&parts->world, NULL, 600.0f, 100000.0f, 0) + 30.0f;
    }
    if (em->be_flag & BE_CLOTH_RESET) {
        PenClothReset(em, info);
    }
    bool use_at = !(info->flag & 1);
    if (use_at) {
        ClothAtSet(info->at_em ? info->at_em : em, info->at, info->at_num);
    }
    float rate = 1.0f;
    if (!(info->flag & 0x40)) {
        info->wind_ang += fRand0_1() * GlobalWindAdd;
        info->wind_ang = LIMIT_ANGLE(info->wind_ang);
        rate += Vu0Sinf(info->wind_ang);
        PSVECScale(&GlobalWind, &wind, rate);
    }
    no = info->parts_no;
    for (i = 0; i < info->num; i++, no++) {
        parts = getClothPartsAt(em, info, no);
        parts->cloth.at_flag = 0;
    }
    if (!(info->flag & 0x20)) {
        if (em->be_flag & BE_CARRIED) {
            cParts* root = em->getPartsPtr(0);
            PSVECSubtract(&root->world, &root->old_world, &move);
        } else {
            cParts* root = em->getPartsPtr(0);
            PSVECSubtract(&root->world, &root->old_world, &move);
            PSVECScale(&move, &move, info->move_rate);
        }
        if (em->carry_flag & 1) {
            move = em->carry_move;
        }
        no = info->parts_no;
        for (i = 0; i < info->num; i++, no++) {
            parts = getClothPartsAt(em, info, no);
            PSVECAdd(&parts->cloth.pos, &move, &parts->cloth.pos);
            parts->cloth.old_pos = parts->cloth.pos;
            wk = &parts->cloth;
            if (info->gravity_tbl) {
                wk->speed.y -= info->gravity_tbl[i];
            } else {
                wk->speed.y -= info->gravity;
            }
            PSVECAdd(&wk->pos, &wk->speed, &wk->pos);
            if ((pG->status_flag[0] & 0x10) && !(info->flag & 0x40) && info->wind_rate) {
                rate = 0.0f;
                if (info->wind_phase) {
                    rate = info->wind_ang + info->wind_phase[i];
                    rate = LIMIT_ANGLE(rate);
                    rate = Vu0Sinf(rate) + 1.0f;
                    PSVECScale(&GlobalWind, &wind, rate);
                }
                if (info->wind_rate) {
                    PSVECScale(&GlobalWind, &wind, rate);
                    PSVECScale(&wind, &wind, info->wind_rate[i]);
                }
                PSVECAdd(&wk->pos, &wind, &wk->pos);
            }
            if (!(info->flag & 0x100) && wk->pos.y < floor) {
                wk->pos.y = floor;
                u32 no = info->parent_no[i];
                if (no < 0xFF) {
                    PARTS_CLOTH* to = &getClothParts(em, info, no)->cloth;
                    if (wk->pos.x == to->pos.x && wk->pos.z == to->pos.z) {
                        wk->pos.x += fRand1_1();
                        wk->pos.z += fRand1_1();
                    }
                }
            }
            if (wk->flag & 1) {
                wk->pos = wk->fix_pos;
            }
        }
    }
    if (!(info->flag & 0x10) && info->limit_ang) {
        no = info->parts_no;
        for (i = 0; i < info->num; i++, no++) {
            parts = getClothPartsAt(em, info, no);
            wk = &parts->cloth;
            if (wk->flag & 1) {
                continue;
            }
            u32 parent_no = info->parent_no[i];
            if (parent_no < 0xFF) {
                to = getClothParts(em, info, parent_no);
                parts->world = to->cloth.pos;
                PSVECSubtract(&to->cloth.pos, &to->world, &move);
                if (move.x == 0.0f && move.y == 0.0f && move.z == 0.0f) {
                    move = wk->axis;
                } else {
                    VECNormalize(&move, &move);
                }
            } else {
                PSMTXMultVecSR(parts->mat, &parts->cloth.axis, &move);
                VECNormalize(&move, &move);
            }
            PSVECSubtract(&wk->pos, &parts->world, &dir);
            length = SQRTF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                dir = wk->axis;
            } else {
                VECNormalize(&dir, &dir);
            }
            rate = acosf(PSVECDotProduct(&move, &dir));
            limit = info->limit_ang[i];
            if (rate > limit && rate < PI - 0.01f) {
                PSVECCrossProduct(&move, &dir, &d);
                PSMTXRotAxisRad(mtx, &d, rate * 0.2f + limit * 0.8f);
                PSMTXMultVecSR(mtx, &move, &wk->pos);
                PSVECScale(&wk->pos, &wk->pos, length);
                PSVECAdd(&wk->pos, &parts->world, &wk->pos);
            }
        }
    }
    if (!(info->flag & 2)) {
        for (u32 n = 0; n < info->repeat; n++) {
            no = info->parts_no;
            for (i = 0; i < info->num; i++, no++) {
                parts = getClothPartsAt(em, info, no);
                wk = &parts->cloth;
                if (!(info->flag & 4)) {
                    if (info->left) {
                        u32 near_no = info->left[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = (length * 0.5f - wk->near_len[0]) * info->spring / length;
                            PSVECScale(&d, &d, scale);
                            PSVECAdd(&wk->pos, &d, &wk->pos);
                            PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                        }
                    }
                    if (info->right) {
                        u32 near_no = info->right[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = (length * 0.5f - wk->near_len[1]) * info->spring / length;
                            PSVECScale(&d, &d, scale);
                            PSVECAdd(&wk->pos, &d, &wk->pos);
                            PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                        }
                    }
                    if (info->left2) {
                        u32 near_no = info->left2[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = (length * 0.5f - wk->near_len[2]) * info->spring / length;
                            PSVECScale(&d, &d, scale);
                            PSVECAdd(&wk->pos, &d, &wk->pos);
                            PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                        }
                    }
                    if (info->right2) {
                        u32 near_no = info->right2[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = (length * 0.5f - wk->near_len[3]) * info->spring / length;
                            PSVECScale(&d, &d, scale);
                            PSVECAdd(&wk->pos, &d, &wk->pos);
                            PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                        }
                    }
                }
                u32 parent_no = info->parent_no[i];
                if (parent_no < 0xFF) {
                    to = getClothParts(em, info, parent_no);
                    parent = &to->cloth;
                    PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                    length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                    scale = (length - wk->length) * 0.5f * info->spring / length;
                    PSVECScale(&d, &d, scale);
                    PSVECAdd(&wk->pos, &d, &wk->pos);
                    PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                    if (!(info->flag & 0x100) && wk->pos.y < floor) {
                        wk->pos.y = floor;
                        u32 no = info->parent_no[i];
                        if (no < 0xFF) {
                            PARTS_CLOTH* to = &getClothParts(em, info, no)->cloth;
                            if (wk->pos.x == to->pos.x && wk->pos.z == to->pos.z) {
                                wk->pos.x += fRand1_1();
                                wk->pos.z += fRand1_1();
                            }
                        }
                    }
                    if (wk->flag & 1) {
                        wk->pos = wk->fix_pos;
                    }
                    if (parent->flag & 1) {
                        parent->pos = parent->fix_pos;
                    }
                } else {
                    PSVECSubtract(&parts->world, &wk->pos, &d);
                    length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                    scale = (length - wk->length) * 0.5f * info->spring / length;
                    PSVECScale(&d, &d, scale);
                    PSVECAdd(&wk->pos, &d, &wk->pos);
                    if (!(info->flag & 0x100) && wk->pos.y < floor) {
                        wk->pos.y = floor;
                        u32 no = info->parent_no[i];
                        if (no < 0xFF) {
                            PARTS_CLOTH* to = &getClothParts(em, info, no)->cloth;
                            if (wk->pos.x == to->pos.x && wk->pos.z == to->pos.z) {
                                wk->pos.x += fRand1_1();
                                wk->pos.z += fRand1_1();
                            }
                        }
                    }
                    if (wk->flag & 1) {
                        wk->pos = wk->fix_pos;
                    }
                }
            }
        }
    }
    no = info->parts_no;
    for (i = 0; i < info->num; i++, no++) {
        parts = getClothPartsAt(em, info, no);
        wk = &parts->cloth;
        parent = NULL;
        u32 parent_no = info->parent_no[i];
        if (parent_no < 0xFF) {
            to = getClothParts(em, info, parent_no);
            parts->world = to->cloth.pos;
            parent = &to->cloth;
        }
        if (!(info->flag & 8)) {
            PSVECSubtract(&wk->pos, &parts->world, &d);
            if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
                d = wk->axis;
            } else {
                VECNormalize(&d, &d);
            }
            PSVECScale(&d, &d, wk->length);
            PSVECAdd(&parts->world, &d, &wk->pos);
        }
        if (!(info->flag & 0x100) && wk->pos.y < floor) {
            wk->pos.y = floor;
            if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                wk->pos.x += fRand1_1();
                wk->pos.z += fRand1_1();
            }
        }
        if (wk->flag & 1) {
            wk->pos = wk->fix_pos;
        }
        if (info->resist_tbl) {
            limit = info->resist_tbl[i];
        } else {
            limit = info->resist;
        }
        if (wk->at_flag & 1) {
            limit *= 0.3f;
        }
        PSVECSubtract(&wk->pos, &wk->old_pos, &wk->speed);
        PSVECScale(&wk->speed, &wk->speed, limit);
        PSMTXMultVecSR(parts->mat, &wk->axis, &move);
        PSVECSubtract(&wk->pos, &parts->world, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir = wk->axis;
        } else {
            VECNormalize(&dir, &dir);
        }
        rate = acosf(PSVECDotProduct(&move, &dir));
        if (rate > 0.01f && rate < PI - 0.01f) {
            PSVECCrossProduct(&move, &dir, &move);
            PSMTXRotAxisRad(mtx, &move, rate);
            PSMTXConcat(mtx, parts->mat, parts->mat);
        }
        TransMatrix(parts->mat, parts->world);
    }
}

void PenClothMove3(cEm* em, CLOTH_INFO* info, bool at_ck)
{
    Mtx mtx;
    Vec d;
    Vec wind;
    Vec move;
    Vec dir;
    u32 i;
    u8* no;
    cParts* parts;
    PARTS_CLOTH* wk;
    cParts* to;
    PARTS_CLOTH* parent;
    float length;
    float limit;
    float scale;

    if (info->num == 0) {
        return;
    }
    parts = em->getPartsPtr(0);
    float floor = -100000.0f;
    if (!(info->flag & 0x100)) {
        floor = SatMgr.getFloor(&parts->world, NULL, 600.0f, 100000.0f, 0) + 30.0f;
    }
    if (em->be_flag & BE_CLOTH_RESET) {
        PenClothReset(em, info);
    }
    bool use_at = !(info->flag & 1);
    CLOTH_AT_WORK* at = NULL;
    if (use_at) {
        at = ClothAtSet(info->at_em ? info->at_em : em, info->at, info->at_num);
    }
    float rate = 1.0f;
    if (!(info->flag & 0x40)) {
        info->wind_ang += fRand0_1() * GlobalWindAdd;
        info->wind_ang = LIMIT_ANGLE(info->wind_ang);
        rate += Vu0Sinf(info->wind_ang);
        PSVECScale(&GlobalWind, &wind, rate);
    }
    no = info->parts_no;
    for (i = 0; i < info->num; i++, no++) {
        parts = getClothPartsAt(em, info, no);
        parts->cloth.at_flag = 0;
    }
    if (!(info->flag & 0x20)) {
        if (em->be_flag & BE_CARRIED) {
            cParts* root = em->getPartsPtr(0);
            PSVECSubtract(&root->world, &root->old_world, &move);
        } else {
            cParts* root = em->getPartsPtr(0);
            PSVECSubtract(&root->world, &root->old_world, &move);
            PSVECScale(&move, &move, info->move_rate);
        }
        if (em->carry_flag & 1) {
            move = em->carry_move;
        }
        no = info->parts_no;
        for (i = 0; i < info->num; i++, no++) {
            parts = getClothPartsAt(em, info, no);
            PSVECAdd(&parts->cloth.pos, &move, &parts->cloth.pos);
            parts->cloth.old_pos = parts->cloth.pos;
            wk = &parts->cloth;
            if (info->gravity_tbl) {
                wk->speed.y -= info->gravity_tbl[i];
            } else {
                wk->speed.y -= info->gravity;
            }
            PSVECAdd(&wk->pos, &wk->speed, &wk->pos);
            if ((pG->status_flag[0] & 0x10) && !(info->flag & 0x40) && info->wind_rate) {
                rate = 0.0f;
                if (info->wind_phase) {
                    rate = info->wind_ang + info->wind_phase[i];
                    rate = LIMIT_ANGLE(rate);
                    rate = Vu0Sinf(rate) + 1.0f;
                    PSVECScale(&GlobalWind, &wind, rate);
                }
                if (info->wind_rate) {
                    PSVECScale(&GlobalWind, &wind, rate);
                    PSVECScale(&wind, &wind, info->wind_rate[i]);
                }
                PSVECAdd(&wk->pos, &wind, &wk->pos);
            }
            if (!(info->flag & 0x100) && wk->pos.y < floor) {
                wk->pos.y = floor;
                u32 no = info->parent_no[i];
                if (no < 0xFF) {
                    PARTS_CLOTH* to = &getClothParts(em, info, no)->cloth;
                    if (wk->pos.x == to->pos.x && wk->pos.z == to->pos.z) {
                        wk->pos.x += fRand1_1();
                        wk->pos.z += fRand1_1();
                    }
                }
            }
            if (wk->flag & 1) {
                wk->pos = wk->fix_pos;
            }
        }
    }
    if (!(info->flag & 0x10) && info->limit_ang) {
        no = info->parts_no;
        for (i = 0; i < info->num; i++, no++) {
            parts = getClothPartsAt(em, info, no);
            wk = &parts->cloth;
            if (wk->flag & 1) {
                continue;
            }
            u32 parent_no = info->parent_no[i];
            if (parent_no < 0xFF) {
                to = getClothParts(em, info, parent_no);
                parts->world = to->cloth.pos;
                PSVECSubtract(&to->cloth.pos, &to->world, &move);
                if (move.x == 0.0f && move.y == 0.0f && move.z == 0.0f) {
                    move = wk->axis;
                } else {
                    VECNormalize(&move, &move);
                }
            } else {
                PSMTXMultVecSR(parts->mat, &parts->cloth.axis, &move);
                VECNormalize(&move, &move);
            }
            PSVECSubtract(&wk->pos, &parts->world, &dir);
            length = SQRTF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                dir = wk->axis;
            } else {
                VECNormalize(&dir, &dir);
            }
            rate = acosf(PSVECDotProduct(&move, &dir));
            limit = info->limit_ang[i];
            if (rate > limit && rate < PI - 0.01f) {
                PSVECCrossProduct(&move, &dir, &d);
                PSMTXRotAxisRad(mtx, &d, rate * 0.2f + limit * 0.8f);
                PSMTXMultVecSR(mtx, &move, &wk->pos);
                PSVECScale(&wk->pos, &wk->pos, length);
                PSVECAdd(&wk->pos, &parts->world, &wk->pos);
            }
        }
    }
    if (!(info->flag & 2)) {
        for (u32 n = 0; n < info->repeat; n++) {
            no = info->parts_no;
            for (i = 0; i < info->num; i++, no++) {
                parts = getClothPartsAt(em, info, no);
                wk = &parts->cloth;
                if (!(info->flag & 4)) {
                    if (info->left2) {
                        u32 near_no = info->left2[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            parent = &to->cloth;
                            if (!(info->flag & 0x100)) {
                                if (wk->pos.y < floor) {
                                    wk->pos.y = floor;
                                    if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                                        wk->pos.x += fRand1_1();
                                        wk->pos.z += fRand1_1();
                                    }
                                }
                                if (parent->pos.y < floor) {
                                    parent->pos.y = floor;
                                }
                            }
                            if (wk->flag & 1) {
                                wk->pos = wk->fix_pos;
                            }
                            if (parent->flag & 1) {
                                parent->pos = parent->fix_pos;
                            }
                        }
                    }
                    if (info->right2) {
                        u32 near_no = info->right2[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            parent = &to->cloth;
                            if (!(info->flag & 0x100)) {
                                if (wk->pos.y < floor) {
                                    wk->pos.y = floor;
                                    if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                                        wk->pos.x += fRand1_1();
                                        wk->pos.z += fRand1_1();
                                    }
                                }
                                if (parent->pos.y < floor) {
                                    parent->pos.y = floor;
                                }
                            }
                            if (wk->flag & 1) {
                                wk->pos = wk->fix_pos;
                            }
                            if (parent->flag & 1) {
                                parent->pos = parent->fix_pos;
                            }
                        }
                    }
                    if (info->left) {
                        u32 near_no = info->left[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            parent = &to->cloth;
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = (length * 0.5f - wk->near_len[0]) * info->spring / length;
                            PSVECScale(&d, &d, scale);
                            PSVECAdd(&wk->pos, &d, &wk->pos);
                            PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                            if (!(info->flag & 0x100)) {
                                if (wk->pos.y < floor) {
                                    wk->pos.y = floor;
                                    if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                                        wk->pos.x += fRand1_1();
                                        wk->pos.z += fRand1_1();
                                    }
                                }
                                if (parent->pos.y < floor) {
                                    parent->pos.y = floor;
                                }
                            }
                            if (wk->flag & 1) {
                                wk->pos = wk->fix_pos;
                            }
                            if (parent->flag & 1) {
                                parent->pos = parent->fix_pos;
                            }
                        }
                    }
                    if (info->right) {
                        u32 near_no = info->right[i];
                        if (near_no < 0xFF) {
                            to = getClothParts(em, info, near_no);
                            parent = &to->cloth;
                            PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                            length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                            scale = (length * 0.5f - wk->near_len[1]) * info->spring / length;
                            PSVECScale(&d, &d, scale);
                            PSVECAdd(&wk->pos, &d, &wk->pos);
                            PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                            if (!(info->flag & 0x100)) {
                                if (wk->pos.y < floor) {
                                    wk->pos.y = floor;
                                    if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                                        wk->pos.x += fRand1_1();
                                        wk->pos.z += fRand1_1();
                                    }
                                }
                                if (parent->pos.y < floor) {
                                    parent->pos.y = floor;
                                }
                            }
                            if (wk->flag & 1) {
                                wk->pos = wk->fix_pos;
                            }
                            if (parent->flag & 1) {
                                parent->pos = parent->fix_pos;
                            }
                        }
                    }
                }
                u32 parent_no = info->parent_no[i];
                if (parent_no < 0xFF) {
                    to = getClothParts(em, info, parent_no);
                    parent = &to->cloth;
                    PSVECSubtract(&to->cloth.pos, &wk->pos, &d);
                    length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                    scale = (length - wk->length) * 0.5f * info->spring / length;
                    PSVECScale(&d, &d, scale);
                    PSVECAdd(&wk->pos, &d, &wk->pos);
                    PSVECSubtract(&to->cloth.pos, &d, &to->cloth.pos);
                    if (!(info->flag & 0x100)) {
                        if (wk->pos.y < floor) {
                            wk->pos.y = floor;
                            if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                                wk->pos.x += fRand1_1();
                                wk->pos.z += fRand1_1();
                            }
                        }
                        if (parent->pos.y < floor) {
                            parent->pos.y = floor;
                        }
                    }
                    if (wk->flag & 1) {
                        wk->pos = wk->fix_pos;
                    }
                    if (parent->flag & 1) {
                        parent->pos = parent->fix_pos;
                    }
                } else {
                    PSVECSubtract(&parts->world, &wk->pos, &d);
                    length = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
                    scale = (length - wk->length) * 0.5f * info->spring / length;
                    PSVECScale(&d, &d, scale);
                    PSVECAdd(&wk->pos, &d, &wk->pos);
                    if (!(info->flag & 0x100) && wk->pos.y < floor) {
                        wk->pos.y = floor;
                    }
                    if (wk->flag & 1) {
                        wk->pos = wk->fix_pos;
                    }
                }
            }
        }
    }
    no = info->parts_no;
    for (i = 0; i < info->num; i++, no++) {
        parts = getClothPartsAt(em, info, no);
        wk = &parts->cloth;
        parent = NULL;
        u32 parent_no = info->parent_no[i];
        if (parent_no < 0xFF) {
            to = getClothParts(em, info, parent_no);
            parts->world = to->cloth.pos;
            parent = &to->cloth;
        }
        if (!(info->flag & 8)) {
            PSVECSubtract(&wk->pos, &parts->world, &d);
            if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
                d = wk->axis;
            } else {
                VECNormalize(&d, &d);
            }
            PSVECScale(&d, &d, wk->length);
            PSVECAdd(&parts->world, &d, &wk->pos);
        }
        if (parent) {
            if (!(info->flag & 0x80) && at_ck && ClothAtCk(&wk->pos, &parent->pos, at)) {
                wk->at_flag |= 1;
            }
        } else {
            if (!(info->flag & 0x80) && at_ck && ClothAtCk(&wk->pos, &parts->world, at)) {
                wk->at_flag |= 1;
            }
        }
        if (!(info->flag & 0x100) && wk->pos.y < floor) {
            wk->pos.y = floor;
            if (parent && wk->pos.x == parent->pos.x && wk->pos.z == parent->pos.z) {
                wk->pos.x += fRand1_1();
                wk->pos.z += fRand1_1();
            }
        }
        if (wk->flag & 1) {
            wk->pos = wk->fix_pos;
        }
        if (info->resist_tbl) {
            limit = info->resist_tbl[i];
        } else {
            limit = info->resist;
        }
        if (wk->at_flag & 1) {
            limit *= 0.3f;
        }
        PSVECSubtract(&wk->pos, &wk->old_pos, &wk->speed);
        PSVECScale(&wk->speed, &wk->speed, limit);
        PSMTXMultVecSR(parts->mat, &wk->axis, &move);
        PSVECSubtract(&wk->pos, &parts->world, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir = wk->axis;
        } else {
            VECNormalize(&dir, &dir);
        }
        rate = acosf(PSVECDotProduct(&move, &dir));
        Vec* pos = &parts->world;
        if (rate > 0.01f && rate < PI - 0.01f) {
            PSVECCrossProduct(&move, &dir, &move);
            PSMTXRotAxisRad(mtx, &move, rate);
            PSMTXConcat(mtx, parts->mat, parts->mat);
        }
        TransMatrix(parts->mat, *pos);
    }
}

/* Works out where the balls and sticks of a model are now. */
CLOTH_AT_WORK* ClothAtSet(cEm* em, CLOTH_AT* at, u32 num)
{
    if (at == NULL || num == 0 || em == NULL) {
        return NULL;
    }
    CLOTH_AT_WORK* wk = (CLOTH_AT_WORK*)SCRATCH_PAD;
    CLOTH_AT_POS* p = wk->buf;
    wk->num = num;
    wk->at = p;
    for (u32 i = 0; i < num; i++, at++, p++) {
        Vec pos;
        Vec end;
        Vec center;
        Vec x;
        Vec y;
        Vec z;
        u8 no = at->parts1;
        float rate = at->ratio;
        cParts* parts = em->getPartsPtr(at->parts0);
        cParts* parts2 = em->getPartsPtr(no);
        PSMTXMultVec(parts->mat, &at->ofs, &pos);
        PSMTXMultVec(parts2->mat, &at->ofs1, &end);
        if (pos.x == end.x && pos.y == end.y && pos.z == end.z) {
        }
        switch (at->type) {
        case 0:
        default:
            {
                p->type = 0;
                PosToPos(&end, &pos, &center, rate);
                p->pos = center;
                p->radius = at->radius;
            }
            break;
        case 1:
            {
                p->type = 1;
                p->radius = at->radius;
                p->pos = pos;
                p->end = end;
                p->length = GetDistance3(&pos, &end);
                PSVECSubtract(&end, &pos, &y);
                x.x = ABSF(y.x);
                x.z = ABSF(y.z);
                if (x.x < x.z) {
                    z.x = 1.0f;
                    z.y = 0.0f;
                    z.z = 0.0f;
                } else {
                    z.x = 0.0f;
                    z.y = 0.0f;
                    z.z = 1.0f;
                }
                PSVECCrossProduct(&y, &z, &x);
                PSVECCrossProduct(&x, &y, &z);
                VECNormalize(&x, &x);
                VECNormalize(&y, &y);
                VECNormalize(&z, &z);
                p->mtx[0][0] = x.x;
                p->mtx[0][1] = x.y;
                p->mtx[0][2] = x.z;
                p->mtx[1][0] = y.x;
                p->mtx[1][1] = y.y;
                p->mtx[1][2] = y.z;
                p->mtx[2][0] = z.x;
                p->mtx[2][1] = z.y;
                p->mtx[2][2] = z.z;
                TransMatrix(p->mtx, pos);
                PSMTXInverse(p->mtx, p->inverse);
            }
            break;
        }
    }
    return wk;
}

/* Turns a point around the one it hangs on until it is outside of the balls. */
bool ClothAtCk(tagVec* pos, tagVec* center, CLOTH_AT_WORK* wk)
{
    if (wk == NULL) {
        return false;
    }
    float length = GetDistance3(pos, center);
    bool ret = false;
    CLOTH_AT_POS* at = wk->at;
    for (u32 i = 0; i < wk->num; i++, at++) {
        Mtx mtx;
        Vec d;
        Vec d2;
        Vec axis;
        PSVECSubtract(pos, &at->pos, &d);
        float radius2 = at->radius * at->radius;
        if (d.x * d.x + d.y * d.y + d.z * d.z < radius2) {
            PSVECSubtract(&at->pos, center, &d);
            float dist = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z);
            if (dist == 0.0f) {
                *pos = *center;
            } else {
                float c = (radius2 - length * length - dist * dist) / (length * -2.0f * dist);
                float ang = acosf(c);
                PSVECSubtract(pos, center, &d2);
                PSVECCrossProduct(&d, &d2, &axis);
                PSMTXRotAxisRad(mtx, &axis, ang);
                VECNormalize(&d, &d);
                PSVECScale(&d, &d, length);
                PSMTXMultVec(mtx, &d, &d);
                PSVECAdd(center, &d, pos);
            }
            ret = true;
        }
    }
    return ret;
}

/* Lets the cloth hang as at rest. */
void PenClothReset(cEm* em, CLOTH_INFO* info)
{
    u8* no = info->parts_no;
    for (u32 i = 0; i < info->num; i++, no++) {
        cParts* parts = getClothPartsAt(em, info, no);
        PARTS_CLOTH* wk = &parts->cloth;
        cCoord* parent = parts->parent;
        RotMatrix(parts->local_mat, parts->ang);
        TransMatrix(parts->local_mat, parts->pos);
        ScaleMatrix(parts->local_mat, parts->sca);
        PSMTXConcat(parent->mat, parts->local_mat, parts->mat);
        PSMTXMultVec(parent->mat, &parts->pos, &parts->world);
        PSMTXMultVec(parts->mat, &wk->dir, &parts->cloth.pos);
        parts->cloth.old_pos = parts->cloth.pos;
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
    }
    cParts* root = em->getPartsPtr(0);
    root->old_world = root->world;
    root->older_world = root->world;
}

void PenWindSet(float ang, float power, float add)
{
    static const Vec front = { 0.0f, 0.0f, 1.0f };
    Vec dir;
    dir.x = 0.0f;
    dir.y = ang;
    dir.z = 0.0f;
    RotVector(&front, &dir, &GlobalWind);
    PSVECScale(&GlobalWind, &GlobalWind, power * 20.0f);
    GlobalWindAdd = add * (PI / 3);
}
