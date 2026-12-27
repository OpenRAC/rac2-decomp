#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

extern int cd_ncmd_sema;


extern char cd_ncmd_client[];


extern int cd_scmd_check_ready(int);

extern int cd_ncmd_recv_buffer;

extern int sceCdSyncS(int);

extern int cd_read_pending;


extern int cd_debug;

extern char cd_sync_wait_debug_message[];

extern int sif_rpc_is_handle_valid(void *);

extern char cd_s_command_wait_message[];

extern char cd_scmd_client[];

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00120E98 */
/*
 * sceCdNcmdDiskReady, sibling of sceCdGetError (and of the sceSifAllocIopHeap
 * pair): open the service, run one sceSifCallRpc RPC, then release the
 * lock and hand back the reply. The reply is read back through the
 * uncached mirror of the DMA buffer (| 0x20000000), which is why the
 * address is spelled as an integer or.
 *
 * The RPC failure path comes first (release, return 0), then the success
 * path, as retail lays them out. Under 2.9-ee that is the form that keeps
 * the early guard's `return 0` and the failure arm's `return 0` apart
 * (retail keeps two separate zeroings); the success-first spelling that
 * 2.95.3 needed is cross-jumped by 2.9-ee into one tail (SIZE 144/152).
 * The two compilers merge the tails in mirror-image layouts, so the
 * layout alone does not tell them apart; the prebuilt libcdvd.a, which
 * this matches, is 2.9-ee's.
 */
/* Asks the CD drive if the disc is ready and returns the reply. */
int sceCdDiskReady(void) {
    int result;

    if (cd_scmd_check_ready(2) == 0) {
        return 0;
    }
    if (sceSifCallRpc(cd_ncmd_client, 0xE, 0, 0, 0, &cd_ncmd_recv_buffer, 4, 0, 0) < 0) {
        SignalSema(cd_ncmd_sema);
        return 0;
    }
    result = *(int *)((unsigned int)&cd_ncmd_recv_buffer | 0x20000000);
    SignalSema(cd_ncmd_sema);
    return result;
}

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00120F30 */
/* sceCdSyncS */
/* Waits for the last CD system command to finish, or only checks if it is still running. */
int sceCdSyncS(int poll_only) {
    if (poll_only == 0) {
        if (cd_debug > 0) {
            printf_to_deci2_console(cd_sync_wait_debug_message);
        }
        while (cd_read_pending != 0 || sif_rpc_is_handle_valid(cd_ncmd_client) != 0) {
            cd_sleep_with_alarm(0x3C);
        }
        return 0;
    }
    if (cd_read_pending != 0 || sif_rpc_is_handle_valid(cd_ncmd_client) != 0) {
        return 1;
    }
    return 0;
}

/* rac1-decomp src/core/libgcc/eh_find_handler.c: func_00120FD0 */
/* sceCdSync */
/* Waits for the last CD read command to finish, or only checks if it is still running. */
int sceCdSync(int poll_only) {
    if (poll_only == 0) {
        if (cd_debug > 0) {
            printf_to_deci2_console(cd_s_command_wait_message);
        }
        while (sif_rpc_is_handle_valid(cd_scmd_client) != 0) {
            cd_sleep_with_alarm(0x3C);
        }
        return 0;
    }
    return sif_rpc_is_handle_valid(cd_scmd_client);
}
