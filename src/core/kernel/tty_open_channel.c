#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

extern u8 tty_send_packet[];

struct TtyInitState {
    s32 unk0;
    volatile s32 unk4;
    volatile s32 unk8;
    volatile s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
};

struct TtyMmio {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u32 unk8;
};

extern struct TtyInitState tty_info;

extern u8 tty_receive_packet[];



extern s32 deci2_open_channel();

extern void tty_handle_deci2_event();

/* rac1-decomp src/core/00119868.c: func_00119CC8 */
/* Opens the TTY DECI2 endpoint and initializes its uncached packet headers. */
s32 tty_open_channel(void) {
    struct TtyInitState *state = &tty_info;
    struct TtyMmio *tx_block;
    struct TtyMmio *rx_block;
    u32 mask;
    s32 baud;
    s32 cmd;

    FlushCache(0);
    *(volatile s32 *)&state->unk0 = deci2_open_channel(0x210, state, &tty_handle_deci2_event);
    if (state->unk0 < 0) {
        return 0;
    }
    state->unkC = 0;
    mask = 0x20000000;
    rx_block = (struct TtyMmio *)((u32)tty_receive_packet | mask);
    state->unk4 = 0;
    tx_block = (struct TtyMmio *)((u32)tty_send_packet | mask);
    state->unk8 = 0;
    state->unk14 = (s32)rx_block;
    state->unk10 = (s32)tx_block;
    baud = 0x210;
    cmd = 0x45;
    tx_block->unk2 = 0;
    tx_block->unk4 = baud;
    tx_block->unk6 = cmd;
    tx_block->unk7 = 0x48;
    tx_block->unk8 = 0;
    state->unk18 = tty_ring_init(0x100);
    return 1;
}
