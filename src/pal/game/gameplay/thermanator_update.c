#include "common.h"
#include "game/render.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/ui.h"
#include "vector_math.h"
#include "game/moby.h"
#include "enums/hero_state.h"
#include "structs/pad.h"
#include "structs/hero.h"

#include "structs/moby.h"
#include "game/particles.h"
extern int g_thermanator_game_time[] __attribute__((sda));
extern int g_thermanator_level_beam_colors[] __attribute__((sda));
extern void CalculateAimedLaunchVelocity_pal(void *, void *, char *, float, float, float, float, char *);
extern int coll_trace_projectile_to_impact_pal(float *, float *, float *, float *, void *, void *, int *, float);
extern char *part_spawn_flying_chunk_b_pal(Moby *, void *, void *);
extern char *part_spawn_flying_chunk_a_pal(Moby *, void *, void *);
extern void moby_update_attached_effect_by_state_pal(char *);
typedef struct TargetVars {
    char pad0[0x14];
    u8 reverse;
    u8 maximum;
    s16 disabled;
} TargetVars;
typedef struct BeamVars {
    float unknown0[4];
    float endpoint[4];
    float normal[4];
    float position[4];
    int valid;
    int unknown44;
    float smoothed;
    float fraction;
    float fade;
    Moby *hit;
    int countdown;
    int reverse;
    int disabled;
} BeamVars;

/* Thermanator beam: aims from the object, finds what it hits, and fires shots while the button is
 * held. It also fades and smooths the meter showing how far the target is done (PAL version). */
void thermanator_update_pal(Moby *moby)
{
    BeamVars *vars = moby->pvars;
    Moby *hit;
    float *muzzle_pos;
    float launch_velocity[4] __attribute__((aligned(16)));
    float spread[4] __attribute__((aligned(16)));
    float range, ratio, length;
    int gauge_color_a, gauge_color_b;

    muzzle_pos = vars->position;
    moby_transform_joint_to_world(moby, 0, muzzle_pos);
    range = game_get_override_value(4.5f);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        range += 6.5f;
    }
    vars->hit = 0;
    vars->valid = 0;
    CalculateAimedLaunchVelocity_pal(launch_velocity, muzzle_pos, 0, 0.00001f, range, 0.3f, 0.0044f, 0);
    coll_trace_projectile_to_impact_pal(muzzle_pos, launch_velocity, vars->endpoint, vars->normal, moby, &vars->hit, 0, 0.0044f);
    hit = vars->hit;
    if (hit != 0) {
        if (((MobyClass *)hit->pclass)->type == MOBY_TYPE_WATER) {
            TargetVars *target = hit->pvars;
            target->maximum = 25;
            if (vars->hit->group != 255) {
                moby_set_entry_list_flag_byte(vars->hit->group, 25);
            }
            ratio = IntToFloat(vars->hit->command);
            ratio /= IntToFloat(target->maximum);
            vars->fraction = ratio;
            if (target->reverse) {
                vars->fraction = 1.0f - ratio;
                if (vars->fraction == 0.0f) {
                    vars->fraction = -0.001f;
                }
            }
            vars->reverse = target->reverse;
            vars->disabled = target->disabled != 0;
            vars->valid = 1;
        }
    } else {
        vars->fraction = -1000.0f;
    }

    switch (moby->state) {
    case 0:
        moby->state = 1;
        /* fall through: retail's table sends state 0 into state 1's store */
    case 1:
        moby->state = 2;
        break;
    case 2:
        if ((g_pad_state.held & g_hero.items[0].button_mask) && vars->hit && vars->valid && !vars->disabled) {
            stub_empty_10();
            moby->state = 3;
            if (!vars->reverse) {
                part_spawn_flying_chunk_b_pal(moby, vars->position, launch_velocity);
            } else {
                part_spawn_flying_chunk_a_pal(moby, vars->position, launch_velocity);
            }
            snd_play_from_class_bank(1, 0, moby, 0xFB0);
            if (vars->reverse) {
                vars->countdown = 12;
            } else {
                vars->countdown = 6;
            }
        }
        break;
    case 3:
        if (!(g_pad_state.held & g_hero.items[0].button_mask) || !vars->hit || !vars->valid || vars->disabled) {
            stub_empty_11();
            moby->state = 2;
        } else if (fast_dec_word_timer(&vars->countdown)) {
            qcopy(spread, launch_velocity);
            length = FastVecLength(spread);
            spread[0] += math_random_float_range(-0.005f, 0.005f);
            spread[1] += math_random_float_range(-0.005f, 0.005f);
            spread[2] += math_random_float_range(-0.005f, 0.005f);
            vec_scale_to_length(spread, spread, length);
            if (!vars->reverse) {
                part_spawn_flying_chunk_b_pal(moby, vars->position, spread);
            } else {
                part_spawn_flying_chunk_a_pal(moby, vars->position, spread);
            }
            snd_play_from_class_bank(1, 0, moby, 0xFB0);
            if (vars->reverse) {
                vars->countdown = 12;
            } else {
                vars->countdown = 6;
            }
        }
        break;
    case 4:
        break;
    }

    if (g_hero.items[0].state == HERO_ITEM_RELEASED) {
        moby->state = 4;
        vars->fade -= 0.02f;
    } else {
        vars->fade += 0.01f;
    }
    if (vars->fade > 1.0f) {
        vars->fade = 1.0f;
    } else if (vars->fade < 0.0f) {
        vars->fade = 0.0f;
    }

    if (vars->fraction > -100.0f) {
        if (vars->smoothed < -100.0f) {
            vars->smoothed = vars->fraction;
        } else if (vars->fraction < vars->smoothed - 0.01f) {
            vars->smoothed -= 0.01f;
        } else if (vars->smoothed + 0.01f < vars->fraction) {
            vars->smoothed += 0.01f;
        } else {
            vars->smoothed = vars->fraction;
        }
    } else {
        vars->smoothed = vars->fraction;
    }

    gauge_color_a = gfx_blend_colors_by_cycle(g_thermanator_game_time[0], 75, g_thermanator_level_beam_colors[0], g_thermanator_level_beam_colors[1]);
    gauge_color_b = gfx_blend_colors_by_cycle(g_thermanator_game_time[0], 75, g_thermanator_level_beam_colors[2], g_thermanator_level_beam_colors[3]);
    if (vars->smoothed >= 0.0f && vars->smoothed <= 1.0f) {
        gauge_popup_show(0, gauge_color_a, gauge_color_b, vars->smoothed);
    }
    gfx_register_overlay_draw_callback(moby_update_attached_effect_by_state_pal, moby);
}
