#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

extern int top_thread_semaphore;

/*
 * InitThread: start the kernel-side service thread once. Bail with -1 if
 * the thread id top_thread_id is already > 0; CreateSema (CreateSema,
 * maxCount 0xFF, initCount 0) into top_thread_semaphore; CreateThread
 * (CreateThread) with entry topThread (kernel_service_thread_run), stack top_thread_stack,
 * stackSize 0x400, gpReg &_gp (gp_base), initPriority 0, its id into
 * top_thread_id (DeleteSema and -1 on failure); clear top_thread_queue[0..1],
 * StartThread(tid, top_thread_queue), ChangeThreadPriority(GetThreadId(), 1);
 * return top_thread_id (re-read). Exact under 2.9-ee.
 *
 * Levers: Sony's real kernel.h structs -- ThreadParam is 12 ints with
 * `status` first (entry at +4, stack +8, stackSize +0xC, gpReg +0x10,
 * initPriority +0x14), SemaParam 6 ints -- which put the thread at sp+0
 * and the semaphore at sp+0x30 in a 0x80 frame (the old decode had a
 * 9-int struct with entry first); and the CreateSema result stored to
 * the global and the global tested, which gives retail's test of $v0
 * with the store in the bltz slot. Under 2.95.3 the CreateThread failure
 * block is laid out after the success path (48/212, same size).
 */


extern int CreateThread(void *);

extern int StartThread(int, void *);

extern int GetThreadId(void);

extern int ChangeThreadPriority(int, int);

extern void kernel_service_thread_run(void *);

extern int top_thread_id;

extern char top_thread_stack[];

extern char gp_base[];

extern int top_thread_queue[];

typedef struct {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
} ThreadParam_1195A0;

typedef struct {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam_1195A0;

extern int deci2_open_workspace;

/* Deci2Call (syscall 0x7C) returns the result; the file's later
   `extern void Deci2Call(int, void *)` drops it, hence the alias. */

extern int Deci2Call(int, void *);

/* rac1-decomp src/core/00119328.c: func_001195A0 */
/* Starts the background service thread once, with its own semaphore. Returns -1 if it is already running or fails. */
int kernel_service_thread_start(void) {
    ThreadParam_1195A0 tp;
    SemaParam_1195A0 sp;
    int tid;

    if (top_thread_id > 0) {
        return -1;
    }
    sp.maxCount = 0xFF;
    sp.initCount = 0;
    top_thread_semaphore = CreateSema(&sp);
    if (top_thread_semaphore < 0) {
        return -1;
    }
    tp.entry = kernel_service_thread_run;
    tp.stack = top_thread_stack;
    tp.stackSize = 0x400;
    tp.gpReg = gp_base;
    tp.initPriority = 0;
    tid = CreateThread(&tp);
    top_thread_id = tid;
    if (tid < 0) {
        DeleteSema(top_thread_semaphore);
        return -1;
    }
    top_thread_queue[0] = 0;
    top_thread_queue[1] = 0;
    StartThread(tid, top_thread_queue);
    ChangeThreadPriority(GetThreadId(), 1);
    return top_thread_id;
}

ASM_FUNC("asm/core", deci2_process_request);


/* rac1-decomp src/core/00119328.c: func_00119718 */
/* libkernel sceDeci2Open(protocol, opt, handler): Deci2Call(1, {protocol,
   opt, handler, uncached &deci2_open_workspace}). Returning the call's value is
   what gives retail's schedule (tag complete before the stores, the &buf
   move ahead of the $ra save); the void spelling is 30/68. */
/* sceDeci2Open: returns Deci2Call's int result (Deci2Call is
   Deci2Call, declared void in this file, so it is reached through an
   alias). */
/* Opens a debug-network (DECI2) channel and returns its handle. */
int deci2_open_channel(unsigned short protocol, void *option, void *handler) {
    unsigned int buf[4];

    buf[0] = protocol;
    buf[1] = (unsigned int)option;
    buf[2] = (unsigned int)handler;
    buf[3] = (unsigned int)&deci2_open_workspace | 0x20000000;
    return Deci2Call(1, buf);
}


/* rac1-decomp src/core/00119328.c: func_00119768 */
/* Asks the debug network to send data on a channel. */
int deci2_send_data(int sock, signed char dest) {
    int buf[4];
    buf[0] = sock;
    buf[1] = dest;
    return Deci2Call(0x3, buf);
}

/* rac1-decomp src/core/00119328.c: func_00119798 */
/* Polls a debug-network channel so its pending events get handled. */
void deci2_poll_channel(int sock) {
    int local = sock;
    Deci2Call(0x4, &local);
}

/* rac1-decomp src/core/00119328.c: func_001197C0 */
/* Reads bytes from a debug-network channel into a buffer. */
int deci2_read_data(int sock, int buffer, unsigned short length) {
    int buf[4];
    buf[0] = sock;
    buf[1] = buffer;
    buf[2] = length;
    return Deci2Call(-0x5, buf);
}

/* rac1-decomp src/core/00119328.c: func_001197F8 */
/* Writes bytes to a debug-network channel from a buffer. */
int deci2_write_data(int sock, int buffer, unsigned short length) {
    int buf[4];
    buf[0] = sock;
    buf[1] = buffer;
    buf[2] = length;
    return Deci2Call(-0x6, buf);
}


/* rac1-decomp src/core/00119328.c: func_00119840 */
/* Closes a debug-network channel. */
void deci2_close_channel(int sock) {
    int local = sock;
    Deci2Call(0x10, &local);
}
