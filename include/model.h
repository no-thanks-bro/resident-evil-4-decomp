#ifndef MODEL_H
#define MODEL_H

#include "types.h"
#include "libc.h"
#include "main_mem.h"
#include "gx.h"
#include "motion.h"
#include "light_area.h"
#include "atari_info.h"
#include "coord.h"
#include "manager.h"
#include "ps2otw.h"
#include "vec.h"
#include "unit.h"

struct cModelData;
struct TEXBLEND_TBL;
struct TEXPalette;
struct MOTION_INFO;
class cCoord;
class cModel;
class cModelInfo;
class cParts;
class cPartsMgr;
class cModInfoMgr;

enum TEXANM_BLND_TYPE { TEXANM_BLND_TYPE_0, TEXANM_BLND_TYPE_1, TEXANM_BLND_TYPE_2 };

/* A texture that is replaced by one that the game draws itself */
struct TEXBLEND_TEX {
    u8 no;                           /* 0x00: its number in the texture file, 0xF7 = all */
    u8 render_no;                    /* 0x01: from 0xF8 on, for GetTexRenderMgrAddr() */
};

struct TEXBLEND_TBL {
    u8 num;                          /* 0x00: how many of tex are used */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02[0x2];              /* 0x02 */
    TEXBLEND_TEX tex[14];            /* 0x04 */
};

struct cBoundingBox {
    Vec center;
    Vec size;                        /* 0x10 */
};

struct cModelData {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03;                   /* 0x03 ? */
    s32 joint_offset;                /* 0x04: to the table of JOINT_DATA */
    u8 point_shift;                  /* 0x08: how many bits of a point are behind the comma */
    u8 parts_num;                    /* 0x09 */
    u16 material_num;                /* 0x0A */
    s32 material_offset;             /* 0x0C */
    s32 weight_offset;               /* 0x10 ? */
    s32 weight_num;                  /* 0x14 ? */
    s32 version;                     /* 0x18: a date: only 0x20030818 has the two tables of setJointInfo() */
    s32 mix_table_offset;            /* 0x1C ? */
    s32 shape_offset;                /* 0x20: a motion file for ShapeMove(), 0 = none */
    s32 flag;                        /* 0x24 ? */
    s32 bounding_box_offset;         /* 0x28 ? */
    s32 parts_tbl_offset;            /* 0x2C: cModel::parts_tbl, behind its first word */
    s32 uv_offset;                   /* 0x30: from here on: MODEL_SHAPE_DATA */
    s32 point_offset;                /* 0x34 ? */
    s32 normal_offset;               /* 0x38 ? */
    u16 point_num;                   /* 0x3C */
    u8 field_0x3e[0x2];              /* 0x3E */
    /* size 0x40 or more */
};

/* Where a part stands, and on which part it hangs */
struct JOINT_DATA {
    u8 no;                           /* 0x00 ? */
    u8 parent;                       /* 0x01: 0xFF = the model itself */
    u8 field_0x02[0x2];              /* 0x02 */
    float x;                         /* 0x04 */
    float y;                         /* 0x08 */
    float z;                         /* 0x0C */
};

struct MODEL_MATERIAL {
    u8 field_0x00[0x5];              /* 0x00 */
    u8 specular_r;                   /* 0x05 */
    u8 specular_g;                   /* 0x06 */
    u8 specular_b;                   /* 0x07 */
    u8 field_0x08[0x8];              /* 0x08 */
    /* size 0x10 */
};

struct cModelState {
    u32 at_flag;                     /* 0x00: 1 = in a light area */
    u32 flag;                        /* 0x04: 0x1 = SetLightIgnore(), 0x2 = setScaleOn() */
    s32 light_no;                    /* 0x08 */
    float scale;                     /* 0x0C: setScale(): how bright light_no is for it */
    /* size 0x10 */

    cModelState() : at_flag(0), flag(0), light_no(0), scale(0.0f) {}
    void SetLightIgnore(int ignore)
    {
        if (ignore) {
            flag |= 1;
        } else {
            flag &= ~1;
        }
    }
    void setFlag(u32 bit) { flag |= bit; }
    /* The scale is for the light that setLight() names. */
    void setScaleOn(bool on)
    {
        if (on) {
            flag |= 2;
        } else {
            flag &= ~2;
        }
    }
    void setLight(int no) { light_no = no; }
    void setScale(float scale) { this->scale = scale; }
    int getLight() { return light_no; }
    float getScale() { return scale; }
    bool isLit() { return (flag & 1) ? true : false; }
    /* Is there a scale for the light that setLight() names? */
    bool isScale()
    {
        if (flag & 2) {
            return true;
        }
        return false;
    }
};

/* A shape that is mixed into a model: a frame of a motion file. */
struct MODEL_SHAPE {
    float frame;
    u32 data;    /* 0x04: 0 = none */
};

/* How the texture of a model moves */
struct TEX_ANM {
    u16 flag;                        /* 0x00: 0x1 = it moves, 0x4 = TexBlend() */
    u16 blend_ratio;                 /* 0x02 */
    u8 field_0x04[0x1];              /* 0x04 */
    u8 blend_type;                   /* 0x05 */
    u8 field_0x06[0x2];              /* 0x06 */
    TEXBLEND_TBL* blend_tbl;         /* 0x08 */
    float u;                         /* 0x0C */
    float v;                         /* 0x10 */
    float speed_u;                   /* 0x14: for each frame */
    float speed_v;                   /* 0x18 */
};

/* cModelInfo::be_flag, besides BE_ALIVE. Nothing tests the bit 0x20, which some models set. */
enum {
    INFO_BE_SHAPE = 0x2,             /* its file has shapes, for ShapeMove() */
    INFO_BE_TRANS = 0x8,             /* is drawn: ModelInfoSetTrans() */
    INFO_BE_TRANS_2ND = 0x40         /* is drawn in the second pass of a model with BE_TRANS_2ND, not in the first */
};

class cModelInfo : public cUnit {
public:
    cModelData* model_data;          /* 0x0C */
    TEXPalette* tex_palette;         /* 0x10 */
    cModelInfo* next_info;           /* 0x14 */
    _GXColor color;                  /* 0x18 */
    _GXColor color2;                 /* 0x1C */
    MODEL_MATERIAL* material;        /* 0x20: they stand with the lists of polygons, see cPolyHeader */
    u32 shape_data;                  /* 0x24: a motion file, for ShapeMove() */
    s32 material_num;                /* 0x28 */
    s32 weight;                      /* 0x2C: which parts move a point, WEIGHT */
    s32 weight_num;                  /* 0x30 ? */
    u8 alpha_type;                   /* 0x34: how it is blended with the picture, a number in alpha_tbl */
    u8 field_0x35[0x7];              /* 0x35 */
    u32 shape_flag;                  /* 0x3C */
    s16 shape_frame;                 /* 0x40 */
    u8 field_0x42[0x2];              /* 0x42 */
    float alpha;                     /* 0x44: of this piece, on top of that of the model */
    s32 tex_num;                     /* 0x48: in the file at tpl_addr */
    s32 tpl_addr;                    /* 0x4C ? */
    u8 field_0x50[0xc];              /* 0x50 */
    MODEL_SHAPE shape[5];            /* 0x5C */
    union {
        TEX_ANM tex_anm;             /* 0x84 */
        struct {
            u16 blend_flag;          /* 0x84 */
            u16 blend_ratio;         /* 0x86 ? */
            u8 field_0x88[0x1];      /* 0x88 */
            u8 blend_type;           /* 0x89 ? */
            u8 field_0x8a[0x2];      /* 0x8A */
            TEXBLEND_TBL* blend_tbl; /* 0x8C ? */
            float tex_u;             /* 0x90: the same as in tex_anm */
            float tex_v;             /* 0x94 */
            float tex_speed_u;       /* 0x98 */
            float tex_speed_v;       /* 0x9C */
        };
    };
    u8 field_0xa0[0x30];             /* 0xA0 */
    cBoundingBox bounding_box;       /* 0xD0 */
    Mtx field_0xf0;                  /* 0xF0 */
    /* size 0x130 */

    cModelInfo();
    virtual ~cModelInfo() {}

    void init(u32, u32);
    void addTplAddr(u32);
    void setTexBlendTbl(TEXBLEND_TBL*);
    void setBlendRatio(u16);
    void setBlendType(TEXANM_BLND_TYPE);
    void setSpecular(u8, u8, u8);
};

class cModInfoMgr : public cManager<cModelInfo> {
public:
    cModInfoMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual void log(char*, ...);
    virtual int construct(cModelInfo*, u32);

    cModelInfo* create(u32, u32);
};

struct PARTS_IK {
    Mtx to_axes;                     /* 0x1B0: from the limb's directions at rest to the axes */
    Vec axis;                        /* 0x1F0: the limb bends around it */
    Vec dir;                         /* 0x200: from the first joint to the last, at rest */
    u8 field_0x60[0x30];             /* 0x210 */
    float twist;                     /* 0x240: the last angle between the last two parts */
    float length;                    /* 0x244: to the next part */
};

/* A part of a cloth, a rope or of hair: a point that hangs on another one (pen_cloth) */
struct PARTS_CLOTH {
    Vec dir;                         /* 0x1B0: to the next point, at rest, as the part sees it */
    Vec axis;                        /* 0x1C0: the same with the length 1 */
    float near_len[4];               /* 0x1D0: half the way to the neighbours */
    Vec speed;                       /* 0x1E0 */
    Vec pos;                         /* 0x1F0: the point */
    Vec old_pos;                     /* 0x200 */
    Vec fix_pos;                     /* 0x210: where the point is held */
    float length;                    /* 0x220 */
    u8 field_0x74[0x14];             /* 0x224 */
    u8 at_flag;                      /* 0x238: 1 = it has touched something */
    u8 flag;                         /* 0x239: 1 = it is held at fix_pos */
};

/* A part that has broken off: five points around it fall and hold it between them (em3c) */
struct PARTS_FALL {
    Vec point[5];                    /* 0x1B0 */
    Vec speed[5];                    /* 0x200 */
    u16 ground;                      /* 0x250: a bit for each point that has touched the ground */
    s16 wait;                        /* 0x252: frames until it begins to fall */
};

class cParts : public cCoord {
public:
    cParts* next_parts;              /* 0x110 */
    u32 flag;                        /* 0x114: PARTS_..., IK_... */
    u8 field_0x118[0x8];             /* 0x118 */
    Mtx offset_mat;                  /* 0x120: from the model at rest to the part */
    u8 field_0x160[0x10];            /* 0x160 */
    Mtx old_mtx;                     /* 0x170: the pose before the motion */
    union {
        struct {
            Vec add_ang;             /* 0x1B0: turned on top of the motion: a look, a bend */
            u8 field_0x1c0[0x20];    /* 0x1C0 */
            Vec field_0x1e0;         /* 0x1E0 */
            u8 field_0x1f0[0x20];    /* 0x1F0 */
            Vec save_pos;            /* 0x210: pos, ang and sca as SavePoseM() kept them */
            Vec save_ang;            /* 0x220 */
            Vec save_sca;            /* 0x230 */
            u8 field_0x240[0x8];     /* 0x240 */
            u16 ang_key[3];          /* 0x248: where in the keys of the motion the part is */
            u16 pos_key[3];          /* 0x24E */
            u16 sca_key[3];          /* 0x254 */
            u16 blend_ang_key[3];    /* 0x25A: the same for a motion that is mixed in */
            u16 blend_pos_key[3];    /* 0x260 */
            u16 blend_sca_key[3];    /* 0x266 */
        };
        PARTS_IK ik;                 /* 0x1B0: a limb whose end is led to a place (ik) */
        struct {
            s32 state;               /* 0x1B0: 0 = still in place, 1 = flies, 2 = lies */
            Vec speed;               /* 0x1C0 */
            Vec ang_speed;           /* 0x1D0 */
        } brk;                       /* 0x1B0: a part that breaks off (cObj05) */
        PARTS_CLOTH cloth;           /* 0x1B0 */
        PARTS_FALL fall;             /* 0x1B0 */
    };
    /* size 0x270 */

    cParts();
};

class cPartsMgr : public cManager<cParts> {
public:
    cPartsMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual void log(char*, ...);
    virtual int construct(cParts*, u32);

    cParts* createSequential(u32);
};

inline bool IsZero(u8 a, u8 b)
{
    if (a) {
        return false;
    }
    return b == 0;
}

/* cModel::be_flag, besides those of cUnit. Bits that are only set and that nothing tests have no name:
   0x40, 0x80, 0x4000, 0x80000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000. */
enum {
    BE_TRANS = 0x2,                  /* is drawn: setTrans() */
    BE_MODEL = 0x4,                  /* modelInit() has given it a model; nothing is drawn without */
    BE_ADD_COLOR = 0x8,              /* add_r, add_g, add_b are added: setAddColor() */
    BE_FOOT_SHADOW = 0x10,           /* has the shadows of foot_shadow */
    BE_MOVE = 0x20,                  /* its manager moves it: setMove() */
    BE_NO_SUSPEND = 0x800,           /* goes on and is drawn while an event stops the others: setNoSuspend() */
    BE_NO_CLIP = 0x1000,             /* is drawn wherever it is: its size counts as endless */
    BE_PARTS_ARRAY = 0x2000,         /* its parts lie one behind the other in memory */
    BE_NO_LIGHT = 0x8000,            /* no lamp shines on it, only the light that is everywhere */
    BE_NO_ITEM = 0x10000,            /* cEm: leaves no item, or has left it already */
    BE_FLAT_COLOR = 0x20000,         /* is not lit at all, it has the color of its cModelInfo */
    BE_CARRIED = 0x100000,           /* cEm: something it stands on moves it; its cloth does not trail behind */
    BE_CLOTH_RESET = 0x200000,       /* its cloth begins again from where it hangs */
    BE_TRANS_2ND = 0x08000000,       /* the first of its two passes is drawn: INFO_BE_TRANS_2ND */
    BE_NO_AIM = 0x10000000,          /* cEm: GetWepTargetPos() does not find it */
    BE_RIDE = 0x20000000,            /* cEm: stands on the trolley or the machine that has moved it in this frame */
    BE_NO_OFFSET_MAT = 0x40000000    /* a model of one part that is drawn without cParts::offset_mat */
};

class cModel : public cCoord {
public:
    cParts* parts;                   /* 0x110 */
    u32 serial_no;                   /* 0x114: of the manager; tells a new model in the same place from the old one */
    u8 r_no[4];                      /* 0x118 */
    u8 id;                           /* 0x11C */
    u8 type;                         /* 0x11D: which one of its kind */
    u8 parts_num;                    /* 0x11E */
    u8 alpha_ref;                    /* 0x11F: points of a texture below this alpha are not drawn, 0xFF = all are but the clear ones */
    Vec move_speed;                  /* 0x120: of an effect that flies (cObj04) */
    Vec old_pos;                     /* 0x130 */
    Vec wall_normal;                 /* 0x140: of the wall it has touched, 0 = none */
    tagVec* floor_normal;            /* 0x150: of the floor it stands on */
    u8 z_mask;                       /* 0x154: 1 = drawn without writing its depth */
    u8 color_scale;                  /* 0x155: how much brighter its colors come out, for gxCsScale */
    u8 model_type;                   /* 0x156: what kind of model: 1 = map, 2 = effect, 5 = piece of the room, ... */
    u8 ot_kind;                      /* 0x157: how AppendModelOt() puts it into the ordering table */
    s32 field_0x158;                 /* 0x158 */
    u8 shadow_fade;                  /* 0x15C: how far the foot shadow is faded out, 0xFF = none */
    u8 field_0x15d;                  /* 0x15D: of a piece of the room; on the screens 2 */
    u8 overlay_kind;                 /* 0x15E: how the texture of setTexBlendTbl() lies over its own, 0 = not at all */
    u8 field_0x15f;                  /* 0x15F: goes with it */
    u8 overlay_rate;                 /* 0x160: how much its own texture counts then, 0xFF = only that */
    u8 add_r;                        /* 0x161: setAddColor() */
    u8 add_g;                        /* 0x162 ? */
    u8 add_b;                        /* 0x163 ? */
    u32 fix_parts;                   /* 0x164: number + 1 of the part that partsFixAdjust() keeps in its place */
    s32 field_0x168;                 /* 0x168 */
    s32 field_0x16c;                 /* 0x16C */
    Vec fix_pos;                     /* 0x170: that place */
    union {
        s32 field_0x180;             /* 0x180 */
        u8 field_0x180_b[4];
    };
    s32 field_0x184;                 /* 0x184 */
    float alpha;                     /* 0x188: 0 = cannot be seen */
    float alpha2;                    /* 0x18C: the same once more, for the fade of a screen */
    cModelInfo* model_info;          /* 0x190 */
    s32 field_0x194;                 /* 0x194 */
    s32 field_0x198;                 /* 0x198 */
    s32 field_0x19c;                 /* 0x19C */
    cLightInfo light_info;           /* 0x1A0 */
    MOTION_INFO motion;              /* 0x220 */
    MOTION_INFO* blend_motion;       /* 0x310: a motion that is mixed in, NULL = none */
    s32 parts_tbl;                   /* 0x314: for a motion played mirrored: which parts change places */
    cModelData* mix_table;           /* 0x318: MOTION_MIX_TABLE: parts whose pose is mixed from others after the motion */
    u8 field_0x31c[0x4];             /* 0x31C */
    cAtariInfo atari_info;           /* 0x320 */
    s32 field_0x390;                 /* 0x390 ? */
    s32 field_0x394;                 /* 0x394 ? */
    void* foot_shadow;               /* 0x398: FOOT_SHADOW_TBL */
    cModelState state;               /* 0x39C */
    u16 ot_no;                       /* 0x3AC: its place there, 0xFFFF = by the distance */
    u16 ot_type;                     /* 0x3AE: OT_TYPE */
    u8 field_0x3b0[0x4];             /* 0x3B0 */
    u8 no_sca_fix;                   /* 0x3B4: 1 = its parts are not corrected for a scale that differs by axis */
    u8 field_0x3b5[0x7];             /* 0x3B5 */
    OTW otw;                         /* 0x3BC */
    /* size 0x3E0 */


    cModel();
    virtual void matUpdate();
    virtual void move() {}
    /* A color that is added to the whole model; none when all are 0 */
    void setAddColor(u8 r, u8 g, u8 b)
    {
        /* FAKE: only with the first color tested apart from the other two */
        if (r == 0 && IsZero(g, b)) {
            be_flag &= ~BE_ADD_COLOR;
        } else {
            be_flag |= BE_ADD_COLOR;
        }
        add_r = r;
        add_g = g;
        add_b = b;
    }
    virtual void setNoSuspend(int on)
    {
        if (on) {
            be_flag |= BE_NO_SUSPEND;
        } else {
            be_flag &= ~BE_NO_SUSPEND;
        }
    }
    u32 isNoSuspend() { return be_flag & BE_NO_SUSPEND; }

    cModelInfo* modelInit(u32, u32);
    bool initJoint(cModelData*);
    void releaseJoint();
    void setPartsOffset(cModelData*);
    void setPartsParent();
    void partsMatCalc();
    void matBlend(float, u32);
    void zeroPartsPosInit(tagVec&, tagVec&);
    void partsWorldCalc();
    void setParent(cCoord*, tagVec&, tagVec&);
    void setParent(cModel*, u32, tagVec&, tagVec&);
    void updateOldPos();
    void setPos(const tagVec&);
    void setAng(const tagVec&);
    void setPos(float x, float y, float z)
    {
        Vec v;

        v.x = x;
        v.y = y;
        v.z = z;
        setPos(v);
    }
    void setAng(float x, float y, float z)
    {
        Vec v;

        v.x = x;
        v.y = y;
        v.z = z;
        setAng(v);
    }
    void setSca(const tagVec&);
    void addModel(cModelInfo*);
    void partsFixMemory(u32);
    void partsFixAdjust();
    void push();
    int deleteModelData(cModelData*);
    int deleteModelInfo(cModelInfo*);
    int swapModelInfo(cModelData*, cModelInfo*);
    void releaseModelInfo();
    bool makePartsList(u8);
    void setJointInfo(cModelData*);
    void releasePartsList(u32);
    void motionSet(u32, u8, u16, u16, u32);
    int motionMove();
    void motionPause();
    void setRno(u8 no0, u8 no1, u8 no2, u8 no3)
    {
        r_no[0] = no0;
        r_no[1] = no1;
        r_no[2] = no2;
        r_no[3] = no3;
    }
    void setRno(u8 no0, u8 no1, u8 no2)
    {
        r_no[0] = no0;
        r_no[1] = no1;
        r_no[2] = no2;
    }
    bool isTrans() const;
    void setTrans(bool on)
    {
        if (on == true) {
            be_flag |= BE_TRANS;
        } else {
            be_flag &= ~BE_TRANS;
        }
    }
    bool isMove() const { return (be_flag & BE_MOVE) != 0; }
    void setMove(bool on)
    {
        if (on == true) {
            be_flag |= BE_MOVE;
        } else {
            be_flag &= ~BE_MOVE;
        }
    }
    cParts* getPartsPtr(int no) const;

    /* The managers in use: a screen with a memory of its own puts others in. */
    static cModInfoMgr* mm;
    static cPartsMgr* pm;
};

extern cPartsMgr PartsMgr;
extern cModInfoMgr ModInfoMgr;

void getBoundingBox(cModelData*, cBoundingBox*);
cParts* GetPartsAddr(cParts*, u32);
cModelInfo* GetModelInfoAddr(cModelInfo*, u32);
void ModelInfoSetTrans(cModel*, u32, bool);

#endif
