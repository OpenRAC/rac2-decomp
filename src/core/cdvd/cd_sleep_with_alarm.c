#include "common.h"
#include "structs.h"


extern int CreateSema(void *);

extern void cd_delay_alarm_handler_base();

extern void SetAlarm(int, void *, int);

extern int DeleteSema(int);

extern int sceCdSyncS(int);

extern int DIntr(void);

extern void EIntr(void);

extern void *cd_user_callback;

/*
 * _sceCd_cd_callback: the N-command completion callback. Latch *arg0 into
 * cd_callback_num and native_cd_last_command_state; status 0xB clears cd_callback_num/cd_read_pending and
 * returns; otherwise signal the cd_ncmd_sema semaphore (iSignalSema,
 * iSignalSema, int return) and cd_callback_sema too if cd_callback_thread_id and the
 * handler cd_user_callback are set, else clear cd_read_pending; finally clear
 * cd_callback_num.
 *
 * Every global it touches is read and written as `volatile`, through
 * `__asm__` aliases (the file's plain `extern int` declarations below
 * stay as they are). That gives retail's two reloads of cd_callback_num, the
 * bare `nop`s after both jal (the semaphore-id loads cannot go into the
 * slots) and the unfilled `b` slot; with fewer volatiles the size
 * changes. Exact under 2.9-ee only: 2.95.3's GCSE copies the %hi of
 * cd_callback_num into $16 (`lui $2` + `move $16,$2`) where retail loads
 * `lui $16` directly (SIZE 164/160).
 */
extern volatile int cd_callback_num;

extern volatile int native_cd_last_command_state;


extern volatile int cd_callback_sema_v __asm__("D_001363A0");

extern volatile int cd_ncmd_sema_v __asm__("D_001363A8");



extern int iSignalSema(int);

extern int cd_callback_sema;

extern int cd_ncmd_sema;

extern volatile int cd_read_pending;

extern int cd_callback_thread_id;

extern int cd_scmd_sema;

/* DeleteSema returns int; declared void, the lui after each call would take
   $v0 instead of retail's $v1. */

extern s32 SignalSema(int);

extern void sif_cmd_remove_handler(int);

extern void sceSifAddCmdHandler(int arg0, int arg1, int arg2);

extern int g_cd_callback_saved;

extern int cd_poweroff_installed;

extern void cd_call_saved_callback(void);

typedef struct {
    char pad[0x24];
    void *serve;
} SifRpcClientData;


extern int PollSema(int);

extern int ReferThreadStatus(int, void *);

extern void sceSifInitRpc(int);

extern int sceSifBindRpc(void *, unsigned int, int);

extern void printf_to_deci2_console();

extern int cd_ncmd_keep_cmd;

extern int cd_debug;

extern int cd_ncmd_rpc_bound;

extern int cd_thread_id;

extern char cd_thread_status[];

extern char cd_ncmd_sema_fail_msg[];

extern char cd_ncmd_bind_error_message[];

extern char cd_ncmd_client[];

extern int cd_scmd_check_ready(int);

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00120910 */
/* sceCdDelayThread: sleep on an alarm. Same stack-descriptor idiom as
   fs_call_sema_init (a SemaParam: initCount [2] = 0, maxCount [1] = 1,
   option [5] = 0). The second argument to SetAlarm (SetAlarm) is the
   address of cd_delay_alarm_handler_base's *second* instruction -- retail builds it as
   one %hi/%lo pair on `cd_delay_alarm_handler_base + 4`, so it is a code address the
   source names by symbol, not a separate label. `unsigned short arg0` is
   what puts `andi $17,$4,0xFFFF` in the prologue.

   Exact under 2.9-ee with the stores written initCount, maxCount, option
   (as iop_file_init_semaphores). Under 2.95.3 it was 24/104: that build front-loads
   `sd $31` where retail interleaves the descriptor stores between the
   `$16` and `$31` saves. */
/* Sleeps for a number of ticks by setting an alarm that wakes this thread, then waiting on it. */
void cd_sleep_with_alarm(unsigned short delay_ticks) {
    int sema_param[8];
    int alarm_sema;
    sema_param[2] = 0;
    sema_param[1] = 1;
    sema_param[5] = 0;
    alarm_sema = CreateSema(sema_param);
    SetAlarm(delay_ticks, (char *)cd_delay_alarm_handler_base + 4, alarm_sema);
    WaitSema(alarm_sema);
    DeleteSema(alarm_sema);
}

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00120978 */
/* Sets the CD callback handler and returns the previous one. Does nothing if the CD system is busy. */
void *sceCdCallback(void *new_handler) {
    void *old_handler;
    int intr_was_on;
    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    intr_was_on = DIntr();
    old_handler = cd_user_callback;
    cd_user_callback = new_handler;
    if (intr_was_on != 0) {
        EIntr();
    }
    return old_handler;
}

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_001209D8 */
/* Runs when a CD command finishes. Records the status and wakes up the thread waiting for the result. */
void cd_command_done_callback(int *cmd_status) {
    cd_callback_num = *cmd_status;
    native_cd_last_command_state = cd_callback_num;
    if (cd_callback_num == 0xB) {
        cd_callback_num = 0;
        cd_read_pending = 0;
        return;
    }
    iSignalSema(cd_ncmd_sema_v);
    if (cd_callback_thread_id != 0 && cd_user_callback != 0) {
        iSignalSema(cd_callback_sema_v);
    } else {
        cd_read_pending = 0;
    }
    cd_callback_num = 0;
}

typedef struct {
    int n0;
    int n1;
    char *dst0;
    char *dst1;
    char buf0[0x40];
    char buf1[0x40];
} CdRecv;
extern void cd_command_done_callback(int *arg0);

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_001246D0 */
/* Copies the two small result buffers from the CD reply packet to their destinations, then finishes the command. */
void cd_copy_reply_buffers(int buf_addr) {
    CdRecv *recv = (CdRecv *)(buf_addr | 0x20000000);
    int i;

    if (recv->n0 > 0) {
        char *dst0 = recv->dst0;
        for (i = 0; i < recv->n0; i++) dst0[i] = recv->buf0[i];
    }
    if (recv->n1 > 0) {
        char *dst1 = recv->dst1;
        for (i = 0; i < recv->n1; i++) dst1[i] = recv->buf1[i];
    }
    cd_command_done_callback((int *)&cd_callback_num);
}

extern int CreateSema(void *);
extern int cd_callback_sema;
extern int cd_ncmd_sema;
extern int cd_scmd_sema;
extern int cd_read_pending;
struct SemaParam_120B28 {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
};
extern volatile s32 cd_callback_sema_120B28[] __asm__("D_001363A0");
extern s32 cd_ncmd_sema_120B28[] __asm__("D_001363A8");
extern s32 cd_scmd_sema_120B28[] __asm__("D_001363AC");
extern volatile s32 cd_read_pending_120B28[] __asm__("D_001363B0");


/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00124780 */
/* cmd_sem_init: unless both command semaphores already exist, create them
   (count 1, max 1) and the completion semaphore (count 0) through
   CreateSema (CreateSema), then clear cd_read_pending.
   Adapted from Lombyte's project (GPL-3.0): src/sdk/library/cmd_sem_init.c, cmd_sem_init. */
/* Creates the CD command semaphores if they do not exist yet. */
void cd_create_semaphores(void) {
    struct SemaParam_120B28 sema;

    if ((cd_ncmd_sema_120B28[0] != -1) && (cd_scmd_sema_120B28[0] != -1)) {
        return;
    }
    sema.option = 0;
    sema.initCount = 1;
    sema.maxCount = 1;
    /* Both results use the same record; storing the first handle inside
       the second call's argument puts the store in that jal's delay slot,
       as retail has it (the open residual of the old near-miss). */
    cd_scmd_sema_120B28[0] = CreateSema(
        (cd_ncmd_sema_120B28[0] = CreateSema(&sema)) ? &sema : &sema);
    sema.initCount = 0;
    cd_callback_sema_120B28[0] = CreateSema(&sema);
    cd_read_pending_120B28[0] = 0;
}

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00120BC0 */
/*
 * cdvd_exit (libcdvd.a cdvd000.o): if the callback thread exists
 * (cd_callback_thread_id, cb_thid), set the callback number (cd_callback_num,
 * sceCdCbfunc_num) to -1 and SignalSema its semaphore (cd_callback_sema,
 * cb_semid); DeleteSema the N-command, S-command and callback
 * semaphores; then remove SIF command handler 0x80000012 with interrupts
 * off, re-enabling them if DIntr said they were on.
 *
 * The do-while (0) around the store leaves loop notes in the block, which
 * the scheduler treats as a barrier: the store stays ahead of the
 * semaphore-id load, as in retail, and the load still fills the jal's
 * delay slot. Without it the load is hoisted above the store.
 */
/* Shuts down the CD system: wakes the callback thread, deletes the semaphores and removes the command handler. */
void cd_shutdown(void) {
    int intr_was_on;
    if (cd_callback_thread_id != 0) {
        do {
            cd_callback_num = -1;
        } while (0);
        SignalSema(cd_callback_sema);
    }
    DeleteSema(cd_ncmd_sema);
    DeleteSema(cd_scmd_sema);
    DeleteSema(cd_callback_sema);
    intr_was_on = DIntr();
    sif_cmd_remove_handler(0x80000012);
    if (intr_was_on != 0) {
        EIntr();
    }
}


/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00120CA0 */
/* Installs the CD command handler with interrupts off and marks the CD system as ready. */
int cd_install_command_handler(void) {
    int intr_was_on;

    g_cd_callback_saved = 1;
    intr_was_on = DIntr();
    sceSifAddCmdHandler(0x80000012, (int)cd_call_saved_callback, 0);
    if (intr_was_on != 0) {
        EIntr();
    }
    g_cd_callback_saved = 0;
    cd_poweroff_installed = 1;
    return 1;
}


/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00120D28 */
/* _sceCd_scmd_prechk (libcdvd.a cdvd000.o) */
/* Checks that a CD system command can start. Takes the lock and connects to the CD server, retrying until it answers. */
int cd_scmd_check_ready(int cmd_id) {
    int spin;
    volatile int *sem = &cd_ncmd_sema;

    cd_create_semaphores();
    if (*sem != PollSema(*sem)) {
        if (cd_debug > 0) {
            printf_to_deci2_console(cd_ncmd_sema_fail_msg, cmd_id, cd_ncmd_keep_cmd);
        }
        return 0;
    }
    cd_ncmd_keep_cmd = cmd_id;
    ReferThreadStatus(cd_thread_id, cd_thread_status);
    if (sceCdSyncS(1) != 0) {
        SignalSema(*sem);
        return 0;
    }
    sceSifInitRpc(0);
    if (cd_ncmd_rpc_bound >= 0) {
        return 1;
    }
    while (1) {
        if (sceSifBindRpc(cd_ncmd_client, 0x80000595, 0) < 0) {
            if (cd_debug > 0) {
                printf_to_deci2_console(cd_ncmd_bind_error_message);
            }
            for (spin = 0x100000; spin != -1; spin--)
                ;
        } else {
            if (((SifRpcClientData *)cd_ncmd_client)->serve != 0) {
                break;
            }
            for (spin = 0x100000; spin != -1; spin--)
                ;
        }
    }
    cd_ncmd_rpc_bound = 0;
    return 1;
}
