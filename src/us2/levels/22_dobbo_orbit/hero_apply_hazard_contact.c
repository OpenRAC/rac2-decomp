#include "common.h"
#include "enums/game_mode.h"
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
extern Impact g_impact_l22_queue[];
extern s32 g_game_l22_mode __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern s32 hero_l22_set_move_state_us2(s32, s32);
extern void AdjustPlayerHealth_us2(s32);
extern void player_slot_clear_object(u8 *);

/* Called when the hero touches a hazard object. Checks whether the hit counts, then knocks the hero back or hurts them, depending on the hero's state (USA v2.00). */
s32 hero_l22_apply_hazard_contact_us2(s32 apply_push) {
    VecQuad vec;
    Impact *contact;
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
    if (g_game_l22_mode != GAME_MODE_PLAY) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    contact = &g_impact_l22_queue[moby->hit_slot];
    if (contact->target != moby) {
        return 0;
    }
    if ((g_hero.vehicle_mode == HERO_AS_GIANT_CLANK ? contact->flags & 2 : contact->flags & 9) == 0) {
        return 0;
    }
    if (contact->damage != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        contact->damage = fade_reduce_value(contact->damage);
        if (contact->damage == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = contact->source;
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        g_hero.hurt_moby = contact;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        g_hero.vehicle_hud_time -= FloatToInt(contact->damage);
        if (g_hero.vehicle_hud_time < 0) {
            g_hero.vehicle_hud_time = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (contact->has_push & 1) {
        qcopy(&vec, contact->push);
        if (contact->push[3] == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (contact->source != 0) {
        FastVecSub(&vec, (VecQuad *)g_hero.motion.pos, contact->source->position);
    } else {
        hero_build_relative_point(&vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other = g_hero.damage_source_moby;
        if (other != 0 && (other->oclass == 0x4EB || other->oclass == 0x558)) {
            hero_l22_set_move_state_us2(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(contact->flags & 8)) {
            Impact *effect_slot = moby_get_hit(g_hero.moby, 1, 0);

            if (effect_slot != 0) {
                AdjustPlayerHealth_us2(FloatToInt(effect_slot->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_l22_set_move_state_us2(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x4D;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            hero_l22_set_move_state_us2(HERO_STATE_WATER_SURFACE_HURT, 1);
        } else if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            hero_l22_set_move_state_us2(HERO_STATE_SWIM_HURT, 1);
        } else if (contact->flags & 8) {
            hero_l22_set_move_state_us2(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l22_set_move_state_us2(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&vec);
        } else {
            hero_flatten_push_vector(&vec, flag, g_hero.on_magnet_ground ? 0.0f : 0.055000003f, 0.028333336f);
            if (flag != 0 && contact->kind == 4) {
                cam_scale_view_space_height(&vec, &vec, 2.0f);
            }
        }
        break;
    case HERO_AS_CLANK:
        hero_l22_set_move_state_us2(HERO_STATE_CLANK_HURT, 1);
        hero_flatten_push_vector(&vec, flag, 0.083333336f, 0.050000004f);
        break;
    case HERO_AS_GIANT_CLANK:
        if ((contact->flags & 4) || g_hero.vehicle_hud_time <= 0) {
            if (contact->source != 0 && contact->source->oclass == 0x11DF) {
                hero_l22_set_move_state_us2(0x5A, 1);
            } else {
                hero_l22_set_move_state_us2(HERO_STATE_GIANT_CLANK_HURT, 1);
            }
            player_slot_clear_object(g_hero.moby);
            FastVecScale(&vec, &vec, 0.095f);
        } else {
            vec_clear_128(&vec);
        }
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &vec);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &vec);
    return 1;
}
