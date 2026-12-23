/* The requests to the I/O processor and the thread that sends them. */
#include "eflSifRpc.h"
#include "cselib.h"
#include "libc.h"
#include "sif.h"

#define SOURCE_FILE "D:/ps2/Bio4/cselib/src/fl/eflSifRpc.c"

#define ALIGN64 __attribute__((aligned(64)))

enum { SEND_SIZE = 0x40, RECEIVE_SIZE = 0x400 };

static const int stack_size = 0x800;
static int thread_id = -1;
static int rpc_sema = -1;  /* one request at a time */
static int send_sema = -1; /* to the thread: there is a request */
static int end_sema = -1;  /* from the I/O processor: done */
static sceSifEndFunc end_func = NULL;

static int command;
static sceSifClientData* client;

static sceSifClientData command_client;
static sceSifClientData status_client;
static sceSifClientData thread_client;
static u8 send_buffer[SEND_SIZE] ALIGN64;
static u8 receive_buffer[RECEIVE_SIZE] ALIGN64;
static u8 command_reply[0x40] ALIGN64;
static u8 status_reply[0x20] ALIGN64;
static u8 thread_reply[0x400] ALIGN64;
static u8 thread_stack[0x800] ALIGN64;

static void rpcThread(void* arg);
static void rpcEnd(void* arg);
static void rpcCall();

int flSifRpcInit() {
    struct SemaParam sema;

    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&command_client, 0x434F4D4D /* COMM */, 0) < 0) {
            CSE_ERROR("sndtest(EE_RPC) : Error : sceSifBindRpc \n");
            CSE_ASSERT(0, 0x66);
        }
        DelayThread(1000);
    } while (command_client.serve == NULL);
    do {
        if (sceSifBindRpc(&status_client, 0x53544154 /* STAT */, 0) < 0) {
            CSE_ERROR("sndtest(EE_RPC) : Error : sceSifBindRpc \n");
            CSE_ASSERT(0, 0x77);
        }
        DelayThread(1000);
    } while (status_client.serve == NULL);
    do {
        if (sceSifBindRpc(&thread_client, 0x54484D4E /* THMN */, 0) < 0) {
            CSE_ERROR("sndtest(EE_RPC) : Error : sceSifBindRpc \n");
            CSE_ASSERT(0, 0x89);
        }
        DelayThread(1000);
    } while (thread_client.serve == NULL);
    sema.initCount = 1;
    sema.maxCount = 1;
    rpc_sema = CreateSema(&sema);
    if (rpc_sema == -1) {
        CSE_ERROR("[CSE] Missing at CreateSema\n");
        CSE_ASSERT(0, 0x9F);
    }
    return 0;
}

int flSifRpcSetupThrd(u32 priority) {
    struct SemaParam send_param;
    struct SemaParam end_param;
    struct ThreadParam status;
    struct ThreadParam param;

    send_param.initCount = 0;
    send_param.maxCount = 1;
    send_sema = CreateSema(&send_param);
    if (send_sema == -1) {
        CSE_ERROR("[CSE] Missing at CreateSema\n");
        CSE_ASSERT(0, 0xBD);
    }
    end_param.initCount = 0;
    end_param.maxCount = 1;
    end_sema = CreateSema(&end_param);
    if (end_sema == -1) {
        CSE_ERROR("[CSE] Missing at CreateSema\n");
        CSE_ASSERT(0, 0xCD);
    }
    end_func = rpcEnd;
    ReferThreadStatus(GetThreadId(), &status);
    if (status.currentPriority < priority) {
        CSE_ERROR("Main thread prio is higher than SifRpc thread.\n");
        CSE_ERROR("Check flSifRpcInit function call\n");
        CSE_ASSERT(false, 0xDE);
    }
    memset(&param, 0, sizeof(param));
    param.entry = rpcThread;
    param.stack = thread_stack;
    param.stackSize = stack_size;
    param.gpReg = _gp;
    param.initPriority = priority;
    thread_id = CreateThread(&param);
    if (thread_id >= 0) {
        StartThread(thread_id, NULL);
    }
    CSE_SYSTEM("(eflSifRpc) Create thread. Use thread mode.\n");
    return thread_id;
}

/* Sends a request and waits for the reply */
void* flSifRpcSend(u32 kind, void* data, u32 size) {
    void* reply;

    WaitSema(rpc_sema);
    switch (kind) {
    case RPC_COMMAND:
    case RPC_TRANSFER:
    case RPC_INIT:
        client = &command_client;
        break;
    case RPC_STATUS:
        client = &status_client;
        break;
    case RPC_THREAD:
        client = &thread_client;
        break;
    default:
        CSE_ERROR("sndtest(EE_RPC) : Error : Unknown command.\n");
        return NULL;
    }
    memset(send_buffer, 0xFF, SEND_SIZE);
    memset(receive_buffer, 0xFF, RECEIVE_SIZE);
    memcpy(send_buffer, data, size <= SEND_SIZE ? size : SEND_SIZE);
    command = kind;
    if (end_func) {
        SignalSema(send_sema);
        WaitSema(end_sema);
    } else {
        rpcCall();
    }
    switch (kind) {
    case RPC_COMMAND:
    case RPC_TRANSFER:
    case RPC_INIT:
        memcpy(command_reply, receive_buffer, sizeof(command_reply));
        reply = command_reply;
        break;
    case RPC_STATUS:
        memcpy(status_reply, receive_buffer, sizeof(status_reply));
        reply = status_reply;
        break;
    case RPC_THREAD:
        memcpy(thread_reply, receive_buffer, sizeof(thread_reply));
        reply = thread_reply;
        break;
    default:
        reply = NULL;
        break;
    }
    SignalSema(rpc_sema);
    return reply;
}

static void rpcThread(void* arg) {
    while (1) {
        WaitSema(send_sema);
        rpcCall();
    }
}

static void rpcEnd(void* arg) {
    iSignalSema(end_sema);
}

static void rpcCall() {
    int result;

    while (sceSifCheckStatRpc(&client->rpcd) == 1) {
        DelayThread(100);
    }
    if (!QueryIntrContext()) {
        FlushCache(0);
    }
    do {
        result = sceSifCallRpc(client, command, 0, send_buffer, SEND_SIZE, receive_buffer, RECEIVE_SIZE, end_func, NULL);
        if (result < 0) {
            CSE_ERROR("sceSifCallRpc : error!\n");
        }
    } while (result != 0);
}
