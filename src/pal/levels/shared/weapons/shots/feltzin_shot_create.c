#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int FloatToInt(float value);
extern void vec_scale_to_length(void *out, void *in, float scale);
extern void FastVecCross(void *out, void *a, void *b);
extern float g_projectile_speed_normal __attribute__((sda));
extern float g_projectile_speed_alt __attribute__((sda));
extern float g_projectile_range_normal __attribute__((sda));
extern float g_projectile_range_alt __attribute__((sda));
extern float g_projectile_scale_a __attribute__((sda));
extern float g_projectile_scale_b __attribute__((sda));

/* Creates a shot at a position flying in a direction, with a speed and lifetime based on its kind (PAL: 50 Hz speed). */
unsigned char *feltzin_shot_create_pal(void *position, void *direction, int value, char *owner, int kind)
{
    Moby *object;
    char *state;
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
        speed = (kind ? g_projectile_speed_alt : g_projectile_speed_normal) * 0.020000001f;
        *(int *)(state + 0x24) = kind;
        duration = (kind ? g_projectile_range_alt : g_projectile_range_normal) / speed;
        *(int *)(state + 0x18) = FloatToInt(duration);
        *(float *)(state + 0x1C) = 1.0f / duration;
        *(int *)(state + 0x10) = value;
        *(char **)(state + 0x20) = owner;
        *(int *)(state + 0x14) = 0;
        if (kind)
            object->scale *= g_projectile_scale_b;
        else
            object->scale *= g_projectile_scale_a;
        object->flags |= MOBY_OWN_MATRIX;
        qcopy(object->position, position);
        vec_scale_to_length(state, direction, speed);
        vec_scale_to_length(object->rot_rows, state, 1.0f);
        FastVecCross(object->rot_rows[1], object->rot_rows, owner + 0xE0);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
    }
    return object;
}
