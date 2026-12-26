#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int Quad __attribute__((mode(TI)));
extern int g_thrown_burst_initialized __attribute__((sda));
typedef struct { char pad[0x34]; int owner; char tail[8]; } ParticleRecord;
extern ParticleRecord g_spark_records[100];
typedef struct { char pad[0x24]; int kind; char *owner; char tail[0x3C]; int active; } OwnerContext;
extern OwnerContext g_music_state;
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
extern void ref_PAL_L00_003E4498_00(void *, void *);

/* Updates a thrown projectile: it flies, bursts into sparks when it hits something, then fades away and is removed (PAL: 50 Hz timings). */
void thrown_burst_projectile_update_pal(Moby *self)
{
    float previous[4], velocity[4];
    char *state = self->pvars;
    float angle, elevation;
    switch (self->state) {
    case 0: {
        self->state = 1;
        *(int *)(state + 0x48) = 0;
        {
            int initialized = g_thrown_burst_initialized;
            *(int *)(state + 0x4C) = 0;
            *(int *)(state + 0x50) = 0;
            if (!initialized) {
                int i;
                for (i = 99; i >= 0; i--) g_spark_records[i].owner = 0;
                g_thrown_burst_initialized = 1;
            }
        }
        {
            OwnerContext *context = &g_music_state;
            if (!context->active && context->kind == -1) {
                context->owner = self;
                context->kind = 0xDB9;
            }
        }
    }
    /* Fall through to move the object on its first update. */
    case 1:
        *(Quad *)previous = *(Quad *)self->position;
        FastVecAdd(self->position, self->position, state);
        *(float *)(state + 8) -= 0.0044f;
        self->rot[1] = FastAddRotations(self->rot[1], *(float *)(state + 0x14));
        self->rot[2] = FastAddRotations(self->rot[2], *(float *)(state + 0x18));
        part_claim_spark_record(self);
        SpawnObjectParticle_pal(self, self->position, fast_vec_dist(previous, self->position) * 0.5f);
        if (moby_place_at_collision_point(self, previous)) {
            self->state = 2;
            *(int *)(state + 0x44) = 17;
            *(int *)(state + 0x58) = 128;
            self->flags |= 8;
            vec_clear_128(state);
            hero_check_hit_by_object(self);
            PlayMobySound(0, 0, self);
            FastVecScale(state + 0x20, g_coll_hit_position + 0x20, 0.0009765625f);
            vec_scale_to_length(state + 0x20, state + 0x20, 1.0f);
            *(Quad *)(state + 0x30) = *(Quad *)g_coll_hit_position;
            if (!*(int *)(state + 0x54)) {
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
        *(float *)(state + 8) -= 0.0022f;
        self->alpha -= 4;
        fast_dec_word_timer((int *)(state + 0x44));
        if (self->alpha > 4) self->alpha -= 4;
        if (!*(int *)(state + 0x44) && self->alpha < 4) self->state = 3;
        break;
    case 3:
        if (self->alpha) --self->alpha;
        if (*(int *)(state + 0x58) >= 5) *(int *)(state + 0x58) -= 4;
        else if (*(int *)(state + 0x58) > 0) --*(int *)(state + 0x58);
        if (!*(long long *)(state + 0x48) && !*(int *)(state + 0x58)) {
            self->state = 4;
            self->collision = 0;
            self->flags = (self->flags | 0x41) & 0xEFFF;
        }
        break;
    case 4:
        if (fast_dec_word_timer((int *)(state + 0x5C))) {
            DeleteMoby(self);
            return;
        }
        break;
    }
    part_update_orbiting_sparks_pal(self);
    part_update_object_particles(self);
    ref_PAL_L00_003E4498_00(DrawObjectSpriteEffects_pal, self);
}
