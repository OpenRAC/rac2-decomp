#include "common.h"
#include "game/gameplay.h"
#include "structs.h"

extern int sif_rpc_is_handle_valid(void *);

extern int g_mc_sema;

extern int sceMcSync(int, int *, int *);

extern char g_mc_rpc_client[];

extern char g_mc_rpc_result[];

extern int g_mc_result_code;

extern void mc_delay_thread(int);

extern int *mc_get_info_type_out;

extern int *mc_get_info_free_out;

extern int *mc_get_info_format_out;

extern int g_mc_format_request[];

extern char mc_rpc_end_data[];

extern char g_mc_get_dir_request[];

extern char dbc_rpc_client[];

extern int g_vibration_packet;

extern char g_vibration_rpc_client[];

extern char dbc_rpc_bind_failure_message[];

extern char dbc_module_version_mismatch_message[];

extern char str_dbc_version_pair_fmt[];

extern char str_dbc_sif_dma_addr_fmt[];

extern int dbc_port_link_states[];

extern char dbc_work_area[];

extern void exit_run_atexit(int) __attribute__((noreturn));

 /* exit */
extern void debug_print_stub(void *, ...);

extern int dbc_set_dma_buffer(void *);

/* rac1-decomp src/core/001236F0.c: func_00123F30 */
/* sceMcSync(mode, &cmd, &result): polls the pending memory card command
   (or waits for it when mode is 0) and hands back its result. Exact
   only under 2.9-ee: 2.95.3's gcse leaves two extra %hi copies. */
/* Checks whether the last memory card command has finished, and can wait for it to finish. */
int sceMcSync(int mode, int *cmd, int *result) {
    int r;

    if (g_mc_result_code == 0) {
        return -1;
    }
    r = sif_rpc_is_handle_valid(g_mc_rpc_client);
    if (mode == 0 && r != 0) {
        while (sif_rpc_is_handle_valid(g_mc_rpc_client) != 0) {
            mc_delay_thread(0x3C);
        }
        r = 0;
    }
    r = (r == 0);
    if (cmd != 0) {
        *cmd = g_mc_result_code;
    }
    if (r != 0) {
        g_mc_result_code = 0;
        if (result != 0) {
            *result = *(int *)g_mc_rpc_result;
        }
        SignalSema(g_mc_sema);
    }
    return r;
}

typedef struct {
    /* 0x00 */ s32 mc_get_info_type_out;
    /* 0x04 */ s32 mc_get_info_free_out;
    /* 0x08 */ u8 pad_08[0x88];
    /* 0x90 */ s32 mc_get_info_format_out;
} McCopyGetInfoReply;

/* rac1-decomp src/core/001236F0.c: func_00124010 */
/* Copies the card type, free space and format state out of the reply to the caller's variables. */
void mc_copy_get_info_reply(int reply_addr) {
    McCopyGetInfoReply *reply = (char *)(reply_addr | 0x20000000);
    if (mc_get_info_type_out != 0) *mc_get_info_type_out = reply->mc_get_info_type_out;
    if (mc_get_info_free_out != 0) *mc_get_info_free_out = reply->mc_get_info_free_out;
    if (mc_get_info_format_out != 0) *mc_get_info_format_out = reply->mc_get_info_format_out;
}

/* rac1-decomp src/core/001236F0.c: func_00124068 */
/* sceMcGetInfo-style RPC 1 (libmc): asks for the card type, free space
   and format state (each only when its result pointer is given); the
   reply lands in mc_rpc_end_data and mc_copy_get_info_reply copies it out. */
/* Asks the memory card for its type, free space and format state. */
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format) {
    int rpc_result;

    {
        char *client = g_mc_rpc_client;
        if (*(int *)(client + 0x24) == 0) {
            return -100;
        }
    }
    if (PollSema(g_mc_sema) < 0) {
        return -200;
    }
    g_mc_format_request[1] = port;
    g_mc_format_request[2] = slot;
    g_mc_format_request[7] = (int)mc_rpc_end_data;
    if (type != 0) {
        g_mc_format_request[5] = 1;
    } else {
        g_mc_format_request[5] = 0;
    }
    if (free != 0) {
        g_mc_format_request[4] = 1;
    } else {
        g_mc_format_request[4] = 0;
    }
    if (format != 0) {
        g_mc_format_request[3] = 1;
    } else {
        g_mc_format_request[3] = 0;
    }
    mc_get_info_type_out = type;
    mc_get_info_free_out = free;
    mc_get_info_format_out = format;
    sif_process_cmd_queue_b(mc_rpc_end_data, 0xC0);
    rpc_result = sceSifCallRpc(g_mc_rpc_client, 1, 1, g_mc_format_request, 0x30, g_mc_rpc_result, 4, mc_copy_get_info_reply, mc_rpc_end_data);
    if (rpc_result == 0) {
        g_mc_result_code = 1;
    } else {
        SignalSema(g_mc_sema);
    }
    return rpc_result;
}

typedef struct {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 unk_08;
} SceMcDeleteRequest;

/* rac1-decomp src/core/001236F0.c: func_00124410 */
/* sceMcDelete(port, slot, fname): rejects a null/empty fname (SignalSema,
   return -210), else strncpy's it into the shared sifParamFname
   descriptor's name field (g_mc_get_dir_request+0x14), fills in port/slot/flags
   and force-terminates at the max length, then runs RPC 0xF (delete)
   through cd_base. Nonzero (queued) result SignalSemas and returns the
   handle; 0 records the command and returns 0 -- the same idiom as
   sceMcRead/sceMcRead. */
/* Deletes a file on a memory card. */
int sceMcDelete(int port, int slot, char *fname) {
    char *client = g_mc_rpc_client;
    SceMcDeleteRequest *request;
    int rpc_result;

    if (*(int *)(client + 0x24) == 0) {
        return -100;
    }
    if (PollSema(g_mc_sema) < 0) {
        return -200;
    }
    if (fname == 0 || *fname == 0) {
        SignalSema(g_mc_sema);
        return -210;
    }
    strncpy(g_mc_get_dir_request + 0x14, fname, 0x3FF);
    request = g_mc_get_dir_request;
    request->port = port;
    request->slot = slot;
    ((u8 *)request)[0x413] = 0;
    request->unk_08 = 0;
    rpc_result = sceSifCallRpc(client, 0xF, 1, request, 0x414, g_mc_rpc_result, 4, 0, 0);
    if (rpc_result == 0) {
        g_mc_result_code = 0xF;
    } else {
        SignalSema(g_mc_sema);
    }
    return rpc_result;
}

/* rac1-decomp src/core/001236F0.c: func_00124528 */
/* RPC 0x11, the same shape with two request words. */
/* Sends a memory card command that takes a port and a slot (probably the unformat command). */
int sceMcUnformat(int port, int slot) {
    char *client = g_mc_rpc_client;
    int *request;
    int rpc_result;

    if (*(int *)(client + 0x24) == 0) {
        return -100;
    }
    if (PollSema(g_mc_sema) < 0) {
        return -200;
    }
    request = &g_mc_format_request;
    request[1] = port;
    request[2] = slot;
    rpc_result = sceSifCallRpc(client, 0x11, 1, request, 0x30, g_mc_rpc_result, 4, 0, 0);
    if (rpc_result == 0) {
        g_mc_result_code = 0x11;
    } else {
        SignalSema(g_mc_sema);
    }
    return rpc_result;
}

/* rac1-decomp src/core/001236F0.c: func_001245F8 */
/* Asks the controller server for its version number. */
int dbc_get_server_version(void) {
    sceSifCallRpc(dbc_rpc_client, 0x80000963, 0, &g_vibration_packet, 0x400,
                  &g_vibration_packet, 0x400, 0, 0);
    return g_vibration_packet;
}

/* rac1-decomp src/core/001236F0.c: func_00124650 */
/* Bind the two IOP servers 0x80000900 and 0x8000091B (retrying with a
   busy wait; exit(-1) if binding fails), check the server version
   (dbc_get_server_version: major 2), clear the 16-word table dbc_port_link_states and read
   the configuration into dbc_work_area. Returns 1, or 0 on a version
   mismatch. */
/* Connects to the controller servers, checks their version and sets up the shared tables. */
int sceDbcInit(void) {
    int i;
    int version;

    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(dbc_rpc_client, 0x80000900, 0) < 0) {
            debug_print_stub(dbc_rpc_bind_failure_message);
            exit_run_atexit(-1);
        }
        if (*(int *)(dbc_rpc_client + 0x24) != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    for (;;) {
        if (sceSifBindRpc(g_vibration_rpc_client, 0x8000091B, 0) < 0) {
            debug_print_stub(dbc_rpc_bind_failure_message);
            exit_run_atexit(-1);
        }
        if (*(int *)(g_vibration_rpc_client + 0x24) != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    version = dbc_get_server_version();
    if (version >> 8 != 2) {
        printf_to_deci2_console(dbc_module_version_mismatch_message);
        printf_to_deci2_console(str_dbc_version_pair_fmt, 2, 0, version >> 8, version & 0xFF);
        return 0;
    }
    for (i = 15; i >= 0; i--) {
        dbc_port_link_states[i] = 0;
    }
    debug_print_stub(str_dbc_sif_dma_addr_fmt, dbc_work_area);
    dbc_set_dma_buffer(dbc_work_area);
    return 1;
}
