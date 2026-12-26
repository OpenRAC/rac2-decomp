/* func_PAL_L01_003BFAF4, the PAL copy of func_L01_003BBF68: the same C with 50 Hz timings. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaHeroGrabberVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x1B];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 pad_54[0xC];
    /* 0x60 */ s32 timer_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ s32 timer_70;
    /* 0x74 */ f32 frame;
    /* 0x78 */ s32 unk_78;
} OozlaHeroGrabberVars;

extern float g_grabber_field_value __attribute__((sda));
extern float g_grabber_scale_factor __attribute__((sda));
extern float moby_get_anim_value(void *);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int FloatToInt(float);
extern int actuator_play_pattern(int);
extern void actuator_end_looping_waves(int);
extern int fast_dec_word_timer(void *);
extern int PlayMobySound(int, int, void *);
extern int math_random_int_below(int);
extern void hero_record_play_counters_pal(void);
extern void part_init_effect_record(void *, void *, int, float);
extern void QueueMobyImpact(int, void *);
extern void hero_start_move_state_walk_or_run(int);
extern s32 SetHeroMoveState_pal(int, int);
extern void set_hero_animation_pal(int, int, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_clamp_length(void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void vec_clear_128(void *);

/* Updates a creature that waits for the player, grabs and holds him while it plays its animation, then lets go (PAL: 50 Hz timings). */
void hero_grabber_update_pal(Moby *moby)
{
    union {
        char query[0x24];
        struct { float pos[4], delta[4]; } vec;
    } scratch;
    OozlaHeroGrabberVars *state = moby->pvars;
    float frame = moby_get_anim_value(moby);
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        if (moby->next_seq != 0) anim_start_blended_pal(moby, 0, 0, 2);
        moby->ray_collision = 3;
        moby->flags &= ~MOBY_IS_TARGET;
        state->unk_78 = -1;
        break;
    case 1:
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            moby_set_state(moby, 2, -1);
            state->timer_60 = FloatToInt((state->unk_50 * 300.0f + 2.0f) * 0.16666667f);
            state->unk_78 = actuator_play_pattern(7);
            if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 8);
        }
        break;
    case 2:
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            state->unk_78 = actuator_play_pattern(4);
        } else if (state->unk_78 != -1) {
            actuator_end_looping_waves(state->unk_78);
            state->unk_78 = -1;
        }
        if (fast_dec_word_timer((char *)state + 0x70) && fast_dec_word_timer(&state->timer_60)) {
            if (state->unk_78 != -1) {
                actuator_end_looping_waves(state->unk_78);
                state->unk_78 = -1;
            }
            moby_set_state(moby, 3, -1);
            PlayMobySound(0, 0, moby);
            if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 5);
            if (g_hero.ground_moby == moby && g_hero.grounded_frames)
                state->unk_78 = actuator_play_pattern(5);
            moby->anim_speed = g_grabber_field_value;
        }
        break;
    case 3:
        if (state->frame < 4.0f && frame > 4.0f) {
            moby->flags |= MOBY_IS_TARGET;
            state->unk_64 = 500;
            if (g_hero.ground_moby == moby && g_hero.ground_distance < 0.5f) {
                state->unk_78 = actuator_play_pattern(5);
                state->unk_68 = 1;
                moby->ray_collision = -1;
            } else {
                if (state->unk_78 != -1) {
                    actuator_end_looping_waves(state->unk_78);
                    state->unk_78 = -1;
                }
                moby->ray_collision = 0x80000000;
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (state->unk_68 && !math_random_int_below(11)) state->unk_78 = actuator_play_pattern(5);
        if (state->frame < 46.0f && frame > 46.0f) {
            if (state->unk_68) {
                if (g_hero.health.hp < 2) hero_record_play_counters_pal();
                else {
                    part_init_effect_record(scratch.query, moby, 1, (float)state->unk_34);
                    QueueMobyImpact((int)g_hero.moby, scratch.query);
                }
                g_hero.hide_hero = 0;
                hero_start_move_state_walk_or_run(0);
                state->unk_68 = 0;
                state->timer_70 = 100;
            }
            moby->ray_collision = 3;
            moby->flags &= ~MOBY_IS_TARGET;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (state->unk_78 != -1) {
                actuator_end_looping_waves(state->unk_78);
                state->unk_78 = -1;
            }
            moby_set_state(moby, 1, -1);
            if (moby->next_seq != 0) anim_start_blended_pal(moby, 0, 0, 8);
        } else if (state->unk_68) {
            if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                SetHeroMoveState_pal(111, 1);
                set_hero_animation_pal(10, 0, 8.0f);
            }
            g_hero.collision_off_frames = 2;
            qcopy(scratch.vec.pos, moby->position);
            scratch.vec.pos[2] += 2.0f;
            FastVecSub(scratch.vec.delta, scratch.vec.pos, (&g_hero.motion));
            vec_clamp_length(scratch.vec.delta, 0.080000006f);
            FastVecAdd((&g_hero.motion), (&g_hero.motion), scratch.vec.delta);
            vec_clear_128((g_hero.motion.velocity));
            vec_clear_128((g_hero.motion.displacement));
            vec_clear_128((g_hero.motion.resolved_velocity));
            vec_clear_128((g_hero.motion.resolved_velocity_z));
            if (state->unk_64 > 50) state->unk_64 = 50;
        }
        break;
    }
    moby->scale = moby->pclass->scale * g_grabber_scale_factor;
    moby->hit_slot = MOBY_NO_HIT;
    state->frame = frame;
}
