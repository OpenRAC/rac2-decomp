#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "pvars/hero_timer.h"
extern Impact g_impact_queue_l20[];
extern s32 g_current_game_mode_l20 __attribute__((sda));
extern s32 g_target_lock_disabled_l20 __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern float fade_reduce_value_pal(float);
extern s32 hero_l20_set_move_state_pal(s32, s32);
extern void AdjustPlayerHealth_pal(s32);

/* Handles the hero touching a hurting object and, when asked, pushes the hero away and plays the hurt animation. Returns 1 if the hero was hit. (PAL version) */
s32 hero_handle_hazard_contact_pal(s32 apply_push) {
    VecQuad push;
    Impact *entry;
    Moby *moby;
    Moby *other;
    s32 flag;
    s32 bits;

    if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_HURT) {
        return 0;
    }
    if (g_hero.state.current == HERO_STATE_RIDE) {
        return 0;
    }
    if (g_hero.invulnerable_frames != 0) {
        return 0;
    }
    if (g_current_game_mode_l20 != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    entry = &g_impact_queue_l20[moby->hit_slot];
    if (entry->target != moby) {
        return 0;
    }
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        if (g_target_lock_disabled_l20 != 0 || g_hero.state.current == HERO_STATE_STAND_STILL) {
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
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT && g_target_lock_disabled_l20 == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
        HeroTimerVars *hero_vars = g_hero.moby->pvars;
        hero_vars->time_left -= 0x96;
        if (hero_vars->time_left < 0) {
            hero_vars->time_left = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (entry->has_push & 1) {
        qcopy(&push, entry->push);
        if (entry->push[3] == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (entry->source != 0) {
        FastVecSub(&push, (VecQuad *)g_hero.motion.pos, entry->source->position);
    } else {
        hero_build_relative_point(&push, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other = g_hero.damage_source_moby;
        if (other != 0 && (other->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || other->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            hero_l20_set_move_state_pal(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->flags & 8)) {
            Impact *effect_slot = moby_get_hit(g_hero.moby, 1, 0);

            if (effect_slot != 0) {
                AdjustPlayerHealth_pal(FloatToInt(effect_slot->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_l20_set_move_state_pal(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x40;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0xF;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            hero_l20_set_move_state_pal(HERO_STATE_WATER_SURFACE_HURT, 1);
        } else if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            hero_l20_set_move_state_pal(HERO_STATE_SWIM_HURT, 1);
        } else if (entry->flags & 8) {
            hero_l20_set_move_state_pal(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l20_set_move_state_pal(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&push);
        } else {
            hero_flatten_push_vector(&push, flag, g_hero.on_magnet_ground ? 0.0f : PAL_SPEED(PER_SEC(3.3f)), 0.034f);
            if (flag != 0 && entry->kind == 4) {
                cam_scale_view_space_height(&push, &push, 2.0f);
            }
        }
        break;
    case HERO_AS_CLANK:
        hero_l20_set_move_state_pal(HERO_STATE_CLANK_HURT, 1);
        hero_flatten_push_vector(&push, flag, PAL_SPEED(PER_SEC(5)), 0.060000002f);
        break;
    case HERO_AS_RECEIVER_BOT:
        hero_l20_set_move_state_pal(HERO_STATE_RECEIVER_BOT_HURT, 1);
        hero_flatten_push_vector(&push, flag, PAL_SPEED(PER_SEC(5)), 0.060000002f);
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &push);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &push);
    return 1;
}
