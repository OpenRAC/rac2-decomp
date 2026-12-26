#include "common.h"
#include "pvars/endako_breakable.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void vec_scale_to_length(void *, void *, float);
extern void *part_spawn_object_following_effect(void *, void *, u32, int, int, int, int, int, float, float);
extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, u32, int);
extern void part_explode_object_into_pieces(void *, float *, float *, float *, int, int, int, int, int, u8, void *);
extern void part_spawn_scaled_bolts(void *, int, float);
extern void moby_compute_local_point(void *, void *, float, float, float);
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, int, int, int, int, int, int, float, float, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void SpawnTintedEffects(float, void *, void *, int, int, void *, u32, int, float, float, float);
extern void DeleteMoby(void *);

/* At -G0, the assembler emits GP accesses in delay slots and absolute
 * accesses elsewhere for this counter. The settings below use explicit GP views. */
extern int g_arc_effect_count __attribute__((sda));

extern int g_breakable_flag_bit SDATA(D_L03_001B1AD0) __attribute__((sda));
extern float g_breakable_piece_lifetimes[2] SDATA(D_L03_001B1AB0) __attribute__((sda));
extern float g_breakable_piece_spin[2] SDATA(D_L03_001B1AA8) __attribute__((sda));
extern float g_breakable_piece_speeds[2] SDATA(D_L03_001B1AA0) __attribute__((sda));

/* Waits for a hit, then blows up with sparks and flying bits. */
void endako_breakable_update(Moby *moby) {
    EndakoBreakableVars *vars = moby->pvars;
    float point[4] __attribute__((aligned(16)));
    VecQuad zero = 0;
    float zero_vec[4] __attribute__((aligned(16)));
    float center[4] __attribute__((aligned(16)));
    int i;
    switch (moby->state) {
    case 0:
        vec_scale_to_length(point, moby->rot_rows[2], moby->scale*20.0f);
        part_spawn_object_following_effect(point, moby, 0x28208080, -1, 0, -1, 0, 0x60, 367500.0f, 0.0f);
        part_spawn_object_following_effect(point, moby, 0x20208080, -1, 1, -1, 0, 0x60, 325500.0f, 0.75f);
        if (vars->unbreakable)
            --g_arc_effect_count;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) && !vars->unbreakable) {
            --g_arc_effect_count;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby, g_breakable_piece_lifetimes, g_breakable_piece_spin, g_breakable_piece_speeds, 127, 0, g_breakable_flag_bit, 1, 65535, 255, 0);
        part_spawn_scaled_bolts(moby, 1, 3.0f);
        *(VecQuad *)zero_vec = zero;
        moby_compute_local_point(moby, point, 0, 0, moby->scale*20.0f);
        SpawnExplosion(point, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 20.0f);
        SpawnExplosionEffects(moby, zero_vec, point, 0.0f, 0.0f, 15, 0, 0, 0.0f, 0.0f, -1, 0, 0, -1, 0, 0x810001, 9.0f, 1.0f, 0.0f);
        moby_compute_local_point(moby, center, 0, 0, moby->scale*20.0f);
        for (i = 0; i < 4; i++) {
            float velocity[4] __attribute__((aligned(16)));
            velocity[0] = (i / 2 * 2 - 1) * 0.033333335f;
            velocity[1] = (i % 2 * 2 - 1) * 0.033333335f;
            velocity[2] = 0.06666667f;
            matrix_mul_vec3(velocity, velocity, moby->rot_rows);
            SpawnTintedEffects(0.25f, moby, center, 6, 1, velocity, 0x50404040, 0, 5, 0.75f, 1.25f);
        }
        if (g_breakable_flag_bit >= 0) {
            moby->parts_left=(1<<g_breakable_flag_bit)|0x8000;
            moby_set_state(moby, 3, -1);
        } else {
            DeleteMoby(moby);
        }
        break;
    }
}
