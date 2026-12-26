#include "common.h"
#include "structs.h"

extern int tty_write_via_deci2();

extern int r1_D_0012FCF0 NOT_SDA;

/* r1_func_00119CC8 takes no argument (it sets $a0 itself before its first
   call); the file's `extern int r1_func_00119CC8(int)` below is wrong. */
extern int r1_func_00119CC8_v(void) __asm__("r1_func_00119CC8");

extern int r1_func_00119AA8(int, int);

extern int r1_func_00119CC8(int);

/* rac1-decomp src/core/00118A40.c: func_00119008 */
/* Deci2 tty write for fd 1/2: open the tty channel on first use
   (r1_func_00119CC8), then write. Calling the opener with no argument is
   what leaves retail's `jal; nop`: the `a0 = arg1` in the bnez slot is
   the write's argument, stolen from the branch target. */
/* r1_func_00119CC8 takes no argument; passing one puts a redundant move in
   the jal slot and swaps $s0/$s1. */
int tty_write_via_deci2(int fd, int buf, int len) {
    if (fd == 1 || fd == 2) {
        if (r1_D_0012FCF0 == 0) {
            if (r1_func_00119CC8_v() == 0) {
                return -1;
            }
            r1_D_0012FCF0 = 1;
        }
        return r1_func_00119AA8(buf, len);
    }
    return -1;
}


ASM_FUNC("asm/core", kernel_process_request_a);

ASM_FUNC("asm/core", kernel_process_request);

ASM_FUNC("asm/core", kernel_process_request_b);

ASM_FUNC("asm/core", kernel_process_request_c);

ASM_FUNC("asm/core", kernel_process_request_d);
