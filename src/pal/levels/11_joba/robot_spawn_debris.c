#include "common.h"
#include "pal_units.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/shot.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void *part_spawn_ground_effect(void *, unsigned int, int, unsigned int, int, char *, float, float, float, int);
extern Vec4 g_zero_vector_l11 __attribute__((sda));

/* Spawns a spinning debris moby from a robot at a position, with a ground dust effect; returns it. */
char *robot_spawn_debris_pal(Moby *robot, VecQuad *velocity, VecQuad *position, float scale)
{
    Moby *projectile = CreateMoby(MOBY_CLASS_SHOT_2);

    if (projectile != 0) {
        ShotVars *vars;
        float size;

        projectile->update_dist = 0xFF;
        projectile->draw_dist = 0xFF;
        projectile->in_view = 1;
        projectile->state = 0;
        projectile->light = (long long)robot->light;
        qcopy(projectile->position, position);
        vars = projectile->pvars;
        qcopy(vars, velocity);
        vars->life_scale = scale;
        vars->owner = robot;
        vars->angle = math_random_angle();
        vars->spin_speed = math_random_float_range(PAL_SPEED(PER_SEC(DEG(720))), PAL_SPEED(DEG(36)));
        vars->unk_20 = 0.15f;
        projectile->alpha = 0x80;
        projectile->flags |= MOBY_OWN_MATRIX;
        projectile->scale = math_random_float_range(0.005f, 0.00625f);
        vars->frames = 0;
        projectile->flags |= MOBY_BLENDS_ADD;
        size = math_random_float_range(2.0f, 4.0f);
        projectile->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        part_spawn_ground_effect(projectile->position, 3, 0x801060E0, 0, 10, &g_zero_vector_l11, size * 0.3f, size, 0.0f, 0);
        part_spawn_ground_effect(projectile->position, 3, -1, 1, -10, &g_zero_vector_l11, size * 0.04f, size * 0.4f, 0.0f, 0);
    }
    return projectile;
}
