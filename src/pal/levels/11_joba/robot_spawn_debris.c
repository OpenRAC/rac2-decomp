#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float math_random_float_range(float a, float b);
extern float math_random_angle(void);
extern void *part_spawn_ground_effect(void *, unsigned int, int, unsigned int, int, char *, float, float, float, int);
extern char g_identity_l11_matrix[] __attribute__((sda));

/* func_L11_0044C850 is defined in L11_004465F8-aim-0044C850-g8.c. */

/* Spawns a spinning debris moby from a robot at a position, with a ground dust effect; returns it. */
char *robot_spawn_debris_pal(char *robot, VecQuad *velocity, VecQuad *position, float scale)
{
    Moby *debris = CreateMoby(0xDD9);

    if (debris != 0) {
        char *vars;
        float size;

        debris->update_dist = 0xFF;
        debris->draw_dist = 0xFF;
        debris->in_view = 1;
        debris->state = 0;
        debris->light = *(long long *)(robot + 0x38);
        qcopy(debris->position, position);
        vars = debris->pvars;
        qcopy(vars, velocity);
        *(float *)(vars + 0x14) = scale;
        *(char **)(vars + 0x10) = robot;
        *(float *)(vars + 0x18) = math_random_angle();
        *(float *)(vars + 0x1C) = math_random_float_range(0.25132746f, 0.75398237f);
        *(float *)(vars + 0x20) = 0.15f;
        debris->alpha = 0x80;
        debris->flags |= 0x100;
        debris->scale = math_random_float_range(0.005f, 0.00625f);
        *(int *)(vars + 0x24) = 0;
        debris->flags |= 0x200;
        size = math_random_float_range(2.0f, 4.0f);
        debris->flags |= 0x41;
        part_spawn_ground_effect(debris->position, 3, 0x801060E0, 0, 10, g_identity_l11_matrix, size * 0.3f, size, 0.0f, 0);
        part_spawn_ground_effect(debris->position, 3, -1, 1, -10, g_identity_l11_matrix, size * 0.04f, size * 0.4f, 0.0f, 0);
    }
    return debris;
}

