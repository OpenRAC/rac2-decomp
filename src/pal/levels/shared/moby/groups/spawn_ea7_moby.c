#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/flying_projectile.h"
extern void *part_spawn_ground_effect(void *, int, int, float, int, int, int, float, float, int);
extern float g_effect_object_scale __attribute__((sda));
extern int g_sign_sparkle_color_a __attribute__((sda));
extern int g_sign_sparkle_color_b __attribute__((sda));
extern Vec4 g_zero_vector_l13 __attribute__((sda));

/* Spawns a sparkle moby (class 0xEA7) at a position, facing along a direction, with random
 * spin and two ground sparkle effects (PAL). */
char *SpawnEA7Moby_pal(char *owner, char *direction, char *position, int unused, float param)
{
    float angle, scale;
    FlyingProjectileVars *p = position;
    char *q = owner;
    Moby *entity = CreateMoby(MOBY_CLASS_FLYING_PROJECTILE);

    if (entity != 0) {
        entity->update_dist = 0xFF;
        entity->draw_dist = 0xFF;
        entity->in_view = 1;
        entity->state = 0;
        entity->light = *(long long *)(q + 0x38);
        vec_copy(entity->position, p);
        p = entity->pvars;
        vec_copy(p, direction);
        p->owner = q;
        p->damage = param;
        *(float *)(&p->pad_18[8]) = 0.15f;
        entity->flags |= 0x208;

        entity->rot[2] =
            FastAddRotations(fast_arc_tan(*(float *)direction, *(float *)(direction + 4)), DEG(90));
        entity->rot[0] = -fast_arc_tan(vec_length_xy(direction), *(float *)(direction + 8));
        angle = math_random_angle();

        q = ((char *)entity->rot_rows);
        math_apply_axis_rotation_to_quat(entity->rot_rows[2], entity->rot_rows[2], entity->rot_rows[1], angle);
        math_apply_axis_rotation_to_quat(q, q, entity->rot_rows[1], angle);
        euler_rotation_basis(q, entity->rot);

        entity->alpha = 0x80;
        entity->flags |= 0x100;
        entity->scale = g_effect_object_scale;
        p->frames = 0;
        scale = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(entity->position, 0xC, g_sign_sparkle_color_a, scale * 0.3f, 0, 0xA,
                    (int)&g_zero_vector_l13, scale, 0.0f, 0);
        part_spawn_ground_effect(entity->position, 0xC, g_sign_sparkle_color_b, scale * 0.04f, 1, -0xA,
                    (int)&g_zero_vector_l13, scale * 0.4f, 0.0f, 0);
        PlayMobySound(0, 0, entity);
    }
    return entity;
}
