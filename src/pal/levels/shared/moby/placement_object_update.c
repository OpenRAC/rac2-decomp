#include "common.h"
#include "enums/hero_state.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "pvars/placement_object.h"
#include "game/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/enemies.h"
#include "game/render.h"

extern int *g_placement_object_current __attribute__((sda));
extern int g_current_game_mode_l00;
extern int g_requested_game_mode_l00;
extern int g_hollow_world_l00;
extern void CalculateAimedLaunchVelocity(void *out, void *pos, int a, int b, float c, float d, float e, float f);
extern int coll_trace_projectile_to_impact_pal(void *a, void *b, void *c, void *d, void *e, void *f, void *g, float h);
extern void start_equipped_item_animation_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern void object_run_effect_if_active_pal(char *arg);

/* per-frame update of a four-state object: probes the ground below it (ctx+44 set means
   "not usable now": global flags, a blocking surface, some player states or attached/hit
   object types, or a ground normal too steep), then 0/1 wait for the player's input to
   start (player+0x1E0 = 120 and a sound), 2 spawns a spider_bot_create object after the
   ctx+32 timer, 3 returns to 1 after the timer; g_hero is the player block */
void placement_object_update_pal(Moby *obj)
{
    float pos[4], offset[4], normal[4];
    Moby *hit;
    int surface, blocked, ready;
    PlacementObjectVars *ctx = obj->pvars;

    {
        Hero *player = ((u8 *)&g_hero);

        if (player->items[0].state == HERO_ITEM_RELEASED)
            g_placement_object_current = 0;
        moby_transform_joint_to_world(obj, 0, pos);
        ctx->is_shown = 0;
        CalculateAimedLaunchVelocity(offset, pos, 0, 0, 1.6f, player->state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 4.5f,
                      PAL_SPEED(PER_SEC(8)), 0.0044f);
    }
    ctx->has_hit = coll_trace_projectile_to_impact_pal(pos, offset, ctx, ctx->normal, obj, &hit, &surface, 0.0044f);
    blocked = weapon_get_group(surface);
    if (g_current_game_mode_l00 != GAME_MODE_PLAY || g_requested_game_mode_l00 != -2)
        ctx->is_shown = 1;
    if (g_hollow_world_l00 != 0 && ctx->hero_distance < 462.43f)
        ctx->is_shown = 1;
    if (blocked || ctx->has_hit == 0 || ctx->is_valid == 0) {
        ctx->is_shown = 1;
    } else {
        int state = g_hero.state.current;
        Moby *attached;

        if (state == HERO_STATE_GRIND_JUMP || state == HERO_STATE_GRIND_HURT || state == HERO_STATE_GRIND || state == HERO_STATE_GRIND_RAIL_TRANSFER || state == HERO_STATE_GRIND_ATTACK || state == HERO_STATE_FALL
            || state == HERO_STATE_FATAL_FALL || state == HERO_STATE_BOUNCE_JUMP) {
            ctx->is_shown = 1;
        } else if (((attached = g_hero.ground_moby) != 0
                    && (attached->oclass == MOBY_CLASS_TAXI || attached->oclass == MOBY_CLASS_FLOATING_PLATFORM))
                   || (hit != 0 && (hit->oclass == MOBY_CLASS_FLOATING_PLATFORM || hit->oclass == MOBY_CLASS_YAW_SPINNER))) {
            ctx->is_shown = 1;
        } else {
            moby_get_facing_direction(ctx, normal);
            if (FastVecDot(ctx->normal, normal) < 0.75f)
                ctx->is_shown = 1;
        }
    }

    ready = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown))
            ready = 0;
    } else {
        g_hero.weapon_cooldown = 33;
    }
    switch (obj->state) {
    case 0:
        g_placement_object_current = (int *)obj;
        obj->state = 1;
        ctx->is_valid = 1;
        ctx->has_hit = 0;
    case 1: {

        if ((g_pad_state.pressed & g_hero.items[0].button_mask) && ready && !g_hero.item_use_locked
            && !ctx->is_shown) {
            if (weapon_spend_ammo(-1, 1)) {
                g_hero.move_lock_timer = 120;
                ForceClaimNotice(6, 0, 1);
                start_equipped_item_animation_pal();
                obj->state = 2;
                ctx->timer = 10;
                ctx->is_valid = 0;
            } else {
                PlayMobySound(0, 0, obj);
            }
        }
        break;
    }
    case 2:
        if (fast_dec_word_timer(&ctx->timer)) {
            char *spawn = spider_bot_create(pos, offset);

            *(char **)(spawn + 0xB8) = obj;
            cancel_hero_item_animation_pal();
            obj->state = 3;
            ctx->timer = 4;
        }
        break;
    case 3:
        if (fast_dec_word_timer(&ctx->timer))
            obj->state = 1;
        break;
    }
    gfx_register_overlay_draw_callback(object_run_effect_if_active_pal, obj);
}

extern void linked_object_activate_data(void);
extern int g_level_data_pointer __attribute__((sda));

/* Writes the object's state byte (7 when arg0 is zero, 5 otherwise), lets the shared
 * updater run, then writes the caller's value in the object's slot - 10 when it is -1. */
void global_object_start_pal(int is_active, int frames)
{
    Moby *moby = g_level_data_pointer;
    int duration = frames;
    char *vars;

    if (moby == 0)
        return;
    vars = moby->pvars;
    if (is_active != 0)
        moby->state = 5;
    else
        moby->state = 7;
    linked_object_activate_data();
    if (duration != -1)
        *(int *)(vars + 0x60) = ((s32)(duration) * 5 + 2) / 6;
    else
        *(int *)(vars + 0x60) = 8;
}
