#include "include_asm.h"

#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ThrownBurstUpdateL04Vars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x14];
    /* 0x44 */ s32 timer;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
} ThrownBurstUpdateL04Vars;

extern int g_thrown_burst_initialized __attribute__((sda));
typedef struct { char pad[0x34]; int owner; char tail[8]; } ParticleRecord;
extern ParticleRecord g_spark_records[100];
extern MusicStreamState g_music_state;
extern char g_coll_hit_position[0x30];
extern void FastVecAdd(void *, void *, void *);
extern void vec_clear_128(void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern float FastAddRotations(float, float), fast_vec_dist(void *, void *);
extern void part_claim_spark_record(void *), SpawnObjectParticle_pal(void *, void *, float);
extern int moby_place_at_collision_point(void *, void *);
extern void hero_check_hit_by_object(void *);
extern int PlayMobySound(int, int, void *);
extern float math_random_angle(void), math_random_float_range(float, float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern void part_spawn_white_flash_pal(void *, void *, int, float);
extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *), part_update_orbiting_sparks_pal(void *), part_update_object_particles(void *);
extern void gfx_add_draw_callback_third(void *, void *);
extern void DrawObjectSpriteEffects_pal(void);

/* Updates a thrown ball-like object: it flies and falls, bursts into sparks when it hits something, then fades away and is deleted (PAL). */
void thrown_burst_update_l04_pal(Moby *self)
{
    float previous[4], velocity[4];
    ThrownBurstUpdateL04Vars *state = self->pvars;
    float angle, elevation;
    switch (self->state) {
    case 0: {
        self->state = 1;
        state->unk_48 = 0;
        {
            int initialized = g_thrown_burst_initialized;
            state->unk_4C = 0;
            state->unk_50 = 0;
            if (!initialized) {
                int i;
                for (i = 99; i >= 0; i--) g_spark_records[i].owner = 0;
                g_thrown_burst_initialized = 1;
            }
        }
        {
            MusicStreamState *context = &g_music_state;
            if (!(int)context->secondary.handle && context->queued_secondary_track == -1) {
                *(Moby * *)&context->queued_volume = self;
                context->queued_secondary_track = 0xDB9;
            }
        }
    }
    /* Fall through to move the object on its first update. */
    case 1:
        *(VecQuad *)previous = *(VecQuad *)self->position;
        FastVecAdd(self->position, self->position, state);
        state->unk_08 -= 0.0044f;
        self->rot[1] = FastAddRotations(self->rot[1], state->unk_14);
        self->rot[2] = FastAddRotations(self->rot[2], state->unk_18);
        part_claim_spark_record(self);
        SpawnObjectParticle_pal(self, self->position, fast_vec_dist(previous, self->position) * 0.5f);
        if (moby_place_at_collision_point(self, previous)) {
            self->state = 2;
            state->timer = 17;
            state->unk_58 = 128;
            self->flags |= 8;
            vec_clear_128(state);
            hero_check_hit_by_object(self);
            PlayMobySound(0, 0, self);
            FastVecScale(state->unk_20, g_coll_hit_position + 0x20, 0.0009765625f);
            vec_scale_to_length(state->unk_20, state->unk_20, 1.0f);
            *(VecQuad *)((char *)state + 0x30) = *(VecQuad *)g_coll_hit_position;
            if (!state->unk_54) {
                float *v = velocity;
                int i;
                for (i = 7; i >= 0; i--) {
                    angle = math_random_angle();
                    elevation = math_random_float_range(0.392699093f, 3.14159274f);
                    vec_build_spherical_offset(v, 0.16000001f, angle, elevation);
                    part_spawn_white_flash_pal(self->position, v, 0, -1.0f);
                }
            }
        }
        break;
    case 2:
        SpawnObjectParticle_pal(self, self->position, 0.1f);
        FastVecAdd(self->position, self->position, state);
        state->unk_08 -= 0.0022f;
        self->alpha -= 4;
        fast_dec_word_timer((int *)&state->timer);
        if (self->alpha > 4) self->alpha -= 4;
        if (!state->timer && self->alpha < 4) self->state = 3;
        break;
    case 3:
        if (self->alpha) --self->alpha;
        if (state->unk_58 >= 5) state->unk_58 -= 4;
        else if (state->unk_58 > 0) --state->unk_58;
        if (!*(long long *)&state->unk_48 && !state->unk_58) {
            self->state = 4;
            self->collision = 0;
            self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        }
        break;
    case 4:
        if (fast_dec_word_timer((int *)((char *)state + 0x5C))) {
            DeleteMoby(self);
            return;
        }
        break;
    }
    part_update_orbiting_sparks_pal(self);
    part_update_object_particles(self);
    gfx_add_draw_callback_third(DrawObjectSpriteEffects_pal, self);
}
