#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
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
extern Impact g_impact_queue_l01[];
extern s32 g_current_game_mode_l01 __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern float fade_reduce_value_pal(float);
extern s32 SetHeroMoveState_pal(unsigned long, unsigned long);
extern void AdjustPlayerHealth_pal(s32);

/* Handles the hero being touched by a hazard. It checks the hero can be hurt and, if asked, pushes the hero away and starts the hurt reaction. Returns 1 when the hit counts (PAL). */
s32 hero_apply_hazard_contact_l01_pal(s32 apply_impulse) {
    VecQuad push_vec;
    Impact *contact_entry;
    Moby *hero_moby;
    Moby *other_moby;
    s32 from_above;

    if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_HURT) {
        return 0;
    }
    if (g_hero.state.current == HERO_STATE_RIDE) {
        return 0;
    }
    if (g_hero.invulnerable_frames != 0) {
        return 0;
    }
    if (g_current_game_mode_l01 != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    hero_moby = g_hero.moby;
    if (hero_moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    contact_entry = &g_impact_queue_l01[hero_moby->hit_slot];
    if (contact_entry->target != hero_moby) {
        return 0;
    }
    if ((contact_entry->flags & 9) == 0) {
        return 0;
    }
    if (contact_entry->damage != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        contact_entry->damage = fade_reduce_value_pal(contact_entry->damage);
        if (contact_entry->damage == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = contact_entry->source;
    if (apply_impulse == 0) {
        return 1;
    }
    from_above = 0;
    hero_clear_tracked_slots();
    if (contact_entry->has_push & 1) {
        qcopy(&push_vec, contact_entry->push);
        if (contact_entry->push[3] == HIT_PUSH_MARK) {
            from_above = 1;
        }
    } else if (contact_entry->source != 0) {
        FastVecSub(&push_vec, (VecQuad *)g_hero.motion.pos, contact_entry->source->position);
    } else {
        hero_build_relative_point(&push_vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other_moby = g_hero.damage_source_moby;
        if (other_moby != 0 && (other_moby->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || other_moby->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            SetHeroMoveState_pal(0x7D, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(contact_entry->flags & 8)) {
            Impact *hit_info = moby_get_hit(g_hero.moby, 1, 0);

            if (hit_info != 0) {
                AdjustPlayerHealth_pal(FloatToInt(hit_info->damage));
            }
            if (g_hero.health.hp == 0) {
                SetHeroMoveState_pal(0x16, 1);
            }
            g_hero.invulnerable_frames = 0x40;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0xF;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (contact_entry->flags & 8) {
            SetHeroMoveState_pal(0x8C, 1);
        } else {
            SetHeroMoveState_pal(0x16, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&push_vec);
        } else {
            hero_flatten_push_vector(&push_vec, from_above, g_hero.on_magnet_ground ? 0.0f : PAL_SPEED(PER_SEC(3.3f)), 0.034f);
            if (from_above != 0 && contact_entry->kind == 4) {
                cam_scale_view_space_height(&push_vec, &push_vec, 2.0f);
            }
        }
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &push_vec);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &push_vec);
    return 1;
}
