#include "common.h"
#include "units.h"
#include "pvars/breakable_piece.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/particles.h"


/* breakable_piece_update is a unit of its own: retail clears its vector as plain C, with the zero
   materialised (`por $v0,$zero,$zero` ... `sq $v0,0($sp)`), which -frac2-zero-ti-por keeps
   (config/cflags.txt). */


extern int g_hovering_object_count __attribute__((sda));
extern float g_breakable_piece_speed_min __attribute__((sda));
extern float D_L02_001B2020_1[8] __attribute__((sda));
extern float g_breakable_piece_size_min __attribute__((sda));
extern float D_L02_001B2040_1[4] __attribute__((sda));

extern Moby *cam_moby_create(char *, int, int, int, char *, char *, float *, int, float, float);
extern void SpawnTintedEffects(char *, char *, float, int, int, char *, float, float, int, float, int);
extern void part_throw_spark_burst(u8 *, float, float);

/* A breakable object (moby class 3341). It waits to be hit, then flies apart into pieces with a puff of sparks, and goes away. */
void breakable_piece_update(Moby *moby) {
    BreakablePieceVars *state = moby->pvars;
    float velocity[4];
    float backDir[4];
    int firstValue, secondValue, partMask, unusedValue;
    int i;
    float sizeA, sizeB;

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
        state->unk_00 = 0x78;
        moby->collision = 0;
        part_spawn_scaled_bolts(moby, 1, 1.0f);
        moby_get_anim_entry_count(moby, &partMask, &unusedValue);
        PlayMobySound(0, 0, moby);
        for (i = 0; i < 16; i++) {
            if ((partMask >> i) & 1) {
                sizeA = math_random_float_range(g_breakable_piece_size_min, D_L02_001B2040_1[1]);
                sizeB = math_random_float_range(D_L02_001B2040_1[2], D_L02_001B2040_1[3]);
                velocity[0] = math_random_float_range(g_breakable_piece_speed_min, D_L02_001B2020_1[4]) * PER_SEC(1);
                velocity[1] = math_random_signed_float_range(D_L02_001B2020_1[1], D_L02_001B2020_1[5]) * PER_SEC(1);
                velocity[2] = math_random_float_range(D_L02_001B2020_1[2], D_L02_001B2020_1[6]) * PER_SEC(1);
                matrix_mul_vec3(velocity, velocity, moby->rot_rows);
                cam_moby_create((char *)moby, 2, 0xD0D /* moby class 3341 */, i, (char *)moby->position, (char *)moby->rot, velocity, 0xFF, sizeB, sizeA);
            }
        }
        *(VecQuad *)velocity = 0;
        velocity[0] = -0.8f;
        velocity[2] = 1.5f;
        matrix_mul_vec3(velocity, velocity, moby->rot_rows);
        FastVecAdd(velocity, velocity, moby->position);
        vec_scale_to_length(backDir, moby->rot_rows, -PER_SEC(5));
        SpawnTintedEffects((char *)moby, (char *)velocity, 0.25f, 4, 1, (char *)backDir, 5.0f, 0.5f, 0x50404040, 1.0f, 0);
        part_throw_spark_burst(moby, -PER_SEC(5), -0.25f);
        moby_set_state(moby, 3, -1);
        break;
    }
    moby->hit_slot = MOBY_NO_HIT;
}
