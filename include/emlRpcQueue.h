#ifndef EMLRPCQUEUE_H
#define EMLRPCQUEUE_H

#include "types.h"


extern "C" {
void mlRpcQueueSetupThrd();
void mlRpcQueueInit();
void mlRpcQueueGetNumVtransReq();
void mlRpcQueueReferStatus();
void mlRpcQueueSetData();
void mlRpcQueueSend();
void mlRpcQueueSendIntr();
}

#endif
