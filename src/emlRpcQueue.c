/* The queue of requests that wait for the I/O processor. */
#include "emlRpcQueue.h"
#include "cselib.h"
#include "eflSifRpc.h"
#include "emlGuid.h"
#include "libc.h"

#define SOURCE_FILE "D:/ps2/Bio4/cselib/src/ml/emlRpcQueue.c"

enum { QUEUE_MAX = 64 };

typedef struct REQUEST {
    u32 kind;
    u32 data[16];
    u32 size;
} REQUEST;

static volatile int transfer_num = 0; /* requests of the kind RPC_TRANSFER */
static int sending = 0;
static const int stack_size = 0x800;
static int thread_id = -1;
static int wait_sema = -1; /* to the thread: there is something to send */
static int list_sema = -1; /* send_list is free */

static volatile u32 write_pos;
static volatile u32 read_pos;
static volatile int queue_num;
static volatile u32 send_num;

static REQUEST queue[QUEUE_MAX];
static u8 thread_stack[0x800] __attribute__((aligned(64)));
static REQUEST send_list[QUEUE_MAX]; /* what the thread sends */

static void sendThread(void* arg);

int mlRpcQueueSetupThrd(int priority) {
    struct SemaParam wait_param;
    struct SemaParam list_param;
    struct ThreadParam param;

    wait_param.initCount = 0;
    wait_param.maxCount = 1;
    wait_sema = CreateSema(&wait_param);
    if (wait_sema == -1) {
        CSE_ERROR("[CSE] Missing at CreateSema\n");
        CSE_ASSERT(0, 0x68);
    }
    list_param.initCount = 1;
    list_param.maxCount = 1;
    list_sema = CreateSema(&list_param);
    if (list_sema == -1) {
        CSE_ERROR("[CSE] Missing at CreateSema\n");
        CSE_ASSERT(0, 0x73);
    }
    memset(&param, 0, sizeof(param));
    param.entry = sendThread;
    param.stack = thread_stack;
    param.stackSize = stack_size;
    param.gpReg = _gp;
    param.initPriority = priority;
    thread_id = CreateThread(&param);
    CSE_SYSTEM("(emlRpcQueue) Create thread. Use thread mode.\n");
    return 0;
}

int mlRpcQueueInit() {
    memset(queue, 0, sizeof(queue));
    write_pos = 0;
    read_pos = 0;
    queue_num = 0;
    transfer_num = 0;
    if (thread_id >= 0) {
        StartThread(thread_id, NULL);
    }
    return 0;
}

int mlRpcQueueGetNumVtransReq() {
    return transfer_num;
}

int mlRpcQueueReferStatus() {
    if (queue_num == QUEUE_MAX) {
        CSE_ERROR("mlRpcQueueReferStatus : Queue is full!\n");
        return CSE_ERR_QUEUE_FULL;
    }
    return 0;
}

/* Puts a request into the queue; returns its number, 0 = no room */
u32 mlRpcQueueSetData(int kind, void* data, u32 size) {
    RPC_HEAD* head;

    if (mlRpcQueueReferStatus() < 0) {
        return 0;
    }
    head = data;
    if (head->guid == 0) {
        head->guid = CreateGuid();
    }
    queue[write_pos].kind = kind;
    queue[write_pos].size = size;
    memset(queue[write_pos].data, 0, sizeof(queue[write_pos].data));
    memcpy(queue[write_pos].data, data, size);
    write_pos = (write_pos + 1) % QUEUE_MAX;
    queue_num++;
    if (kind == RPC_TRANSFER) {
        transfer_num++;
    }
    return head->guid;
}

int mlRpcQueueSend() {
    int* reply;
    int i;

    sending = 1;
    for (i = queue_num; i != 0; i--) {
        reply = flSifRpcSend(queue[read_pos].kind, queue[read_pos].data, queue[read_pos].size);
        if (*reply < 0) {
            CSE_ERROR("mlRpcQueueSend : IOP側キュー / メッセージボックス がいっぱい!!\n");
            break;
        }
        queue_num--;
        if (queue[read_pos].kind == RPC_TRANSFER) {
            transfer_num--;
        }
        read_pos = (read_pos + 1) % QUEUE_MAX;
    }
    sending = 0;
    return queue_num;
}

/* The same from an interrupt: the thread sends the requests */
int mlRpcQueueSendIntr() {
    struct SemaParam status;
    int num;
    int i;

    if (iPollSema(list_sema) == -1 || sending) {
        return 0;
    }
    if (thread_id == -1 || wait_sema == -1) {
        CSE_ERROR("mlRpcQueueSendIntr : emlRpcQueueモジュール内で、スレッドの生成が行われていない!!\n");
        CSE_ASSERT(0, 0x13A);
    }
    num = queue_num;
    i = 0;
    send_num = 0;
    memset(send_list, 0, sizeof(send_list));
    while (num != 0) {
        send_list[i] = queue[read_pos];
        num--;
        i++;
        send_num++;
        queue_num--;
        read_pos = (read_pos + 1) % QUEUE_MAX;
    }
    read_pos = write_pos;
    iReferSemaStatus(wait_sema, &status);
    if (status.currentCount < status.maxCount) {
        iSignalSema(wait_sema);
    }
    return queue_num;
}

static void sendThread(void* arg) {
    int* reply;
    u32 i;

    while (1) {
        WaitSema(wait_sema);
        for (i = 0; i < send_num; i++) {
            reply = flSifRpcSend(send_list[i].kind, send_list[i].data, send_list[i].size);
            if (*reply >= 0) {
                if (send_list[i].kind == RPC_TRANSFER) {
                    DIntr();
                    transfer_num--;
                    EIntr();
                }
            } else {
                CSE_ERROR("mlRpcQueueSend : IOP側キュー / メッセージボックス がいっぱい!!\n");
            }
        }
        SignalSema(list_sema);
    }
}
