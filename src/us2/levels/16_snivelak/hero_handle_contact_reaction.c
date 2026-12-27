#include "names.h"
/* hero_handle_contact_reaction_us2, the USA v2.00 copy of hero_handle_contact_reaction: the same C, where rename hero_l16_set_move_state becomes hero_l16_set_move_state_us2; rename AdjustPlayerHealth becomes AdjustPlayerHealth_us2. */
/* Apply a validated contact impulse to the player. */
#include "common.h"
#include "units.h"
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

extern s32 hero_l16_set_move_state_us2(unsigned long, unsigned long);
extern void AdjustPlayerHealth_us2(s32);

/* Handles a contact between the hero and a moby (USA v2.00): finds the moby's reaction entry,
   fades it and applies its impulse and state change to the hero. Returns 0 when ignored. */
s32 hero_handle_contact_reaction_us2(s32 apply_reaction) {
    VecQuad vec;
    Impact *entry;
    Moby *moby;
    Moby *other;
    s32 flag;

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
        entry->damage = fade_reduce_value(entry->damage);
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
    if (apply_reaction == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (entry->has_push & 1) {
        qcopy(&vec, entry->push);
        if (entry->push[3] == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (entry->source != 0) {
        FastVecSub(&vec, (VecQuad *)g_hero.motion.pos, entry->source->position);
    } else {
        hero_build_relative_point(&vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other = g_hero.damage_source_moby;
        if (other != 0 && (other->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || other->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            hero_l16_set_move_state_us2(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->flags & 8)) {
            Impact *r = moby_get_hit(g_hero.moby, 1, 0);

            if (r != 0) {
                AdjustPlayerHealth_us2(FloatToInt(r->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_l16_set_move_state_us2(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x4D;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (entry->flags & 8) {
            hero_l16_set_move_state_us2(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l16_set_move_state_us2(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&vec);
        } else {
            hero_flatten_push_vector(&vec, flag, g_hero.on_magnet_ground ? 0.0f : PER_SEC(3.3f), 0.028333336f);
            if (flag != 0 && entry->kind == 4) {
                cam_scale_view_space_height(&vec, &vec, 2.0f);
            }
        }
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &vec);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &vec);
    return 1;
}
