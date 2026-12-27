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
    Moby *debris = CreateMoby(MOBY_CLASS_SHOT_2);

    if (debris != 0) {
        ShotVars *vars;
        float size;

        debris->update_dist = 0xFF;
        debris->draw_dist = 0xFF;
        debris->in_view = 1;
        debris->state = 0;
        debris->light = (long long)robot->light;
        qcopy(debris->position, position);
        vars = debris->pvars;
        qcopy(vars, velocity);
        vars->life_scale = scale;
        vars->owner = robot;
        vars->angle = math_random_angle();
        vars->spin_speed = math_random_float_range(PAL_SPEED(PER_SEC(DEG(720))), PAL_SPEED(DEG(36)));
        vars->unk_20 = 0.15f;
        debris->alpha = 0x80;
        debris->flags |= 0x100;
        debris->scale = math_random_float_range(0.005f, 0.00625f);
        vars->frames = 0;
        debris->flags |= 0x200;
        size = math_random_float_range(2.0f, 4.0f);
        debris->flags |= 0x41;
        part_spawn_ground_effect(debris->position, 3, 0x801060E0, 0, 10, &g_zero_vector_l11, size * 0.3f, size, 0.0f, 0);
        part_spawn_ground_effect(debris->position, 3, -1, 1, -10, &g_zero_vector_l11, size * 0.04f, size * 0.4f, 0.0f, 0);
    }
    return debris;
}
