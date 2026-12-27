#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "enums/game_mode.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "pvars/hero_timer.h"
extern Impact g_impact_queue_l18[];
extern s32 g_current_game_mode_l18 __attribute__((sda));
extern s32 g_target_lock_disabled_l18 __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern float fade_reduce_value_pal(float);
extern s32 hero_l18_set_move_state_pal(s32, s32);
extern void AdjustPlayerHealth_pal(s32);

/* Handles the hero touching a hit object: checks if the touch counts, then pushes the hero and picks the reaction animation (PAL: other timings). */
s32 hero_handle_hit_object_contact_pal(s32 apply_push) {
    VecQuad push_vec;
    Impact *entry;
    Moby *touched_moby;
    Moby *hit_moby;
    s32 is_special;
    s32 unused_bits;

    if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_HURT) {
        return 0;
    }
    if (g_hero.state.current == HERO_STATE_RIDE) {
        return 0;
    }
    if (g_hero.invulnerable_frames != 0) {
        return 0;
    }
    if (g_current_game_mode_l18 != GAME_MODE_PLAY) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    touched_moby = g_hero.moby;
    if (touched_moby->hit_slot == 0xFF) {
        return 0;
    }
    entry = &g_impact_queue_l18[touched_moby->hit_slot];
    if (entry->target != touched_moby) {
        return 0;
    }
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        if (g_target_lock_disabled_l18 != 0 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            return 0;
        }
    } else if ((entry->flags & 9) == 0) {
        return 0;
    }
    if (entry->damage != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        entry->damage = fade_reduce_value_pal(entry->damage);
        if (entry->damage == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = entry->source;
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        g_hero.hurt_moby = entry;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT && g_target_lock_disabled_l18 == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
        HeroTimerVars *moby_vars = g_hero.moby->pvars;
        moby_vars->time_left -= 0x96;
        if (moby_vars->time_left < 0) {
            moby_vars->time_left = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    is_special = 0;
    hero_clear_tracked_slots();
    if (entry->has_push & 1) {
        qcopy(&push_vec, entry->push);
        if (entry->push[3] == HIT_PUSH_MARK) {
            is_special = 1;
        }
    } else if (entry->source != 0) {
        FastVecSub(&push_vec, (VecQuad *)g_hero.motion.pos, entry->source->position);
    } else {
        hero_build_relative_point(&push_vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        hit_moby = g_hero.damage_source_moby;
        if (hit_moby != 0 && (hit_moby->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || hit_moby->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            hero_l18_set_move_state_pal(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->flags & 8)) {
            Impact *effect_slot = moby_get_hit(g_hero.moby, 1, 0);

            if (effect_slot != 0) {
                AdjustPlayerHealth_pal(FloatToInt(effect_slot->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_l18_set_move_state_pal(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x40;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0xF;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            hero_l18_set_move_state_pal(HERO_STATE_WATER_SURFACE_HURT, 1);
        } else if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            hero_l18_set_move_state_pal(HERO_STATE_SWIM_HURT, 1);
        } else if (entry->flags & 8) {
            hero_l18_set_move_state_pal(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l18_set_move_state_pal(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&push_vec);
        } else {
            hero_flatten_push_vector(&push_vec, is_special, g_hero.on_magnet_ground ? 0.0f : PAL_SPEED(PER_SEC(3.3f)), 0.034f);
            if (is_special != 0 && entry->kind == 4) {
                cam_scale_view_space_height(&push_vec, &push_vec, 2.0f);
            }
        }
        break;
    case HERO_AS_RECEIVER_BOT:
        hero_l18_set_move_state_pal(HERO_STATE_RECEIVER_BOT_HURT, 1);
        hero_flatten_push_vector(&push_vec, is_special, PAL_SPEED(PER_SEC(5)), 0.060000002f);
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &push_vec);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &push_vec);
    return 1;
}

/* hero_l18_update_speed_targets_pal, the PAL copy of hero_l18_update_speed_targets: the same C, where the step 0.02f becomes
   0.024f and the last call takes 0.0288f, 0.432f and 0.08f. */
/* Sets the hero's movement speed targets for the current state and eases the current speeds toward them (PAL: 50 Hz step). */
void hero_l18_update_speed_targets_pal(void) {
    int mode;
    int anim_state;
    float dist;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET || g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    mode = g_hero.state.control_mode;
    if (mode == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        anim_state = g_hero.state.current;
        if (anim_state == HERO_STATE_FALL) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (anim_state == HERO_STATE_CROUCH) {
            g_hero.capsule_top_target = PER_SEC(21);
        } else if ((u32)(mode - 0x11) < 2) {
            g_hero.capsule_top_target = 0;
            g_hero.capsule_bottom_target = 0;
        } else if (g_hero.on_ice_ground != 0 && g_hero.grounded_frames != 0) {
            g_hero.capsule_top_target = 0.8f;
            g_hero.capsule_bottom_target = 0.9f;
        } else if (g_hero.state.current == HERO_STATE_FREEZE_IN_WATER) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0 || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE) goto slow;
    if (g_hero.state.prev2_control_mode == HERO_MODE_WATER_SURFACE)
        goto slow;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water != 0) goto slow;

    dist = vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos);
    if (dist > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *channels = &g_hero.capsule_top;
        float step = PAL_SPEED(0.02f);
        ApproachValue((float *)channels, g_hero.capsule_top_target, step);
        ApproachValue((float *)(channels + 4), g_hero.capsule_bottom_target, step);
        math_spring_float_to_goal(
            (float *)(channels + 0x14),
            (float *)(channels + 0x18),
            g_hero.capsule_radius_target,
            PAL_ACCEL(0.02f),
            PAL_ACCEL(0.3f),
            PAL_SPEED(PER_SEC(4)));
    }
}
