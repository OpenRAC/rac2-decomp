#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShooterVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x18C];
    /* 0x220 */ f32 target[4];
    /* 0x230 */ void *unk_230;
    /* 0x234 */ u8 pad_234[0x15E];
    /* 0x392 */ u16 cooldown;
    /* 0x394 */ s16 unk_394;
    /* 0x396 */ u16 delay;
} ShooterVars;

extern float g_shooter_attack_distance __attribute__((sda));
extern int g_enemy_timer_reset_value __attribute__((sda)), g_shooter_cooldown_reset __attribute__((sda));
extern int g_shooter_cooldown __attribute__((sda));
extern u8 g_shooter_burst_count __attribute__((sda));
extern int g_shooter_burst_delay_min __attribute__((sda)), g_shooter_burst_delay_max __attribute__((sda));
extern u32 g_pad_pressed_flags[];
extern char g_str_debug_stub[];
extern float vec_distance_xy(void *, void *), fast_arc_tan(float, float);
extern int moby_step_at_own_position_factor_pal(void *, float);
extern int moby_step_at_own_position_pal(void *);
extern int enemy_aim_at_target(void *);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern int FastDecTimer(short *), fast_dec_byte_timer(u8 *);
extern void SetDeathBits_pal(void *, int, int), moby_set_state(void *, int, int);
extern void moby_start_or_forward_anim_pal(void *, int, int, float), moby_apply_pending_speed_limits_pal(void *);
extern u8 *shooter_fire_shot_pal(void *, int);
extern int math_random_int_range(int, int), func_001163B0(void);
extern void STUB_printf(const char *, ...);


/* func_PAL_L18_0042D3B8, the PAL copy of func_L18_00428738: the same C, with its timers scaled to 50 Hz and
   the burst's phase counted in fifths instead of sixths. */
/* Advance the shared enemy's ranged attack and its two muzzle timers. */
int shooter_update_ranged_attack_pal(Moby *moby)
{
    ShooterVars *vars = moby->pvars;
    int changed = 0;
    switch (moby->oclass) {
    case 0xEC0: /* moby class 3776 */
        if (moby->command != 1) {
            if (vec_distance_xy(moby->position, vars->target) < g_shooter_attack_distance)
                moby_step_at_own_position_pal(moby);
            else moby_l01_turn_toward_target_pal(moby, vars->target);
        } else {
            if (g_pad_pressed_flags[1] & 0x80) vars->cooldown = (g_enemy_timer_reset_value * 5 + 2) / 6;
            FastDecTimer((short *)&vars->cooldown);
        }
        if (moby->position[2] < vars->unk_90) {
            SetDeathBits_pal(moby, 0, 3);
            changed = 1;
            moby_set_state(moby, 12, -1);
        }
        enemy_aim_at_target(moby);
        if ((short)vars->cooldown == 0) {
            if (moby->command != 1) {
                moby_apply_pending_speed_limits_pal(moby);
                changed = 1;
                vars->delay = (g_shooter_cooldown_reset * 5 + 2) / 6;
                moby_start_or_forward_anim_pal(moby, 2, 0, 10.0f);
                moby_set_state(moby, 4, 6);
            } else changed = 1;
        }
        break;
    case 0xED4: /* moby class 3796 */
    case MOBY_CLASS_RECEIVER_BOT:
        if (moby->command != 1) {
            u8 *target = vars->unk_230;
            moby_step_at_own_position_factor_pal(moby, fast_arc_tan(*(float *)(target + 0x10) - moby->position[0],
                                             *(float *)(target + 0x14) - moby->position[1]));
        }
        switch (moby->seq) {
        case 10:
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                moby_start_or_forward_anim_pal(moby, 11, 0, 10.0f);
                moby->anim_speed = 3.0f;
                {
                    u8 bursts = g_shooter_burst_count;
                    vars->unk_394 = 0;
                    ((u8 *)vars)[0x39D] = bursts;
                }
            }
            break;
        case 11:
            if (moby->oclass == MOBY_CLASS_RECEIVER_BOT) {
                if (vars->unk_394 % 5 == 0) {
                    shooter_fire_shot_pal(moby, 0);
                    fast_dec_byte_timer((u8 *)vars + 0x39D);
                }
                if ((vars->unk_394 + 2) % 5 == 0) shooter_fire_shot_pal(moby, 1);
            } else if (moby->oclass == 0xED4 /* moby class 3796 */ && vars->unk_394 % 5 != 0) {
                shooter_fire_shot_pal(moby, 0);
                fast_dec_byte_timer((u8 *)vars + 0x39D);
            }
            {
                int controlled = moby->command;
                if (controlled == 1) {
                    changed = (g_pad_pressed_flags[0] & 0x80) ? changed : controlled;
                } else if (((u8 *)vars)[0x39D] == 0) moby_start_or_forward_anim_pal(moby, 12, 0, 10.0f);
            }
            break;
        case 12:
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                changed = 1;
                vars->delay = (math_random_int_range(g_shooter_burst_delay_min, g_shooter_burst_delay_max) * 5 + 2) / 6;
                vars->cooldown = (g_shooter_cooldown * 5 + 2) / 6;
                moby_start_or_forward_anim_pal(moby, (func_001163B0() & 1) | 4, 0, 10.0f);
                moby_set_state(moby, 2, 6);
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
