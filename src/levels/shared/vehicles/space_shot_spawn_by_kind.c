#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/space_shot.h"
extern float g_projectile_speed_normal __attribute__((sda));
extern float g_projectile_speed_alt __attribute__((sda));
extern float g_projectile_range_normal __attribute__((sda));
extern float g_projectile_range_alt __attribute__((sda));
extern float g_projectile_scale_a __attribute__((sda));
extern float g_projectile_scale_b __attribute__((sda));

/* Creates a shot at a position flying in a direction with a speed and lifetime based on its
   kind. */
unsigned char *space_shot_spawn_by_kind(void *position, void *direction, int value, Moby *owner, int kind)
{
    Moby *object;
    SpaceShotVars *state;
    float speed;
    float duration;
    float distance;
    float scale;
    if (kind)
        object = CreateMoby(0x1161);
    else
        object = CreateMoby(0x974);
    if (object != 0) {
        state = object->pvars;
        object->update_dist = 255;
        object->draw_dist = 511;
        object->in_view = 1;
        object->state = 1;
        speed = (kind ? g_projectile_speed_alt : g_projectile_speed_normal) * PER_SEC(1);
        state->is_large = kind;
        duration = (kind ? g_projectile_range_alt : g_projectile_range_normal) / speed;
        state->timer = FloatToInt(duration);
        state->step = 1.0f / duration;
        state->target = value;
        state->owner = owner;
        *(int *)(&state->turn_velocity) = 0;
        if (kind)
            object->scale *= g_projectile_scale_b;
        else
            object->scale *= g_projectile_scale_a;
        object->flags |= MOBY_OWN_MATRIX;
        qcopy(object->position, position);
        vec_scale_to_length(state, direction, speed);
        vec_scale_to_length(object->rot_rows, state, 1.0f);
        FastVecCross(object->rot_rows[1], object->rot_rows, owner->rot_rows[2]);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
    }
    return object;
}
