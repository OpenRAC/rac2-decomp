#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"

#include "structs/vector.h"
#include "structs/moby.h"
extern int g_oozla_intro_timer MACRO_ADDR;
extern int g_breakable_count MACRO_ADDR;
extern int g_breakable_active_limit[] NOT_SDA;
extern float g_breakable_alpha_check_a_gp[] SDATA(D_L01_001B2090);
extern float g_breakable_alpha_check_b_gp[] SDATA(D_L01_001B208C);
extern float g_breakable_effect_offset_x_gp_gp[] SDATA(D_L01_001B1640);
extern float g_breakable_effect_offset_y_alt[] NOT_SDA;
extern float g_breakable_offset_z[] NOT_SDA;
extern void part_spawn_masked_debris_pal(void *, int, float *, unsigned char, float, float, float, float);
extern void part_spawn_spark_burst_l01_pal(float *, float *, int, int, int, float, float, float);
extern void part_spawn_scaled_bolts_pal(void *, int, float);
typedef struct { int blocked, timer; } DestructionState;

/* Counts itself in g_oozla_intro_timer until a hit (moby_get_hit, mask 0x4010000)
   arrives while not blocked; then spawns its debris and sparks, plays its sound 0,
   and once moby_enters_state reports done hides itself, counts in g_breakable_count
   for 120 frames and deletes itself. */
void breakable_object_update_2_l01_pal(Moby *object)
{
    float velocity[4] __attribute__((aligned(16)));
    Vec4 tilt;
    float position[4] __attribute__((aligned(16)));
    DestructionState *state = object->pvars;

    switch (object->state) {
    case 0:
        g_oozla_intro_timer++;
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_get_hit(object, 0x4010000, 0) && !state->blocked) {
            g_oozla_intro_timer--;
            moby_set_state(object, 2, -1);
        }
        object->hit_slot = 255;
        break;
    case 2:
        FastVecScale(velocity, object->rot_rows[1], -PAL_SPEED(PER_SEC(4)));
        if (object->in_view && g_breakable_alpha_check_a_gp[0] < 0.9f && g_breakable_alpha_check_b_gp[0] < 0.9f &&
            g_breakable_count < g_breakable_active_limit[0]) {
            part_spawn_masked_debris_pal(object, 0x3F, velocity, 255, 1.0f, 3.0f, 2.0f, 5.0f);
            tilt.q = 0;
            tilt.f[1] = -PAL_SPEED(PER_SEC(0.9f));
            vec_local_offset_to_world(object, position, g_breakable_effect_offset_x_gp_gp[0], g_breakable_effect_offset_y_alt[0], g_breakable_offset_z[0]);
            matrix_mul_vec3(tilt.f, tilt.f, object->rot_rows[0]);
            part_spawn_spark_burst_l01_pal(position, tilt.f, 10, 0x3F7FFF3F, 0, 0.008f, 1.0f, 1.03f);
        } else
            part_spawn_masked_debris_pal(object, 2, velocity, 255, 1.0f, 3.0f, 2.0f, 5.0f);
        part_spawn_scaled_bolts_pal(object, 1, 0.0f);
        PlayMobySound(0, 0, object);
        moby_set_state(object, 3, -1);
        break;
    case 3:
        if (moby_enters_state(object)) {
            object->in_view = 0;
            object->collision = 0;
            object->flags |= MOBY_HIDDEN;
            state->timer = 100;
            g_breakable_count++;
        }
        if (fast_dec_word_timer(&state->timer)) {
            g_breakable_count--;
            DeleteMoby(object);
        }
        break;
    }
}
