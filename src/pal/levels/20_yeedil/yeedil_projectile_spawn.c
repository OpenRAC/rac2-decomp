#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "pvars/yeedil_projectile.h"
#include "structs/moby.h"
#include "pvars/yeedil_turret.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

extern float g_yeedil_projectile_radius __attribute__((sda));

/* Creates a new projectile (moby class 4846) at a position, with a direction, speed and lifetime, and returns it. */
char *yeedil_projectile_spawn_pal(char *source, char *position, char *direction, float speed, int lifetime,
                        float extra_value) {
    Moby *projectile;
    YeedilProjectileVars *state;

    projectile = CreateMoby(MOBY_CLASS_YEEDIL_PROJECTILE);
    if (projectile != 0) {
        moby_init_child_from_parent(projectile, source);
        qcopy(projectile->position, position);
        projectile->rot[0] = math_random_angle();
        projectile->rot[1] = math_random_angle();
        euler_rotation_basis(projectile->rot_rows, projectile->rot);
        projectile->state = 1;
        projectile->flags |= MOBY_OWN_MATRIX;
        projectile->scale =
            projectile->pclass->scale * g_yeedil_projectile_radius;
        state = projectile->pvars;
        qcopy(state, direction);
        state->spin = speed * 0.019867549f;
        state->lifetime = lifetime;
        state->unk_1C = extra_value;
        state->timer = 0x32;
        state->gravity = math_random_float_range(10.0f, 20.0f) * PAL_ACCEL(PER_SEC_SQ(1));
    }
    return projectile;
}

extern float g_turret_small_turn_step __attribute__((sda));
extern float g_turret_turn_step __attribute__((sda));
extern float math_approach_target_with_direction_mode(char *a, char *b, int c, float d, float e, float f,
                            float g);

/* Turns the turret to face its target and eases its yaw and pitch toward the aimed angles. */
void turret_turn_toward_target_pal(Moby *moby) {
    YeedilTurretVars *state = moby->pvars;
    char *angles = &moby->rot[2];
    float delta_x = state->aim.position[0] - moby->position[0];
    float delta_y = state->aim.position[1] - moby->position[1];
    float c = g_turret_small_turn_step * PAL_ACCEL(DEG_PER_SEC_SQ(1));
    float turn_step = g_turret_turn_step * PAL_SPEED(DEG_PER_SEC(1));
    float r;

    r = fast_arc_tan(delta_x, delta_y);
    math_approach_target_with_direction_mode(angles, &state->turn_velocity, 0, r, c, c, turn_step);
    turn_step = turn_step * 4.0f;
    ApproachValue(moby->rot, state->yaw, turn_step);
    state->yaw = 0.0f;
    ApproachValue(&moby->rot[1], state->pitch, turn_step);
    state->pitch = 0.0f;
}
