#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "pvars/placement_object.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"


extern unsigned char *g_global_object_data __attribute__((sda));

extern int g_global_object_flag __attribute__((sda));

extern int *g_placement_object_current __attribute__((sda));

/* Tells whether the global object exists and is in one of its three busy states. */
int global_object_is_busy(char *arg)
{
    unsigned char *p = g_global_object_data;
    if (!p) {
        return 0;
    }
    return (unsigned int)(p[32] - 5) < 3;
}

/* Returns the stored flag value if the global object exists, otherwise zero. */
int global_object_get_flag(void)
{
    if (!g_global_object_data) {
        return 0;
    }
    return g_global_object_flag;
}

/* Marks the linked object's private data as active. */
void linked_object_activate_data(char *arg)
{
    int *p = g_placement_object_current;
    if (p) {
        int *q = (int *)p[26];
        q[10] = 1;
    }
}

extern void linked_object_activate_data(char *arg);

/* Puts the global object into its start state and stores a countdown value (10 by default). */
void global_object_start(char *arg, int value)
{
    Moby *p = g_global_object_data;
    int *o;

    if (!p) {
        return;
    }
    o = p->pvars;
    p->state = (arg != 0) ? 5 : 7;
    linked_object_activate_data(arg);
    if (value != -1) {
        o[24] = value;
    } else {
        o[24] = 10;
    }
}

extern int D_L00_001B19C8_1[] __attribute__((sda));
extern char *D_L00_001B1EA8_1[] __attribute__((sda));
extern float g_nearby_object_notify_range __attribute__((sda));

extern int pickup_start_fly_if_idle(char *a, char *b);

/* walks the object list once the shared flag is set, stopping at either special state and
   otherwise acting on the entries whose handle reports type 0x13 */
void nearby_typed_objects_notify(Moby *arg)
{
    Moby *o;

    if ((D_L00_001B19C8_1[0] & 1) == 0)
        return;

    for (o = D_L00_001B1EA8_1[0]; o != 0; o = o->next) {
        unsigned char state = o->state;

        if (state == MOBY_FREE)
            return;
        if (state == MOBY_DELETED)
            return;
        if (o == 0 || (int)o->pclass == 0 || *(short *)((int)o->pclass + 70) != 0x13)
            continue;
        if (fast_vec_dist(o->position, arg->position) < g_nearby_object_notify_range)
            pickup_start_fly_if_idle(o, arg);
    }
}

extern int g_current_game_mode_l00;
extern int g_requested_game_mode_l00;
extern int g_hollow_world_l00;
extern void CalculateAimedLaunchVelocity(void *out, void *pos, int a, float c, float d, float e, float f, int b);
extern void moby_get_facing_direction(void *a, void *b);
extern char *spider_bot_create(void *pos, void *offset);
/* gfx_add_draw_callback_third in most levels; another function in levels 08, 09, 19 and 30 */
extern void ref_L00_004029E8_00(void (*f)(char *), char *arg);
extern void object_run_effect_if_active(char *arg);

/* per-frame update of a four-state object: probes the ground below it (ctx+44 set means
   "not usable now": global flags, a blocking surface, some player states or attached/hit
   object types, or a ground normal too steep), then 0/1 wait for the player's input to
   start (player+0x1E0 = 120 and a sound), 2 spawns a spider_bot_create object after the
   ctx+32 timer, 3 returns to 1 after the timer; g_hero is the player block */
void placement_object_update(Moby *obj)
{
    float pos[4], offset[4], normal[4];
    Moby *hit;
    int surface, blocked, ready;
    PlacementObjectVars *ctx = obj->pvars;


    if (g_hero.items[0].state == HERO_ITEM_RELEASED)
        g_placement_object_current = 0;
    moby_transform_joint_to_world(obj, 0, pos);
    ctx->is_shown = 0;
    CalculateAimedLaunchVelocity(offset, pos, 0, 1.6f, g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 4.5f, PER_SEC(8), PER_SEC_SQ(11), 0);
    ctx->has_hit = coll_trace_projectile_to_impact(pos, offset, ctx, ctx->normal, obj, &hit, &surface, PER_SEC_SQ(11));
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
                   || (hit != 0 && (hit->oclass == MOBY_CLASS_FLOATING_PLATFORM || hit->oclass == 0xB5B /* moby class 2907 */))) {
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
        g_hero.weapon_cooldown = 40;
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
                start_equipped_item_animation();
                obj->state = 2;
                ctx->timer = 12;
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
            cancel_hero_item_animation();
            obj->state = 3;
            ctx->timer = 5;
        }
        break;
    case 3:
        if (fast_dec_word_timer(&ctx->timer))
            obj->state = 1;
        break;
    }
    ref_L00_004029E8_00(object_run_effect_if_active, obj);
}
