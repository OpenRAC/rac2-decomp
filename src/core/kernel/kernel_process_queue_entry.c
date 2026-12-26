#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

typedef struct {
    unsigned char type;
    unsigned char id;
} TopThreadEntry;

typedef struct {
    int counter;
    unsigned int pad;
    TopThreadEntry entries[0x200];
} TopThreadContext;

extern int r1_D_00154600;

extern char r1_D_001527E8[];


extern int r1_func_00118C10(int);

extern int r1_func_00118BC0(int);

extern int r1_func_00118C40(int);

extern int r1_func_0011A690(const char *, ...);

extern void kernel_service_thread_run(void *);

ASM_FUNC("asm/core", kernel_process_queue_entry);

ASM_FUNC("asm/core", kernel_process_queue_entry_b);

ASM_FUNC("asm/core", kernel_process_queue_entry_c);

ASM_FUNC("asm/core", kernel_process_queue_entry_d);

/* rac1-decomp src/core/00119328.c: func_001194C8 */
/* topThread: kernel service dispatcher. Adapted from Lombyte (GPL-3.0) for PAL. */
/* Runs forever as the kernel service thread. It waits for a request, then runs the matching handler. */
void kernel_service_thread_run(void *thread_arg) {
    TopThreadContext *ctx = (TopThreadContext *)thread_arg;
    int i;
    unsigned char type;

    for (;;) {
        r1_func_00118CB0(r1_D_00154600);
        i = ctx->counter & 0x1FF;
        ctx->counter = i + 1;
        type = ctx->entries[i].type;
        switch (type) {
        case 0:
            r1_func_00118C10(ctx->entries[i].id);
            break;
        case 1:
            r1_func_00118BC0(ctx->entries[i].id);
            break;
        case 2:
            r1_func_00118C40(ctx->entries[i].id);
            break;
        default:
            r1_func_0011A690(r1_D_001527E8);
            break;
        }
    }
}
