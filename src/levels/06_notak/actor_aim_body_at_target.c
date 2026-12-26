#include "common.h"
#include "units.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/render.h"

extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);
extern void joint_turn_update(void *, void *, int, float, float);

extern void joint_turn_set_cheat_scale(char *, char *, int, int, float);
extern float math_spring_float_to_goal(char *, float, float, float, float, char *);

/* Keeps the actor on the ground and turns its upper body toward the player while it attacks. */
void actor_aim_body_at_target(Moby *moby)
{
    PatrolShooterVars *vars = moby->pvars;
    float ground_height, angle;

    gfx_update_color_fade(moby, (char *)vars + 0x50);
    FastDecTimer(&vars->attack_delay);
    if (moby->state_time <= 0xFFFE)
        ++moby->state_time;
    ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (math_fabs(moby->position[2] - ground_height) < 10.0f) {
        math_spring_float_to_goal(&moby->position[2], ground_height, 0.0008333334f,
                      PER_SEC(0.6f), 0.18f, &vars->turn_velocity);
        if (moby->position[2] < ground_height)
            moby->position[2] = ground_height;
    }
    if (FastDiffRots(moby->rot[2],
                      fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                    vars->aim.position[1] - moby->position[1]))
            <= DEG(150) && (unsigned char)(s8)moby->behavior == 2) {
        angle = fast_subtract_rotations(
            fast_arc_tan(vars->aim.position[0] - moby->position[0],
                          vars->aim.position[1] - moby->position[1]),
            moby->rot[2]);
        if (angle > DEG(80))
            angle = DEG(80);
        else if (angle < -DEG(80))
            angle = -DEG(80);
        vars->joint2_turn.goal[2] = angle * 0.75f;
        vars->joint1_turn.goal[2] = angle * 0.4f;
        joint_turn_update(moby, &vars->joint1_turn, 1, 0.02f, 0.3f);
        joint_turn_update(moby, &vars->joint2_turn, 2, 0.02f, 0.3f);
        joint_turn_set_cheat_scale(moby, &vars->joint1_turn, 1, 1, 2.5f);
    }
}
