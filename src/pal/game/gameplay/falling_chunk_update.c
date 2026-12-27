#include "common.h"
#include "pal_units.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/ui.h"

#include "pvars/falling_chunk.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"
#include "game/hero.h"

extern float g_falling_chunk_random_range SDATA(D_001B0228);
extern char *part_spawn_drifting_2_pal(void *, void *, int);
extern void hero_check_under_falling_object_pal(void *);
extern void part_emit_spark_burst_pal(void *);
extern void *part_spawn_bubble_pal(void *, void *, float, float);

/* Per-frame update of a falling chunk: it falls and spins, drops dust while it moves, lands on
   the ground or on the hero and bursts into sparks, then fades out and is freed (PAL: 50 Hz rates). */
void falling_chunk_update_pal(Moby *moby)
{
    float previous_pos[4] __attribute__((aligned(16)));
    float hit[4], zero[4], random[4];
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    FallingChunkVars *state = moby->pvars;
    int i;
    float height;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        moby->state=1;
        moby->flags|=8;
        state->age=0;
        state->lock_mode=0;
        state->player=0;
        if (!(int)g_music_state.secondary.handle && g_music_state.queued_secondary_track==-1) {
            g_music_state.queued_volume=moby;
            g_music_state.queued_secondary_track=0xDB8;
        }
    case 1:
        qcopy(previous_pos, moby->position);
        FastVecAdd(moby->position, moby->position, state);
        state->velocity[2]-=0.0044f;
        moby->rot[1]=FastAddRotations(moby->rot[1], state->pitch_speed);
        moby->rot[2]=FastAddRotations(moby->rot[2], state->yaw_speed);
        coll_get_ground_height_at_position(moby->position, hit);
        vec_clear_128(zero);
        for (i=7;i>=0;i--) {
            random[0]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            random[1]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            random[2]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            FastVecAdd(random, random, moby->position);
            part_spawn_drifting_2_pal(random, state, math_random_int_range(20, 40));
        }
        fast_vec_dist(previous_pos, moby->position);
        if (moby_place_at_collision_point_mirror(moby, previous_pos)) {
            hero_check_under_falling_object_pal(moby);
            if (state->lock_mode==2) moby->state=2;
            else {
                if (state->lock_mode) {
                    moby->position[2]+=1;
                    vec_copy(velocity, ((Moby *)moby)->position);
                    part_spawn_ground_impact_effect(velocity);
                    moby->position[2]-=1;
                    SampleSurfaceHeightMap(&moby->position[2], velocity, moby->position[0], moby->position[1], moby->position[2]);
                    if (!state->has_burst) part_emit_spark_burst_pal(moby);
                }
                moby->state=3;
                state->timer=67;
            }
        }
        break;
    case 2:
        qcopy(previous_pos, moby->position);
        FastVecAdd(moby->position, moby->position, state);
        state->velocity[2]-=0.0044f;
        moby->rot[1]=FastAddRotations(moby->rot[1], state->pitch_speed);
        moby->rot[2]=FastAddRotations(moby->rot[2], state->yaw_speed);
        hero_check_under_falling_object_pal(moby);
        if (state->lock_mode==1) {
            PlayMobySound(0, 0, moby);
            moby->state=3;
            state->timer=67;
            moby->position[2]+=1;
            vec_copy(position, ((Moby *)moby)->position);
            part_spawn_ground_impact_effect(position);
            moby->position[2]-=1;
            SampleSurfaceHeightMap(&moby->position[2], velocity, moby->position[0], moby->position[1], moby->position[2]);
            if (!state->has_burst) part_emit_spark_burst_pal(moby);
        }
        break;
    case 3: {
        float low, high, scale;
        qcopy(previous_pos, moby->position);
        FastVecAdd(moby->position, moby->position, state);
        FastVecScale(state, state, 0.8f);
        state->velocity[2]-=0.00352f;
        moby->rot[1]=FastAddRotations(moby->rot[1], state->pitch_speed);
        moby->rot[2]=FastAddRotations(moby->rot[2], state->yaw_speed);
        fast_vec_dist(previous_pos, moby->position);
        state->pitch_speed*=0.8f;
        state->yaw_speed*=0.8f;
        if ((unsigned char)(s8)moby->alpha >= 3)
            (s8)moby->alpha -= 2;
        else
            moby->alpha = 0;
        low = -0.5f;
        high = 0.5f;
        scale = 0.2f;
        moby->position[2]+=1.0f;
        height=coll_get_ground_height_at_position(moby->position, hit);
        moby->position[2]-=1.0f;
        velocity[0]=math_random_float_range(low, high);
        velocity[1]=math_random_float_range(low, high);
        velocity[2]=math_random_float_range(low, 2);
        velocity[3]=0;
        vec_scale_to_length(velocity, velocity, math_random_float_range(PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(8)))*scale);
        part_spawn_bubble_pal(moby->position, velocity, math_random_float_range(0.05f, 0.1f)*210000.0f, height);
        if (fast_dec_word_timer(&state->timer)) moby->state=4;
        break;
    }
    case 4:
        if (!state->age) {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    gfx_register_overlay_draw_callback(moby_do_nothing, moby);
}
