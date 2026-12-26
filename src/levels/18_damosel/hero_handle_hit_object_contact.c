/* Contact response (the level-18 copy of func_L11_002CB130's routine): pushes the hero along the contact direction. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"




typedef struct {
    u8 pad0[0x10];
    float f10;
    float f14;
    float f18;
    float f1C;
    u8 *f20;
    s32 f24;
    u8 f28;
    u8 pad29[3];
    float f2C;
    s32 f30;
    u8 pad34[4];
    u8 *f38;
    u8 pad3C[4];
} Entry;

extern Entry g_hero_contact_table[];
extern s32 g_game_l18_mode_state __attribute__((sda));
extern s32 g_hero_frozen_flag __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));

extern float fade_get_value(void);
extern float fade_reduce_value(float);
extern s32 FloatToInt(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(void *, void *, void *);
extern void hero_build_relative_point(void *, s32, float, float, float);
extern s32 hero_l18_set_move_state(s32, s32);
extern u8 *moby_get_hit(u8 *, s32, s32);
extern void AdjustPlayerHealth(s32);
extern int hero_play_sound(s32, s32);
extern void hero_flatten_push_vector(void *, s32, float, float);
extern void cam_scale_view_space_height(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Handles the hero touching a hit object: checks if the touch counts, then pushes the hero and picks the reaction animation. */
s32 hero_handle_hit_object_contact(s32 apply_push) {
    VecQuad push_vec;
    Entry *entry;
    Moby *touched_moby;
    u8 *hit_moby;
    s32 is_special;
    s32 unused_bits;

    if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_HURT) {
        return 0;
    }
    if (g_hero.state.current == HERO_STATE_RIDE) {
        return 0;
    }
    if (g_hero.invulnerable_frames != 0) {
        return 0;
    }
    if (g_game_l18_mode_state != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    touched_moby = g_hero.moby;
    if (touched_moby->hit_slot == 0xFF) {
        return 0;
    }
    entry = &g_hero_contact_table[touched_moby->hit_slot];
    if (entry->f38 != touched_moby) {
        return 0;
    }
    if (g_hero.vehicle_mode == 4) {
        if (g_hero_frozen_flag != 0 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            return 0;
        }
    } else if ((entry->f24 & 9) == 0) {
        return 0;
    }
    if (entry->f2C != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        entry->f2C = fade_reduce_value(entry->f2C);
        if (entry->f2C == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = entry->f20;
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        g_hero.unk_6C4 = entry;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (g_hero.vehicle_mode == 4 && g_hero_frozen_flag == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
        u8 *touched_vars = g_hero.moby->pvars;
        *(s16 *)(touched_vars + 0x3BC) -= 0xB4;
        if (*(s16 *)(touched_vars + 0x3BC) < 0) {
            *(s16 *)(touched_vars + 0x3BC) = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    is_special = 0;
    hero_clear_tracked_slots();
    if (entry->f30 & 1) {
        qcopy(&push_vec, &entry->f10);
        if (entry->f1C == HIT_PUSH_MARK) {
            is_special = 1;
        }
    } else if (entry->f20 != 0) {
        FastVecSub(&push_vec, g_hero.motion.pos, entry->f20 + 0x10);
    } else {
        hero_build_relative_point(&push_vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        hit_moby = g_hero.damage_source_moby;
        if (hit_moby != 0 && (*(s16 *)(hit_moby + 0xAA) == 0x4EB /* moby class 1259 */ || *(s16 *)(hit_moby + 0xAA) == 0x558 /* moby class 1368 */)) {
            hero_l18_set_move_state(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->f24 & 8)) {
            u8 *hit_info = moby_get_hit(g_hero.moby, 1, 0);

            if (hit_info != 0) {
                AdjustPlayerHealth(FloatToInt(*(float *)(hit_info + 0x2C)));
            }
            if (g_hero.health.hp == 0) {
                hero_l18_set_move_state(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x4D;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            hero_l18_set_move_state(HERO_STATE_WATER_SURFACE_HURT, 1);
        } else if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            hero_l18_set_move_state(HERO_STATE_SWIM_HURT, 1);
        } else if (entry->f24 & 8) {
            hero_l18_set_move_state(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l18_set_move_state(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&push_vec);
        } else {
            hero_flatten_push_vector(&push_vec, is_special, g_hero.on_magnet_ground ? 0.0f : 0.055000003f, 0.028333336f);
            if (is_special != 0 && entry->f28 == 4) {
                cam_scale_view_space_height(&push_vec, &push_vec, 2.0f);
            }
        }
        break;
    case 4:
        hero_l18_set_move_state(0x90, 1);
        hero_flatten_push_vector(&push_vec, is_special, 0.083333336f, 0.050000004f);
        break;
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &push_vec);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, &push_vec);
    return 1;
}
