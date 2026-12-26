#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/gameplay.h"

/* breakable_l01_object_update_2, in a unit of its own: retail reaches its globals with
   assembler macro loads (-mno-split-addresses), $gp-relative where they sit in
   a delay slot or are small-data views (SDATA), absolute elsewhere. */


extern int g_oozla_intro_timer MACRO_ADDR;
extern int g_breakable_count MACRO_ADDR;
extern int g_breakable_active_limit[] NOT_SDA;
extern float g_breakable_alpha_check_a_gp[] SDATA(D_L01_001B2090);
extern float g_breakable_alpha_check_b_gp[] SDATA(D_L01_001B208C);
extern float g_breakable_effect_offset_x_gp_gp[] SDATA(D_L01_001B1640);
extern float g_breakable_effect_offset_y_alt[] NOT_SDA;
extern float g_breakable_offset_z[] NOT_SDA;

extern void part_spawn_masked_debris(void *, int, float *, float, float, float, float, unsigned char);

typedef struct { int blocked, timer; } DestructionState;

/* The moby fields this function touches. Struct (not cast) accesses matter:
   GCC only lets a global's load pass a store through a varying address when
   that store is a structure field. */

/* Counts itself in g_oozla_intro_timer until a hit (moby_get_hit, mask 0x4010000)
   arrives while not blocked; then spawns its debris and sparks, plays its sound 0,
   and once flag_set_first_pending reports done hides itself, counts in g_breakable_count
   for 120 frames and deletes itself. */
/* Breakable object. When something hits it, it breaks into pieces, hides, and removes itself after a short wait. */
void breakable_l01_object_update_2(Moby *object)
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
        FastVecScale(velocity, object->rot_rows[1], -0.06666667014360428f);
        if (object->in_view && g_breakable_alpha_check_a_gp[0] < 0.9f && g_breakable_alpha_check_b_gp[0] < 0.9f &&
            g_breakable_count < g_breakable_active_limit[0]) {
            part_spawn_masked_debris(object, 0x3F, velocity, 1.0f, 3.0f, 2.0f, 5.0f, 255);
            tilt.q = 0;
            tilt.f[1] = -0.015000000596046448f;
            vec_local_offset_to_world(object, position, g_breakable_effect_offset_x_gp_gp[0], g_breakable_effect_offset_y_alt[0], g_breakable_offset_z[0]);
            matrix_mul_vec3(tilt.f, tilt.f, object->rot_rows[0]);
            part_l01_spawn_spark_burst(position, tilt.f, 10, 0x3F7FFF3F, 0, 0.0066666672937572f, 1.0f, 1.0299999713897705f);
        } else
            part_spawn_masked_debris(object, 2, velocity, 1.0f, 3.0f, 2.0f, 5.0f, 255);
        part_spawn_scaled_bolts(object, 1, 0.0f);
        PlayMobySound(0, 0, object);
        moby_set_state(object, 3, -1);
        break;
    case 3:
        if (flag_set_first_pending(object)) {
            object->in_view = 0;
            object->collision = 0;
            object->flags |= 1;
            state->timer = 120;
            g_breakable_count++;
        }
        if (fast_dec_word_timer(&state->timer)) {
            g_breakable_count--;
            DeleteMoby(object);
        }
        break;
    }
}
