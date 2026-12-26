#include "common.h"
#include "structs.h"

extern int sceSifLoadModuleBuffer(int arg0, int arg1, int arg2, void *arg3);

/* Loads an IOP module from a buffer when the caller does not need the extra result value. */
/* rac1-decomp src/core/sif/load_module.c: sif_load_iop_module_buffer() */
int iop_load_module_buffer_no_result(int addr, int arg_len, int args) {
    char buf[16];
    return sceSifLoadModuleBuffer(addr, arg_len, args, buf);
}
