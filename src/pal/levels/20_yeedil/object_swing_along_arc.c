#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
/* object_swing_along_arc_pal, the PAL copy of object_swing_along_arc: the same C, where 0.00027777778f
   becomes 0.00040000002f; 0.016666668f becomes 0.020000001f; 0.00087266474f becomes 0.0012566373f;
   0.052359886f becomes 0.062831864f. */
#include "pvars/yeedil_enemy.h"

#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)

extern float g_swing_turn_speed __attribute__((sda));
extern float g_swing_spin_speed __attribute__((sda));
extern char *g_linked_moby_table __attribute__((nosda));

extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);

/* Swings the object back and forth along an arc around its anchor, reversing at each end (PAL: 50 Hz speeds). */
void object_swing_along_arc_pal(Moby *obj) {
    YeedilEnemyVars *state = obj->pvars;
    char *entry;
    float turn;
    float spin;
    float target;
    float angle_diff;

    entry = (char *)((state->home_cuboid << 7) + (unsigned int)g_linked_moby_table);
    turn = g_swing_turn_speed * 0.00040000002f;
    spin = g_swing_spin_speed * 0.020000001f;
    target = FLD(entry, float, 0x78);
    if (state->turn_side < 0) {
        target = FastAddRotations(target, 3.1415927f);
    }
    angle_diff = FastDiffRots(obj->rot[2], target);
    if (angle_diff > 0.017453294f) {
        math_approach_target_with_direction_mode((u8 *)obj + 0xF8, target, 0.0012566373f, 0.0012566373f, 0.062831864f,
                      &state->turn_velocity, 0);
    } else {
        math_step_value_toward_target(&state->turn_speed, &state->turn_speed_velocity, (float)state->turn_side, turn,
                      turn, spin);
        angle_diff = state->turn_speed * (float)state->turn_side;
        if (angle_diff > 0.0f) {
            target = math_fabs(state->turn_speed);
            if ((float)subtract_integer_with_clamp(state->turn_side) <= target) {
                state->turn_side = -state->turn_side;
            }
        }
    }
    vec_store_helper((u8 *)obj + 0x10);
    obj->position[0] = state->turn_speed;
    transform_vector((u8 *)obj + 0x10, (u8 *)obj + 0x10, g_linked_moby_table + (state->home_cuboid << 7));
}
