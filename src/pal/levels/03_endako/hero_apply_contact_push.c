#include "include_asm.h"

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
extern Entry g_contact_l03_push_table[];
extern s32 g_hero_l03_mode __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern float fade_get_value(void);
extern float fade_reduce_value_pal(float);
extern s32 FloatToInt(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(void *, void *, void *);
extern void hero_build_relative_point(void *, s32, float, float, float);
extern s32 hero_l03_set_move_state_pal(s32, s32);
extern u8 *moby_get_hit(u8 *, s32, s32);
extern void AdjustPlayerHealth_pal(s32);
extern int hero_play_sound(s32, s32);
extern void hero_flatten_push_vector(void *, s32, float, float);
extern void cam_scale_view_space_height(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Checks what the hero touched and, if it is pushing, plays a sound or takes health and pushes the hero away. (PAL) */
s32 hero_l03_apply_contact_push_pal(s32 do_push) {
    VecQuad push;
    Entry *entry;
    Moby *moby;
    u8 *other_moby;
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
    if (entry->f38 != moby) {
        return 0;
    }
    if ((entry->f24 & 9) == 0) {
        return 0;
    }
    if (entry->f2C != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        entry->f2C = fade_reduce_value_pal(entry->f2C);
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
    if (do_push == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (entry->f30 & 1) {
        qcopy(&push, &entry->f10);
        if (entry->f1C == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (entry->f20 != 0) {
        FastVecSub(&push, (VecQuad *)g_hero.motion.pos, entry->f20 + 0x10);
    } else {
        hero_build_relative_point(&push, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other_moby = g_hero.damage_source_moby;
        if (other_moby != 0 && (*(s16 *)(other_moby + 0xAA) == 0x4EB || *(s16 *)(other_moby + 0xAA) == 0x558)) {
            hero_l03_set_move_state_pal(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->f24 & 8)) {
            u8 *effect = moby_get_hit(g_hero.moby, 1, 0);

            if (effect != 0) {
                AdjustPlayerHealth_pal(FloatToInt(*(float *)(effect + 0x2C)));
            }
            if (g_hero.health.hp == 0) {
                hero_l03_set_move_state_pal(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x40;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0xF;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (entry->f24 & 8) {
            hero_l03_set_move_state_pal(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l03_set_move_state_pal(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&push);
        } else {
            hero_flatten_push_vector(&push, flag, g_hero.on_magnet_ground ? 0.0f : 0.06600001f, 0.034f);
            if (flag != 0 && entry->f28 == 4) {
                cam_scale_view_space_height(&push, &push, 2.0f);
            }
        }
        break;
    case HERO_AS_CLANK:
        hero_l03_set_move_state_pal(HERO_STATE_CLANK_HURT, 1);
        hero_flatten_push_vector(&push, flag, 0.10000001f, 0.060000002f);
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &push);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &push);
    return 1;
}

