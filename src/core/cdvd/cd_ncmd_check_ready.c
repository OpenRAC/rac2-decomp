#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

extern int cd_ncmd_sema;

typedef struct {
    char pad[0x24];
    void *serve;
} SifRpcClientData;

extern void cd_create_semaphores(void);

extern int ReferThreadStatus(int, void *);

extern int cd_debug;

extern int cd_ncmd_rpc_bound;

extern int cd_thread_id;

extern char cd_thread_status[];

extern int cd_scmd_sema;

extern void cd_create_semaphores(void);

extern int PollSema(int);

extern void printf_to_deci2_console();

extern int cd_debug;

extern int D_00136398;

extern int cd_thread_id;

extern char cd_thread_status[];

extern int sceCdSync(int);

extern int SignalSema(int);

extern void sceSifInitRpc(int);

extern int D_001363C8;

extern char D_0013B228[];

extern char D_0013B250[];

extern char cd_scmd_client[];

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00121040 */
/* _sceCd_ncmd_prechk (libcdvd.a cdvd000.o): take the command semaphore,
   record the command, bind the 0x80000593 server once and retry until it
   answers. The two wait loops are written out separately, as retail keeps
   both copies. */
/* Checks that a CD read command can start. Takes the lock and connects to the CD server, retrying until it answers. */
int cd_ncmd_check_ready(int cmd_id) {
    int spin;
    volatile int *sem = &cd_scmd_sema;

    cd_create_semaphores();
    if (*sem != PollSema(*sem)) {
        if (cd_debug > 0) {
            printf_to_deci2_console(D_0013B228, cmd_id, D_00136398);
        }
        return 0;
    }
    D_00136398 = cmd_id;
    ReferThreadStatus(cd_thread_id, cd_thread_status);
    if (sceCdSync(1) != 0) {
        SignalSema(*sem);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_001363C8 >= 0) {
        return 1;
    }
    while (1) {
        if (sceSifBindRpc(cd_scmd_client, 0x80000593, 0) < 0) {
            if (cd_debug > 0) {
                printf_to_deci2_console(D_0013B250);
            }
            for (spin = 0x100000; spin != -1; spin--)
                ;
        } else {
            if (((SifRpcClientData *)cd_scmd_client)->serve != 0) {
                break;
            }
            for (spin = 0x100000; spin != -1; spin--)
                ;
        }
    }
    D_001363C8 = 0;
    return 1;
}

extern int GetThreadId(void);

extern void sif_process_cmd_queue_b(void *, int);

extern void cd_shutdown(void);

extern int cd_install_command_handler(void);

extern int D_001363D0;

extern volatile int g_cd_callback_saved;

extern volatile int cd_read_mode_flags;

extern int cd_ncmd_rpc_bound;

extern int cd_poweroff_installed;

extern int D_001363C0;

extern int cd_disk_ready_rpc_bound;

extern int D_001363CC;

extern volatile int cd_callback_sema;

extern volatile int cd_ncmd_sema;

extern volatile int cd_scmd_sema_v __asm__("D_001363AC");

extern int help_records;

extern int D_00141AC0;

extern char cd_scmd_result[];

extern char D_0013B268[];

extern char D_0013B288[];

/* sceCdInit (libcdvd cdvd000.o): reset the RPC bind states, bind the
   0x80000592 init server (retrying until it answers), send init_mode and
   read the IOP reply. The store to 63B4 is volatile and the store of the
   thread id plain: with the copy of GetThreadId's result folded into its
   store, sched1 leaves retail's register allocation in the init block.
   Making any one other init store volatile instead (e.g. 63C8) gives the
   same bytes. */
/* Starts up the CD system. Connects to the CD server, sends the start mode and reads back the drive version. */
int sceCdInit(int init_mode) {
    int result;
    int rpc_result;
    int spin;
    int status;
    int ver1;
    int ver2;
    int thread_id;
    char *reply_buf;

    if (sceCdSync(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    thread_id = GetThreadId();
    g_cd_callback_saved = 1;
    cd_thread_id = thread_id;
    D_001363C0 = -1;
    cd_ncmd_rpc_bound = -1;
    D_001363C8 = -1;
    cd_disk_ready_rpc_bound = -1;
    D_001363CC = -1;
    cd_poweroff_installed = -1;
    cd_read_mode_flags = 0;
    D_001363D0++;
    while (1) {
        rpc_result = sceSifBindRpc(&help_records, 0x80000592, 0);
        if (rpc_result < 0) {
            if (cd_debug > 0) {
                printf_to_deci2_console(D_0013B268, rpc_result, D_001363D0);
            }
            for (spin = 0x100000; spin != -1; spin--) {
            }
            continue;
        }
        if (((SifRpcClientData *)&help_records)->serve != 0) {
            D_00141AC0 = init_mode;
            D_001363CC = 0;
            sif_process_cmd_queue_b(&D_00141AC0, 4);
            reply_buf = cd_scmd_result;
            if (sceSifCallRpc(&help_records, 0, 0, &D_00141AC0, 4, reply_buf, 0x10, 0, 0) < 0) {
                g_cd_callback_saved = 0;
                return 0;
            }
            break;
        }
        for (spin = 0x100000; spin != -1; spin--) {
        }
    }
    ver1 = *(int *)((unsigned int)(reply_buf + 4) | 0x20000000);
    ver2 = *(int *)((unsigned int)(reply_buf + 8) | 0x20000000);
    status = *(int *)((unsigned int)(reply_buf + 0xC) | 0x20000000);
    result = 1;
    if (status == 0xFF) {
    } else if (status == 0xFE) {
        cd_debug = result;
    } else {
        if (ver1 / 256 < 2 || ver2 / 256 < 2) {
            result = 2;
        }
    }
    g_cd_callback_saved = 0;
    switch (init_mode) {
    case 5:
        if (cd_debug > 0) {
            printf_to_deci2_console(D_0013B288);
        }
        cd_shutdown();
        cd_ncmd_sema = -1;
        cd_scmd_sema_v = -1;
        cd_callback_sema = -1;
        break;
    case 0:
    case 1:
    default:
        cd_create_semaphores();
        cd_install_command_handler();
        break;
    }
    return result;
}

struct sceSifRpcData {
    void *paddr; /* 0x0: packet in flight; released by _request_end */
    u32 pid; /* 0x4 */
    s32 tid; /* 0x8: semaphore signalled by _request_end when >= 0 */
    u32 mode; /* 0xC */
};

struct sceSifClientData {
    struct sceSifRpcData rpcd; /* 0x0 */
    u32 command; /* 0x10 */
    void *buff; /* 0x14 */
    void *cbuff; /* 0x18 */
    void (*func)(void *); /* 0x1C: end function, called with para when the call completes */
    void *para; /* 0x20 */
    void *serve; /* 0x24: server bound by sceSifBindRpc; 0 until bound */
};

extern s32 cd_debug_21490[] __asm__("D_00136390");

extern volatile s32 cd_scmd_sema_21490[] __asm__("D_001363AC");

extern s32 cd_disk_ready_rpc_bound_21490[] __asm__("D_001363C4");

extern struct sceSifClientData cd_disk_ready_rpc_client;

extern s32 cd_disk_ready_send_buffer[];


extern u8 cd_disk_ready_entry_message[];

extern u8 cd_disk_ready_bind_error_message[];

extern u8 cd_disk_ready_completion_message[];


extern s32 sceCdSync();

extern int sceCdSync();

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00121490 */
/* libcdvd disk-ready query (the sceCdDiskReady pattern): take the S-command semaphore, bind the 0x8000059A server once, send mode and return the server's status word. Mode 8 reports -1 on failure, every other mode 6.
   Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/textbin/fun_00121190.c, FUN_00121190. */
/* Asks the CD drive if the disc is ready for the given mode and returns the status. */
s32 sce_cd_disk_ready(s32 mode) {
    s32 response;
    s32 spin;

    if (cd_debug_21490[0] > 0) {
        printf_to_deci2_console(cd_disk_ready_entry_message);
    }
    cd_create_semaphores();
    if (cd_scmd_sema_21490[0] != PollSema(cd_scmd_sema_21490[0])) {
        return 6;
    }
    if (sceCdSync(1) != 0) {
        SignalSema(cd_scmd_sema_21490[0]);
        if (mode == 8) {
            return -1;
        }
        return 6;
    }
    sceSifInitRpc(0);
    if (cd_disk_ready_rpc_bound_21490[0] < 0) {
        for (;;) {
            if (sceSifBindRpc(&cd_disk_ready_rpc_client, 0x8000059A, 0) < 0) {
                if (cd_debug_21490[0] > 0) {
                    printf_to_deci2_console(cd_disk_ready_bind_error_message);
                }
                for (spin = 0x100000; spin != -1; spin--) {
                }
                continue;
            }
            if (cd_disk_ready_rpc_client.serve != 0) {
                cd_disk_ready_rpc_bound_21490[0] = 0;
                break;
            }
            for (spin = 0x100000; spin != -1; spin--) {
            }
        }
    }
    cd_disk_ready_send_buffer[0] = mode;
    sif_process_cmd_queue_b(cd_disk_ready_send_buffer, 4);
    if (sceSifCallRpc(&cd_disk_ready_rpc_client, 0, 0, cd_disk_ready_send_buffer, 4, cd_scmd_result, 4, 0, 0) < 0) {
        SignalSema(cd_scmd_sema_21490[0]);
        if (mode == 8) {
            return -1;
        }
        return 6;
    }
    if (cd_debug_21490[0] > 0) {
        printf_to_deci2_console(cd_disk_ready_completion_message);
    }
    response = *(s32 *)((u32)cd_scmd_result | 0x20000000);
    SignalSema(cd_scmd_sema_21490[0]);
    return response;
}

extern int cd_media_mode_request;

extern int cd_scmd_sema;

extern int cd_scmd_sema;

extern char cd_scmd_client[];

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00121688 */
/* sceCdMmode */
/* Sets the CD media mode and returns the drive reply. */
int sceCdMmode(int media_mode) {
    int *mode_buf = &cd_media_mode_request;
    int result;

    if (cd_ncmd_check_ready(0x22) == 0) {
        return 0;
    }
    cd_media_mode_request = media_mode;
    sif_process_cmd_queue_b(mode_buf, 4);
    if (sceSifCallRpc(cd_scmd_client, 0x22, 0, mode_buf, 4, &cd_scmd_result, 4, 0, 0) < 0) {
        SignalSema(cd_scmd_sema);
        return 0;
    }
    result = *(int *)((unsigned int)&cd_scmd_result | 0x20000000);
    SignalSema(cd_scmd_sema);
    return result;
}
