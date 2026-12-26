#include "common.h"
#include "pvars/oozla_hero_grabber.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern float g_grabber_field_value __attribute__((sda));
extern float g_grabber_scale_factor __attribute__((sda));
extern float moby_get_anim_value(void *);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern int FloatToInt(float);
extern int actuator_play_pattern(int);
extern void actuator_end_looping_waves(int);
extern int fast_dec_word_timer(void *);
extern int PlayMobySound(int, int, void *);
extern int math_random_int_below(int);
extern void hero_record_play_counters(void);
extern void part_init_effect_record(void *, void *, int, float);
extern void QueueMobyImpact(int, void *);
extern void hero_start_move_state_walk_or_run(int);
extern s32 SetHeroMoveState(int, int);
extern void set_hero_animation(int, int, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_clamp_length(void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void vec_clear_128(void *);

/* Updates a creature that waits for the player, grabs and holds him while it plays its animation, then lets go. The player is dragged towards it while he is held. */
void hero_grabber_update(Moby *moby)
{
    union {
        char query[0x24];
        struct { float pos[4], delta[4]; } vec;
    } scratch;
    OozlaHeroGrabberVars *vars = moby->pvars;
    float frame = moby_get_anim_value(moby);
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        if (moby->next_seq != 0) anim_start_blended(moby, 0, 0, 2);
        moby->ray_collision = 3;
        moby->flags &= ~MOBY_IS_TARGET;
        vars->rumble = -1;
        break;
    case 1:
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            moby_set_state(moby, 2, -1);
            vars->timer_60 = FloatToInt(vars->grab_time * 60.0f);
            vars->rumble = actuator_play_pattern(7);
            if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 10);
        }
        break;
    case 2:
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            vars->rumble = actuator_play_pattern(4);
        } else if (vars->rumble != -1) {
            actuator_end_looping_waves(vars->rumble);
            vars->rumble = -1;
        }
        if (fast_dec_word_timer(&vars->timer_70) && fast_dec_word_timer(&vars->timer_60)) {
            if (vars->rumble != -1) {
                actuator_end_looping_waves(vars->rumble);
                vars->rumble = -1;
            }
            moby_set_state(moby, 3, -1);
            PlayMobySound(0, 0, moby);
            if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 6);
            if (g_hero.ground_moby == moby && g_hero.grounded_frames)
                vars->rumble = actuator_play_pattern(5);
            moby->anim_speed = g_grabber_field_value;
        }
        break;
    case 3:
        if (vars->frame < 4.0f && frame > 4.0f) {
            moby->flags |= MOBY_IS_TARGET;
            vars->pull_frames = 600;
            if (g_hero.ground_moby == moby && g_hero.ground_distance < 0.5f) {
                vars->rumble = actuator_play_pattern(5);
                vars->is_pulling = 1;
                moby->ray_collision = -1;
            } else {
                if (vars->rumble != -1) {
                    actuator_end_looping_waves(vars->rumble);
                    vars->rumble = -1;
                }
                moby->ray_collision = 0x80000000;
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (vars->is_pulling && !math_random_int_below(11)) vars->rumble = actuator_play_pattern(5);
        if (vars->frame < 46.0f && frame > 46.0f) {
            if (vars->is_pulling) {
                if (g_hero.health.hp < 2) hero_record_play_counters();
                else {
                    part_init_effect_record(scratch.query, moby, 1, (float)vars->info.damage);
                    QueueMobyImpact((int)g_hero.moby, scratch.query);
                }
                g_hero.hide_hero = 0;
                hero_start_move_state_walk_or_run(0);
                vars->is_pulling = 0;
                vars->timer_70 = 120;
            }
            moby->ray_collision = 3;
            moby->flags &= ~MOBY_IS_TARGET;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->rumble != -1) {
                actuator_end_looping_waves(vars->rumble);
                vars->rumble = -1;
            }
            moby_set_state(moby, 1, -1);
            if (moby->next_seq != 0) anim_start_blended(moby, 0, 0, 10);
        } else if (vars->is_pulling) {
            if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                SetHeroMoveState(111, 1);
                set_hero_animation(10, 0, 10.0f);
            }
            g_hero.collision_off_frames = 2;
            qcopy(scratch.vec.pos, moby->position);
            scratch.vec.pos[2] += 2.0f;
            FastVecSub(scratch.vec.delta, scratch.vec.pos, g_hero.motion.pos);
            vec_clamp_length(scratch.vec.delta, 0.06666667f);
            FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, scratch.vec.delta);
            vec_clear_128(g_hero.motion.velocity);
            vec_clear_128(g_hero.motion.displacement);
            vec_clear_128(g_hero.motion.resolved_velocity);
            vec_clear_128(g_hero.motion.resolved_velocity_z);
            if (vars->pull_frames > 60) vars->pull_frames = 60;
        }
        break;
    }
    moby->scale = moby->pclass->scale * g_grabber_scale_factor;
    moby->hit_slot = MOBY_NO_HIT;
    vars->frame = frame;
}
