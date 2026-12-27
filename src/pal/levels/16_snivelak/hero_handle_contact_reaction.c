#include "names.h"
/* hero_handle_contact_reaction_pal, the PAL copy of hero_handle_contact_reaction: the same C, where rename fade_reduce_value becomes fade_reduce_value_pal; rename hero_set_move_state_l16 becomes hero_set_move_state_l16_pal; rename AdjustPlayerHealth becomes AdjustPlayerHealth_pal. */
/* Apply a validated contact impulse to the player. */
#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"

extern Impact g_impact_queue_l16[];
extern s32 g_current_game_mode_l16 __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));

extern float fade_reduce_value_pal(float);
extern s32 hero_set_move_state_l16_pal(unsigned long, unsigned long);
extern void AdjustPlayerHealth_pal(s32);

/* Applies the hit reaction (damage, sound, push) when the hero touches a contact object (PAL). Returns 1 when the contact counts. */
s32 hero_handle_contact_reaction_pal(s32 apply_reaction) {
    VecQuad impulse;
    Impact *entry;
    Moby *moby;
    Moby *contact_moby;
    s32 fixed_direction;

    if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_HURT) {
        return 0;
    }
    if (g_hero.state.current == HERO_STATE_RIDE) {
        return 0;
    }
    if (g_hero.invulnerable_frames != 0) {
        return 0;
    }
    if (g_current_game_mode_l16 != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    entry = &g_impact_queue_l16[moby->hit_slot];
    if (entry->target != moby) {
        return 0;
    }
    if ((entry->flags & 9) == 0) {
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
        g_hero.last_impact = entry;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (apply_reaction == 0) {
        return 1;
    }
    fixed_direction = 0;
    hero_clear_tracked_slots();
    if (entry->has_push & 1) {
        qcopy(&impulse, entry->push);
        if (entry->push[3] == HIT_PUSH_MARK) {
            fixed_direction = 1;
        }
    } else if (entry->source != 0) {
        FastVecSub(&impulse, g_hero.motion.pos, entry->source->position);
    } else {
        hero_build_relative_point(&impulse, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        contact_moby = g_hero.damage_source_moby;
        if (contact_moby != 0 && (contact_moby->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || contact_moby->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            hero_set_move_state_l16_pal(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->flags & 8)) {
            Impact *hit_info = moby_get_hit(g_hero.moby, 1, 0);

            if (hit_info != 0) {
                AdjustPlayerHealth_pal(FloatToInt(hit_info->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_set_move_state_l16_pal(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x40;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0xf;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (entry->flags & 8) {
            hero_set_move_state_l16_pal(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_set_move_state_l16_pal(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&impulse);
        } else {
            hero_flatten_push_vector(&impulse, fixed_direction, g_hero.on_magnet_ground ? 0.0f : PAL_SPEED(PER_SEC(3.3f)), 0.034f);
            if (fixed_direction != 0 && entry->kind == 4) {
                cam_scale_view_space_height(&impulse, &impulse, 2.0f);
            }
        }
        break;
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &impulse);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, &impulse);
    return 1;
}
