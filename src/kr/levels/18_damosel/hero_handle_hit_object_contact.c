/* Contact response (the level-18 copy of hero_handle_contact_hit's routine): pushes the hero along the contact direction. */
#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "enums/game_mode.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/hero.h"
#include "vector_math.h"
#include "pvars/hero_timer.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"

extern int hero_set_move_state_l18_kr(int action, int animate);
extern void AdjustPlayerHealth_kr(int amount);

extern Impact g_impact_queue_l18[];
extern s32 g_current_game_mode_l18 __attribute__((sda));
extern s32 g_target_lock_disabled_l18 __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_multiplier_kills __attribute__((sda));

/* Handles the hero touching a hit object: checks if the touch counts, then pushes the hero and picks the reaction animation. */
s32 hero_handle_hit_object_contact_kr(s32 apply_push) {
    VecQuad push_vec;
    Impact *entry;
    Moby *touched_moby;
    Moby *hit_moby;
    s32 is_special;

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
        g_multiplier_kills = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        entry->damage = fade_reduce_value(entry->damage);
        if (entry->damage == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = entry->source;
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        g_hero.last_impact = entry;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT && g_target_lock_disabled_l18 == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
        HeroTimerVars *touched_vars = g_hero.moby->pvars;
        touched_vars->time_left -= 0xB4;
        if (touched_vars->time_left < 0) {
            touched_vars->time_left = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    is_special = 0;
    hero_stop_slot_sounds();
    if (entry->has_push & 1) {
        qcopy(&push_vec, entry->push);
        if (entry->push[3] == HIT_PUSH_MARK) {
            is_special = 1;
        }
    } else if (entry->source != 0) {
        FastVecSub(&push_vec, g_hero.motion.pos, entry->source->position);
    } else {
        hero_build_relative_point(&push_vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        hit_moby = g_hero.damage_source_moby;
        if (hit_moby != 0 && (hit_moby->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || hit_moby->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            hero_set_move_state_l18_kr(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->flags & 8)) {
            Impact *hit_info = moby_get_hit(g_hero.moby, 1, 0);

            if (hit_info != 0) {
                AdjustPlayerHealth_kr(FloatToInt(hit_info->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_set_move_state_l18_kr(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x4D;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            hero_set_move_state_l18_kr(HERO_STATE_WATER_SURFACE_HURT, 1);
        } else if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            hero_set_move_state_l18_kr(HERO_STATE_SWIM_HURT, 1);
        } else if (entry->flags & 8) {
            hero_set_move_state_l18_kr(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_set_move_state_l18_kr(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&push_vec);
        } else {
            hero_flatten_push_vector(&push_vec, is_special, g_hero.on_magnet_ground ? 0.0f : PER_SEC(3.3f), 0.028333336f);
            if (is_special != 0 && entry->kind == 4) {
                cam_scale_view_space_height(&push_vec, &push_vec, 2.0f);
            }
        }
        break;
    case HERO_AS_RECEIVER_BOT:
        hero_set_move_state_l18_kr(HERO_STATE_RECEIVER_BOT_HURT, 1);
        hero_flatten_push_vector(&push_vec, is_special, PER_SEC(5), PER_SEC(3));
        break;
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &push_vec);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, &push_vec);
    return 1;
}
