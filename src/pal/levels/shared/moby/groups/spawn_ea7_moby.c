#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float vec_length_xy(char *);
extern float math_random_angle(void);
extern void math_apply_axis_rotation_to_quat(char *, char *, char *, float);
extern void euler_rotation_basis(char *, char *);
extern float math_random_float_range(float, float);
extern void *part_spawn_ground_effect(void *, int, int, float, int, int, int, float, float, int);
extern int PlayMobySound(int, int, char *);
extern float g_effect_object_scale __attribute__((sda));
extern int g_sign_sparkle_color_a __attribute__((sda));
extern int g_sign_sparkle_color_b __attribute__((sda));
extern char g_default_l13_effect_vector[] __attribute__((sda));

/* Spawns a sparkle moby (class 0xEA7) at a position, facing along a direction, with random
 * spin and two ground sparkle effects (PAL). */
char *SpawnEA7Moby_pal(char *owner, char *direction, char *position, int unused, float param)
{
    float angle, scale;
    char *p = position;
    char *q = owner;
    Moby *entity = CreateMoby(0xEA7);

    if (entity != 0) {
        entity->update_dist = 0xFF;
        entity->draw_dist = 0xFF;
        entity->in_view = 1;
        entity->state = 0;
        entity->light = *(long long *)(q + 0x38);
        *(VecQuad *)entity->position = *(VecQuad *)p;
        p = entity->pvars;
        *(VecQuad *)p = *(VecQuad *)direction;
        *(char **)(p + 0x10) = q;
        *(float *)(p + 0x14) = param;
        *(float *)(p + 0x20) = 0.1500000059604645f;
        entity->flags |= 0x208;

        entity->rot[2] =
            FastAddRotations(fast_arc_tan(*(float *)(direction + 0), *(float *)(direction + 4)), 1.5707964906692505f);
        entity->rot[0] = -fast_arc_tan(vec_length_xy(direction), *(float *)(direction + 8));
        angle = math_random_angle();

        q = ((char *)entity->rot_rows);
        math_apply_axis_rotation_to_quat(entity->rot_rows[2], entity->rot_rows[2], entity->rot_rows[1], angle);
        math_apply_axis_rotation_to_quat(q, q, entity->rot_rows[1], angle);
        euler_rotation_basis(q, entity->rot);

        entity->alpha = 0x80;
        entity->flags |= 0x100;
        entity->scale = g_effect_object_scale;
        *(int *)(p + 0x24) = 0;
        scale = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(entity->position, 0xC, g_sign_sparkle_color_a, scale * 0.30000001192092896f, 0, 0xA,
                    (int)g_default_l13_effect_vector, scale, 0.0f, 0);
        part_spawn_ground_effect(entity->position, 0xC, g_sign_sparkle_color_b, scale * 0.03999999910593033f, 1, -0xA,
                    (int)g_default_l13_effect_vector, scale * 0.4000000059604645f, 0.0f, 0);
        PlayMobySound(0, 0, entity);
    }
    return entity;
}
