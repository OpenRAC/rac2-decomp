#include "common.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "globals/player_contact_entry.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
extern PlayerContactEntry g_player_contact_table[];
extern s32 g_hero_l01_control_mode __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern float fade_reduce_value_pal(float);
extern s32 SetHeroMoveState_pal(unsigned long, unsigned long);
extern void AdjustPlayerHealth_pal(s32);

/* Handles the hero being touched by a hazard. It checks the hero can be hurt and, if asked, pushes the hero away and starts the hurt reaction. Returns 1 when the hit counts (PAL). */
s32 hero_l01_apply_hazard_contact_pal(s32 apply_impulse) {
    VecQuad vec;
    PlayerContactEntry *entry;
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
    if (g_hero_l01_control_mode != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    entry = &g_player_contact_table[moby->hit_slot];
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
        entry->f2_c = fade_reduce_value_pal(entry->f2_c);
        if (entry->f2_c == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = entry->unk_020;
    if (apply_impulse == 0) {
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
        FastVecSub(&vec, (VecQuad *)g_hero.motion.pos, entry->unk_020 + 0x10);
    } else {
        hero_build_relative_point(&vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other = g_hero.damage_source_moby;
        if (other != 0 && (other->oclass == 0x4EB || other->oclass == 0x558)) {
            SetHeroMoveState_pal(0x7D, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->unk_024 & 8)) {
            Impact *effect = moby_get_hit(g_hero.moby, 1, 0);

            if (effect != 0) {
                AdjustPlayerHealth_pal(FloatToInt(effect->damage));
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
        if (entry->unk_024 & 8) {
            SetHeroMoveState_pal(0x8C, 1);
        } else {
            SetHeroMoveState_pal(0x16, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&vec);
        } else {
            hero_flatten_push_vector(&vec, flag, g_hero.on_magnet_ground ? 0.0f : 0.06600001f, 0.034f);
            if (flag != 0 && entry->unk_028 == 4) {
                cam_scale_view_space_height(&vec, &vec, 2.0f);
            }
        }
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &vec);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &vec);
    return 1;
}
