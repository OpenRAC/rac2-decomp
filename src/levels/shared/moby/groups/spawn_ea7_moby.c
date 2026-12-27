#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "pvars/flying_projectile.h"


/* The EE passes the seven integer and three float arguments in separate banks. */
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, int, float, int);

extern float g_effect_object_scale __attribute__((sda));
extern int g_sign_sparkle_color_a __attribute__((sda));
extern int g_sign_sparkle_color_b __attribute__((sda));
extern Vec4 g_zero_vector_l13 __attribute__((sda));

/* Creates a projectile moby of class 3751 at the given position, aimed along the given direction, and starts its launch effects. */
char *SpawnEA7Moby(char *owner, float *direction, char *position, int unused, float speed)
{
    float angle, scale;
    FlyingProjectileVars *p = position;
    Moby *q = owner;
    Moby *entity = CreateMoby(MOBY_CLASS_FLYING_PROJECTILE);

    if (entity != 0) {
        entity->update_dist = 0xFF;
        entity->draw_dist = 0xFF;
        entity->in_view = 1;
        entity->state = 0;
        entity->light = q->light;
        vec_copy(entity->position, p);
        p = entity->pvars;
        vec_copy(p, direction);
        p->owner = q;
        p->damage = speed;
        *(float *)(&p->pad_18[8]) = 0.15f;
        ((Moby *)entity)->flags |= 0x208;

        entity->rot[2] =
            FastAddRotations(fast_arc_tan(direction[0], direction[1]), DEG(90));
        entity->rot[0] = -fast_arc_tan(vec_length_xy(direction), direction[2]);
        angle = math_random_angle();

        q = entity->rot_rows;
        math_apply_axis_rotation_to_quat(entity->rot_rows[2], entity->rot_rows[2], entity->rot_rows[1], angle);
        math_apply_axis_rotation_to_quat(q, q, entity->rot_rows[1], angle);
        euler_rotation_basis(q, entity->rot);

        ((Moby *)entity)->alpha = 0x80;
        ((Moby *)entity)->flags |= 0x100;
        ((Moby *)entity)->scale = g_effect_object_scale;
        p->frames = 0;
        scale = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(entity->position, 0xF, scale * 0.3f, scale, g_sign_sparkle_color_a, 0, 0xA, (int)&g_zero_vector_l13, 0.0f, 0);
        part_spawn_ground_effect(entity->position, 0xF, scale * 0.04f, scale * 0.4f, g_sign_sparkle_color_b, 1, -0xA, (int)&g_zero_vector_l13, 0.0f, 0);
        PlayMobySound(0, 0, entity);
    }
    return entity;
}
