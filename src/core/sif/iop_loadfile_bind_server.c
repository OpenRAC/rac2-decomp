#include "common.h"
#include "structs.h"

extern void *memset(void *, int, int);
#include <stdarg.h>

extern int sceSifBindRpc();

extern int sceSifCallRpc();

extern void *memcpy(void *, const void *, unsigned int);

extern int g_iop_loadfile_state;

extern char lf_rpc_client[];

extern char lf_rpc_buffer[];

extern char g_iop_loadfile_state_2[];

extern int memcmp();

extern char g_iop_loadfile_reference[];

extern int iop_loadfile_buffers_equal();

struct SifLoadCmd {
    int module_addr;
    int arg_len;
};

#define SIFCMD ((struct SifLoadCmd *) lf_rpc_buffer)

extern int sceSifLoadModuleBuffer(int arg0, int arg1, int arg2, void *arg3);

/* rac1-decomp src/core/0011CCE0.c: func_0011CCE0 */
/* _lf_bind (libkernl.a eeloadfile.o): unless already bound (g_iop_loadfile_state
 * >= 0), bind the IOP loadfile RPC server (sceSifBindRpc, 0x80000006),
 * busy-waiting 0x100000 counts between tries until its server pointer
 * (+0x24) is set; a failed bind returns -1. Then mark it bound, call
 * function 0xFF (sceSifCallRpc) for the 4-byte reply at lf_rpc_buffer
 * (-0x10001 if the call fails) and copy it to g_iop_loadfile_state_2.
 *
 * The success path has its own `return 0`: its $v0 = 0 is scheduled
 * ahead of the inlined memcpy, which moves the copy's registers up by
 * one as in retail. The already-bound test jumps to the shared one. */
/* Connects to the IOP file loader server once and reads its start-up reply. */
int iop_loadfile_bind_server(void) {
    int i;

    if (g_iop_loadfile_state < 0) {
        for (;;) {
            char *slot = lf_rpc_client;

            if (sceSifBindRpc(slot, 0x80000006, 0) < 0)
                return -1;

            if (*(int *)(slot + 0x24) != 0) {
                g_iop_loadfile_state = 0;
                if (sceSifCallRpc(slot, 0xFF, 0, 0, 0, lf_rpc_buffer, 4, 0, 0) < 0)
                    return 0xFFFEFFFF;
                memcpy(g_iop_loadfile_state_2, lf_rpc_buffer, 4);
                return 0;
            }

            for (i = 0x100000; i != -1; i--)
                ;
        }
    }
    return 0;
}
extern int iop_loadfile_buffers_equal(void);
extern char g_iop_loadfile_reference[];
extern char g_iop_loadfile_state_2[];
extern char *g_iop_loadfile_magic;
extern int memcmp(void *, void *, int);

/* Compares three small buffers to see whether they all agree. Returns 1 only if they do. */
int iop_loadfile_buffers_equal(void) {
    char *reference = g_iop_loadfile_reference;
    char *state = g_iop_loadfile_state_2;
    int result = 0;
    if (memcmp(state, reference, 4) != 0) {
        if (memcmp(state, g_iop_loadfile_magic, 4) != 0)
            result = memcmp(reference, g_iop_loadfile_magic, 4) != 0;
    }
    return result;
}

extern int g_iop_loadfile_state;
extern char g_iop_loadfile_state_2[];

/* Marks the module loader as not ready and clears its saved buffer. */
int iop_loadfile_reset_state(void) {
    g_iop_loadfile_state = -1;
    memset(g_iop_loadfile_state_2, 0, 4);
    return 0;
}

/* rac1-decomp src/core/0011CCE0.c: func_0011CE70 */
/* _sceSifLoadModuleBuffer. Adapted from Lombyte (GPL-3.0) for PAL. */
/* Asks the IOP to load a module from a buffer and returns the module result. */
int sceSifLoadModuleBuffer(int module_addr, int arg_len, int args, void *out_arg) {
    int *result_out = out_arg;
    int error_code;
    int module_result;

    error_code = 0xFFFF0000;
    if (iop_loadfile_bind_server() < 0) {
        return error_code;
    }
    if (iop_loadfile_buffers_equal() != 0) {
        return 0xFFFEFFFC;
    }
    SIFCMD->module_addr = module_addr;
    if (args != 0) {
        if (arg_len >= 0xFD) {
            memcpy(lf_rpc_buffer + 0x104, (void *) args, 0xFC);
            SIFCMD->arg_len = 0xFC;
        } else {
            memcpy(lf_rpc_buffer + 0x104, (void *) args, arg_len);
            SIFCMD->arg_len = arg_len;
        }
    } else {
        SIFCMD->arg_len = 0;
    }
    if (sceSifCallRpc(lf_rpc_client, 6, 0, lf_rpc_buffer, 0x200, lf_rpc_buffer, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    module_result = SIFCMD->module_addr;
    *result_out = SIFCMD->arg_len;
    return module_result;
}
