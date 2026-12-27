#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

typedef struct {
    unsigned short len;
} TtyHdr;

struct TtyRing {
    int size;
    int count;
    char *rp;
    char *wp;
};

typedef struct {
    int sock;
    volatile int wlen;
    volatile int rlen;
    volatile int busy;
    char *wbuf;
    char *rbuf;
    struct TtyRing *queue;  /* tty_ring_init's input ring */
} TtyHandlerState;

extern void printf_formatted(const char *, ...);

extern int deci2_read_data(int, char *, unsigned short);

extern int deci2_write_data(int, char *, unsigned short);

extern char tty_packet_size_error_message[];

extern char tty_receive_error_message[];

extern char tty_send_error_format[];

extern char tty_pending_send_bytes_error_format[];

extern void tty_handle_deci2_event();

struct TtyState {
    volatile s32 unk0; /* deci2 handle from sceDeci2Open */
    volatile s32 unk4; /* published payload length */
    volatile s32 unk8;
    volatile s32 unkC; /* busy flag, also written by sceTtyHandler */
    s32 unk10; /* MMIO block pointer (with 0x20000000 flag bit) */
    s32 unk14;
    s32 unk18;
};

struct Mmio {
    u16 unk0; /* transmit length */
    u16 unk2;
    u16 unk4;
    u8 unk6;
    s8 unk7; /* CallDebugCharacter mode byte (read with `lb`) */
    u32 unk8;
    u8 data[0xF4]; /* payload window, addressed at block + 0xC */
};

extern struct TtyState tty_info;

extern u8 tty_send_packet[];

extern s32 deci2_send_data(s32, s32);

extern void deci2_poll_channel(s32);

struct TtyInitState {
    s32 unk0;
    volatile s32 unk4;
    volatile s32 unk8;
    volatile s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
};

/* Moves the ring buffer write position forward by one and wraps it at the end. */
/* rac1-decomp src/core/kernel/tty_queue.c: tty_queue_write_advance() */
void tty_ring_advance_write_ptr(struct TtyRing *self) {
    char *p;
    self->count += 1;
    p = self->wp + 1;
    self->wp = p;
    if (p == (char *)(self + 1) + self->size) {
        self->wp = (char *)(self + 1);
    }
}

/* rac1-decomp src/core/00119868.c: func_00119910 */
/* sceTtyHandler: the DECI2 event callback (1/2 read, 3 write, 4 write done). */
/* Handles debug-network events for the text console: receives typed text and sends queued output. */
void tty_handle_deci2_event(int event, int param, TtyHandlerState *state) {
    int count;

    switch (event) {
    case 1:
    case 2:
        if (param != 0) {
            if ((unsigned int)(state->rlen + param) > 0x140) {
                printf_formatted(tty_packet_size_error_message);
            }
            {
                int offset = state->rlen;

                count = deci2_read_data(state->sock, state->rbuf + offset, param);
            }
            if (count < 0) {
                printf_formatted(tty_receive_error_message);
            }
            state->rlen += count;
        } else {
            TtyHdr *header = (TtyHdr *)state->rbuf;

            for (count = 0xC; count < header->len; count++) {
                *state->queue->wp = state->rbuf[count];
                tty_ring_advance_write_ptr(state->queue);
            }
            state->rlen = 0;
        }
        break;
    case 3: {
        int written = deci2_write_data(state->sock, state->wbuf, state->wlen);

        if (written < 0) {
            printf_formatted(tty_send_error_format, written);
            state->busy = 0;
        } else {
            state->wbuf += written;
            state->wlen -= written;
        }
        break;
    }
    case 4:
        if (state->wlen != 0) {
            printf_formatted(tty_pending_send_bytes_error_format, state->wlen);
        }
        state->busy = 0;
        break;
    }
}

/* rac1-decomp src/core/00119868.c: func_00119AA8 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/sdk/debug/sce_tty_write.c, sceTtyWrite. */
/* Sends a block of text to the debug console. Newlines become carriage return plus newline. Returns how many characters were sent, or -1 if busy or failed. */
s32 tty_write_text(s8 *text, s32 text_len) {
    s32 written_count; /* characters consumed -> return value */
    s32 remaining; /* countdown, hits -1 after len+1 tests */
    s32 window_bytes; /* bytes resident in the payload window */
    s8 *src; /* source cursor */
    struct Mmio *mmio;
    u8 *dst; /* payload cursor */

    written_count = 0;
    remaining = text_len;
    window_bytes = 0;
    src = text;
    if (tty_info.unkC == 0) {
        DIntr();
        tty_info.unkC = 1;
        mmio = (struct Mmio *)((u32)tty_send_packet | 0x20000000);
        tty_info.unk10 = (s32)mmio;
        dst = mmio->data;
        do {
            remaining = remaining - 1;
            if (remaining == -1) {
                break;
            }
            if (*src == 0xA) {
                *dst = 0xD;
                window_bytes = window_bytes + 1;
                dst = dst + 1;
                if (window_bytes >= 0x100) {
                    break;
                }
            }
            *dst = (u8)*src;
            window_bytes = window_bytes + 1;
            src = src + 1;
            dst = dst + 1;
            written_count = written_count + 1;
        } while (window_bytes < 0x100);
        tty_info.unk4 = window_bytes + 0xC;
        mmio->unk0 = tty_info.unk4;
        if (deci2_send_data(tty_info.unk0, mmio->unk7) < 0) {
            *(s32 *)&tty_info.unkC = 0;
            EIntr();
            return -1;
        }
        if (tty_info.unkC != 0) {
            do {
                deci2_poll_channel(tty_info.unk0);
            } while (tty_info.unkC != 0);
        }
        EIntr();
        return written_count;
    }
    return -1;
}
