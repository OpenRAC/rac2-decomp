/* Apply a validated contact impulse to the player. */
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
} PlayerContactEntry;

extern PlayerContactEntry g_player_contact_table[];
extern s32 g_hero_l01_control_mode __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));

extern float fade_get_value(void);
extern float fade_reduce_value(float);
extern s32 func_002E45B8(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(void *, void *, void *);
extern void hero_build_relative_point(void *, s32, float, float, float);
extern void func_002BEB90(unsigned long, unsigned long);
extern u8 *moby_get_hit(u8 *, s32, s32);
extern void AdjustPlayerHealth(s32);
extern int hero_play_sound(s32, s32);
extern void hero_flatten_push_vector(void *, s32, float, float);
extern void cam_scale_view_space_height(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Handles the hero being touched by a hazard. It checks the hero can be hurt and, if asked, pushes the hero away and starts the hurt reaction. Returns 1 when the hit counts. */
s32 hero_l01_apply_hazard_contact(s32 apply_impulse) {
    VecQuad push_vec;
    PlayerContactEntry *contact_entry;
    Moby *hero_moby;
    u8 *other_moby;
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
    if (g_hero_l01_control_mode != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    hero_moby = g_hero.moby;
    if (hero_moby->hit_slot == 0xFF) {
        return 0;
    }
    contact_entry = &g_player_contact_table[hero_moby->hit_slot];
    if (contact_entry->f38 != hero_moby) {
        return 0;
    }
    if ((contact_entry->f24 & 9) == 0) {
        return 0;
    }
    if (contact_entry->f2C != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        contact_entry->f2C = fade_reduce_value(contact_entry->f2C);
        if (contact_entry->f2C == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = contact_entry->f20;
    if (apply_impulse == 0) {
        return 1;
    }
    from_above = 0;
    hero_clear_tracked_slots();
    if (contact_entry->f30 & 1) {
        qcopy(&push_vec, &contact_entry->f10);
        if (contact_entry->f1C == HIT_PUSH_MARK) {
            from_above = 1;
        }
    } else if (contact_entry->f20 != 0) {
        FastVecSub(&push_vec, g_hero.motion.pos, contact_entry->f20 + 0x10);
    } else {
        hero_build_relative_point(&push_vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other_moby = g_hero.damage_source_moby;
        if (other_moby != 0 && (*(s16 *)(other_moby + 0xAA) == 0x4EB /* moby class 1259 */ || *(s16 *)(other_moby + 0xAA) == 0x558 /* moby class 1368 */)) {
            func_002BEB90(0x7D, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(contact_entry->f24 & 8)) {
            u8 *hit_info = moby_get_hit(g_hero.moby, 1, 0);

            if (hit_info != 0) {
                AdjustPlayerHealth(func_002E45B8(*(float *)(hit_info + 0x2C)));
            }
            if (g_hero.health.hp == 0) {
                func_002BEB90(0x16, 1);
            }
            g_hero.invulnerable_frames = 0x4D;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (contact_entry->f24 & 8) {
            func_002BEB90(0x8C, 1);
        } else {
            func_002BEB90(0x16, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&push_vec);
        } else {
            hero_flatten_push_vector(&push_vec, from_above, g_hero.on_magnet_ground ? 0.0f : 0.055000003f, 0.028333336f);
            if (from_above != 0 && contact_entry->f28 == 4) {
                cam_scale_view_space_height(&push_vec, &push_vec, 2.0f);
            }
        }
        break;
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &push_vec);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, &push_vec);
    return 1;
}
