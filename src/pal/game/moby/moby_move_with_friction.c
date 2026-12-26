#include "common.h"
#include "pvars/spider_bot.h"
#include "structs/moby.h"

extern float g_move_friction_step __attribute__((sda));
extern float math_fabs(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void BuildEightDirectionOffsets(void *);
extern void moby_probe_surface_and_move_pal(void *);
extern void vehicle_align_to_ground_surface_pal(void *);

/* Moves an object along its heading with friction: speeds up toward its limit while driven, slows down otherwise, then re-probes the surface and ground under it. */
void moby_move_with_friction_pal(Moby *object)
{
    float vector[4];
    SpiderBotVars *data = object->pvars;
    float speed = data->speed;
    if (speed != 0.0f && data->can_move) {
        float magnitude;
        float step;
        data->step_length += speed * (0.010000001f);
        magnitude = math_fabs(data->step_length);
        step = g_move_friction_step;
        if (step * (0.020000001f) < magnitude)
            data->step_length = step * data->speed * (0.020000001f);
    } else {
        data->step_length *= 0.85f;
    }
    object->anim_speed = data->step_length * 25.0f;
    if (data->can_move == 0)
        object->anim_speed += data->turn_step * 2.0f;
    vec_scale_to_length(vector, object->rot_rows, data->step_length);
    FastVecAdd(object->position, object->position, vector);
    BuildEightDirectionOffsets(object);
    moby_probe_surface_and_move_pal(object);
    vehicle_align_to_ground_surface_pal(object);
}
