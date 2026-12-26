/* Contact response (the level-23 copy of func_L11_002CB130's routine): pushes the hero along the contact direction. */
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

extern Entry g_contact_l23_push_table[];
extern s32 g_hero_contact_push_flag __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));

extern float fade_get_value(void);
extern float fade_reduce_value(float);
extern s32 FloatToInt(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(void *, void *, void *);
extern void hero_build_relative_point(void *, s32, float, float, float);
extern s32 hero_l22_set_move_state(s32, s32);
extern u8 *moby_get_hit(u8 *, s32, s32);
extern void AdjustPlayerHealth(s32);
extern int hero_play_sound(s32, s32);
extern void hero_flatten_push_vector(void *, s32, float, float);
extern void cam_scale_view_space_height(void *, void *, float);
extern void charged_shot_release(u8 *, s32);
extern void FastVecScale(void *, void *, float);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);

/* Checks whether the hero touched a hit object and, if asked, pushes the hero away and plays the hit reaction. Returns 1 when a push happened. */
s32 hero_l23_apply_contact_push(s32 apply_push) {
    VecQuad vec;
    Entry *e;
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
    if (g_hero_contact_push_flag != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    e = &g_contact_l23_push_table[moby->hit_slot];
    if (e->f38 != moby) {
        return 0;
    }
    if ((g_hero.vehicle_mode == HERO_AS_GIANT_CLANK ? e->f24 & 2 : e->f24 & 9) == 0) {
        return 0;
    }
    if (e->f2C != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        e->f2C = fade_reduce_value(e->f2C);
        if (e->f2C == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = e->f20;
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        g_hero.hurt_moby = e;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        g_hero.vehicle_hud_time -= FloatToInt(e->f2C);
        if (g_hero.vehicle_hud_time < 0) {
            g_hero.vehicle_hud_time = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (e->f30 & 1) {
        qcopy(&vec, &e->f10);
        if (e->f1C == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (e->f20 != 0) {
        FastVecSub(&vec, g_hero.motion.pos, e->f20 + 0x10);
    } else {
        hero_build_relative_point(&vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other = g_hero.damage_source_moby;
        if (other != 0 && (other->oclass == 0x4EB /* moby class 1259 */ || other->oclass == 0x558 /* moby class 1368 */)) {
            hero_l22_set_move_state(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(e->f24 & 8)) {
            u8 *r = moby_get_hit(g_hero.moby, 1, 0);

            if (r != 0) {
                AdjustPlayerHealth(FloatToInt(*(float *)(r + 0x2C)));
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
        } else if (e->f24 & 8) {
            hero_l22_set_move_state(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l22_set_move_state(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&vec);
        } else {
            hero_flatten_push_vector(&vec, flag, g_hero.on_magnet_ground ? 0.0f : 0.055000003f, 0.028333336f);
            if (flag != 0 && e->f28 == 4) {
                cam_scale_view_space_height(&vec, &vec, 2.0f);
            }
        }
        break;
    case HERO_AS_CLANK:
        hero_l22_set_move_state(HERO_STATE_CLANK_HURT, 1);
        hero_flatten_push_vector(&vec, flag, 0.083333336f, 0.050000004f);
        break;
    case HERO_AS_GIANT_CLANK:
        if ((e->f24 & 4) || g_hero.vehicle_hud_time <= 0) {
            if (e->f20 != 0 && *(s16 *)(e->f20 + 0xAA) == 0x11DF /* moby class 4575 */) {
                hero_l22_set_move_state(0x5A, 1);
            } else {
                hero_l22_set_move_state(HERO_STATE_GIANT_CLANK_HURT, 1);
            }
            charged_shot_release(g_hero.moby, 0);
            FastVecScale(&vec, &vec, 0.095f);
        } else {
            vec_clear_128(&vec);
        }
        break;
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &vec);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, &vec);
    return 1;
}
