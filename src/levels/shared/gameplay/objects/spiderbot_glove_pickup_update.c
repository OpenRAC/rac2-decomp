#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "structs/pad.h"
#include "pvars/spiderbot_glove.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/collision.h"
#include "globals/active_pickup_object.h"

extern void CalculateAimedLaunchVelocity(void *, void *, int, float, float, float, float, int);
extern char *spider_bot_spawn(void *, void *);
extern void ref_L00_003B7D48_00(void (*)(void *), void *);
extern void helper_update_hit_test(void *);

extern ActivePickupObject *g_active_pickup_object __attribute__((sda));
extern int g_current_game_mode_l00 MACRO_ADDR;
extern int g_requested_game_mode_l00 MACRO_ADDR;
extern int g_hollow_world_l00 MACRO_ADDR;

/* Updates the Spiderbot Glove: traces where a thrown bot would land and marks the throw blocked
   when the hero's state or what it would hit forbids it. A button press then spends ammo and, 12
   frames later, spawns a spider bot. */
void spiderbot_glove_pickup_update(Moby *moby) {
    float pos[4], velocity_storage[4], normal[4];
    float *launch_velocity;
    Moby *hit;
    int aux;
    SpiderbotGloveVars *vars = moby->pvars;
    int result, state, ready;
    float height;


    if (g_hero.items[0].state == HERO_ITEM_RELEASED)
        g_active_pickup_object = 0;
    moby_transform_joint_to_world(moby, 0, pos);
    vars->is_shown = 0;
    launch_velocity = velocity_storage;
    height = (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) ? 11.0f : 4.5f;
    CalculateAimedLaunchVelocity(launch_velocity, pos, 0, 1.6f, height, PER_SEC(8), PER_SEC_SQ(11), 0);
    vars->has_hit = coll_trace_projectile_to_impact(pos, launch_velocity, vars, vars->normal, moby, &hit, &aux, PER_SEC_SQ(11));
    result = weapon_get_group(aux);
    if (g_current_game_mode_l00 || g_requested_game_mode_l00 != -2)
        vars->is_shown = 1;
    if (g_hollow_world_l00 && vars->hero_distance < 462.43f)
        vars->is_shown = 1;
    if (result || !vars->has_hit || !vars->is_valid)
        goto blocked;

    state = g_hero.state.current;
    if (state == HERO_STATE_GRIND_JUMP || state == HERO_STATE_GRIND_HURT || state == HERO_STATE_GRIND || state == HERO_STATE_GRIND_RAIL_TRANSFER || state == HERO_STATE_GRIND_ATTACK || state == HERO_STATE_FALL ||
        state == HERO_STATE_FATAL_FALL || state == HERO_STATE_BOUNCE_JUMP)
        goto blocked;
    if (g_hero.ground_moby && (g_hero.ground_moby->oclass == MOBY_CLASS_TAXI ||
                                  g_hero.ground_moby->oclass == MOBY_CLASS_FLOATING_PLATFORM))
        goto blocked;
    if (hit && (hit->oclass == MOBY_CLASS_FLOATING_PLATFORM || hit->oclass == 0xB5B /* moby class 2907 */))
        goto blocked;
    moby_get_facing_direction(vars, normal);
    if (!(FastVecDot(vars->normal, normal) < 0.75f))
        goto timer;
blocked:
    vars->is_shown = 1;
timer:

    ready = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown))
            ready = 0;
    } else
        g_hero.weapon_cooldown = 40;
    switch (moby->state) {
    case 0:
        g_active_pickup_object = (ActivePickupObject *)moby;
        moby->state = 1;
        vars->is_valid = 1;
        vars->has_hit = 0;
        /* falls through */
    case 1: {

        if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !g_hero.item_use_locked &&
            !vars->is_shown && ready) {
            if (weapon_spend_ammo(-1, 1)) {
                g_hero.move_lock_timer = 120;
                ForceClaimNotice(6, 0, 1);
                g_hero.item_select_unlock_timer = 0;
                start_equipped_item_animation();
                moby->state = 2;
                vars->timer = 12;
                vars->is_valid = 0;
            } else
                PlayMobySound(0, 0, moby);
        }
        break;
    }
    case 2:
        if (fast_dec_word_timer(&vars->timer)) {
            char *bot = spider_bot_spawn(pos, launch_velocity);

            if (bot)
                *(char **)(bot + 0xB8) = moby;
            PlayMobySound(1, 0, moby);
            cancel_hero_item_animation();
            moby->state = 3;
            vars->timer = 5;
        }
        break;
    case 3:
        if (fast_dec_word_timer(&vars->timer))
            moby->state = 1;
        break;
    }
    ref_L00_003B7D48_00(helper_update_hit_test, moby);
}
