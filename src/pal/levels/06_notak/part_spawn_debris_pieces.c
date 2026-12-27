#include "common.h"
#include "pal_units.h"

#include "structs/moby.h"
#include "vector_math.h"
extern void *cam_moby_create_pal(void *, s32, s16, s32, void *, void *, void *, s32, f32, f32);
extern s32 g_impact_effect_data;
extern s8 object_start_tumble_pal[];

/* Breaks the object into fifteen flying pieces, each with its own update callback. */
void part_spawn_debris_pieces_pal(Moby *moby) {
    void *piece;
    s32 piece_vars;
    s32 index;

    index = 0;
    do {
        piece = cam_moby_create_pal(moby, 2, moby->oclass, index, moby->position, moby->rot, &g_impact_effect_data, 0xFF, 0.0f, 10.0f);
        index += 1;
        if (piece != 0) {
            piece_vars = (*(s32 *)((s8 *)piece + 0x68));
            vec_scale_to_length(piece_vars, piece_vars + 0x20, PAL_SPEED(0.002f));
            (*(s32 *)((s8 *)piece + 0x64)) = (s32)object_start_tumble_pal;
        }
    } while (index < 0xF);
}
