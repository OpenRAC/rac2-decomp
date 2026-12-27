#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "pvars/patrol_shooter.h"
#include "structs/moby.h"

extern CameraSystem g_camera_l06;
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Throws a burst of colored particles away from the hero's side of the given position (PAL: 50 Hz timings). */
void part_spawn_colored_burst_pal(float *pos, int count) {
    float velocity[4], origin[4], direction[4], axis[4], offset[4];
    float size, angle;
    int i;
    int sign;
    Particle *particle;
    FastVecSub(direction, g_camera_l06.pos, pos);
    vec_scale_to_length(offset, direction, 0.3f);
    direction[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (!sign) sign--;
        angle = math_random_float_range(-DEG(60), DEG(60));
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length(velocity, velocity, math_random_float_range(0.05f, 3.0f) * PAL_SPEED(PER_SEC(1)));
        velocity[2] = math_random_float_range(1.0f, 5.0f) * PAL_SPEED(PER_SEC(1));
        FastVecAdd(origin, pos, offset);
        pos[0] += math_random_signed_float_range(0, 0.15f);
        pos[1] += math_random_signed_float_range(0, 0.15f);
        pos[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(origin, 17, size * 0.1f, size, 0x7F801010, 0, sign, velocity, 0, PAL_ACCEL(0.002f));
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
        particle = part_spawn_ground_effect(origin, 17, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, PAL_ACCEL(0.002f));
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
    }
}

extern void anim_start_blended_pal(char *, int, int, int);

/* Picks the actor's next walking or idle animation after it reaches a goal or finishes a turn (PAL: 50 Hz timings). */
void actor_choose_idle_anim_pal(Moby *moby)
{
    PatrolShooterVars *vars = moby->pvars;

    if (vars->is_firing == 1) {
        if (vars->path == -1) {
            if (fast_dec_word_timer(&vars->alert_timer)) {
                moby_set_state(moby, PATROL_SHOOTER_LANDS, PATROL_SHOOTER_FIGHTS);
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 17);
                }
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            }
        } else {
            moby_set_state(moby, PATROL_SHOOTER_FOLLOWS_PATH, PATROL_SHOOTER_FIGHTS);
            if (moby->next_seq != 0x12) {
                anim_start_blended_pal(moby, 0x12, 0, 17);
            }
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
    } else if (vars->is_alert != 0 && fast_dec_word_timer(&vars->alert_timer)) {
        vars->is_alert = 0;
        moby_set_state(moby, PATROL_SHOOTER_LANDS, PATROL_SHOOTER_FIGHTS);
        if (!math_random_int_below(2)) {
            if (moby->next_seq != 0x11) {
                anim_start_blended_pal(moby, 0x11, 0, 17);
            }
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        } else {
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 17);
            }
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
    } else if (vars->is_alert == 0 && fast_dec_word_timer(&vars->alert_timer)) {
        moby_set_state(moby, PATROL_SHOOTER_NOTICES, PATROL_SHOOTER_FIGHTS);
        if (moby->next_seq != 0x12) {
            anim_start_blended_pal(moby, 0x12, 0, 17);
        }
        vars->info.look_range = FloatToInt(20.0f);
        vars->info.look_height = FloatToInt(24.0f);
    }
}
