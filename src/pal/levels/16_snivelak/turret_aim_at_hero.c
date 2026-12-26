#include "common.h"
#include "pvars/snivelak_activation.h"
#include "structs/moby.h"

/* func_PAL_L16_00411E88, the PAL copy of func_L16_0040CF98: the same C, where the lead doubling
   becomes 2 * 5/6 and the turn rates take a 6/5 squared correction at 50 Hz. */

extern int fast_dec_word_timer(void *);
extern s32 FastDecTimer(void *);
extern float fast_vec_dist(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern void moby_update_eased_node(void *, void *, s32, float, float);
extern u8 g_turret_aim_vector[] __attribute__((nosda));
extern float g_turret_ease_rate_a __attribute__((sda));
extern float g_turret_ease_rate_b __attribute__((sda));

/* Turns the turret toward the hero, easing its yaw and pitch joints (PAL: 50 Hz rates). */
void turret_l16_aim_at_hero_pal(Moby *moby)
{
    float joint_pos[4];
    float target[4];
    SnivelakActivationVars *state;
    u8 *origin;
    float value;
    float scale;
    float rate;
    state = moby->pvars;
    fast_dec_word_timer(&state->call_delay);
    FastDecTimer(&state->timer_23C);
    if (moby->state_time < 0xFFFF) ++moby->state_time;
    moby_transform_joint_to_world(moby, 0, joint_pos);
    if (moby->state != 4) {
        origin = ((u8 *)state->aim.position);
        value = fast_vec_dist(joint_pos, origin) - 1.0f;
        FastVecScale(target, g_turret_aim_vector, value * 1.6666666f);
        target[2] = 0.0f;
        FastVecAdd(target, target, origin);
        FastVecSub(joint_pos, target, joint_pos);
        state->joint0_turn.goal[2] = fast_subtract_rotations(fast_arc_tan(joint_pos[0], joint_pos[1]), moby->rot[2]);
        moby_transform_joint_to_world(moby, 1, joint_pos);
        FastVecSub(joint_pos, target, joint_pos);
        value = fast_subtract_rotations(-fast_arc_tan(vec_length_xy(joint_pos), joint_pos[2]), moby->rot[1]);
        if (value > 0.523598849773407f) value = 0.523598849773407f;
        else if (value < -0.523598849773407f) value = -0.523598849773407f;
        state->joint1_turn.goal[1] = value;
        scale = 0.5f;
    } else {
        state->joint0_turn.goal[2] = FastAddRotations(state->joint0_turn.rot[2], 0.523598849773407f);
        scale = 0.085f;
    }
    rate = scale * 1.44f;
    moby_update_eased_node(moby, &state->joint0_turn, 0, g_turret_ease_rate_a * rate, g_turret_ease_rate_b * rate);
    moby_update_eased_node(moby, &state->joint1_turn, 1, g_turret_ease_rate_a * rate, g_turret_ease_rate_b * rate);
}
