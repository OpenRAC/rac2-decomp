#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "pvars/breakable_piece.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"

extern int g_hovering_object_count __attribute__((sda));
extern float g_breakable_piece_speed_min __attribute__((sda));
extern float D_L02_001B2020_1[8] __attribute__((sda));
extern float g_breakable_piece_size_min __attribute__((sda));
extern float D_L02_001B2040_1[4] __attribute__((sda));
extern void part_spawn_scaled_bolts_pal(void *, int, float);
extern Moby *cam_moby_create_pal(char *, int, int, int, char *, char *, float *, float, float, int);
extern void part_spawn_glow_fade_effects_pal(char *, char *, float, int, int, char *, float, int, int, float, float);
extern void part_throw_spark_burst_pal(u8 *, float, float);

/* Updates a breakable piece: when it breaks it throws pieces, bolts and a spark burst, then goes to its final state. */
void breakable_piece_update_pal(Moby *moby) {
    BreakablePieceVars *state = moby->pvars;
    float velocity[4];
    float backDir[4];
    int firstValue, secondValue, partMask, unusedValue;
    int i;
    float piece_size, sizeB;

    switch (moby->state) {
    case 0:
        moby_get_anim_entry_count(moby, &firstValue, &secondValue);
        moby->parts_left = firstValue;
        moby->flags = moby->flags | MOBY_IS_TARGET;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0) {
            g_hovering_object_count = g_hovering_object_count - 1;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        moby->parts_left = 0;
        state->unk_00 = 0x64;
        moby->collision = 0;
        part_spawn_scaled_bolts_pal(moby, 1, 1.0f);
        moby_get_anim_entry_count(moby, &partMask, &unusedValue);
        PlayMobySound(0, 0, moby);
        for (i = 0; i < 16; i++) {
            if ((partMask >> i) & 1) {
                piece_size = math_random_float_range(g_breakable_piece_size_min, D_L02_001B2040_1[1]);
                sizeB = math_random_float_range(D_L02_001B2040_1[2], D_L02_001B2040_1[3]);
                velocity[0] = math_random_float_range(g_breakable_piece_speed_min, D_L02_001B2020_1[4]) * PAL_SPEED(PER_SEC(1));
                velocity[1] = math_random_signed_float_range(D_L02_001B2020_1[1], D_L02_001B2020_1[5]) * PAL_SPEED(PER_SEC(1));
                velocity[2] = math_random_float_range(D_L02_001B2020_1[2], D_L02_001B2020_1[6]) * PAL_SPEED(PER_SEC(1));
                matrix_mul_vec3(velocity, velocity, moby->rot_rows);
                cam_moby_create_pal((char *)moby, 2, MOBY_CLASS_BREAKABLE_PIECE, i, (char *)moby->position, (char *)moby->rot, velocity, sizeB, piece_size, 0xFF);
            }
        }
        *(VecQuad *)velocity = 0;
        velocity[0] = -0.8f;
        velocity[2] = 1.5f;
        matrix_mul_vec3(velocity, velocity, moby->rot_rows);
        FastVecAdd(velocity, velocity, moby->position);
        vec_scale_to_length(backDir, moby->rot_rows, -PAL_SPEED(PER_SEC(5)));
        part_spawn_glow_fade_effects_pal((char *)moby, (char *)velocity, 0.25f, 4, 1, (char *)backDir, 5.0f, 0x50404040, 0, 0.5f, 1.0f);
        part_throw_spark_burst_pal(moby, -PAL_SPEED(PER_SEC(5)), -PAL_SPEED(0.25f));
        moby_set_state(moby, 3, -1);
        break;
    }
    moby->hit_slot = MOBY_NO_HIT;
}
