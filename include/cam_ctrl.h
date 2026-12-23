#ifndef CAM_CTRL_H
#define CAM_CTRL_H

#include "types.h"
#include "vec.h"
#include "camera.h"
#include "cam_qfps.h"
#include "cam_motion.h"

class cCamera;
struct _CUT_INFO;
struct _CAMERA_DATA;
struct ATTACH_CAMERA;
struct CAMERA;
class cEm;
class cModel;
struct tagVec;

/* A camera that a motion moves along with its model */
struct ATTACH_CAMERA {
    Mtx* base;                       /* 0x00: the matrix it is in */
    u8 field_0x04[0xc];              /* 0x04 */
    Mtx mtx;                         /* 0x10: the model's when the motion began */
    Vec value[5];                    /* 0x50: the place, the target, the roll, the angle of view and hokan_time */
    u16 key_no[5][3];                /* 0xA0 */
    u8 track[5];                     /* 0xBE: the tracks of these, 0xFF = none */
    u8 type;                         /* 0xC3: 1 = moves with the model, 2 = stays where it began */
    u8 hokan_time;                   /* 0xC4: how long the change to this camera takes */
    u8 field_0xc5[0x3];              /* 0xC5 */
    /* size 0xD0 */
};

/* A point of the camera data file */
struct CAM_VEC {
    float x;
    float y;
    float z;
};

/* The camera data of a room: the areas, their shapes, the cameras and the ways from one to another stand behind it. */
struct CAM_FILE {
    char id[4];                      /* 0x00: B400 to B404 */
    u8 data_num;                     /* 0x04 */
    u8 area_num;                     /* 0x05 */
    u8 lerp_num;                     /* 0x06 */
    u8 field_0x07[9];                /* 0x07 */
};

enum {
    CUT_ATTR_NORMAL = 0x01,          /* the area counts as long as nobody fights */
    CUT_ATTR_BATTLE = 0x02,
    CUT_ATTR_OFF = 0x04,
    CUT_ATTR_START = 0x08,           /* only for the first camera of the room */
    CUT_ATTR_ONCE = 0x10,
    CUT_ATTR_FIRST = 0x20,           /* looked at before the others */
    CUT_ATTR_DIR = 0x40,             /* the player has to look into the direction */
    CUT_ATTR_NO_LIGHT = 0x80
};

/* The place where a camera is used */
struct CUT_AREA {
    u8 on;                           /* 0x00 */
    s8 area_no;                      /* 0x01 */
    s8 sub_no;                       /* 0x02 */
    u8 attr;                         /* 0x03 */
    float dir;                       /* 0x04 */
    u8 player;                       /* 0x08: for whom, one bit each; 0x2 = Ashley */
    u8 field_0x09;                   /* 0x09 */
    u8 field_0x0a[0x16];             /* 0x0A */
    float height;                    /* 0x20 */
    float bottom;                    /* 0x24 */
    int point_num;                   /* 0x28 */
    CAM_VEC* point;                  /* 0x2C */
};

struct _CAMERA_DATA {
    u8 field_0x00;                   /* 0x00 */
    s8 camera_no;                    /* 0x01 */
    s8 type;                         /* 0x02 */
    u8 flag;                         /* 0x03 */
    float ofs_x;                     /* 0x04: from the player */
    float ofs_y;                     /* 0x08 */
    float ofs_z;                     /* 0x0C */
    u16* time;                       /* 0x10: of the keys, or NULL = one each second */
    float field_0x14;                /* 0x14 */
    float target_ofs_y;              /* 0x18 */
    float target_ofs_z;              /* 0x1C */
    s32 num;                         /* 0x20 */
    Vec* pos;                        /* 0x24 */
    Vec* target;                     /* 0x28 */
    float* roll;                     /* 0x2C */
    float* fovy;                     /* 0x30 */
};

/* How long the camera takes from one area to another */
struct CAM_LERP {
    u8 type;                         /* 0x00 */
    s8 old_area_no;                  /* 0x01 */
    s8 old_sub_no;                   /* 0x02 */
    s8 area_no;                      /* 0x03 */
    s8 sub_no;                       /* 0x04 */
    u8 field_0x05[3];                /* 0x05 */
    s32 frame;                       /* 0x08 */
    u8 field_0x0c[4];                /* 0x0C */
};

enum { CAM_SPLINE_MAX = 26 };

struct _CAM_B_SPLINE {
    s32 order;                       /* 0x00 */
    float t;                         /* 0x04: the place on the rail */
    s32 no;                          /* 0x08: the point before it */
    s32 num;                         /* 0x0C */
    float pos_x[CAM_SPLINE_MAX];     /* 0x10 */
    float pos_y[CAM_SPLINE_MAX];     /* 0x78 */
    float pos_z[CAM_SPLINE_MAX];     /* 0xE0 */
    float target_x[CAM_SPLINE_MAX];  /* 0x148 */
    float target_y[CAM_SPLINE_MAX];  /* 0x1B0 */
    float target_z[CAM_SPLINE_MAX];  /* 0x218 */
    float roll[CAM_SPLINE_MAX];      /* 0x280 */
    float fovy[CAM_SPLINE_MAX];      /* 0x2E8 */
    float basis[CAM_SPLINE_MAX];     /* 0x350 */
    u8 field_0x3b8[8];               /* 0x3B8 */
};

struct _CUT_INFO {
    u8 field_0x00[0x8];              /* 0x00 */
    CUT_AREA* area;                  /* 0x08 */
    _CAMERA_DATA* data;              /* 0x0C */
};

/* Takes the camera from the place it has to a new one, in so many frames */
class CameraInterpolation {
public:
    CAMERA_POINT point;              /* 0x00 */
    s32 cnt;                         /* 0x30 */
    u8 field_0x34[0xc];              /* 0x34 */

    void set(int, CAMERA_POINT&);
    void move(CAMERA_POINT&);
};

enum CAM_MODE {
    CAM_MODE_WAIT,
    CAM_MODE_FIX,
    CAM_MODE_PAN,
    CAM_MODE_TRACK,
    CAM_MODE_RAIL_PAN,
    CAM_MODE_MOTION,
    CAM_MODE_RAIL_BEHIND,
    CAM_MODE_FREE,
    CAM_MODE_DEBUG,
    CAM_MODE_UP_CUT,
    CAM_MODE_QFPS,
    CAM_MODE_LOOK_AT,
    CAM_MODE_BINOCULAR,
    CAM_MODE_LOOK_DOWN,
    CAM_MODE_0E,
    CAM_MODE_PUSH,
    CAM_MODE_SCOPE,
    CAM_MODE_ATTACH,
    CAM_MODE_BATTERY
};

enum {
    CAM_FLAG_NO_AREA = 0x01,         /* the data of the room are of an old kind */
    CAM_FLAG_START = 0x02,
    CAM_FLAG_BATTLE = 0x04,
    CAM_FLAG_AREA_OFF = 0x08,
    CAM_FLAG_RESET = 0x10,           /* look for the area again */
    CAM_FLAG_MOTION = 0x20,
    CAM_FLAG_NO_LIGHT = 0x40
};

enum {
    CAM_STATE_1 = 0x01,
    CAM_STATE_SWITCH = 0x02,
    CAM_STATE_CUT = 0x04,            /* set by CutCall */
    CAM_STATE_COMEBACK = 0x40
};

/* CameraControl::be_flag */
enum {
    CAM_BE_ALIVE = 0x1,              /* the room has a file of cameras */
    CAM_BE_STOP = 0x4                /* Check() looks for no other camera */
};

enum { ATTACH_MAX = 3 };

class CameraControl {
public:
    u8 field_0x00[0x2];              /* 0x00 */
    u8 attach_num;                   /* 0x02 */
    u8 field_0x03;                   /* 0x03 */
    ATTACH_CAMERA* attach_camera[ATTACH_MAX]; /* 0x04 */
    cModel* attach_model[ATTACH_MAX]; /* 0x10 */
    cModel* now_model;               /* 0x1C */
    float scope_param[2];            /* 0x20 */
    u8 be_flag;                      /* 0x28: CAM_BE_... */
    u8 field_0x29[0x3];              /* 0x29 */
    u32 flag;                        /* 0x2C: CAM_FLAG_... */
    u32 state;                       /* 0x30: CAM_STATE_... */
    u8 mode;                         /* 0x34: CAM_MODE_... */
    u8 step;                         /* 0x35 */
    u8 sub_step;                     /* 0x36 */
    u8 old_mode;                     /* 0x37 */
    u8 field_0x38[0x8];              /* 0x38 */
    CAMERA_POINT point;              /* 0x40 */
    u8 field_0x70[0x4];              /* 0x70 */
    CAM_FILE* file;                  /* 0x74 */
    u8 field_0x78[0x8];              /* 0x78 */
    CAMERA camera;                   /* 0x80 */
    CAMERA field_0x1c0;              /* 0x1C0 */
    CAMERA* extra;                   /* 0x300 */
    u8 field_0x304[0xc];             /* 0x304 */
    CameraInterpolation interpolation; /* 0x310 */
    CameraQuasiFPS qfps;             /* 0x350 */
    u8 work[0x280];                  /* 0x5F0: the camera of the mode */
    cCamera* now_camera;             /* 0x870 */
    s8 area_no;                      /* 0x874 */
    s8 sub_no;                       /* 0x875 */
    s8 camera_no;                    /* 0x876 */
    u8 battle;                       /* 0x877: CUT_ATTR_NORMAL or CUT_ATTR_BATTLE */
    _CUT_INFO* cut;                  /* 0x878 */
    s32 battle_wait;                 /* 0x87C */
    Vec aim;                         /* 0x880 */
    u8 field_0x890[0x30];            /* 0x890 */
    float fovy;                      /* 0x8C0: degrees */
    float field_0x8c4;               /* 0x8C4 */
    float back_max;                  /* 0x8C8: how far the player may go back before the rail camera turns */
    float turn_max;                  /* 0x8CC: radians */
    float pitch_max;                 /* 0x8D0 */
    s32 key_cnt_max;                 /* 0x8D4 */
    float stick_rate;                /* 0x8D8 */
    float smooth_rate;               /* 0x8DC */
    Vec pos_ofs;                     /* 0x8E0 */
    Vec target_ofs;                  /* 0x8F0 */

    CameraControl();
    ~CameraControl() {}

    int HermiteExport(_CAMERA_DATA*, u8*);
    bool ckFlag(u32 bit) { return (flag & bit) != 0; }
    void SetExtraCamera(CAMERA* cam) { extra = cam; }
    void Comeback(u32);
    void Disable();
    void AreaCheckOnOff(int);
    int CurrentAreaNo();
    int CurrentCameraNo();
    CAM_LERP* LerpDataSearch(s8, s8, s8, s8);
    CAM_FILE* calcAddr(u8*);
    void RoomDataRead(u8*);
    void CoreDataRead(u8*);
    void AreaOnOff(s8, s8, s8);
    void SetAreaAttr(s8, s8, u8);
    void UnsetAreaAttr(s8, s8, u8);
    void CutCall(s8);
    void switchCamera(_CUT_INFO*);
    void areaHitCheck();
    void roomInit();
    void Check();
    void Move();
    void CalcAim(_CAMERA_DATA*);
    float getCameraPitch();
    void r0_Wait();
    void r0_Debug();
    void r0_Fix();
    void r0_Pan();
    void r0_Track();
    void r0_RailPan();
    void r0_UpCut();
    void r0_RailBehind();
    void r0_Free();
    void resetCameraAngle();
    float getCameraDirection();
    void startPushObject();
    void endPushObject();
    void StartLookDownEm(cEm*);
    void EndLookDownEm();
    void startScope(tagVec*, tagVec*);
    void endScope();
    void getTrajectory(tagVec*, tagVec*);
    void saveScopeParam();
    void loadScopeParam();
    void SetBinocularRange(float, float, float, float);
    void HoldBinocular(u32, u32, tagVec*, tagVec*);
    void LowerBinocular();
    void GetBinocularIDAddr(u32&, u32&);
    void MotionSet(u32, float, int);
    bool IsMotionSet();
    bool IsMotionEnd();
    void setMotionBaseMatPtr(float ((*)[4])[4]);
    void clearAttachCamera();
    void registAttachCamera(ATTACH_CAMERA*, cModel*);
    void deleteAttachCamera(ATTACH_CAMERA*, cModel*);
    cModel* getAttachModel(cModel*);
    ATTACH_CAMERA* getAttachCamera(cModel*);
    void checkAttachCamera();
    void startBattery(float (*)[4], int, bool);
    void endBattery();
};

/* Lets the camera follow slowly */
class CameraSmooth {
public:
    CAMERA camera;                   /* 0x00 */
    s32 flag;                        /* 0x140: 0x1 = start anew */
    float rate;                      /* 0x144: how much of the last place stays */
    u8 field_0x148[0x8];             /* 0x148 */
    CAMERA_POINT point;              /* 0x150 */
    u8 field_0x180[0x10];            /* 0x180 */
    int is_near;                     /* 0x190: pushed away from the player */
    u8 field_0x194[0xc];             /* 0x194 */
    CAMERA_POINT old;                /* 0x1A0 */

    void init(CAMERA_POINT&);
    void move(CAMERA_POINT&);
    void setRate(float r) { rate = r; }
    void onFlag(int bit) { flag |= bit; }
    void offFlag(int bit) { flag &= ~bit; }
    CAMERA_POINT& getPoint() { return point; }
    void start(float r) { rate = r; flag |= 1; }
};

int cameraHitCheck(tagVec*, tagVec*, tagVec, tagVec);
void CameraSetCutData(CAMERA*, _CAMERA_DATA*);
void CamCtrlShoulderSetSearchFrame(int);

void CamCtrlShoulderSetAim(tagVec&);
void Parametrize(_CAMERA_DATA*, _CAM_B_SPLINE*);
void searchRail(_CAM_B_SPLINE*, _CAMERA_DATA*, tagVec*, u32);
int cameraDataVersion(char*);

extern CameraControl CamCtrl;
extern _CAM_B_SPLINE CamBSpline;
extern CameraSmooth CamSmth;
extern u8 CameraMotionBuffer[];

#endif
