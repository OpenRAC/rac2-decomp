#include "common.h"
#include "pvars/yeedil_projectile.h"
#include "structs/moby.h"
#include "pvars/yeedil_turret.h"

extern float g_yeedil_projectile_radius __attribute__((sda));
extern void moby_init_child_from_parent(u8 *, u8 *);
extern float math_random_angle(void);
extern void euler_rotation_basis(void *, void *);
extern float math_random_float_range(float a, float b);
/* func_L20_0044A838 is defined in L20_0044A838-g8.c. */

/* func_L20_00449BB0 is defined in L20_00449BB0-g8.c. */


/* Creates a new projectile (moby class 4846) at a position, with a direction, speed and lifetime, and returns it. */
char *yeedil_projectile_spawn_pal(char *parent, char *position, char *direction, float speed, int lifetime,
                        float extra_value) {
    Moby *projectile;
    YeedilProjectileVars *state;

    projectile = CreateMoby(0x12EE);
    if (projectile != 0) {
        moby_init_child_from_parent((u8 *)projectile, (u8 *)parent);
        qcopy(projectile->position, position);
        projectile->rot[0] = math_random_angle();
        projectile->rot[1] = math_random_angle();
        euler_rotation_basis(projectile->rot_rows, projectile->rot);
        projectile->state = 1;
        projectile->flags |= 0x100;
        projectile->scale =
            *(float *)(((char *)projectile->pclass) + 0x24) * g_yeedil_projectile_radius;
        state = projectile->pvars;
        qcopy(state, direction);
        state->unk_14 = speed * 0.019867549f;
        state->lifetime = lifetime;
        state->unk_1C = extra_value;
        state->timer = 0x32;
        state->unk_10 = math_random_float_range(10.0f, 20.0f) * 0.00040000002f;
    }
    return projectile;
}

extern float g_turret_small_turn_step __attribute__((sda));
extern float g_turret_turn_step __attribute__((sda));
extern float fast_arc_tan(float, float);
extern float math_approach_target_with_direction_mode(char *a, char *b, int c, float d, float e, float f,
                            float g);
extern float ApproachValue(float *, float, float);

/* Turns the turret to face its target and eases its yaw and pitch toward the aimed angles. */
void turret_turn_toward_target_pal(Moby *moby) {
    YeedilTurretVars *state = moby->pvars;
    char *p = &moby->rot[2];
    float a = state->aim.position[0] - moby->position[0];
    float b = state->aim.position[1] - moby->position[1];
    float c = g_turret_small_turn_step * 6.981318e-06f;
    float d = g_turret_turn_step * 0.0003490659f;
    float r;

    r = fast_arc_tan(a, b);
    math_approach_target_with_direction_mode(p, (char *)state + 0x1A4, 0, r, c, c, d);
    d = d * 4.0f;
    ApproachValue(moby->rot, state->yaw, d);
    state->yaw = 0.0f;
    ApproachValue(&moby->rot[1], state->pitch, d);
    state->pitch = 0.0f;
}
