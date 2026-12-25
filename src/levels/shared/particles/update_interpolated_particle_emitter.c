#include "structs/moby.h"
#include "vector_math.h"

#define PER_SECOND (1.0f / 60.0f)

/* The emitter's own data. */
typedef struct {
    /* 0x00 */ f32 offset_start[4];
    /* 0x10 */ f32 offset_end[4];
    /* 0x20 */ f32 progress; /* 0 to 1, also the length of the beam */
    /* 0x24 */ f32 progress_step;
    /* 0x28 */ s32 timer; /* frames that it stays on */
    /* 0x2C */ f32 scroll_a; /* these two: of the beam's texture (assumed) */
    /* 0x30 */ f32 scroll_b;
    /* 0x34 */ f32 strength; /* 0 to 1 */
    /* 0x38 */ s32 damage; /* (assumed) */
    /* 0x3C */ s32 sound; /* its slot, -1: none */
    /* 0x40 */ Moby *parent; /* may be 0 */
} BeamEmitter;

enum BeamEmitterState { BEAM_GROWS = 0, BEAM_IS_ON = 1, BEAM_FADES = 2 };

/* A view of one sound slot. The slots are SOUND_SLOT_SIZE bytes apart, less than this view is long. */
typedef struct {
    u8 unk_00[0x74];
    /* 0x74 */ u8 in_use;
    u8 unk_75[0x13];
    /* 0x88 */ Moby *owner;
} SoundSlotView;

#define SOUND_SLOT_SIZE 0x70

extern int g_hero_l03_mode;
extern char g_effect_descriptor_default[] __attribute__((sda));
extern char g_collision_start_point[]; /* where the last ray hit (assumed) */
extern char g_sound_state[];
extern float g_vars_drift_rate_a __attribute__((sda)); /* these two: turns of the scroll per second */
extern float g_vars_drift_rate_b __attribute__((sda));
extern void moby_mark_spawned(void *moby); /* deletes it (assumed) */
extern int moby_transform_point_and_rotation_by_parent(void *moby, void *parent, void *position, void *rotation,
                                                       void *out_position, void *out_rotation);
extern void vec_transform_by_object_or_given(void *moby, void *out, void *vector, int);
extern void lerp_vector(void *out, void *from, void *to, float amount);
extern float ApproachValue(void *value, float goal, float step);
extern void moby_set_state(void *moby, int state, int);
extern void make_hit_descriptor(void *hit, void *source, int flags, void *vector, float damage);
extern int CollLine(void *start, void *end, int, void *moby, void *hit);
extern void part_spawn_emitter_pair(void *moby, void *position, void *velocity);
extern int PlayMobySound(int sound, int, void *moby);
extern int math_fast_float_d(void *timer); /* FastDecTimer for a 32-bit timer */
extern void snd_stop_voice(int slot);
extern void gfx_add_draw_callback_first(void *draw, void *moby);
extern void gfx_l03_draw_glowing_beam(void *moby);

/* Updates a beam that points down and moves from one offset to another, along with its parent. While it is on it hits
   what is below, throws sparks and makes a sound; then it fades out and goes. */
void UpdateInterpolatedParticleEmitter(Moby *moby)
{
    float offset[4], ray_start[4], ray_end[4], hit[12], spawn_vector[4], spawn_velocity[4];
    BeamEmitter *beam = moby->pvars;
    f32 *position;
    SoundSlotView *slot;
    float angle, speed;

    if (g_hero_l03_mode == 2) {
        moby_mark_spawned(moby);
        return;
    }

    position = moby->position;
    if (beam->parent) {
        moby_transform_point_and_rotation_by_parent(moby, beam->parent, position, moby->rot, position, moby->rot);
        FastVecSub(position, position, beam->parent->position);
        vec_transform_by_object_or_given(beam->parent, position, position, 0);
    }
    lerp_vector(offset, beam->offset_start, beam->offset_end, beam->progress);
    FastVecAdd(position, position, offset);
    ApproachValue(&beam->progress, 1.0f, beam->progress_step);
    if (beam->parent) {
        matrix_mul_vec3(position, position, beam->parent->rot_rows);
        FastVecAdd(position, position, beam->parent->position);
    }

    switch (moby->state) {
    case BEAM_GROWS:
        beam->sound = -1;
        if (beam->progress > 0.5f) {
            moby_set_state(moby, BEAM_IS_ON, -1);
        }
        break;
    case BEAM_IS_ON:
        qcopy(ray_start, position);
        qcopy(ray_end, position);
        ray_end[2] -= beam->progress * 5.0f;
        make_hit_descriptor(hit, moby, 0x10001, g_effect_descriptor_default, (float)beam->damage);
        if (CollLine(ray_start, ray_end, 0, moby, hit) && !beam->parent) {
            angle = math_random_angle();
            speed = math_random_float_range(0, 0.5f) * PER_SECOND;
            spawn_vector[0] = math_fast_sin_or_cos_a(angle) * speed;
            spawn_vector[1] = math_fast_sin_or_cos_b(angle) * speed;
            spawn_vector[2] = 0;
            spawn_vector[2] = math_random_float_range(1, 2) * PER_SECOND;
            part_spawn_emitter_pair(moby, g_collision_start_point, spawn_vector);
        }
        if (!beam->parent && !math_random_int_below(2)) {
            /* Here spawn_vector is the position, somewhere along the beam. */
            qcopy(spawn_vector, position);
            spawn_vector[2] -= math_random_float_range(0, 5);
            vec_random_direction(spawn_velocity, 0, 1.0f / 30.0f);
            part_spawn_emitter_pair(moby, spawn_vector, spawn_velocity);
        }
        slot = (SoundSlotView *)(beam->sound * SOUND_SLOT_SIZE);
        slot = (SoundSlotView *)((int)slot + (int)g_sound_state);
        if ((slot->owner != moby) || !slot->in_use) {
            beam->sound = PlayMobySound(0, 4, moby);
        }
        if (beam->strength < 1) {
            ApproachValue(&beam->strength, 1, 1.0f / 15.0f);
        }
        if (math_fast_float_d(&beam->timer)) {
            moby_set_state(moby, BEAM_FADES, -1);
        }
        break;
    case BEAM_FADES:
        ApproachValue(&beam->strength, 0, 1.0f / 30.0f);
        if (beam->strength <= 0) {
            int sound = beam->sound;

            if (sound != -1) {
                int offset = sound * SOUND_SLOT_SIZE;
                SoundSlotView *slot = (SoundSlotView *)(g_sound_state + offset);

                if ((slot->owner == moby) && slot->in_use) {
                    snd_stop_voice(sound);
                }
            }
            beam->sound = -1;
            moby_mark_spawned(moby);
            return;
        }
        break;
    }

    beam->scroll_a += g_vars_drift_rate_a * PER_SECOND;
    /* BUG: any value below 1 goes up by 1, so it jumps every frame; 0 was probably meant. */
    if (beam->scroll_a > 1) {
        beam->scroll_a -= 1;
    } else if (beam->scroll_a < 1) {
        beam->scroll_a += 1;
    }
    beam->scroll_b += g_vars_drift_rate_b * PER_SECOND;
    if (beam->scroll_b > 1) {
        beam->scroll_b -= 1;
    }
    gfx_add_draw_callback_first(gfx_l03_draw_glowing_beam, moby);
}
