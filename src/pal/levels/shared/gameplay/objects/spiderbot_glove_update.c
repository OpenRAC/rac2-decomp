#include "common.h"
#include "pal_units.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "structs/pad.h"
#include "globals/active_pickup_object.h"

#include "pvars/spiderbot_glove.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void CalculateAimedLaunchVelocity(void *, void *, int, int, float, float, float, float);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, void *, char **, int *, float);
extern void start_equipped_item_animation_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern char *spider_bot_spawn(void *, void *);
extern void ref_L00_003B7D48_00(void (*)(void *), void *);
extern void helper_update_hit_test_pal(void *);
extern ActivePickupObject *g_active_pickup_object __attribute__((sda));
extern int g_current_game_mode_l00 MACRO_ADDR;
extern int g_requested_game_mode_l00 MACRO_ADDR;
extern int g_hollow_world_l00 MACRO_ADDR;

/* Updates the Spiderbot Glove pickup: checks that the hero may use it, lets the hero grab it with the button, and plays its use effect (PAL). */
void spiderbot_glove_update_pal(Moby *moby) {
    float pos[4], sweep_storage[4], normal[4];
    float *sweep;
    Moby *hit;
    int aux;
    SpiderbotGloveVars *moby_vars = moby->pvars;
    int result, state, ready;
    float height;


    if (g_hero.items[0].state == HERO_ITEM_RELEASED)
        g_active_pickup_object = 0;
    moby_transform_joint_to_world(moby, 0, pos);
    moby_vars->is_shown = 0;
    sweep = sweep_storage;
    height = (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) ? 11.0f : 4.5f;
    CalculateAimedLaunchVelocity(sweep, pos, 0, 0, 1.6f, height, PAL_SPEED(PER_SEC(8)), 0.0044f);
    moby_vars->has_hit = coll_trace_projectile_to_impact_pal(pos, sweep, moby_vars, moby_vars->normal, moby, &hit, &aux, 0.0044f);
    result = weapon_get_group(aux);
    if (g_current_game_mode_l00 || g_requested_game_mode_l00 != -2)
        moby_vars->is_shown = 1;
    if (g_hollow_world_l00 && moby_vars->hero_distance < 462.43f)
        moby_vars->is_shown = 1;
    if (result || !moby_vars->has_hit || !moby_vars->is_valid)
        goto blocked;

    state = g_hero.state.current;
    if (state == HERO_STATE_GRIND_JUMP || state == HERO_STATE_GRIND_HURT || state == HERO_STATE_GRIND || state == HERO_STATE_GRIND_RAIL_TRANSFER || state == HERO_STATE_GRIND_ATTACK || state == HERO_STATE_FALL ||
        state == HERO_STATE_FATAL_FALL || state == HERO_STATE_BOUNCE_JUMP)
        goto blocked;
    if (g_hero.ground_moby && (g_hero.ground_moby->oclass == MOBY_CLASS_TAXI ||
                                  g_hero.ground_moby->oclass == MOBY_CLASS_FLOATING_PLATFORM))
        goto blocked;
    if (hit && (hit->oclass == MOBY_CLASS_FLOATING_PLATFORM || hit->oclass == 0xB5B))
        goto blocked;
    moby_get_facing_direction(moby_vars, normal);
    if (!(FastVecDot(moby_vars->normal, normal) < 0.75f))
        goto timer;
blocked:
    moby_vars->is_shown = 1;
timer:

    ready = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown))
            ready = 0;
    } else
        g_hero.weapon_cooldown = 33;
    switch (moby->state) {
    case 0:
        g_active_pickup_object = (ActivePickupObject *)moby;
        moby->state = 1;
        moby_vars->is_valid = 1;
        moby_vars->has_hit = 0;
        /* falls through */
    case 1: {

        if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !g_hero.item_use_locked &&
            !moby_vars->is_shown && ready) {
            if (weapon_spend_ammo(-1, 1)) {
                g_hero.move_lock_timer = 120;
                ForceClaimNotice(6, 0, 1);
                g_hero.item_select_unlock_timer = 0;
                start_equipped_item_animation_pal();
                moby->state = 2;
                moby_vars->timer = 10;
                moby_vars->is_valid = 0;
            } else
                PlayMobySound(0, 0, moby);
        }
        break;
    }
    case 2:
        if (fast_dec_word_timer(&moby_vars->timer)) {
            Moby *effect_moby = spider_bot_spawn(pos, sweep);

            if (effect_moby)
                effect_moby->parent = moby;
            PlayMobySound(1, 0, moby);
            cancel_hero_item_animation_pal();
            moby->state = 3;
            moby_vars->timer = 4;
        }
        break;
    case 3:
        if (fast_dec_word_timer(&moby_vars->timer))
            moby->state = 1;
        break;
    }
    ref_L00_003B7D48_00(helper_update_hit_test_pal, moby);
}
