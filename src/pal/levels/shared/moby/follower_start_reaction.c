#include "common.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/moby_blocks.h"
extern int moby_pick_random_matching_pal(void *, int, int *, float *, float *, float *, float *,
                         float *, float *, float *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void gfx_start_color_fade_pal(void *, void *);
extern int g_spherical_world;
extern int moby_steer_toward_nearby(void *, void *, void *, float, float, float);

/* Select anim_a reaction animation and initialize its velocity and timers. */
int follower_start_reaction_pal(Moby *object, HitReaction *state, float *vector, int reaction)
{
    float forward[4];
    float projected[4];
    float backward[4];
    int index;
    float horizontal, vertical, duration, delay, anim_a, anim_b, scale;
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
        if (moby_pick_random_matching_pal(object, 0, &index, &horizontal, &vertical, &duration, &delay, &anim_a, &anim_b, &scale))
            goto play;
        if (moby_pick_random_matching_pal(object, 1, &index, &horizontal, &vertical, &duration, &delay, &anim_a, &anim_b, &scale))
            break;
        if (state->small_anim != 255) {
            horizontal *= 0.5f;
            vertical *= 0.5f;
            anim_a = state->small_top_time;
            anim_b = state->small_land_time;
            anim_start_blended_pal(object, state->small_anim, 0, 2);
            break;
        }
        valid = 0;
        break;
    case 3:
        state->fade.color[0] = 255;
        if (moby_pick_random_matching_pal(object, 1, &index, &horizontal, &vertical, &duration, &delay, &anim_a, &anim_b, &scale))
            goto play;
        if (moby_pick_random_matching_pal(object, 0, &index, &horizontal, &vertical, &duration, &delay, &anim_a, &anim_b, &scale))
            goto play;
        if (state->big_anim != 255) {
            horizontal *= 0.75f;
            vertical *= 0.75f;
            anim_a = state->big_top_time;
            anim_b = state->big_land_time;
            anim_start_blended_pal(object, state->big_anim, 0, 2);
            break;
        }
        valid = 0;
        break;
    case 6:
        state->fade.color[0] = 255;
        if (moby_pick_random_matching_pal(object, 5, &index, &horizontal, &vertical, &duration, &delay, &anim_a, &anim_b, &scale)) {
            anim_start_blended_pal(object, index, 0, 2);
        } else {
            valid = 0;
        }
        break;
    case 4:
        state->fade.color[0] = 255;
        state->flags |= 1;
        object->collision = 0;
        object->flags &= ~MOBY_IS_TARGET;
        if (moby_pick_random_matching_pal(object, 3, &index, &horizontal, &vertical, &duration, &delay, &anim_a, &anim_b, &scale)) {
play:
            anim_start_blended_pal(object, index, 0, 2);
            break;
        }
        if (state->death_anim != 255) {
            anim_a = state->death_top_time;
            anim_b = state->death_land_time;
            anim_start_blended_pal(object, state->death_anim, 0, 2);
            break;
        }
        valid = 0;
        break;
    case 5:
        state->fade.color[0] = 255;
        state->flags |= 2;
        object->collision = 0;
        object->flags &= ~MOBY_IS_TARGET;
        if (moby_pick_random_matching_pal(object, 4, &index, &horizontal, &vertical, &duration, &delay, &anim_a, &anim_b, &scale)) {
            anim_start_blended_pal(object, index, 0, 2);
        } else if (state->tumble_anim != 255) {
            horizontal *= 1.5f;
            vertical *= 1.5f;
            anim_a = state->death_top_time;
            anim_b = state->death_land_time;
            anim_start_blended_pal(object, state->tumble_anim, 0, 2);
        } else {
            valid = 0;
        }
        state->spin[0] = 0.12566373f;
        state->spin[1] = 0.5026549f;
        break;
    }
    gfx_start_color_fade_pal(object, state);
    if (reaction == 1)
        return 0;
    if (valid) {
        if (g_spherical_world) {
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
            moby_steer_toward_nearby(object, vector, vector, 5.0f, 0.78539824f, 4.0f);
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
            state->top_anim_time = anim_a;
            state->land_anim_time = anim_b;
            state->gravity_now = duration;
            state->fall_gravity_now = delay;
            state->drag = scale;
        }
        return 1;
    }
    return 0;
}
