#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"

/* Partial views of the reaction state and its owning object. */

extern int moby_pick_random_matching(void *, int, int *, float *, float *, float *, float *,
                         float *, float *, float *);
extern void anim_start_blended(void *, int, int, int);
extern void gfx_start_color_fade(void *, void *);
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
int ApplyObjectReaction(Moby *object, HitReaction *state, float *vector, int reaction)
{
    float forward[4];
    float projected[4];
    float backward[4];
    int index;
    float horizontal, vertical, duration, delay, a, b, scale;
    int valid = 1;
    float length;

    duration = state->gravity;
    delay = state->fall_gravity;
    horizontal = state->speed;
    vertical = state->rise_speed;
    scale = state->drag;
    switch (reaction) {
    default:
    case 1:
        state->fade.color[0] = 255;
        break;
    case 2:
        state->fade.color[0] = 255;
        if (moby_pick_random_matching(object, 0, &index, &horizontal, &vertical, &duration, &delay, &a, &b, &scale))
            goto play;
        if (moby_pick_random_matching(object, 1, &index, &horizontal, &vertical, &duration, &delay, &a, &b, &scale))
            break;
        if (state->small_anim != 255) {
            horizontal *= 0.5f;
            vertical *= 0.5f;
            a = state->small_top_time;
            b = state->small_land_time;
            anim_start_blended(object, state->small_anim, 0, 3);
            break;
        }
        valid = 0;
        break;
    case 3:
        state->fade.color[0] = 255;
        if (moby_pick_random_matching(object, 1, &index, &horizontal, &vertical, &duration, &delay, &a, &b, &scale))
            goto play;
        if (moby_pick_random_matching(object, 0, &index, &horizontal, &vertical, &duration, &delay, &a, &b, &scale))
            goto play;
        if (state->big_anim != 255) {
            horizontal *= 0.75f;
            vertical *= 0.75f;
            a = state->big_top_time;
            b = state->big_land_time;
            anim_start_blended(object, state->big_anim, 0, 3);
            break;
        }
        valid = 0;
        break;
    case 6:
        state->fade.color[0] = 255;
        if (moby_pick_random_matching(object, 5, &index, &horizontal, &vertical, &duration, &delay, &a, &b, &scale)) {
            anim_start_blended(object, index, 0, 3);
        } else {
            valid = 0;
        }
        break;
    case 4:
        state->fade.color[0] = 255;
        state->flags |= 1;
        object->collision = 0;
        object->flags &= ~MOBY_IS_TARGET;
        if (moby_pick_random_matching(object, 3, &index, &horizontal, &vertical, &duration, &delay, &a, &b, &scale)) {
play:
            anim_start_blended(object, index, 0, 3);
            break;
        }
        if (state->death_anim != 255) {
            a = state->death_top_time;
            b = state->death_land_time;
            anim_start_blended(object, state->death_anim, 0, 3);
            break;
        }
        valid = 0;
        break;
    case 5:
        state->fade.color[0] = 255;
        state->flags |= 2;
        object->collision = 0;
        object->flags &= ~MOBY_IS_TARGET;
        if (moby_pick_random_matching(object, 4, &index, &horizontal, &vertical, &duration, &delay, &a, &b, &scale)) {
            anim_start_blended(object, index, 0, 3);
        } else if (state->tumble_anim != 255) {
            horizontal *= 1.5f;
            vertical *= 1.5f;
            a = state->death_top_time;
            b = state->death_land_time;
            anim_start_blended(object, state->tumble_anim, 0, 3);
        } else {
            valid = 0;
        }
        state->spin[0] = 0.104719773f;
        state->spin[1] = 0.418879092f;
        break;
    }
    gfx_start_color_fade(object, state);
    if (reaction == 1)
        return 0;
    if (valid) {
        if (g_ground_check_inhibit) {
            length = vec_get_vertical_offset(object, vector, 0);
            if (length < 1.0f)
                length = 1.0f;
            gravity_get_up_direction(object->position, forward, 0);
            vec_scale_to_length(backward, vector, -1.0f);
            vec_pack_to_word(backward, &state->yaw);
            {
                float dot = FastVecDot(forward, vector);
                vec_scale_to_length(projected, forward, dot);
            }
            FastVecSub(vector, vector, projected);
            if (FastVecLength(vector) < 1.0f)
                vec_scale_to_length(vector, vector, 1.0f);
            FastVecScale(state->velocity, vector, horizontal);
            vec_scale_to_length(projected, forward, -vertical * length);
            FastVecAdd(state->velocity, state->velocity, projected);
        } else {
            moby_steer_toward_nearby(object, vector, vector, 5.0f, 0.7853982448577881f, 4.0f);
            if (vec_length_xy(vector) < 1.0f)
                vec_set_length_xy(vector, vector, 1.0f);
            if (vector[2] < 1.0f)
                vector[2] = 1.0f;
            state->velocity[0] = vector[0] * horizontal;
            state->velocity[1] = vector[1] * horizontal;
            state->velocity[2] = vector[2] * vertical;
            state->yaw = FastAddRotations(fast_arc_tan(vector[0], vector[1]), 3.14159f);
        }
        if (state->no_motion && reaction < 4) {
            state->gravity_now = 0.0f;
            state->fall_gravity_now = 0.0f;
            state->top_anim_time = -1.0f;
            state->land_anim_time = -1.0f;
        } else {
            state->top_anim_time = a;
            state->land_anim_time = b;
            state->gravity_now = duration;
            state->fall_gravity_now = delay;
            state->drag = scale;
        }
        return 1;
    }
    return 0;
}
