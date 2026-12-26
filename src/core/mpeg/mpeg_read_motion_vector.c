#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"

/* mpeg_read_ipu_vlc_code returns a short: its epilogue sign-extends $v0. */
extern short mpeg_read_ipu_vlc_code(int, int);

extern int mpeg_read_bits(void *, int);

extern void mpeg_read_motion_vector(void *, int *, int *, int, int, int, int, int);

extern void mpeg_decode_motion_vector(int *, int, int, int, int);

extern void mpeg_send_ipu_command(MpegDecoder *, unsigned int);

extern int r1_D_00132F70[];

extern void mpeg_wait_ipu_idle(MpegDecoder *);


/* rac1-decomp src/core/00125630.c: func_00128410 */
/* motionVector (libmpeg.a:mpc.o): ISO/IEC 13818-2 7.6.3.1 motion_vector(),
 * hardware-VLC variant of mpeg2decode's motion.c. mpeg_read_ipu_vlc_code(s, 2) is
 * Get_motion_code (IPU VLC table 2); mpeg_read_dual_prime_value is Get_dmvector (table
 * 3, already matched in this file). mpeg_decode_motion_vector is decode_motion_vector.
 */
/* Reads one motion vector (horizontal and vertical parts) from the video stream. */
void mpeg_read_motion_vector(void *decoder_ptr, int *PMV, int *dmvector, int h_r_size,
                    int v_r_size, int dmv, int mvscale, int full_pel_vector) {
    char *s = (char *)decoder_ptr;
    int motion_code;
    int motion_residual;

    motion_code = mpeg_read_ipu_vlc_code((int)s, 2);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? mpeg_read_bits(s, h_r_size) : 0;
    mpeg_decode_motion_vector(PMV, h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv) {
        dmvector[0] = mpeg_read_dual_prime_value((int)s);
    }

    motion_code = mpeg_read_ipu_vlc_code((int)s, 2);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? mpeg_read_bits(s, v_r_size) : 0;
    if (mvscale) {
        PMV[1] >>= 1;
    }
    mpeg_decode_motion_vector(PMV + 1, v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale) {
        PMV[1] <<= 1;
    }
    if (dmv) {
        dmvector[1] = mpeg_read_dual_prime_value((int)s);
    }
}

/* rac1-decomp src/core/00125630.c: func_00128560 */
/* Sends a command to the video decoder chip and remembers how many bits it will use. */
void mpeg_send_ipu_command(MpegDecoder *decoder_ptr, unsigned int command) {
    IPU_CMD = command;
    decoder_ptr->ipu_cmd_status = r1_D_00132F70[command >> 28];
}

/* rac1-decomp src/core/00125630.c: func_00128590 */
/* Spins until the VIF1 DMA channel (D_CHCR 0x10002010) reports idle,
   nudging the IOP via r1_func_0012BCC8 every 5001 spins so a stalled
   stream cannot deadlock. Same wait loop documented on mpeg_peek_bits. */
void mpeg_wait_ipu_idle(MpegDecoder *decoder_ptr) {
    int counter = 0;

    while ((((int)IPU_CTRL) & 0x80004000) == 0x80000000) {
        if (counter++ >= 0x1389) {
            r1_func_0012BCC8((int)decoder_ptr->mpeg);
            counter = 0;
        }
    }
}

/* rac1-decomp src/core/00125630.c: func_00128638 */
/*
 * IPU wait: the same spin as mpeg_wait_ipu_idle, while IPU_CMD (0x10002000,
 * read as a 64-bit word) is negative (busy) and IPU_CTRL (0x10002010)
 * bit 0x4000 is clear, kicking r1_func_0012BCC8 every 5001 spins. Returns
 * the raw 64-bit IPU_CMD word; mpeg_peek_bits and mpeg_skip_bits narrow it
 * with dsll32/dsra32, so the return type is `long`.
 *
 * Exact under both compilers once BOTH MMIO reads are spelled inline in
 * the condition: both addresses are then loop invariants that loop.c
 * hoists into $17/$16 as retail has them. The old note's
 * `volatile long *chcr` local made the compiler use the constant as an
 * absolute `ld` address instead (160 against 176 bytes).
 */
long mpeg_wait_ipu_command_done(MpegDecoder *decoder_ptr) {
    long v;
    int counter = 0;
    while ((v = ((long)IPU_CMD64)) < 0 && (((int)IPU_CTRL) & 0x4000) == 0) {
        if (counter++ >= 0x1389) {
            r1_func_0012BCC8((int)decoder_ptr->mpeg);
            counter = 0;
        }
    }
    return v;
}
