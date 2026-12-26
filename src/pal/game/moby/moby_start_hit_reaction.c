#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int moby_pick_random_matching_pal(void *, int, int *, float *, float *, float *, float *,
                         float *, float *, float *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void gfx_start_color_fade_pal(void *, void *);
extern int g_ground_check_inhibit;
extern float vec_get_vertical_offset(void *, void *, int);
extern void gravity_get_up_direction(void *, void *, int);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_pack_to_word(void *, void *);
extern float FastVecDot(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int moby_steer_toward_nearby(void *, void *, void *, float, float, float);
extern float vec_length_xy(void *);
extern void vec_set_length_xy(void *, void *, float);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);

/* Select a reaction animation and initialize its velocity and timers. */
int moby_start_hit_reaction_pal(Moby *object, char *state, float *vector, int reaction)
{
    float forward[4];
    float projected[4];
    float backward[4];
    int index;
    float horizontal, vertical, duration, delay, value_a, value_b, scale;
    int valid = 1;
    float length;

    duration = *(float *)((u8 *)state + 0x24);
    delay = *(float *)((u8 *)state + 0x28);
    horizontal = *(float *)((u8 *)state + 0x1c);
    vertical = *(float *)((u8 *)state + 0x20);
    scale = *(float *)((u8 *)state + 0x2c);
    switch (reaction) {
    default:
    case 1:
        *(u8 *)((u8 *)state + 7) = 255;
        break;
    case 2:
        *(u8 *)((u8 *)state + 7) = 255;
        if (moby_pick_random_matching_pal(object, 0, &index, &horizontal, &vertical, &duration, &delay, &value_a, &value_b, &scale))
            goto play;
        if (moby_pick_random_matching_pal(object, 1, &index, &horizontal, &vertical, &duration, &delay, &value_a, &value_b, &scale))
            break;
        if (*(u8 *)((u8 *)state + 0x11) != 255) {
            horizontal *= 0.5f;
            vertical *= 0.5f;
            value_a = *(s8 *)((u8 *)state + 0x6c);
            value_b = *(s8 *)((u8 *)state + 0x6d);
            anim_start_blended_pal(object, *(u8 *)((u8 *)state + 0x11), 0, 2);
            break;
        }
        valid = 0;
        break;
    case 3:
        *(u8 *)((u8 *)state + 7) = 255;
        if (moby_pick_random_matching_pal(object, 1, &index, &horizontal, &vertical, &duration, &delay, &value_a, &value_b, &scale))
            goto play;
        if (moby_pick_random_matching_pal(object, 0, &index, &horizontal, &vertical, &duration, &delay, &value_a, &value_b, &scale))
            goto play;
        if (*(u8 *)((u8 *)state + 0x12) != 255) {
            horizontal *= 0.75f;
            vertical *= 0.75f;
            value_a = *(s8 *)((u8 *)state + 0x6e);
            value_b = *(s8 *)((u8 *)state + 0x6f);
            anim_start_blended_pal(object, *(u8 *)((u8 *)state + 0x12), 0, 2);
            break;
        }
        valid = 0;
        break;
    case 6:
        *(u8 *)((u8 *)state + 7) = 255;
        if (moby_pick_random_matching_pal(object, 5, &index, &horizontal, &vertical, &duration, &delay, &value_a, &value_b, &scale)) {
            anim_start_blended_pal(object, index, 0, 2);
        } else {
            valid = 0;
        }
        break;
    case 4:
        *(u8 *)((u8 *)state + 7) = 255;
        *(u16 *)((u8 *)state + 0x38) |= 1;
        object->collision = 0;
        object->flags &= 0xefff;
        if (moby_pick_random_matching_pal(object, 3, &index, &horizontal, &vertical, &duration, &delay, &value_a, &value_b, &scale)) {
play:
            anim_start_blended_pal(object, index, 0, 2);
            break;
        }
        if (*(u8 *)((u8 *)state + 0x16) != 255) {
            value_a = *(s8 *)((u8 *)state + 0x72);
            value_b = *(s8 *)((u8 *)state + 0x73);
            anim_start_blended_pal(object, *(u8 *)((u8 *)state + 0x16), 0, 2);
            break;
        }
        valid = 0;
        break;
    case 5:
        *(u8 *)((u8 *)state + 7) = 255;
        *(u16 *)((u8 *)state + 0x38) |= 2;
        object->collision = 0;
        object->flags &= 0xefff;
        if (moby_pick_random_matching_pal(object, 4, &index, &horizontal, &vertical, &duration, &delay, &value_a, &value_b, &scale)) {
            anim_start_blended_pal(object, index, 0, 2);
        } else if (*(u8 *)((u8 *)state + 0x17) != 255) {
            horizontal *= 1.5f;
            vertical *= 1.5f;
            value_a = *(s8 *)((u8 *)state + 0x72);
            value_b = *(s8 *)((u8 *)state + 0x73);
            anim_start_blended_pal(object, *(u8 *)((u8 *)state + 0x17), 0, 2);
        } else {
            valid = 0;
        }
        *(float *)((u8 *)state + 0x90) = 0.12566373f;
        *(float *)((u8 *)state + 0x94) = 0.5026549f;
        break;
    }
    gfx_start_color_fade_pal(object, state);
    if (reaction == 1)
        return 0;
    if (valid) {
        if (g_ground_check_inhibit) {
            length = vec_get_vertical_offset(object, vector, 0);
            if (length < 1.0f)
                length = 1.0f;
            gravity_get_up_direction(object->position, forward, 0);
            vec_scale_to_length(backward, vector, -1.0f);
            vec_pack_to_word(backward, state + 0x64);
            {
                float dot = FastVecDot(forward, vector);
                vec_scale_to_length(projected, forward, dot);
            }
            FastVecSub(vector, vector, projected);
            if (FastVecLength(vector) < 1.0f)
                vec_scale_to_length(vector, vector, 1.0f);
            FastVecScale(state + 0x80, vector, horizontal);
            vec_scale_to_length(projected, forward, -vertical * length);
            FastVecAdd(state + 0x80, state + 0x80, projected);
        } else {
            moby_steer_toward_nearby(object, vector, vector, 5.0f, 0.7853982448577881f, 4.0f);
            if (vec_length_xy(vector) < 1.0f)
                vec_set_length_xy(vector, vector, 1.0f);
            if (vector[2] < 1.0f)
                vector[2] = 1.0f;
            *(float *)((u8 *)state + 0x80) = vector[0] * horizontal;
            *(float *)((u8 *)state + 0x84) = vector[1] * horizontal;
            *(float *)((u8 *)state + 0x88) = vector[2] * vertical;
            *(float *)((u8 *)state + 0x64) = FastAddRotations(fast_arc_tan(vector[0], vector[1]), 3.14159f);
        }
        if (*(u8 *)((u8 *)state + 0x76) && reaction < 4) {
            *(float *)((u8 *)state + 0x4c) = 0.0f;
            *(float *)((u8 *)state + 0x50) = 0.0f;
            *(float *)((u8 *)state + 0x54) = -1.0f;
            *(float *)((u8 *)state + 0x60) = -1.0f;
        } else {
            *(float *)((u8 *)state + 0x54) = value_a;
            *(float *)((u8 *)state + 0x60) = value_b;
            *(float *)((u8 *)state + 0x4c) = duration;
            *(float *)((u8 *)state + 0x50) = delay;
            *(float *)((u8 *)state + 0x2c) = scale;
        }
        return 1;
    }
    return 0;
}
