#include "common.h"
#include "pal_units.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/render.h"

extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);
extern void joint_turn_update(void *, void *, int, float, float);

/* actor_aim_body_at_target_pal, the PAL copy of actor_aim_body_at_target: the same C, where the three
   math_spring_float_to_goal rates are scaled by 1.2f at build time and the two joint_turn_update rates by
   1.44f at run time. They stay in locals so that the product is not folded. */

extern int FastDecTimer(char *);
extern void joint_turn_set_cheat_scale(char *, char *, float, int, int);
extern float math_spring_float_to_goal(char *, float, float, float, float, char *);

/* Keeps the actor on the ground and turns its upper body toward the player while it attacks (PAL: 50 Hz timings). */
void actor_aim_body_at_target_pal(Moby *moby)
{
    PatrolShooterVars *vars = moby->pvars;
    float ground_height, angle, speed, limit;

    gfx_update_color_fade(moby, &vars->fade);
    FastDecTimer(&vars->attack_delay);
    if (moby->state_time <= 0xFFFE)
        ++moby->state_time;
    ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (math_fabs(moby->position[2] - ground_height) < 10.0f) {
        math_spring_float_to_goal(&moby->position[2], ground_height, 0.001f,
                      PAL_SPEED(PER_SEC(0.6f)), PAL_SPEED(0.18f), &vars->turn_velocity);
        if (moby->position[2] < ground_height)
            moby->position[2] = ground_height;
    }
    if (FastDiffRots(moby->rot[2],
                      fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                    vars->aim.position[1] - moby->position[1]))
            <= DEG(150) && (unsigned char)(s8)moby->behavior == PATROL_SHOOTER_FIGHTS) {
        angle = fast_subtract_rotations(
            fast_arc_tan(vars->aim.position[0] - moby->position[0],
                          vars->aim.position[1] - moby->position[1]),
            moby->rot[2]);
        speed = 0.02f;
        limit = 0.3f;
        if (angle > DEG(80))
            angle = DEG(80);
        else if (angle < -DEG(80))
            angle = -DEG(80);
        vars->joint2_turn.goal[2] = angle * 0.75f;
        vars->joint1_turn.goal[2] = angle * 0.4f;
        joint_turn_update(moby, &vars->joint1_turn, 1, speed * 1.44f, limit * 1.44f);
        joint_turn_update(moby, &vars->joint2_turn, 2, speed * 1.44f, limit * 1.44f);
        joint_turn_set_cheat_scale(moby, &vars->joint1_turn, 2.5f, 1, 1);
    }
}
