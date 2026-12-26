#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_enemy.h"

/* Built with -mno-split-addresses (config/cflags.txt): retail reaches D_L20_001B308C
   with an absolute lui/lw pair each time it is read, so it is declared nosda here
   (L20_0039C448-g8.c reaches it through $gp and declares it sda). */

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

/* Swings the object back and forth along an arc around its anchor, reversing at each end. */
void object_swing_along_arc(Moby *obj) {
    YeedilEnemyVars *state = (obj->pvars);
    char *entry;
    float turn;
    float spin;
    float target;
    float r;

    entry = (char *)((state->home_cuboid << 7) + (unsigned int)g_linked_moby_table);
    turn = g_swing_turn_speed * 0.00027777778f;
    spin = g_swing_spin_speed * 0.016666668f;
    target = FLD(entry, float, 0x78);
    if (state->turn_side < 0) {
        target = FastAddRotations(target, 3.1415927f);
    }
    r = FastDiffRots((obj->rot[2]), target);
    if (r > 0.017453294f) {
        math_approach_target_with_direction_mode(&obj->rot[2], target, 0.00087266474f, 0.00087266474f, 0.052359886f,
                      &state->turn_velocity, 0);
    } else {
        math_step_value_toward_target(&state->turn_speed, &state->turn_speed_velocity, (float)state->turn_side, turn,
                      turn, spin);
        r = state->turn_speed * (float)state->turn_side;
        if (r > 0.0f) {
            target = math_fabs(state->turn_speed);
            if ((float)subtract_integer_with_clamp(state->turn_side) <= target) {
                state->turn_side = -state->turn_side;
            }
        }
    }
    vec_store_helper(obj->position);
    (obj->position[0]) = state->turn_speed;
    transform_vector(obj->position, obj->position, g_linked_moby_table + (state->home_cuboid << 7));
}
