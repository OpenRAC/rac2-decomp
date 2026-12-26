#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PlacementObjectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} PlacementObjectVars;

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
    unsigned char *p = g_global_object_data;
    int *o;

    if (!p) {
        return;
    }
    o = *(int **)(p + 104);
    p[32] = (arg != 0) ? 5 : 7;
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

extern float func_002EE2B0(char *a, char *b);
extern void func_00381F80(char *a, char *b);

/* walks the object list once the shared flag is set, stopping at either special state and
   otherwise acting on the entries whose handle reports type 0x13 */
void nearby_typed_objects_notify(char *arg)
{
    char *o;

    if ((D_L00_001B19C8_1[0] & 1) == 0)
        return;

    for (o = D_L00_001B1EA8_1[0]; o != 0; o = *(char **)(o + 40)) {
        unsigned char state = *(unsigned char *)(o + 32);

        if (state == 0xFE)
            return;
        if (state == 0xFD)
            return;
        if (o == 0 || *(int *)(o + 36) == 0 || *(short *)(*(int *)(o + 36) + 70) != 0x13)
            continue;
        if (func_002EE2B0(o + 16, arg + 16) < g_nearby_object_notify_range)
            func_00381F80(o, arg);
    }
}

extern int g_pad_held_flags __attribute__((nosda));
extern int g_game_l00_mode;
extern int g_input_lock_state;
extern int g_hero_action_blocked_flag;
extern void CalculateAimedLaunchVelocity(void *out, void *pos, int a, int b, float c, float d, float e, float f);
extern int coll_trace_projectile_to_impact(void *a, void *b, void *c, void *d, void *e, void *f, void *g, float h);
extern int weapon_get_group(int surface);
extern void moby_get_facing_direction(void *a, void *b);
extern float FastVecDot(void *a, void *b);
extern int fast_dec_word_timer(void *timer);
extern int weapon_spend_ammo(int a, int b);
extern int ForceClaimNotice(int a, int b, int c);
extern void start_equipped_item_animation(void);
extern int PlayMobySound(int a, int b, void *obj);
extern void cancel_hero_item_animation(void);
extern char *spider_bot_create(void *pos, void *offset);
/* func_L00_002E6EF8 in most levels; another function in levels 08, 09, 19 and 30 */
extern void ref_L00_004029E8_00(void (*f)(char *), char *arg);
extern void object_run_effect_if_active(char *arg);

/* per-frame update of a four-state object: probes the ground below it (ctx+44 set means
   "not usable now": global flags, a blocking surface, some player states or attached/hit
   object types, or a ground normal too steep), then 0/1 wait for the player's input to
   start (player+0x1E0 = 120 and a sound), 2 spawns a func_L00_004005B0 object after the
   ctx+32 timer, 3 returns to 1 after the timer; g_hero is the player block */
void placement_object_update(Moby *obj)
{
    float pos[4], offset[4], normal[4];
    char *hit;
    int surface, blocked, ready;
    PlacementObjectVars *ctx = obj->pvars;

    {
        Hero *player = &g_hero;

        if (player->items[0].state == HERO_ITEM_RELEASED)
            g_placement_object_current = 0;
        moby_transform_joint_to_world(obj, 0, pos);
        ctx->unk_2C = 0;
        CalculateAimedLaunchVelocity(offset, pos, 0, 0, 1.6f, player->state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 4.5f,
                      0.13333334f, 0.0030555557f);
    }
    ctx->unk_24 = coll_trace_projectile_to_impact(pos, offset, ctx, ctx->normal, obj, &hit, &surface, 0.0030555557f);
    blocked = weapon_get_group(surface);
    if (g_game_l00_mode != 0 || g_input_lock_state != -2)
        ctx->unk_2C = 1;
    if (g_hero_action_blocked_flag != 0 && ctx->unk_08 < 462.43f)
        ctx->unk_2C = 1;
    if (blocked || ctx->unk_24 == 0 || ctx->unk_28 == 0) {
        ctx->unk_2C = 1;
    } else {
        Hero *player = &g_hero;
        int state = player->state.current;
        char *attached;

        if (state == 40 || state == 62 || state == 39 || state == 41 || state == 42 || state == 6
            || state == 116 || state == 129) {
            ctx->unk_2C = 1;
        } else if (((attached = player->ground_moby) != 0
                    && (*(short *)(attached + 170) == MOBY_CLASS_TAXI || *(short *)(attached + 170) == 0xB21 /* moby class 2849 */))
                   || (hit != 0 && (*(short *)(hit + 170) == 0xB21 /* moby class 2849 */ || *(short *)(hit + 170) == 0xB5B /* moby class 2907 */))) {
            ctx->unk_2C = 1;
        } else {
            moby_get_facing_direction(ctx, normal);
            if (FastVecDot(ctx->normal, normal) < 0.75f)
                ctx->unk_2C = 1;
        }
    }
    {
        Hero *player = &g_hero;

        ready = 1;
        if (player->state.current == HERO_STATE_LOOK_WITH_WEAPON) {
            if (!fast_dec_word_timer(&player->weapon_cooldown))
                ready = 0;
        } else {
            player->weapon_cooldown = 40;
        }
    }
    switch (obj->state) {
    case 0:
        g_placement_object_current = (int *)obj;
        obj->state = 1;
        ctx->unk_28 = 1;
        ctx->unk_24 = 0;
    case 1: {
        Hero *player = &g_hero;

        if ((g_pad_held_flags & player->items[0].button_mask) && ready && !player->item_use_locked
            && !ctx->unk_2C) {
            if (weapon_spend_ammo(-1, 1)) {
                player->move_lock_timer = 120;
                ForceClaimNotice(6, 0, 1);
                start_equipped_item_animation();
                obj->state = 2;
                ctx->timer = 12;
                ctx->unk_28 = 0;
            } else {
                PlayMobySound(0, 0, obj);
            }
        }
        break;
    }
    case 2:
        if (fast_dec_word_timer(&ctx->timer)) {
            char *spawn = spider_bot_create(pos, offset);

            *(char **)(spawn + 184) = obj;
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
