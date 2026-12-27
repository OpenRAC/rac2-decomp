#include "common.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/enemies.h"
#include "game/particles.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShooterVars {
    /* 0x000 */ u8 pad_000[0x90];
    /* 0x90 */ f32 unk_90;
    /* 0x094 */ u8 pad_094[0x18C];
    /* 0x220 */ f32 target[4];
    /* 0x230 */ void *unk_230;
    /* 0x234 */ u8 pad_234[0x15E];
    /* 0x392 */ u16 cooldown;
    /* 0x394 */ s16 unk_394;
    /* 0x396 */ u16 delay;
    /* 0x39D */ u8 timer_39D;
} ShooterVars;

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
    ShooterVars *state = object->pvars;
    int changed = 0;
    switch (object->oclass) {
    case MOBY_CLASS_RECEIVER_BOT_2:
        if (object->command != 1) {
            if (vec_distance_xy(object->position, state->target) < g_shooter_attack_distance)
                moby_step_at_own_position(object);
            else moby_turn_toward_target_l01(object, state->target);
        } else {
            if (g_pad_state.pressed & PAD_SQUARE) state->cooldown = g_enemy_timer_reset_value;
            FastDecTimer((short *)&state->cooldown);
        }
        if (object->position[2] < state->unk_90) {
            SetDeathBits(object, 0, 3);
            changed = 1;
            moby_set_state(object, 12, -1);
        }
        enemy_aim_at_target(object);
        if ((short)state->cooldown == 0) {
            if (object->command != 1) {
                moby_apply_pending_speed_limits(object);
                changed = 1;
                state->delay = g_shooter_cooldown_reset;
                moby_start_or_forward_anim(object, 2, 0, 10.0f);
                moby_set_state(object, 4, 6);
            } else changed = 1;
        }
        break;
    case 0xED4 /* moby class 3796 */:
    case MOBY_CLASS_RECEIVER_BOT:
        if (object->command != 1) {
            Moby *target = state->unk_230;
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
                    state->unk_394 = 0;
                    ((u8 *)state)[0x39D] = bursts;
                }
            }
            break;
        case 11:
            if (object->oclass == MOBY_CLASS_RECEIVER_BOT) {
                if (state->unk_394 % 6 == 0) {
                    shooter_fire_shot(object, 0);
                    fast_dec_byte_timer((u8 *)state + 0x39D);
                }
                if ((state->unk_394 + 3) % 6 == 0) shooter_fire_shot(object, 1);
            } else if (object->oclass == 0xED4 /* moby class 3796 */ && state->unk_394 % 6 != 0) {
                shooter_fire_shot(object, 0);
                fast_dec_byte_timer((u8 *)state + 0x39D);
            }
            {
                int controlled = object->command;
                if (controlled == 1) {
                    changed = (g_pad_state.held & PAD_SQUARE) ? changed : controlled;
                } else if (((u8 *)state)[0x39D] == 0) moby_start_or_forward_anim(object, 12, 0, 10.0f);
            }
            break;
        case 12:
            if (object->anim_flags & MOBY_ANIM_ENDED) {
                changed = 1;
                {
                    int delay = math_random_int_range(g_shooter_burst_delay_min, g_shooter_burst_delay_max);
                    u16 cooldown = g_shooter_cooldown;
                    state->delay = delay;
                    state->cooldown = cooldown;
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
