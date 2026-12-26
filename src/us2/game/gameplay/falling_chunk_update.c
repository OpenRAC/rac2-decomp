#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FallingChunkVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x18];
    /* 0x34 */ s32 timer;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
} FallingChunkVars;

typedef int EffectVector __attribute__((mode(TI)));
typedef struct { char pad[0x10]; EffectVector position; } EffectObject;
typedef struct { char pad[0x24]; int kind; char *object; char pad2[0x3C]; int active; } EffectWorld;
extern EffectWorld g_music_state;
extern float g_falling_chunk_random_range SDATA(D_001B0228);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(float *, float *, float);
extern float FastAddRotations(float, float);
extern float coll_get_ground_height_at_position(void *, void *);
extern void vec_clear_128(void *);
extern float math_random_signed_float_range(float, float);
extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);
extern char *part_spawn_drifting_2(void *, void *, int);
extern float fast_vec_dist(void *, void *);
extern int moby_place_at_collision_point_mirror(void *, void *);
extern void hero_check_under_falling_object_us2(void *);
extern void part_spawn_ground_impact_effect(void *);
extern int SampleSurfaceHeightMap(void *, void *, float, float, float);
extern void part_emit_spark_burst(void *);
extern int PlayMobySound(int, int, void *);
extern void *part_spawn_bubble(void *, void *, float, float);
extern int fast_dec_word_timer(void *);
extern void DeleteMoby(void *);
extern void gfx_register_overlay_draw_callback(void *, void *);
extern void moby_do_nothing(void);

/* Updates a falling chunk of rock: it tumbles and falls, hits the ground with dust and sparks, then fades out in a puddle of bubbles (v2.00 copy). */
void falling_chunk_update_us2(Moby *moby)
{
    float old[4] __attribute__((aligned(16)));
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
        state->unk_40=0;
        state->unk_38=0;
        state->unk_48=0;
        if (!g_music_state.active && g_music_state.kind==-1) {
            g_music_state.object=moby;
            g_music_state.kind=0xDB8;
        }
    case 1:
        qcopy(old, moby->position);
        FastVecAdd(moby->position, moby->position, state);
        state->unk_08-=0.003055555745959282f;
        moby->rot[1]=FastAddRotations(moby->rot[1], state->unk_14);
        moby->rot[2]=FastAddRotations(moby->rot[2], state->unk_18);
        coll_get_ground_height_at_position(moby->position, hit);
        vec_clear_128(zero);
        for (i=7;i>=0;i--) {
            random[0]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            random[1]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            random[2]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            FastVecAdd(random, random, moby->position);
            part_spawn_drifting_2(random, state, math_random_int_range(20, 40));
        }
        fast_vec_dist(old, moby->position);
        if (moby_place_at_collision_point_mirror(moby, old)) {
            hero_check_under_falling_object_us2(moby);
            if (state->unk_38==2) moby->state=2;
            else {
                if (state->unk_38) {
                    moby->position[2]+=1;
                    *(EffectVector *)velocity = ((EffectObject *)moby)->position;
                    part_spawn_ground_impact_effect(velocity);
                    moby->position[2]-=1;
                    SampleSurfaceHeightMap(&moby->position[2], velocity, moby->position[0], moby->position[1], moby->position[2]);
                    if (!state->unk_44) part_emit_spark_burst(moby);
                }
                moby->state=3;
                state->timer=80;
            }
        }
        break;
    case 2:
        qcopy(old, moby->position);
        FastVecAdd(moby->position, moby->position, state);
        state->unk_08-=0.003055555745959282f;
        moby->rot[1]=FastAddRotations(moby->rot[1], state->unk_14);
        moby->rot[2]=FastAddRotations(moby->rot[2], state->unk_18);
        hero_check_under_falling_object_us2(moby);
        if (state->unk_38==1) {
            PlayMobySound(0, 0, moby);
            moby->state=3;
            state->timer=80;
            moby->position[2]+=1;
            *(EffectVector *)position = ((EffectObject *)moby)->position;
            part_spawn_ground_impact_effect(position);
            moby->position[2]-=1;
            SampleSurfaceHeightMap(&moby->position[2], velocity, moby->position[0], moby->position[1], moby->position[2]);
            if (!state->unk_44) part_emit_spark_burst(moby);
        }
        break;
    case 3: {
        float one, low, high, scale;
        qcopy(old, moby->position);
        FastVecAdd(moby->position, moby->position, state);
        FastVecScale(state, state, 0.8f);
        state->unk_08-=0.002444444689899683f;
        moby->rot[1]=FastAddRotations(moby->rot[1], state->unk_14);
        moby->rot[2]=FastAddRotations(moby->rot[2], state->unk_18);
        fast_vec_dist(old, moby->position);
        state->unk_14*=0.8f;
        state->unk_18*=0.8f;
        if ((unsigned char)(s8)moby->alpha >= 3)
            (s8)moby->alpha -= 2;
        else
            moby->alpha = 0;
        one = 1.0f;
        low = -0.5f;
        high = 0.5f;
        scale = 0.2f;
        moby->position[2]+=one;
        height=coll_get_ground_height_at_position(moby->position, hit);
        moby->position[2]-=one;
        velocity[0]=math_random_float_range(low, high);
        velocity[1]=math_random_float_range(low, high);
        velocity[2]=math_random_float_range(low, 2);
        velocity[3]=0;
        vec_scale_to_length(velocity, velocity, math_random_float_range(0.06666667f, 0.13333334f)*scale);
        part_spawn_bubble(moby->position, velocity, math_random_float_range(0.05f, 0.1f)*210000.0f, height);
        if (fast_dec_word_timer(&state->timer)) moby->state=4;
        break;
    }
    case 4:
        if (!state->unk_40) {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    gfx_register_overlay_draw_callback(moby_do_nothing, moby);
}
