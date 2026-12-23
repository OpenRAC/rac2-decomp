#include "names.h"
/* Every 60th frame draws two new table indices into the state; then combines each table vector with the object matrix and stores the two results in the state. */
typedef unsigned char u8;

typedef signed int s32;

typedef int TI128 __attribute__((mode(TI)));

extern s32 g_frame_l18_counter;

extern u8 g_emitter_offset_vectors[];

extern s32 math_random_int_below(s32);

extern void matrix_mul_vec3(void *, const void *, const void *);

extern void FastVecAdd(void *, void *, void *);

extern void spinning_part_update_angles(u8 *);

/* Every 60th frame picks two new random entries (0 to 5) of the offset table. Every frame it
   transforms both offsets by the moby's matrix, adds the moby's position, stores the points at
   pvars+0x10 and pvars+0xB0, and updates the spinning parts. */
void banner_pick_table_vectors(u8 *moby) {
    u8 *pvars;
    u8 *moby_pos;
    u8 *moby_matrix;
    TI128 point;
    s32 i;
    s32 frame = g_frame_l18_counter;
    s32 frame_in_cycle = frame % 60;

    pvars = *(u8 **)(moby + 0x68);
    if (frame_in_cycle) {
        /* the level's frame counter has not reached its turn yet */
    } else {
        *(s32 *)(pvars + 0x160) = math_random_int_below(6);
        *(s32 *)(pvars + 0x164) = math_random_int_below(6);
    }
    moby_pos = moby + 0x10;
    moby_matrix = moby + 0xC0;
    i = *(s32 *)(pvars + 0x160);
    matrix_mul_vec3(&point, g_emitter_offset_vectors + i * 16, moby_matrix);
    FastVecAdd(&point, moby_pos, &point);
    *(TI128 *)(pvars + 0x10) = *(TI128 *)&point;
    i = *(s32 *)(pvars + 0x164);
    matrix_mul_vec3(&point, g_emitter_offset_vectors + i * 16, moby_matrix);
    FastVecAdd(&point, moby_pos, &point);
    *(TI128 *)(pvars + 0xB0) = *(TI128 *)&point;
    spinning_part_update_angles(moby);
}
