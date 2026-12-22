#ifndef AT_CHECK_H
#define AT_CHECK_H

#include "types.h"

class cAtariInfo;
class cEm;
class cModel;
class cSat;
struct tagVec;

struct YARARE_INFO {
};

void YarareInit(cEm*, float, float, float, float, float, short, u16);
void YarareInitCube(cEm*, float, float, float, float, float, float, short, u16);
void YarareAdd(cEm*, YARARE_INFO*, float, float, float, float, float, short, u16);
void YarareAddCube(cEm*, YARARE_INFO*, float, float, float, float, float, float, short, u16);
void EmAtCheck(cModel*);
int At_em_rect_rect_ck(cModel*, cModel*);
int At_em_sphere_rect_ck(cModel*, cModel*);
int At_em_sphere_sphere_ck(cModel*, cModel*);
int EmHitCheck(tagVec*, tagVec*, tagVec*, tagVec*, u32);
int ObjHitCheck(tagVec*, tagVec*, tagVec*, tagVec*, u32);
int ComnHitCheck(tagVec*, tagVec*, cModel*, tagVec*, tagVec*, u32);
int ObaLineHitChk(cModel*, cAtariInfo*, const tagVec&, const tagVec&, tagVec&, tagVec&);
int At_surface_line_ck(tagVec*, tagVec*, tagVec*, tagVec*, tagVec*);
int At_poly_point_rel(tagVec*, tagVec, tagVec);
int At_box_sphere_ck(tagVec*, tagVec*, float);
void Get_normal(tagVec*, tagVec*);
int AtBoxCapsuleCk3(tagVec*, tagVec*, tagVec*, float);
int AtSphereCapsuleCk(tagVec*, float, tagVec*, tagVec*, float);
int At_poly_line_ck(const cSat*, tagVec*, const u16*, const tagVec*, const tagVec*, u32, u32);
int At_poly_sphere_ck(cSat*, u16*, tagVec*, tagVec*, float, u32, u32);
int At_poly_sphere_ck2(tagVec*, tagVec*, u32, tagVec*, tagVec*, float, u32, u32);
int At_rect_point_ck(tagVec*, tagVec*);
int At_rect_rect_ck(tagVec*, tagVec*);
int Get_ang_dir(float);
void InterVectorXYZ(tagVec*, const tagVec*, const tagVec*, float);
int EatGetEffectType(u32);

#endif
