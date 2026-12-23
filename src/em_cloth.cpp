/* The cloth, hair and ropes on enemies: where each one hangs and what holds it away from the body. */
#include "em_cloth.h"
#include "em.h"
#include "math.h"
#include "obj1d.h"
#include "pen_cloth.h"
#include "ps2mtx.h"
#include "vu0math.h"

static u8 em34Cloth1Parts[91] = {
    29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44,
    45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60,
    61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76,
    77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92,
    93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108,
    109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119,
};

static u8 em34Cloth1Parent[91] = {
    0xFF, 29, 30, 31, 32, 33, 34, 0xFF, 36, 37, 38, 39, 40, 41, 0xFF, 43,
    44, 45, 46, 47, 48, 0xFF, 50, 51, 52, 53, 54, 55, 0xFF, 57, 58, 59,
    60, 61, 62, 0xFF, 64, 65, 66, 67, 68, 69, 0xFF, 71, 72, 73, 74, 75,
    76, 0xFF, 78, 79, 80, 81, 82, 83, 0xFF, 85, 86, 87, 88, 89, 90, 0xFF,
    92, 93, 94, 95, 96, 97, 0xFF, 99, 100, 101, 102, 103, 104, 0xFF, 106, 107,
    108, 109, 110, 111, 0xFF, 113, 114, 115, 116, 117, 118,
};

static u8 em34Cloth1Child[91] = {
    30, 31, 32, 33, 34, 35, 0xFF, 37, 38, 39, 40, 41, 42, 0xFF, 44, 45,
    46, 47, 48, 49, 0xFF, 51, 52, 53, 54, 55, 56, 0xFF, 58, 59, 60, 61,
    62, 63, 0xFF, 65, 66, 67, 68, 69, 70, 0xFF, 72, 73, 74, 75, 76, 77,
    0xFF, 79, 80, 81, 82, 83, 84, 0xFF, 86, 87, 88, 89, 90, 91, 0xFF, 93,
    94, 95, 96, 97, 98, 0xFF, 100, 101, 102, 103, 104, 105, 0xFF, 107, 108, 109,
    110, 111, 112, 0xFF, 114, 115, 116, 117, 118, 119, 0xFF,
};

static u8 em34Cloth1Left[91] = {
    36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67,
    68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83,
    84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99,
    100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115,
    116, 117, 118, 119, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static float em34Cloth1LimitAng[91] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
};

CLOTH_AT em34ClothAt2_LongStride[16] = {
    { 0, 18, 18, 1.0f, 150.0f, { 30.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.75f, 160.0f, { 40.0f, 0.0f, 0.0f }, { 40.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.5f, 160.0f, { 60.0f, 0.0f, 0.0f }, { 60.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.25f, 160.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 19, 19, 1.0f, 160.0f, { 80.0f, 0.0f, 0.0f }, { 80.0f, 0.0f, 0.0f } },
    { 0, 19, 20, 0.75f, 160.0f, { 80.0f, 0.0f, 0.0f }, { 80.0f, 0.0f, 0.0f } },
    { 0, 19, 20, 0.5f, 160.0f, { 80.0f, 0.0f, 0.0f }, { 80.0f, 0.0f, 0.0f } },
    { 0, 19, 20, 0.25f, 160.0f, { 80.0f, 0.0f, 0.0f }, { 80.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 150.0f, { -30.0f, 0.0f, 0.0f }, { -30.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.75f, 160.0f, { -40.0f, 0.0f, 0.0f }, { -40.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.5f, 160.0f, { -60.0f, 0.0f, 0.0f }, { -60.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.25f, 160.0f, { -70.0f, 0.0f, 0.0f }, { -70.0f, 0.0f, 0.0f } },
    { 0, 23, 23, 1.0f, 160.0f, { -80.0f, 0.0f, 0.0f }, { -80.0f, 0.0f, 0.0f } },
    { 0, 23, 24, 0.75f, 160.0f, { -80.0f, 0.0f, 0.0f }, { -80.0f, 0.0f, 0.0f } },
    { 0, 23, 24, 0.5f, 160.0f, { -80.0f, 0.0f, 0.0f }, { -80.0f, 0.0f, 0.0f } },
    { 0, 23, 24, 0.25f, 160.0f, { -80.0f, 0.0f, 0.0f }, { -80.0f, 0.0f, 0.0f } },
};

void Em34ClothSet1(cEm* em, CLOTH_INFO* info)
{
    info->num = 91;
    info->parts_no = em34Cloth1Parts;
    info->left = em34Cloth1Left;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em34Cloth1Parent;
    info->child_no = em34Cloth1Child;
    info->limit_ang = em34Cloth1LimitAng;
    info->flag = 0x100;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = em34ClothAt2_LongStride;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 16;
    info->at_em = em;
    info->gravity = 20.0f;
    info->resist = 0.7f;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->parts = NULL;
    info->repeat = 0;
    info->move_rate = 0.0f;
    PenClothSet(em, info, 100.0f);
}

void Em34ClothMove1(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
}

void Em34ClothReset(cEm* em)
{
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}

static u8 em34Cloth2Parts[2] = {
    124, 125,
};

static u8 em34Cloth2Parent[2] = {
    0xFF, 124,
};

static u8 em34Cloth2Child[2] = {
    125, 0xFF,
};

static float em34Cloth2LimitAng[2] = {
    0.3f, 0.4f,
};

static float em34Cloth2Resist[2] = {
    0.8f, 0.8f,
};

CLOTH_AT em34ClothAt[5] = {
    { 0, 4, 4, 1.0f, 120.0f, { 0.0f, -100.0f, -30.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.3f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 5, 5, 1.0f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 11, 1.0f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.7f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

void Em34ClothSet2(cEm* em, CLOTH_INFO* info)
{
    info->num = 2;
    info->parts_no = em34Cloth2Parts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em34Cloth2Parent;
    info->child_no = em34Cloth2Child;
    info->limit_ang = em34Cloth2LimitAng;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = em34ClothAt;
    info->gravity_tbl = NULL;
    info->resist_tbl = em34Cloth2Resist;
    info->at_num = 5;
    info->at_em = em;
    info->gravity = 15.0f;
    info->resist = 0.8f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em34ClothMove2(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
}

static u8 em18ClothParts[27] = {
    56, 57, 58, 59, 60, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44,
    45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55,
};

static u8 em18ClothParent[27] = {
    0xFF, 56, 57, 58, 59, 0xFF, 34, 35, 36, 37, 38, 39, 40, 0xFF, 42, 43,
    44, 45, 46, 47, 48, 0xFF, 50, 51, 52, 53, 54,
};

static u8 em18ClothChild[27] = {
    57, 58, 59, 60, 0xFF, 35, 36, 37, 38, 39, 40, 41, 0xFF, 43, 44, 45,
    46, 47, 48, 49, 0xFF, 51, 52, 53, 54, 55, 0xFF,
};

static u8 em18ClothLeft[27] = {
    37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52,
    53, 54, 55, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static float em18ClothLimitAng[27] = {
    0.3f, 0.4f, 0.5f, 0.5f, 0.5f, 0.3f, 0.4f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.3f, 0.4f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.3f, 0.4f, 0.5f,
    0.5f, 0.5f, 0.5f,
};

static float em18ClothResist[27] = {
    0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f,
    0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f,
    0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f,
    0.8f, 0.8f, 0.8f,
};

CLOTH_AT em18ClothAt[15] = {
    { 0, 2, 2, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, -150.0f, 0.0f } },
    { 0, 1, 2, 0.5f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 1, 1, 1.0f, 170.0f, { 0.0f, 100.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 1, 17, 0.5f, 180.0f, { 0.0f, 0.0f, 25.0f }, { 0.0f, 0.0f, 25.0f } },
    { 0, 17, 17, 1.0f, 180.0f, { 0.0f, -150.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 180.0f, { 40.0f, -30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.33f, 180.0f, { 40.0f, -30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.66f, 180.0f, { 40.0f, -30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 19, 19, 1.0f, 180.0f, { 40.0f, -30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 180.0f, { -40.0f, -30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.33f, 180.0f, { -40.0f, -30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.66f, 180.0f, { -40.0f, -30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 23, 23, 1.0f, 180.0f, { -40.0f, -30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
};

void Em18ClothSet(cEm* em, CLOTH_INFO* info, u32 type)
{
    info->num = 27;
    info->parts_no = em18ClothParts;
    info->left = em18ClothLeft;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em18ClothParent;
    info->child_no = em18ClothChild;
    info->limit_ang = em18ClothLimitAng;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = em18ClothAt;
    info->gravity_tbl = NULL;
    info->resist_tbl = em18ClothResist;
    info->at_num = 15;
    info->at_em = em;
    info->gravity = 20.0f;
    info->resist = 0.1f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 0.05f;
    info->move_rate = 0.0f;
    info->flag = 0x100;
    info->parts = NULL;
    if (type) {
        info->resist_tbl = NULL;
        info->spring = 1.0f;
        info->repeat = 0;
        info->resist = 0.1f;
    }
    PenClothSet(em, info, 100.0f);
}

void Em18ClothMove(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}

static u8 em37HairParts[8] = {
    64, 65, 66, 67, 68, 69, 70, 71,
};

static u8 em37HairParent[8] = {
    0xFF, 64, 65, 66, 0xFF, 68, 0xFF, 70,
};

static u8 em37HairChild[8] = {
    65, 66, 67, 0xFF, 69, 0xFF, 71, 0xFF,
};

static float em37HairLimitAng[8] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

static float em37HairResist[8] = {
    0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f,
};

CLOTH_AT em37HairAt[8] = {
    { 0, 3, 4, 0.1f, 65.0f, { 0.0f, 90.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 4, 0.6f, 75.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 3, 1.0f, 90.0f, { 0.0f, -30.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.5f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 5, 3, 1.0f, 90.0f, { -50.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 5, 3, 1.0f, 100.0f, { -50.0f, -50.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 3, 1.0f, 90.0f, { 50.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 3, 1.0f, 100.0f, { 50.0f, -50.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

void Em37HairSet(cEm* em, CLOTH_INFO* info)
{
    info->num = 8;
    info->parts_no = em37HairParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em37HairParent;
    info->child_no = em37HairChild;
    info->limit_ang = em37HairLimitAng;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = em37HairAt;
    info->gravity_tbl = NULL;
    info->resist_tbl = em37HairResist;
    info->at_num = 8;
    info->at_em = em;
    info->gravity = 10.0f;
    info->resist = 0.8f;
    info->repeat = 4;
    info->wind_ang = 0.0f;
    info->spring = 0.1f;
    info->move_rate = 0.0f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em37HairMove(cEm* em, CLOTH_INFO* info)
{
    PenClothMove(em, info);
}

void Em37ClothReset(cEm* em)
{
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}

static u8 em37CoatParts[39] = {
    72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87,
    88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103,
    104, 105, 106, 107, 108, 109, 110,
};

static u8 em37CoatParent[39] = {
    0xFF, 72, 73, 0xFF, 75, 76, 0xFF, 78, 79, 0xFF, 81, 82, 0xFF, 84, 85, 0xFF,
    87, 88, 0xFF, 90, 91, 0xFF, 93, 94, 0xFF, 96, 97, 0xFF, 99, 100, 0xFF, 102,
    103, 0xFF, 105, 106, 0xFF, 108, 109,
};

static u8 em37CoatChild[39] = {
    73, 74, 0xFF, 76, 77, 0xFF, 79, 80, 0xFF, 82, 83, 0xFF, 85, 86, 0xFF, 88,
    89, 0xFF, 91, 92, 0xFF, 94, 95, 0xFF, 97, 98, 0xFF, 100, 101, 0xFF, 103, 104,
    0xFF, 106, 107, 0xFF, 109, 110, 0xFF,
};

static u8 em37CoatLeft[39] = {
    75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90,
    91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106,
    107, 108, 109, 110, 0xFF, 0xFF, 0xFF,
};

static float em37CoatLimitAng[39] = {
    0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f,
    0.4f, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f, 0.2f,
    0.3f, 0.4f, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f,
    0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f,
    0.4f, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f,
};

static float em37CoatResist[39] = {
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
};

CLOTH_AT em37CoatAt[12] = {
    { 0, 17, 18, 0.3f, 110.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.8f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.6f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.4f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 19, 0.2f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 17, 22, 0.3f, 110.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.8f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.6f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.4f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 23, 0.2f, 100.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

void Em37CoatSet(cEm* em, CLOTH_INFO* info)
{
    info->num = 39;
    info->parts_no = em37CoatParts;
    info->left = em37CoatLeft;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em37CoatParent;
    info->child_no = em37CoatChild;
    info->limit_ang = em37CoatLimitAng;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = em37CoatAt;
    info->gravity_tbl = NULL;
    info->resist_tbl = em37CoatResist;
    info->at_num = 12;
    info->at_em = em;
    info->gravity = 15.0f;
    info->resist = 0.9f;
    info->repeat = 4;
    info->wind_ang = 0.0f;
    info->spring = 0.1f;
    info->move_rate = 0.0f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em37CoatMove(cEm* em, CLOTH_INFO* info)
{
    PenClothMove(em, info);
}

static u8 em33Cloth1Parts[60] = {
    91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106,
    107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122,
    123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138,
    139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150,
};

static u8 em33Cloth1Parent[60] = {
    0xFF, 91, 92, 93, 94, 0xFF, 96, 97, 98, 99, 0xFF, 101, 102, 103, 104, 0xFF,
    106, 107, 108, 109, 0xFF, 111, 112, 113, 114, 0xFF, 116, 117, 118, 119, 0xFF, 121,
    122, 123, 124, 0xFF, 126, 127, 128, 129, 0xFF, 131, 132, 133, 134, 0xFF, 136, 137,
    138, 139, 0xFF, 141, 142, 143, 144, 0xFF, 146, 147, 148, 149,
};

static u8 em33Cloth1Child[60] = {
    92, 93, 94, 95, 0xFF, 97, 98, 99, 100, 0xFF, 102, 103, 104, 105, 0xFF, 107,
    108, 109, 110, 0xFF, 112, 113, 114, 115, 0xFF, 117, 118, 119, 120, 0xFF, 122, 123,
    124, 125, 0xFF, 127, 128, 129, 130, 0xFF, 132, 133, 134, 135, 0xFF, 137, 138, 139,
    140, 0xFF, 142, 143, 144, 145, 0xFF, 147, 148, 149, 150, 0xFF,
};

static u8 em33Cloth1Left[60] = {
    96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127,
    128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143,
    144, 145, 146, 147, 148, 149, 150, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static float em33Cloth1LimitAng[60] = {
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f,
};

CLOTH_AT em33HairAt[17] = {
    { 0, 16, 16, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 16, 17, 0.2f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 16, 17, 0.4f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 16, 17, 0.6f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 16, 17, 0.8f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 17, 17, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 17, 18, 0.5f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 20, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.5f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.2f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.4f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.6f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.8f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 21, 21, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 21, 22, 0.5f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 170.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

CLOTH_AT em33HairAtSmall[17] = {
    { 0, 16, 16, 1.0f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 16, 17, 0.2f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 16, 17, 0.4f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 16, 17, 0.6f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 16, 17, 0.8f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 17, 17, 1.0f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 17, 18, 0.5f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 20, 1.0f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.5f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.2f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.4f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.6f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 20, 21, 0.8f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 21, 21, 1.0f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 21, 22, 0.5f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 144.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

void Em33ClothSet(cEm* em, CLOTH_INFO* info, u32 small)
{
    info->num = 60;
    info->parts_no = em33Cloth1Parts;
    info->left = em33Cloth1Left;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em33Cloth1Parent;
    info->child_no = em33Cloth1Child;
    info->limit_ang = em33Cloth1LimitAng;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    if (small == 0) {
        info->at = em33HairAt;
    } else {
        info->at = em33HairAtSmall;
    }
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 17;
    info->at_em = em;
    info->gravity = 10.0f;
    info->resist = 0.8f;
    info->repeat = 4;
    info->wind_ang = 0.0f;
    info->spring = 0.1f;
    info->move_rate = 0.0f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em33ClothMove(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
}

static u8 em33Cloth2Parts[46] = {
    151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166,
    167, 168, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183,
    185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198,
};

static u8 em33Cloth2Parent[46] = {
    0xFF, 151, 152, 0xFF, 154, 155, 0xFF, 157, 158, 0xFF, 160, 161, 0xFF, 163, 164, 0xFF,
    166, 167, 0xFF, 170, 0xFF, 172, 0xFF, 174, 0xFF, 176, 0xFF, 178, 0xFF, 180, 0xFF, 182,
    0xFF, 185, 0xFF, 187, 0xFF, 189, 0xFF, 191, 0xFF, 193, 0xFF, 195, 0xFF, 197,
};

static u8 em33Cloth2Child[46] = {
    152, 153, 0xFF, 155, 156, 0xFF, 158, 159, 0xFF, 161, 162, 0xFF, 164, 165, 0xFF, 167,
    168, 0xFF, 171, 0xFF, 173, 0xFF, 175, 0xFF, 177, 0xFF, 179, 0xFF, 181, 0xFF, 183, 0xFF,
    186, 0xFF, 188, 0xFF, 190, 0xFF, 192, 0xFF, 194, 0xFF, 196, 0xFF, 198, 0xFF,
};

static u8 em33Cloth2Left[46] = {
    154, 155, 156, 157, 158, 159, 0xFF, 0xFF, 0xFF, 163, 164, 165, 166, 167, 168, 0xFF,
    0xFF, 0xFF, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 0xFF, 0xFF,
    187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 0xFF, 0xFF,
};

static float em33Cloth2LimitAng[46] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
};

CLOTH_AT em33HairAt2[11] = {
    { 0, 2, 2, 1.0f, 220.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 220.0f, { 120.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 220.0f, { -120.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 7, 1.0f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 8, 0.8f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 8, 0.6f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 8, 0.4f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 11, 1.0f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 12, 0.8f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 12, 0.6f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 12, 0.4f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

CLOTH_AT em33HairAt2Small[11] = {
    { 0, 2, 2, 1.0f, 187.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 187.0f, { 102.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 187.0f, { -120.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 7, 1.0f, 127.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 8, 0.8f, 127.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 8, 0.6f, 127.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 8, 0.4f, 127.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 11, 1.0f, 127.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 12, 0.8f, 127.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 12, 0.6f, 127.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 12, 0.4f, 127.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

void Em33ClothSet2(cEm* em, CLOTH_INFO* info, u32 small)
{
    info->num = 46;
    info->parts_no = em33Cloth2Parts;
    info->left = em33Cloth2Left;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em33Cloth2Parent;
    info->child_no = em33Cloth2Child;
    info->limit_ang = em33Cloth2LimitAng;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    if (small == 0) {
        info->at = em33HairAt2;
    } else {
        info->at = em33HairAt2Small;
    }
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 11;
    info->at_em = em;
    info->gravity = 10.0f;
    info->resist = 0.8f;
    info->repeat = 4;
    info->wind_ang = 0.0f;
    info->spring = 0.1f;
    info->move_rate = 0.0f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em33ClothMove2(cEm* em, CLOTH_INFO* info)
{
    cParts* parts = em->getPartsPtr(0xA9);
    parts->ang.z = em->getPartsPtr(7)->ang.z;
    RotMatrix(parts->local_mat, parts->ang);
    TransMatrix(parts->local_mat, parts->pos);
    ScaleMatrix(parts->local_mat, parts->sca);
    PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
    parts->world.x = parts->mat[3][0];
    parts->world.y = parts->mat[3][1];
    parts->world.z = parts->mat[3][2];

    parts = em->getPartsPtr(0xB8);
    parts->ang.z = em->getPartsPtr(0xB)->ang.z;
    RotMatrix(parts->local_mat, parts->ang);
    TransMatrix(parts->local_mat, parts->pos);
    ScaleMatrix(parts->local_mat, parts->sca);
    PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
    parts->world.x = parts->mat[3][0];
    parts->world.y = parts->mat[3][1];
    parts->world.z = parts->mat[3][2];

    PenClothMove3(em, info, false);
}

void Em33ClothReset(cEm* em)
{
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}

static u8 em2bRopeParts[5] = {
    1, 2, 3, 4, 5,
};

static u8 em2bRopeParent[5] = {
    0xFF, 1, 2, 3, 4,
};

static u8 em2bRopeChild[5] = {
    2, 3, 4, 5, 0xFF,
};

CLOTH_AT em2bRopeAt[5] = {
    { 0, 3, 3, 1.0f, 650.0f, { -70.0f, 0.0f, 0.0f }, { -70.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.5f, 750.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 900.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 5, 5, 1.0f, 700.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 11, 11, 1.0f, 700.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
};

cObjChain* Em2bShortRopeSet(cEm* em, CLOTH_INFO* info, u32 model, u32 tpl)
{
    Vec pos;
    Vec pos2;
    Vec ang;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    cObjChain* obj = SetChain(model, tpl, &pos, &ang);
    if (obj == NULL) {
        return NULL;
    }
    info->num = 5;
    info->parts_no = em2bRopeParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em2bRopeParent;
    info->child_no = em2bRopeChild;
    info->limit_ang = NULL;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = em2bRopeAt;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 5;
    info->at_em = em;
    info->gravity = 20.0f;
    info->resist = 0.8f;
    info->repeat = 100;
    info->wind_ang = 0.0f;
    info->spring = 0.1f;
    info->move_rate = 0.0f;
    info->flag = 0;
    info->parts = NULL;
    obj->setChain(info);
    pos.x = -290.0f;
    pos.y = -162.95f;
    pos.z = 655.0f;
    pos2.x = -290.0f;
    pos2.y = -412.32f;
    pos2.z = 39.15f;
    obj->setParent2(em, 3, &pos, 4, &pos2, 0);
    return obj;
}

static u8 em30Cloth1Parts[49] = {
    94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109,
    110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125,
    126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141,
    142,
};

static u8 em30Cloth1Parent[49] = {
    0xFF, 94, 95, 96, 97, 98, 99, 0xFF, 101, 102, 103, 104, 105, 106, 0xFF, 108,
    109, 110, 111, 112, 113, 0xFF, 115, 116, 117, 118, 119, 120, 0xFF, 122, 123, 124,
    125, 126, 127, 0xFF, 129, 130, 131, 132, 133, 134, 0xFF, 136, 137, 138, 139, 140,
    141,
};

static u8 em30Cloth1Child[49] = {
    95, 96, 97, 98, 99, 100, 0xFF, 102, 103, 104, 105, 106, 107, 0xFF, 109, 110,
    111, 112, 113, 114, 0xFF, 116, 117, 118, 119, 120, 121, 0xFF, 123, 124, 125, 126,
    127, 128, 0xFF, 130, 131, 132, 133, 134, 135, 0xFF, 137, 138, 139, 140, 141, 142,
    0xFF,
};

static u8 em30Cloth1Left[49] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 94, 95, 96, 97, 98, 99, 100, 101, 102,
    103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118,
    119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134,
    135,
};

static float em30Cloth1LimitAng[49] = {
    0.8f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8f,
    0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8f, 0.8f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8f, 0.8f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 0.8f, 0.8f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 0.8f, 0.8f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 0.8f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f,
};

static float em30Cloth1WindPhase[49] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.5f, 1.5f, 1.5f,
    1.5f, 1.5f, 1.5f, 1.5f, 2.0f, 2.0f, 2.0f, 2.0f,
    2.0f, 2.0f, 2.0f, 2.5f, 2.5f, 2.5f, 2.5f, 2.5f,
    2.5f, 2.5f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f,
    3.0f,
};

static float em30Cloth1WindRate[49] = {
    0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.0f, 0.5f,
    0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.0f, 0.5f, 0.6f,
    0.7f, 0.8f, 0.9f, 1.0f, 1.0f, 0.5f, 0.6f, 0.7f,
    0.8f, 0.9f, 1.0f, 1.0f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f, 1.0f, 1.0f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f,
    1.0f, 1.0f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f,
    1.0f,
};

CLOTH_AT em30ClothAt[2] = {
    { 0, 1, 1, 1.0f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 150.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

void Em30ClothSet1(cEm* em, CLOTH_INFO* info)
{
    info->num = 49;
    info->parts_no = em30Cloth1Parts;
    info->left = em30Cloth1Left;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em30Cloth1Parent;
    info->child_no = em30Cloth1Child;
    info->limit_ang = em30Cloth1LimitAng;
    info->wind_phase = em30Cloth1WindPhase;
    info->wind_rate = em30Cloth1WindRate;
    info->at = em30ClothAt;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 2;
    info->at_em = em;
    info->gravity = 30.0f;
    info->resist = 0.9f;
    info->repeat = 20;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em30ClothMove1(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
}

static u8 em30Cloth2Parts[30] = {
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
    80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93,
};

static u8 em30Cloth2Parent[30] = {
    0xFF, 64, 0xFF, 66, 0xFF, 68, 69, 0xFF, 71, 72, 73, 74, 0xFF, 76, 77, 78,
    79, 0xFF, 81, 82, 83, 84, 0xFF, 86, 87, 88, 89, 0xFF, 91, 92,
};

static u8 em30Cloth2Child[30] = {
    65, 0xFF, 67, 0xFF, 69, 70, 0xFF, 72, 73, 74, 75, 0xFF, 77, 78, 79, 80,
    0xFF, 82, 83, 84, 85, 0xFF, 87, 88, 89, 90, 0xFF, 92, 93, 0xFF,
};

static u8 em30Cloth2Left[30] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 68, 69, 70, 71, 72, 73, 74,
    75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 88, 89, 90,
};

static float em30Cloth2LimitAng[30] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

void Em30ClothSet2(cEm* em, CLOTH_INFO* info)
{
    info->num = 30;
    info->parts_no = em30Cloth2Parts;
    info->left = em30Cloth2Left;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em30Cloth2Parent;
    info->child_no = em30Cloth2Child;
    info->limit_ang = em30Cloth2LimitAng;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 0;
    info->at_em = em;
    info->gravity = 15.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 0.05f;
    info->move_rate = 0.0f;
    info->flag = 0;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em30ClothMove2(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
}

void Em30ClothReset(cEm* em)
{
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}

static u8 em3fCloth1Parts[6] = {
    48, 49, 50, 51, 52, 53,
};

static u8 em3fCloth1Parent[6] = {
    0xFF, 48, 49, 0xFF, 51, 52,
};

static u8 em3fCloth1Child[6] = {
    49, 50, 0xFF, 52, 53, 0xFF,
};

static u8 em3fCloth1Left[6] = {
    0xFF, 0xFF, 0xFF, 48, 49, 50,
};

static u8 em3fCloth1Right[6] = {
    51, 52, 53, 0xFF, 0xFF, 0xFF,
};

static float em3fCloth1LimitAng[6] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

static float em3fCloth1WindPhase[6] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};

static float em3fCloth1WindRate[8] = {
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
};

void Em3fClothSet1(cEm* em, CLOTH_INFO* info)
{
    info->num = 6;
    info->parts_no = em3fCloth1Parts;
    info->left = em3fCloth1Left;
    info->right = em3fCloth1Right;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em3fCloth1Parent;
    info->child_no = em3fCloth1Child;
    info->limit_ang = em3fCloth1LimitAng;
    info->wind_phase = em3fCloth1WindPhase;
    info->wind_rate = em3fCloth1WindRate;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 4;
    info->at_em = em;
    info->gravity = 30.0f;
    info->resist = 0.9f;
    info->repeat = 20;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em3fClothMove1(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
}

static u8 em3fCloth2Parts[10] = {
    38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
};

static u8 em3fCloth2Parent[10] = {
    0xFF, 38, 0xFF, 40, 0xFF, 42, 43, 0xFF, 45, 46,
};

static u8 em3fCloth2Child[10] = {
    39, 0xFF, 41, 0xFF, 43, 44, 0xFF, 46, 47, 0xFF,
};

static u8 em3fCloth2Left[10] = {
    0xFF, 0xFF, 0xFF, 0xFF, 45, 46, 47, 0xFF, 0xFF, 0xFF,
};

static u8 em3fCloth2Right[10] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 42, 43, 44,
};

static float em3fCloth2LimitAng[10] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f,
};

void Em3fClothSet2(cEm* em, CLOTH_INFO* info)
{
    info->num = 10;
    info->parts_no = em3fCloth2Parts;
    info->left = em3fCloth2Left;
    info->right = em3fCloth2Right;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = em3fCloth2Parent;
    info->child_no = em3fCloth2Child;
    info->limit_ang = em3fCloth2LimitAng;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 0;
    info->at_em = em;
    info->gravity = 10.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 0.05f;
    info->move_rate = 0.0f;
    info->flag = 0;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em3fClothMove2(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
}

void Em3fClothReset(cEm* em)
{
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}
