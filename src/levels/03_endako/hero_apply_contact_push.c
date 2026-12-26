/* Contact response (the level-03 copy of hero_handle_contact_hit's routine): pushes the hero along the contact direction. */
#include "common.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "globals/contact_push_entry_data.h"

extern ContactPushEntryData g_contact_l03_push_table[];
extern s32 g_hero_l03_mode __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));

/* Lets the hero be pushed by a touched object. Returns 1 if the push was applied, 0 if ignored. */
s32 hero_l03_apply_contact_push(s32 apply_push) {
    VecQuad vec;
    ContactPushEntryData *entry;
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
    if (g_hero_l03_mode != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    entry = &g_contact_l03_push_table[moby->hit_slot];
    if (entry->unk_038 != moby) {
        return 0;
    }
    if ((entry->unk_024 & 9) == 0) {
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
    if (apply_push == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (entry->unk_030 & 1) {
        qcopy(&vec, &entry->unk_010);
        if (entry->f1_c == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (entry->unk_020 != 0) {
        FastVecSub(&vec, g_hero.motion.pos, entry->unk_020 + 0x10);
    } else {
        hero_build_relative_point(&vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other = g_hero.damage_source_moby;
        if (other != 0 && (other->oclass == 0x4EB /* moby class 1259 */ || other->oclass == 0x558 /* moby class 1368 */)) {
            hero_l03_set_move_state(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->unk_024 & 8)) {
            Impact *anim_record = moby_get_hit(g_hero.moby, 1, 0);

            if (anim_record != 0) {
                AdjustPlayerHealth(FloatToInt(anim_record->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_l03_set_move_state(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x4D;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (entry->unk_024 & 8) {
            hero_l03_set_move_state(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l03_set_move_state(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&vec);
        } else {
            hero_flatten_push_vector(&vec, flag, g_hero.on_magnet_ground ? 0.0f : 0.055000003f, 0.028333336f);
            if (flag != 0 && entry->unk_028 == 4) {
                cam_scale_view_space_height(&vec, &vec, 2.0f);
            }
        }
        break;
    case HERO_AS_CLANK:
        hero_l03_set_move_state(HERO_STATE_CLANK_HURT, 1);
        hero_flatten_push_vector(&vec, flag, 0.083333336f, 0.050000004f);
        break;
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &vec);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, &vec);
    return 1;
}
