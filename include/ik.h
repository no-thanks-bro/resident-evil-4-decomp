#ifndef IK_H
#define IK_H

#include "types.h"

struct MOTION_INFO;
class cEm;
class cModel;

void IKInit(cModel*, MOTION_INFO*);
void InverseKinematics(cEm*, int);

#endif
