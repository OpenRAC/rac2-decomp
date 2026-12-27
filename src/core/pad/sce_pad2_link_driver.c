#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include "globals/r1_d0015b640.h"
#include "core/mc/pad2.h"

extern R1D0015b640 pad2_sockets[];

extern int scePad2LinkDriver(int);

extern int sceDbcGetDepNumber(int);

extern void *pad_select_newer_buffer(int);

extern int scePad2CheckDma(int);

extern int pad2_last_dma_counters[];

extern int pad_expand_button_mask(unsigned char *, int *);

/* rac1-decomp src/core/001236F0.c: func_00125020 */
/* scePad2LinkDriver(port): opens the link driver for `port` and, on
   success, records the handle in its table entry. The failure path needs
   its own early return: with one shared `return t` the compiler moves the
   result copy to the end of the function. */
/* Links the driver to a controller port and remembers the handle. */
int scePad2LinkDriver(int port) {
    int handle = sceDbcGetDepNumber(port);
    if (handle < 0) {
        return handle;
    }
    pad2_sockets[port].link_handle = handle;
    pad2_sockets[port].is_linked = 1;
    return handle;
}

/* rac1-decomp src/core/001236F0.c: func_00125078 */
/*
 * Close, not exact (3/100), same size. Logic confirmed: take entry
 * arg0 of the 0x330-stride table pad2_sockets, follow its +0xC pointer,
 * record that pointer and pointer+0x80 in a two-slot stack array, call
 * kernel_process_request_b(p, p+0x100), then return whichever slot has the smaller
 * +0x7C field -- retail indexes the array with the `slt` result
 * directly, which plain C reproduces.
 *
 * The three differing bytes were one instruction: retail forms the entry
 * address as `addu $2,$2,$4` (base, index) where we emitted
 * `addu $a0,$a0,$v0` (index, base). Writing the addition the other way
 * round changes nothing -- GCC canonicalises the PLUS -- and this was
 * recorded here as "the allocator's destination choice, not operand
 * order", which was wrong. It is operand order, and it is steerable:
 * give the table a real element type and index it. See Ent330 above.
 */
/* Returns whichever of the two controller data buffers was written most recently. */
void *pad_select_newer_buffer(int port) {
    char *pad_buf = pad2_sockets[port].dma_buffer;
    char *slot[2];

    slot[0] = pad_buf;
    slot[1] = pad_buf + 0x80;
    kernel_process_request_b(pad_buf, pad_buf + 0x100);
    return slot[*(int *)(slot[0] + 0x7C) < *(int *)(slot[1] + 0x7C)];
}

/* rac1-decomp src/core/001236F0.c: func_001250E0 */
/* Has entry arg0's current pair changed? Follow entry arg0 of the
   0x330-stride table to its buffer p; the pair is p+0x7C and p+0x80+0x7C.
   If the first is zero, or both equal the cached pair pad2_last_dma_counters[0..1],
   report 0; otherwise cache them and report 1. The two-slot stack array
   is retail's (the same idiom as pad_select_newer_buffer). Exact under this file's
   2.9-ee; under 2.95.3 it was a word long. */
/* The old note's decode, exact since 001236F0.c builds with 2.9-ee. */
/* Returns 1 if the controller data has changed since the last check, otherwise 0. */
int scePad2CheckDma(int port) {
    char *pad_buf = pad2_sockets[port].dma_buffer;
    char *slot[2];

    slot[0] = pad_buf;
    slot[1] = pad_buf + 0x80;
    /* BUG: one pair of counts for all sockets, so with two of them each would hide the other's news. */
    if (*(int *)(pad_buf + 0x7C) == 0 ||
        (pad2_last_dma_counters[0] == *(int *)(pad_buf + 0x7C) &&
         pad2_last_dma_counters[1] == *(int *)(slot[1] + 0x7C))) {
        return 0;
    }
    pad2_last_dma_counters[0] = *(int *)(slot[0] + 0x7C);
    pad2_last_dma_counters[1] = *(int *)(slot[1] + 0x7C);
    return 1;
}


/* Expand a 40-bit mask into 40 four-word slots. For each set bit, record
   slot type 1 plus the running (a, b) pair; entries 0x10..0x1F and
   0x23..0x26 are "wide" (size 8) and only advance a, everything else is
   size 1 and advances b, rolling a over every eighth. Clear bits zero
   the slot's type and both counters. Initialising b before the loop
   sets i gives i the shorter live range, so this file's compiler
   (2.9-ee) allocates it first, as retail. */
/* Turns a bit mask of buttons into a list of button slots. */
/* rac1-decomp src/core/mc/memory_card.c: sce_pad2_set_button_order() */
int pad_expand_button_mask(unsigned char *src, int *out) {
    int bit;
    int a;
    int i;
    int b;

    bit = 0;
    a = 0;
    b = 0;
    for (i = 0; i < PAD2_BUTTONS; i++) {
        if (((*src >> bit) & 1) != 0) {
            out[0] = 1;
            out[2] = a;
            out[3] = b;
            if ((i >= 0x10 && i < 0x20) || (i >= 0x23 && i < 0x27)) {
                out[1] = 8;
                a++;
            } else {
                b++;
                out[1] = 1;
                if ((b & 7) == 0) {
                    a++;
                    b = 0;
                }
            }
        } else {
            out[0] = 0;
            out[2] = 0;
            out[3] = 0;
        }
        bit++;
        if ((bit & 7) == 0) {
            src++;
            bit = 0;
        }
        out += 4;
    }
    return 1;
}

typedef struct {
    unsigned long a : 14;
    unsigned long b : 2;
    unsigned long c : 8;
    unsigned long d : 8;
} Mode;

extern int dbc_send_command(int, Mode, int *, int);

/* rac1-decomp src/core/00125218.c: func_00125218 */
/* Builds a mode word from bitfields and runs the dbc_send_command round
   trip. The fields are 64-bit, so each insert is a doubleword and/or,
   and the struct is passed by value. `if (r >= 0) return out;` keeps
   retail's two returns; an `r = out` spelling becomes slt/movz. */
/* Sends a command to a controller port and returns the result value. */
int pad_send_command(int port, int dst) {
    Mode m;
    int out;
    int status;

    m.a = 2;
    m.b = 2;
    m.c = 3;
    m.d = 1;
    status = dbc_send_command(port, m, &out, dst);
    if (status >= 0) {
        return out;
    }
    return status;
}

extern void *func_001153D4(void *, const void *, unsigned int);

/* libvib's command to the dbc send call, passed by value like
   pad_send_command's: retail moves the whole 64-bit register into $a1
   (daddu), where an int view of it would be truncated (dsll32/dsra32,
   as libpad2's pad_read_button_mask shows). */
extern int dbc_send_vibration_command(int, Mode, int *, unsigned char *);

/* The libvib sibling of pad_send_command: build command {0xB, 1, 3, 1}, pack
   both sizes and the two blocks (first, then second) into one packet and
   send it through dbc_send_vibration_command with a 0x28-byte size word. Initialising
   `result` before the bitfields gives retail's insert schedule; adding the
   packet's address to first_size gives retail's second destination. */
int sceVibSetActParam(int port, int second_size, void *second, int first_size, void *first) {
    Mode m;
    struct {
        int sizes[2];
        unsigned char buffer[0x28];
    } packet;
    int result;

    result = 0x28;
    m.a = 0xB;
    m.b = 1;
    m.c = 3;
    m.d = 1;
    packet.sizes[1] = first_size;
    func_001153D4(packet.buffer, first, first_size);
    packet.sizes[0] = second_size;
    first_size += (int)&packet;
    func_001153D4((void *)(first_size + 8), second, second_size);
    return dbc_send_vibration_command(port, m, &result, (unsigned char *)&packet);
}

ASM_FUNC("asm/core", pad_vib_routine_a);

ASM_FUNC("asm/core", pad_vib_routine_b);

ASM_FUNC("asm/core", pad_vib_routine_c);

ASM_FUNC("asm/core", pad_vib_routine_d);

ASM_FUNC("asm/core", pad_vib_routine_e);

ASM_FUNC("asm/core", pad_vib_routine_f);

ASM_FUNC("asm/core", pad_vib_routine_g);
