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
extern char *part_spawn_drifting_2_pal(void *, void *, int);
extern float fast_vec_dist(void *, void *);
extern int moby_place_at_collision_point_mirror(void *, void *);
extern void hero_check_under_falling_object_pal(void *);
extern void part_spawn_ground_impact_effect(void *);
extern int SampleSurfaceHeightMap(void *, void *, float, float, float);
extern void part_emit_spark_burst_pal(void *);
extern int PlayMobySound(int, int, void *);
extern void *part_spawn_bubble_pal(void *, void *, float, float);
extern int fast_dec_word_timer(void *);
extern void DeleteMoby(void *);
extern void gfx_register_overlay_draw_callback(void *, void *);
extern void moby_do_nothing(void);

/* Per-frame update of a falling chunk: it falls and spins, drops dust while it moves, lands on
   the ground or on the hero and bursts into sparks, then fades out and is freed (PAL: 50 Hz rates). */
void falling_chunk_update_pal(Moby *self)
{
    float old[4] __attribute__((aligned(16)));
    float hit[4], zero[4], random[4];
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    FallingChunkVars *state = self->pvars;
    int i;
    float height;
    switch ((unsigned char)(s8)self->state) {
    case 0:
        self->state=1;
        self->flags|=8;
        state->unk_40=0;
        state->unk_38=0;
        state->unk_48=0;
        if (!g_music_state.active && g_music_state.kind==-1) {
            g_music_state.object=self;
            g_music_state.kind=0xDB8;
        }
    case 1:
        qcopy(old, self->position);
        FastVecAdd(self->position, self->position, state);
        state->unk_08-=0.0044f;
        self->rot[1]=FastAddRotations(self->rot[1], state->unk_14);
        self->rot[2]=FastAddRotations(self->rot[2], state->unk_18);
        coll_get_ground_height_at_position(self->position, hit);
        vec_clear_128(zero);
        for (i=7;i>=0;i--) {
            random[0]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            random[1]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            random[2]=math_random_signed_float_range(0, g_falling_chunk_random_range);
            FastVecAdd(random, random, self->position);
            part_spawn_drifting_2_pal(random, state, math_random_int_range(20, 40));
        }
        fast_vec_dist(old, self->position);
        if (moby_place_at_collision_point_mirror(self, old)) {
            hero_check_under_falling_object_pal(self);
            if (state->unk_38==2) self->state=2;
            else {
                if (state->unk_38) {
                    self->position[2]+=1;
                    *(EffectVector *)velocity = ((EffectObject *)self)->position;
                    part_spawn_ground_impact_effect(velocity);
                    self->position[2]-=1;
                    SampleSurfaceHeightMap(&self->position[2], velocity, self->position[0], self->position[1], self->position[2]);
                    if (!state->unk_44) part_emit_spark_burst_pal(self);
                }
                self->state=3;
                state->timer=67;
            }
        }
        break;
    case 2:
        qcopy(old, self->position);
        FastVecAdd(self->position, self->position, state);
        state->unk_08-=0.0044f;
        self->rot[1]=FastAddRotations(self->rot[1], state->unk_14);
        self->rot[2]=FastAddRotations(self->rot[2], state->unk_18);
        hero_check_under_falling_object_pal(self);
        if (state->unk_38==1) {
            PlayMobySound(0, 0, self);
            self->state=3;
            state->timer=67;
            self->position[2]+=1;
            *(EffectVector *)position = ((EffectObject *)self)->position;
            part_spawn_ground_impact_effect(position);
            self->position[2]-=1;
            SampleSurfaceHeightMap(&self->position[2], velocity, self->position[0], self->position[1], self->position[2]);
            if (!state->unk_44) part_emit_spark_burst_pal(self);
        }
        break;
    case 3: {
        float one, low, high, scale;
        qcopy(old, self->position);
        FastVecAdd(self->position, self->position, state);
        FastVecScale(state, state, 0.8f);
        state->unk_08-=0.00352f;
        self->rot[1]=FastAddRotations(self->rot[1], state->unk_14);
        self->rot[2]=FastAddRotations(self->rot[2], state->unk_18);
        fast_vec_dist(old, self->position);
        state->unk_14*=0.8f;
        state->unk_18*=0.8f;
        if ((unsigned char)(s8)self->alpha >= 3)
            (s8)self->alpha -= 2;
        else
            self->alpha = 0;
        one = 1.0f;
        low = -0.5f;
        high = 0.5f;
        scale = 0.2f;
        self->position[2]+=one;
        height=coll_get_ground_height_at_position(self->position, hit);
        self->position[2]-=one;
        velocity[0]=math_random_float_range(low, high);
        velocity[1]=math_random_float_range(low, high);
        velocity[2]=math_random_float_range(low, 2);
        velocity[3]=0;
        vec_scale_to_length(velocity, velocity, math_random_float_range(0.080000006f, 0.16000001f)*scale);
        part_spawn_bubble_pal(self->position, velocity, math_random_float_range(0.05f, 0.1f)*210000.0f, height);
        if (fast_dec_word_timer(&state->timer)) self->state=4;
        break;
    }
    case 4:
        if (!state->unk_40) {
            DeleteMoby(self);
            return;
        }
        break;
    }
    gfx_register_overlay_draw_callback(moby_do_nothing, self);
}
