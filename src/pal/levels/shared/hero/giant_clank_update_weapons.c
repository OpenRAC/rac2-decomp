#include "common.h"
#include "pal_units.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/render.h"
#include "structs/pad.h"

#include "structs/hero.h"
extern void weapon_wheel_init_pal(void);
extern void UpdateRadialMenuSelection_pal(void);
extern int DrawRadialSelectorPanel_pal(void);

/* giant_clank_update_weapons_pal, the PAL copy of giant_clank_update_weapons: the same C, where the fade rates
   0.07f and 0.13f become 0.08400001f and 0.156f, the timer 5 becomes 4, and the three call
   arguments 7, 8 and 9 become 6, 7 and 7. fast_dec_word_timer is declared int, as at its other call
   sites: the ignored result keeps $v0 from the base load after the call. */
/* the two calls whose targets differ between levels 22 and 23 */
extern void keyed_object_place_any(void *, void *, int);
extern void homing_projectile_spawn_any(void *, void *, int, int, int);

/* The two weapons of Giant Clank. Triangle throws a bomb, and Circle shoots from both hands while it is held: the
   shooting is a second animation that fades in and out over his own. */
void giant_clank_update_weapons_pal(void) {
    float v[4];
    int available;
    int i;

    if (g_hero.move_lock_timer)
        return;
    if (g_hero.state.current == 1 && PadPressedWithin(PAD_TRIANGLE, 6, 0) && !player_slot_has_object(g_hero.moby) &&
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
                    ApproachValue(&g_hero.giant_clank_shoot_anim->weight, 0, PAL_SPEED(0.07f));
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
                    ApproachValue(&g_hero.giant_clank_shoot_anim->weight, 0, PAL_SPEED(0.07f));
                }
            } else
                g_hero.giant_clank_shoots = 0;
        } else if (g_hero.giant_clank_ammo->ammo)
            g_hero.giant_clank_shoot_ends = 0;
    }
    if (!g_hero.giant_clank_shoots && available && PadPressedWithin(PAD_CIRCLE, 7, 0)) {
        MobyAnimSlot *effect_slot = allocate_moby_animation_slot(g_hero.moby, 2);
        g_hero.giant_clank_shoot_ends = 0;
        g_hero.giant_clank_shoot_anim = effect_slot;
        if (effect_slot) {
            g_hero.giant_clank_shoots = 1;
            initialize_moby_animation_blend(g_hero.moby, effect_slot, 13, 0, 7, 1);
        }
    }
    if (!g_hero.giant_clank_shoots || !g_hero.giant_clank_shoot_anim || g_hero.giant_clank_shoot_ends)
        return;
    ApproachValue(&g_hero.giant_clank_shoot_anim->weight, 1, 0.156f);
    g_hero.giant_clank_shoot_anim->speed = 2;
    AdvanceAndDecodeAnimationFrames(g_hero.moby, g_hero.giant_clank_shoot_anim);
    fast_dec_word_timer(&g_hero.giant_clank_shoot_timer);
    if (g_hero.giant_clank_shoot_anim->next_frame == 4 && !g_hero.giant_clank_shoot_timer) {
        g_hero.giant_clank_shoot_timer = 4;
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

/* Gives the hero another form (enum HeroForm) and the moby that goes with it, and starts it in the state entryId.
   Each part takes the address of g_hero again: that gives the game's code. */
void hero_start_in_form_pal(int mode, int entryId, void *mobyArg) {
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
            hud_set_slot_contents(0x23, 0, &weapon_wheel_init_pal, &UpdateRadialMenuSelection_pal,
                          &DrawRadialSelectorPanel_pal, 0, 0);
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
