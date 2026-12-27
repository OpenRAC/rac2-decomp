#include "common.h"
#include "pvars/receiver_bot.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/enemies.h"
#include "game/particles.h"

extern float g_shooter_attack_distance __attribute__((sda));
extern u16 g_enemy_timer_reset_value __attribute__((sda)), g_shooter_cooldown_reset __attribute__((sda));
extern u16 g_shooter_cooldown __attribute__((sda));
extern u8 g_shooter_burst_count __attribute__((sda));
extern int g_shooter_burst_delay_min __attribute__((sda)), g_shooter_burst_delay_max __attribute__((sda));
extern char g_str_debug_stub[];
extern void STUB_printf(const char *, ...);

/* Advance the shared enemy's ranged attack and its two muzzle timers. */
int shooter_update_ranged_attack(Moby *object)
{
    ReceiverBotVars *state = object->pvars;
    int changed = 0;
    switch (object->oclass) {
    case MOBY_CLASS_RECEIVER_BOT_2:
        if (object->command != 1) {
            if (vec_distance_xy(object->position, state->aim.position) < g_shooter_attack_distance)
                moby_step_at_own_position(object);
            else moby_turn_toward_target_l01(object, state->aim.position);
        } else {
            if (g_pad_state.pressed & PAD_SQUARE) state->state_timer = g_enemy_timer_reset_value;
            FastDecTimer(&state->state_timer);
        }
        if (object->position[2] < state->reaction.min_height) {
            SetDeathBits(object, 0, 3);
            changed = 1;
            moby_set_state(object, 12, -1);
        }
        enemy_aim_at_target(object);
        if (state->state_timer == 0) {
            if (object->command != 1) {
                moby_apply_pending_speed_limits(object);
                changed = 1;
                state->take_over_timer = g_shooter_cooldown_reset;
                moby_start_or_forward_anim(object, 2, 0, 10.0f);
                moby_set_state(object, 4, 6);
            } else changed = 1;
        }
        break;
    case 0xED4 /* moby class 3796 */:
    case MOBY_CLASS_RECEIVER_BOT:
        if (object->command != 1) {
            Moby *target = state->aim.moby;
            moby_step_at_own_position_factor(object, fast_arc_tan(target->position[0] - object->position[0],
                                             target->position[1] - object->position[1]));
        }
        switch (object->seq) {
        case 10:
            if (object->anim_flags & MOBY_ANIM_ENDED) {
                moby_start_or_forward_anim(object, 11, 0, 10.0f);
                object->anim_speed = 3.0f;
                {
                    u8 bursts = g_shooter_burst_count;
                    state->attack_frames = 0;
                    state->shots_left = bursts;
                }
            }
            break;
        case 11:
            if (object->oclass == MOBY_CLASS_RECEIVER_BOT) {
                if (state->attack_frames % 6 == 0) {
                    shooter_fire_shot(object, 0);
                    fast_dec_byte_timer(&state->shots_left);
                }
                if ((state->attack_frames + 3) % 6 == 0) shooter_fire_shot(object, 1);
            } else if (object->oclass == 0xED4 /* moby class 3796 */ && state->attack_frames % 6 != 0) {
                shooter_fire_shot(object, 0);
                fast_dec_byte_timer(&state->shots_left);
            }
            {
                int controlled = object->command;
                if (controlled == 1) {
                    changed = (g_pad_state.held & PAD_SQUARE) ? changed : controlled;
                } else if (state->shots_left == 0) moby_start_or_forward_anim(object, 12, 0, 10.0f);
            }
            break;
        case 12:
            if (object->anim_flags & MOBY_ANIM_ENDED) {
                changed = 1;
                {
                    int delay = math_random_int_range(g_shooter_burst_delay_min, g_shooter_burst_delay_max);
                    u16 cooldown = g_shooter_cooldown;
                    state->take_over_timer = delay;
                    state->state_timer = cooldown;
                }
                moby_start_or_forward_anim(object, (rand() & 1) | 4, 0, 10.0f);
                moby_set_state(object, 2, 6);
            }
            break;
        }
        break;
    default:
        STUB_printf(g_str_debug_stub);
        break;
    }
    return changed;
}
