#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "enums/hero_state.h"
#include "structs/weapon_row.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/ui.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/hero.h"
extern Hero g_hero;

/* Loads the level's tuning constants and starts the two subsystems. */

/* the two calls whose targets differ between levels 22 and 23 */
extern void keyed_object_place_any(void *, void *, int);
extern void homing_projectile_spawn_any(void *, void *, int, int, int);

/* The two weapons of Giant Clank. Triangle throws a bomb, and Circle shoots from both hands while it is held: the
   shooting is a second animation that fades in and out over his own. */
void giant_clank_update_weapons(void) {
    float v[4];
    int available;
    int i;

    if (g_hero.move_lock_timer)
        return;
    if (g_hero.state.current == 1 && PadPressedWithin(PAD_TRIANGLE, 7, 0) && !player_slot_has_object(g_hero.moby) &&
        g_hero.giant_clank_ammo->second_ammo) {
        hero_build_relative_point(v, 1, 2.0f, -2.1f, 8.7f);
        keyed_object_place_any(g_hero.moby, v, 1);
        g_hero.giant_clank_ammo->second_ammo--;
    }
    available = 1;
    if (!g_hero.giant_clank_ammo->ammo || player_slot_has_object(g_hero.moby))
        available = 0;
    if ((unsigned)(g_hero.state.current - HERO_STATE_GIANT_CLANK_PUNCH) <= 1)
        available = 0;
    if (g_hero.giant_clank_shoots) {
        if (!g_hero.giant_clank_ammo->ammo) {
            if (g_hero.giant_clank_shoot_anim) {
                if (g_hero.giant_clank_shoot_anim->events & MOBY_ANIM_LOOPED)
                    g_hero.giant_clank_shoot_ends = 1;
                if (g_hero.giant_clank_shoot_ends) {
                    if (g_hero.giant_clank_shoot_anim->weight == 0) {
                        release_moby_animation_slot(g_hero.moby, &g_hero.giant_clank_shoot_anim);
                        g_hero.giant_clank_shoots = 0;
                        return;
                    }
                    ApproachValue(&g_hero.giant_clank_shoot_anim->weight, 0, 0.07f);
                }
            } else
                g_hero.giant_clank_shoots = 0;
        }
    }
    if (g_hero.giant_clank_shoots) {
        if (!(g_pad_state.held & PAD_CIRCLE) || !available) {
            if (g_hero.giant_clank_shoot_anim) {
                if (g_hero.giant_clank_shoot_anim->events & MOBY_ANIM_LOOPED)
                    g_hero.giant_clank_shoot_ends = 1;
                if (g_hero.giant_clank_shoot_ends) {
                    if (g_hero.giant_clank_shoot_anim->weight == 0) {
                        release_moby_animation_slot(g_hero.moby, &g_hero.giant_clank_shoot_anim);
                        g_hero.giant_clank_shoots = 0;
                        return;
                    }
                    ApproachValue(&g_hero.giant_clank_shoot_anim->weight, 0, 0.07f);
                }
            } else
                g_hero.giant_clank_shoots = 0;
        } else if (g_hero.giant_clank_ammo->ammo)
            g_hero.giant_clank_shoot_ends = 0;
    }
    if (!g_hero.giant_clank_shoots && available && PadPressedWithin(PAD_CIRCLE, 8, 0)) {
        MobyAnimSlot *p = allocate_moby_animation_slot(g_hero.moby, 2);
        g_hero.giant_clank_shoot_ends = 0;
        g_hero.giant_clank_shoot_anim = p;
        if (p) {
            g_hero.giant_clank_shoots = 1;
            initialize_moby_animation_blend(g_hero.moby, p, 13, 0, 9, 1);
        }
    }
    if (!g_hero.giant_clank_shoots || !g_hero.giant_clank_shoot_anim || g_hero.giant_clank_shoot_ends)
        return;
    ApproachValue(&g_hero.giant_clank_shoot_anim->weight, 1, 0.13f);
    g_hero.giant_clank_shoot_anim->speed = 2;
    AdvanceAndDecodeAnimationFrames(g_hero.moby, g_hero.giant_clank_shoot_anim);
    fast_dec_word_timer(&g_hero.giant_clank_shoot_timer);
    if (g_hero.giant_clank_shoot_anim->next_frame == 4 && !g_hero.giant_clank_shoot_timer) {
        g_hero.giant_clank_shoot_timer = 5;
        for (i = 0; i < 2; i++) {
            moby_transform_joint_to_world(g_hero.moby, i + 3, v);
            vec_add_transformed_point(g_hero.moby, v, 1.4f, 0, 0);
            if (g_hero.giant_clank_ammo->ammo) {
                homing_projectile_spawn_any(g_hero.moby, v, 0, 0, g_hero.giant_clank_ammo->boost_frames != 0);
                g_hero.giant_clank_ammo->ammo--;
            }
        }
    }
}

/* the three routines the tuning table points at; their places differ per level */
extern void weapon_wheel_init(void);

extern void UpdateRadialMenuSelection(void);

extern int DrawRadialSelectorPanel(void);

/* Gives the hero another form (enum HeroForm) and the moby that goes with it, and starts it in the state entryId.
   Each part takes the address of g_hero again: that gives the game's code. */
void hero_start_in_form(int mode, int entryId, void *mobyArg) {
    Hero *hero = &g_hero;

    cancel_hero_item_animation();
    hero->force_wrench = 1;
    UpdateHeroSlotCallbacks();
    *(int *)&hero->moby = (int)hero->own_moby;
    moby_trail_end(hero->trail.pos[0]);
    moby_trail_end(hero->wrench_trail.pos[0]);
    hero->moby->ray_collision = -1;
    if (mode != 4 || hero->vehicle_mode != mode)
        hero_hide_mobys();
    hero_stop_slot_sounds();
    attachment_reset_all();
    {
        Hero *heroAfter = &g_hero;

        heroAfter->vehicle_mode = (u8)mode;
        *(int *)&heroAfter->vehicle_moby = (int)mobyArg;
        *(int *)&heroAfter->moby = (int)mobyArg;
    }
    if ((mode & 0xFF) == 1) {
        if (g_pad_state.held & PAD_TRIANGLE) {
            hud_set_slot_contents(0x23, 0, &weapon_wheel_init, &UpdateRadialMenuSelection,
                          &DrawRadialSelectorPanel, 0, 0);
            hud_init_element(3);
        }
    }
    hero_update_speed_targets_l22();
    {
        Hero *heroInit = &g_hero;

        heroInit->capsule_top = heroInit->capsule_top_target;
        heroInit->capsule_bottom = heroInit->capsule_bottom_target;
        heroInit->moby->flags |= 6;
        heroInit->anim_speed = 1.0f;
        heroInit->anim_frame_rate = 1.0f;
        hero_clear_queued_anim();
        light_moby_from_zones(heroInit->moby);
        heroInit->condition_anim = (u16)entryId;
        switch (mode) {
        case 1:
            heroInit->health.saved_hp = heroInit->health.hp;
            heroInit->health.hp = heroInit->health.vehicle_mode_hp;
            if (heroInit->health.vehicle_mode_hp >= 5)
                heroInit->health.hp = 4;
            break;
        case 2:
            heroInit->vehicle_hud_time = 0x4B0;
            break;
        }
    }
    hero_set_move_state_l22(entryId, 2);
}

typedef struct {
    /* 0x000 */ u8 pad_000[0x258];
    /* 0x258 */ f32 unk_258;
    /* 0x25C */ f32 unk_25C;
    /* 0x260 */ f32 unk_260;
} HeroUpdateSpeedTargetsG;

/* Sets the hero's movement speed targets for the current mode and eases the current speeds toward them. */
void hero_update_speed_targets_l22(void) {
    Hero *g = &g_hero;
    switch (g->vehicle_mode) {
    case 0:
        g->capsule_top_target = 0.8f;
        g->capsule_bottom_target = 0.7f;
        g->capsule_radius_target = 0.45f;
        break;
    case 1:
        g->capsule_top_target = 0.59999996f;
        g->capsule_bottom_target = 0.45000002f;
        g->capsule_radius_target = 0.3f;
        break;
    case 2:
        g->capsule_top_target = 5.25f;
        g->capsule_bottom_target = 4.45f;
        g->capsule_radius_target = 3.75f;
        break;
    }
    {
        Hero *g = &g_hero;
        if (g->state.control_mode == 4) {
            if (g->takeoff_frame < g->state_timer && !g->past_jump_apex)
                g->capsule_bottom_target = g->jump_capsule_bottom;
        } else if (g->state.current == 6) {
            g->capsule_bottom_target = 0.5f;
        } else if (g->state.current == 4) {
            g->capsule_top_target = 0.35000002f;
        } else if ((unsigned)(g->state.control_mode - 17) < 2) {
            g->capsule_top_target = 0;
            g->capsule_bottom_target = 0;
        } else if (g->on_ice_ground && g->grounded_frames) {
            g->capsule_top_target = 0.8f;
            g->capsule_bottom_target = 0.9f;
        } else {
            Hero *g = &g_hero;
            if (g->state.current == 0x7C)
                g->capsule_radius_target = 0.8f;
        }
    }
    {
        Hero *g = &g_hero;
        if (g->wall_hit && g->state.prev_control_mode != 18 && g->state.prev2_control_mode != 18 &&
            (g->vehicle_mode != 0 || !(g->capsule_bottom < 0.53f)) &&
            g->state.control_mode != 17 && !g->in_water &&
            !(vec_distance_xy(g->wall_contact_point, g->motion.pos) > g->capsule_radius * 0.5f))
            return;
    }
    {
        float *speeds = (float *)((u8 *)&g_hero + 0x250);
        HeroUpdateSpeedTargetsG *g = (char *)speeds - 0x250;
        ApproachValue(speeds, g->unk_258, 0.02f);
        ApproachValue(speeds + 1, g->unk_25C, 0.02f);
        math_spring_float_to_goal(speeds + 5, speeds + 6, g->unk_260, 0.02f, 0.3f, PER_SEC(4));
    }
}

extern unsigned char g_screen_mode_flag;

/* plays one of three resident messages, picked by the type byte; the second argument
   is 1 or 2 depending on the caller's flag */
void text_play_mode_message(int slow) {
    unsigned char type = g_screen_mode_flag;
    int mode = 1;

    if (slow != 0)
        mode = 2;
    switch (type) {
    case 0:
        hero_set_move_state_l22(HERO_STATE_IDLE, mode);
        break;
    case 1:
        hero_set_move_state_l22(HERO_STATE_CLANK_IDLE, mode);
        break;
    case 2:
        hero_set_move_state_l22(HERO_STATE_GIANT_CLANK_IDLE, mode);
        break;
    }
}
