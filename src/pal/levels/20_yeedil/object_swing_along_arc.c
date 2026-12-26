#include "names.h"
/* func_PAL_L20_003A1940, the PAL copy of func_L20_0039E9F8: the same C, where 0.00027777778f
   becomes 0.00040000002f; 0.016666668f becomes 0.020000001f; 0.00087266474f becomes 0.0012566373f;
   0.052359886f becomes 0.062831864f. */
#include "common.h"
#include "pvars/yeedil_enemy.h"

#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)

extern float g_swing_turn_speed __attribute__((sda));
extern float g_swing_spin_speed __attribute__((sda));
extern char *g_linked_moby_table __attribute__((nosda));

extern float FastAddRotations(float, float);
extern float FastDiffRots(float, float);
extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern float math_fabs(float);
extern int subtract_integer_with_clamp(int);
extern void vec_store_helper(char *);
extern void transform_vector(char *, char *, char *);

/* Swings the object back and forth along an arc around its anchor, reversing at each end (PAL: 50 Hz speeds). */
void object_swing_along_arc_pal(char *obj) {
    YeedilEnemyVars *state = FLD(obj, char *, 0x68);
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
    angle_diff = FastDiffRots(FLD(obj, float, 0xF8), target);
    if (angle_diff > 0.017453294f) {
        math_approach_target_with_direction_mode(obj + 0xF8, target, 0.0012566373f, 0.0012566373f, 0.062831864f,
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
    vec_store_helper(obj + 0x10);
    FLD(obj, float, 0x10) = state->turn_speed;
    transform_vector(obj + 0x10, obj + 0x10, g_linked_moby_table + (state->home_cuboid << 7));
}
