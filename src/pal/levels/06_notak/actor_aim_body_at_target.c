#include "common.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"

/* func_PAL_L06_004238A0, the PAL copy of func_L06_0041F558: the same C, where the three
   func_002AA3A8 rates are scaled by 1.2f at build time and the two func_002AEC48 rates by
   1.44f at run time. They stay in locals so that the product is not folded. */

extern int FastDecTimer(char *);
extern float fast_arc_tan(float, float);
extern void value_set_and_smooth(char *, char *, float, int, int);
extern void gfx_update_color_fade(char *, char *);
extern float coll_probe_ground_height_below(char *, int, float);
extern float math_fabs(float);
extern float math_spring_float_to_goal(char *, float, float, float, float, char *);
extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);
extern void moby_update_eased_node(char *, char *, int, float, float);

/* Keeps the actor on the ground and turns its upper body toward the player while it attacks (PAL: 50 Hz timings). */
void actor_aim_body_at_target_pal(Moby *obj)
{
    PatrolShooterVars *state = obj->pvars;
    float height, angle, speed, limit;

    gfx_update_color_fade(obj, (char *)state + 0x50);
    FastDecTimer(&state->attack_delay);
    if (obj->state_time <= 0xFFFE)
        ++obj->state_time;
    height = coll_probe_ground_height_below(obj->position, 0, 0.5f);
    if (math_fabs(obj->position[2] - height) < 10.0f) {
        math_spring_float_to_goal(&obj->position[2], height, 0.001f,
                      0.012000001f, 0.21600002f, &state->turn_velocity);
        if (obj->position[2] < height)
            obj->position[2] = height;
    }
    if (FastDiffRots(obj->rot[2],
                      fast_arc_tan(state->aim.position[0] - obj->position[0],
                                    state->aim.position[1] - obj->position[1]))
            <= 2.6179940700531006f && (unsigned char)(s8)obj->behavior == 2) {
        angle = fast_subtract_rotations(
            fast_arc_tan(state->aim.position[0] - obj->position[0],
                          state->aim.position[1] - obj->position[1]),
            obj->rot[2]);
        speed = 0.02f;
        limit = 0.3f;
        if (angle > 1.396263599395752f)
            angle = 1.396263599395752f;
        else if (angle < -1.396263599395752f)
            angle = -1.396263599395752f;
        state->joint2_turn.goal[2] = angle * 0.75f;
        state->joint1_turn.goal[2] = angle * 0.4f;
        moby_update_eased_node(obj, &state->joint1_turn, 1, speed * 1.44f, limit * 1.44f);
        moby_update_eased_node(obj, &state->joint2_turn, 2, speed * 1.44f, limit * 1.44f);
        value_set_and_smooth(obj, &state->joint1_turn, 2.5f, 1, 1);
    }
}
