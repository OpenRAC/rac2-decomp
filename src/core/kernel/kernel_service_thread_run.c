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

extern int top_thread_semaphore;

extern char thread_command_error_message[];


extern int WakeupThread(int);

extern int RotateThreadReadyQueue(int);

extern int SuspendThread(int);

extern void printf_formatted(const char *, ...);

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
        WaitSema(top_thread_semaphore);
        i = ctx->counter & 0x1FF;
        ctx->counter = i + 1;
        type = ctx->entries[i].type;
        switch (type) {
        case 0:
            WakeupThread(ctx->entries[i].id);
            break;
        case 1:
            RotateThreadReadyQueue(ctx->entries[i].id);
            break;
        case 2:
            SuspendThread(ctx->entries[i].id);
            break;
        default:
            printf_formatted(thread_command_error_message);
            break;
        }
    }
}
