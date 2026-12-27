#include "common.h"

#include "structs/moby.h"
#include "pvars/synthenoid.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
extern float g_synthenoid_yaw_rate __attribute__((sda));
extern float g_synthenoid_pitch_rate __attribute__((sda));
extern float g_synthenoid_turn_rate __attribute__((sda));
extern float g_synthenoid_move_param __attribute__((sda));
extern float g_synthenoid_move_param_b __attribute__((sda));
extern float g_synthenoid_move_param_c __attribute__((sda));
extern float g_synthenoid_turn_limit __attribute__((sda));
extern float g_synthenoid_turn_scale __attribute__((sda));
extern void moby_turn_toward_target_l00(void *, void *, void *, float, float, float);

/* Moves a Synthenoid: it follows the player, keeps its distance and bobs up and down (PAL). */
void synthenoid_update_movement_l00_pal(Moby *object, SynthenoidVars *vars)
{
    float difference[4], offset[4];
    float distance, angle, correction, speed;
    int hit;
    Moby *target;
    FastVecSub(difference, vars->goal, object->position);
    distance = vec_distance_xy(object->position, g_hero.motion.pos);
    vec_distance_xy(object->position, vars->goal);
    switch (object->command) {
    case 0:
        moby_turn_toward_target_l00(object, vars->goal, vars->turn_velocity,
                           0.0025132746f, 0.0012566373f, 0.2303835f);
        object->command = 2;
        break;
    case 2:
        target = vars->target;
        if (!target)
            moby_turn_toward_target_l00(object, vars->goal, vars->turn_velocity,
                               0.0025132746f, 0.0012566373f, 0.2303835f);
        else
            moby_turn_toward_target_l00(object, target->position, vars->turn_velocity,
                               g_synthenoid_yaw_rate * 6.981318e-6f,
                               g_synthenoid_pitch_rate * 6.981318e-6f,
                               g_synthenoid_turn_rate * 0.0003490659f);
        FastVecScale(difference, difference, 0.048f);
        FastVecSub(difference, difference, vars->velocity);
        if (distance > 1.3f)
            FastVecScale(difference, difference, 0.1872f);
        else
            FastVecScale(difference, difference, 0.36f);
        difference[2] *= 0.88f;
        FastVecAdd(vars->velocity, vars->velocity, difference);
        if (object->state == 2)
            clamp_vector_length(vars->velocity, vars->velocity, 0.054000005f);
        hit = moby_move_and_collide(object, vars->velocity, 0, 1.0f, 0.5f, 0.0f);
        speed = FastVecLength(vars->velocity);
        if (hit) {
            if (speed < 0.005f) {
                if (++vars->stuck_frames > 17 && !object->in_view) {
                    qcopy(object->position, vars->goal);
                    vars->stuck_frames = 0;
                }
            }
        } else {
            vars->stuck_frames = 0;
        }
        if (distance < 1.1f) {
            correction = 1.1f - distance;
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0],
                                      g_hero.motion.pos[1] - object->position[1]);
            vars->velocity[0] -= correction * FastCos(angle) * 0.14400001f;
            vars->velocity[1] -= correction * FastSin(angle) * 0.14400001f;
        }
        break;
    default:
        object->command = 0;
        if (distance > 1.3f) object->command = 2;
        break;
    }
    vars->bob_angle = FastAddRotations(vars->bob_angle, g_synthenoid_turn_limit);
    FastVecScale(offset, object->rot_rows[2], vars->bob_height);
    FastVecSub(object->position, object->position, offset);
    vars->bob_height = FastSin(vars->bob_angle) * g_synthenoid_turn_scale;
    FastVecScale(offset, object->rot_rows[2], vars->bob_height);
    FastVecAdd(object->position, object->position, offset);
    moby_wobble(object, &vars->wobble_angle_a, &vars->wobble_angle_b, g_synthenoid_move_param, g_synthenoid_move_param_b, g_synthenoid_move_param_c);
}
