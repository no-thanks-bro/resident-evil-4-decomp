#ifndef EMLRPCQUEUE_H
#define EMLRPCQUEUE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int mlRpcQueueSetupThrd(int priority);
int mlRpcQueueInit();
int mlRpcQueueGetNumVtransReq();
int mlRpcQueueReferStatus();
u32 mlRpcQueueSetData(int kind, void* data, u32 size);
int mlRpcQueueSend();
int mlRpcQueueSendIntr();
#ifdef __cplusplus
}
#endif

#endif
