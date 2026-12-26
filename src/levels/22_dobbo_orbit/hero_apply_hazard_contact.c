/* Contact response (the level-22 copy of hero_handle_contact_hit's routine): pushes the hero along the contact direction. */
#include "common.h"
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
#include "globals/hazard_contact_entry_data.h"

extern HazardContactEntryData g_hazard_l22_contact_table[];
extern s32 g_hero_l22_mode_state __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));

extern void player_slot_clear_object(u8 *);

/* Called when the hero touches a hazard object. Checks whether the hit counts, then knocks the hero back or hurts them, depending on the hero's state. */
s32 hero_l22_apply_hazard_contact(s32 apply_push) {
    VecQuad push;
    HazardContactEntryData *entry;
    Moby *moby;
    Moby *other_moby;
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
    if (g_hero_l22_mode_state != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    entry = &g_hazard_l22_contact_table[moby->hit_slot];
    if (entry->unk_038 != moby) {
        return 0;
    }
    if ((g_hero.vehicle_mode == HERO_AS_GIANT_CLANK ? entry->unk_024 & 2 : entry->unk_024 & 9) == 0) {
        return 0;
    }
    if (entry->f2_c != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        entry->f2_c = fade_reduce_value(entry->f2_c);
        if (entry->f2_c == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = entry->unk_020;
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        g_hero.hurt_moby = entry;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        g_hero.vehicle_hud_time -= FloatToInt(entry->f2_c);
        if (g_hero.vehicle_hud_time < 0) {
            g_hero.vehicle_hud_time = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (entry->unk_030 & 1) {
        qcopy(&push, &entry->unk_010);
        if (entry->f1_c == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (entry->unk_020 != 0) {
        FastVecSub(&push, g_hero.motion.pos, entry->unk_020 + 0x10);
    } else {
        hero_build_relative_point(&push, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other_moby = g_hero.damage_source_moby;
        if (other_moby != 0 && (other_moby->oclass == 0x4EB /* moby class 1259 */ || other_moby->oclass == 0x558 /* moby class 1368 */)) {
            hero_l22_set_move_state(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->unk_024 & 8)) {
            Impact *weapon_moby = moby_get_hit(g_hero.moby, 1, 0);

            if (weapon_moby != 0) {
                AdjustPlayerHealth(FloatToInt(weapon_moby->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_l22_set_move_state(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x4D;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            hero_l22_set_move_state(HERO_STATE_WATER_SURFACE_HURT, 1);
        } else if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            hero_l22_set_move_state(HERO_STATE_SWIM_HURT, 1);
        } else if (entry->unk_024 & 8) {
            hero_l22_set_move_state(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l22_set_move_state(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&push);
        } else {
            hero_flatten_push_vector(&push, flag, g_hero.on_magnet_ground ? 0.0f : 0.055000003f, 0.028333336f);
            if (flag != 0 && entry->unk_028 == 4) {
                cam_scale_view_space_height(&push, &push, 2.0f);
            }
        }
        break;
    case HERO_AS_CLANK:
        hero_l22_set_move_state(HERO_STATE_CLANK_HURT, 1);
        hero_flatten_push_vector(&push, flag, 0.083333336f, 0.050000004f);
        break;
    case HERO_AS_GIANT_CLANK:
        if ((entry->unk_024 & 4) || g_hero.vehicle_hud_time <= 0) {
            if (entry->unk_020 != 0 && *(s16 *)(entry->unk_020 + 0xAA) == 0x11DF /* moby class 4575 */) {
                hero_l22_set_move_state(0x5A, 1);
            } else {
                hero_l22_set_move_state(HERO_STATE_GIANT_CLANK_HURT, 1);
            }
            player_slot_clear_object(g_hero.moby);
            FastVecScale(&push, &push, 0.095f);
        } else {
            vec_clear_128(&push);
        }
        break;
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &push);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, &push);
    return 1;
}
