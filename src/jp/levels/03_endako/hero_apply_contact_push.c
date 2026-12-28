/* Contact response (the level-03 copy of hero_handle_contact_hit's routine): pushes the hero along the contact direction. */
#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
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

extern int hero_set_move_state_l03_jp(int action, int animate);
extern void AdjustPlayerHealth_jp(int amount);

extern Impact g_impact_queue_l03[];
extern s32 g_current_game_mode_l03 __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_multiplier_kills __attribute__((sda));

/* Lets the hero be pushed by a touched object. Returns 1 if the push was applied, 0 if ignored. */
s32 hero_apply_contact_push_l03_jp(s32 apply_push) {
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
    if (g_current_game_mode_l03 != GAME_MODE_PLAY) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    entry = &g_impact_queue_l03[moby->hit_slot];
    if (entry->target != moby) {
        return 0;
    }
    if ((entry->flags & 9) == 0) {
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
    if (apply_push == 0) {
        return 1;
    }
    flag = 0;
    hero_stop_slot_sounds();
    if (entry->has_push & 1) {
        qcopy(&vec, entry->push);
        if (entry->push[3] == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (entry->source != 0) {
        FastVecSub(&vec, g_hero.motion.pos, entry->source->position);
    } else {
        hero_build_relative_point(&vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other = g_hero.damage_source_moby;
        if (other != 0 && (other->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || other->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            hero_set_move_state_l03_jp(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->flags & 8)) {
            Impact *anim_record = moby_get_hit(g_hero.moby, 1, 0);

            if (anim_record != 0) {
                AdjustPlayerHealth_jp(FloatToInt(anim_record->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_set_move_state_l03_jp(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x4D;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (entry->flags & 8) {
            hero_set_move_state_l03_jp(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_set_move_state_l03_jp(HERO_STATE_HURT, 1);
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
    case HERO_AS_CLANK:
        hero_set_move_state_l03_jp(HERO_STATE_CLANK_HURT, 1);
        hero_flatten_push_vector(&vec, flag, PER_SEC(5), PER_SEC(3));
        break;
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &vec);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, &vec);
    return 1;
}
