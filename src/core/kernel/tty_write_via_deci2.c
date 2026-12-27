#include "common.h"
#include "structs.h"

extern int tty_write_via_deci2();

extern int level_tty_initialized NOT_SDA;

/* tty_open_channel takes no argument (it sets $a0 itself before its first
   call); the file's `extern int tty_open_channel(int)` below is wrong. */

extern int tty_write_text(int, int);

/* rac1-decomp src/core/00118A40.c: func_00119008 */
/* Deci2 tty write for fd 1/2: open the tty channel on first use
   (tty_open_channel), then write. Calling the opener with no argument is
   what leaves retail's `jal; nop`: the `a0 = arg1` in the bnez slot is
   the write's argument, stolen from the branch target. */
/* tty_open_channel takes no argument; passing one puts a redundant move in
   the jal slot and swaps $s0/$s1. */
int tty_write_via_deci2(int fd, int buf, int len) {
    if (fd == 1 || fd == 2) {
        if (level_tty_initialized == 0) {
            if (tty_open_channel() == 0) {
                return -1;
            }
            level_tty_initialized = 1;
        }
        return tty_write_text(buf, len);
    }
    return -1;
}

ASM_FUNC("asm/core", kernel_process_request_a);

ASM_FUNC("asm/core", kernel_process_request);

ASM_FUNC("asm/core", kernel_process_request_b);

ASM_FUNC("asm/core", kernel_process_request_c);

ASM_FUNC("asm/core", kernel_process_request_d);
