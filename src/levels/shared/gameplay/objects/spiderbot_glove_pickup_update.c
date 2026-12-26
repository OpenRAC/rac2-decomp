#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpiderbotGloveVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} SpiderbotGloveVars;

extern int fast_dec_word_timer(char *);
extern void CalculateAimedLaunchVelocity(void *, void *, int, int, float, float, float, float);
extern int coll_trace_projectile_to_impact(void *, void *, void *, void *, void *, char **, int *, float);
extern int weapon_get_group(int);
extern void moby_get_facing_direction(void *, void *);
extern float FastVecDot(void *, void *);
extern int weapon_spend_ammo(int, int);
extern int ForceClaimNotice(int, int, int);
extern void start_equipped_item_animation(void);
extern void cancel_hero_item_animation(void);
extern int PlayMobySound(int, int, void *);
extern char *spider_bot_spawn(void *, void *);
extern void ref_L00_003B7D48_00(void (*)(void *), void *);
extern void helper_update_hit_test(void *);
typedef struct OBJ2 {
    char pad0[0x28];
    int f28;
    char pad1[0x68 - 0x2C];
    struct OBJ2 *f68;
} OBJ2;

extern OBJ2 *g_active_pickup_object __attribute__((sda));
extern int g_game_l00_mode MACRO_ADDR;
extern int g_input_lock_state MACRO_ADDR;
extern int g_hero_action_blocked_flag MACRO_ADDR;
extern int g_pad_held_flags NOT_SDA;

/* Updates the Spiderbot Glove: traces where a thrown bot would land and marks the throw blocked
   when the hero's state or what it would hit forbids it. A button press then spends ammo and, 12
   frames later, spawns a spider bot. */
void spiderbot_glove_pickup_update(Moby *moby) {
    float pos[4], velocity_storage[4], normal[4];
    float *launch_velocity;
    char *hit;
    int aux;
    SpiderbotGloveVars *vars = moby->pvars;
    int result, state, ready;
    float height;

    {
        Hero *hero = &g_hero;

        if (hero->items[0].state == HERO_ITEM_RELEASED)
            g_active_pickup_object = 0;
        moby_transform_joint_to_world(moby, 0, pos);
        vars->unk_2C = 0;
        launch_velocity = velocity_storage;
        height = (hero->state.current == HERO_STATE_LOOK_WITH_WEAPON) ? 11.0f : 4.5f;
        CalculateAimedLaunchVelocity(launch_velocity, pos, 0, 0, 1.6f, height, 0.13333334028720856f, 0.003055555745959282f);
    }
    vars->unk_24 = coll_trace_projectile_to_impact(pos, launch_velocity, vars, vars->normal, moby, &hit, &aux, 0.003055555745959282f);
    result = weapon_get_group(aux);
    if (g_game_l00_mode || g_input_lock_state != -2)
        vars->unk_2C = 1;
    if (g_hero_action_blocked_flag && vars->unk_08 < 462.42999267578125f)
        vars->unk_2C = 1;
    if (result || !vars->unk_24 || !vars->unk_28)
        goto blocked;
    {
        Hero *hero = &g_hero;

        state = hero->state.current;
        if (state == 40 || state == 62 || state == 39 || state == 41 || state == 42 || state == 6 ||
            state == 116 || state == 129)
            goto blocked;
        if (hero->ground_moby && (hero->ground_moby->oclass == MOBY_CLASS_TAXI ||
                                      hero->ground_moby->oclass == 0xB21 /* moby class 2849 */))
            goto blocked;
        if (hit && (*(short *)(hit + 0xAA) == 0xB21 /* moby class 2849 */ || *(short *)(hit + 0xAA) == 0xB5B /* moby class 2907 */))
            goto blocked;
    }
    moby_get_facing_direction(vars, normal);
    if (!(FastVecDot(vars->normal, normal) < 0.75f))
        goto timer;
blocked:
    vars->unk_2C = 1;
timer:
    {
        Hero *hero = &g_hero;

        ready = 1;
        if (hero->state.current == HERO_STATE_LOOK_WITH_WEAPON) {
            if (!fast_dec_word_timer(&hero->weapon_cooldown))
                ready = 0;
        } else
            hero->weapon_cooldown = 40;
    }
    switch (moby->state) {
    case 0:
        g_active_pickup_object = (OBJ2 *)moby;
        moby->state = 1;
        vars->unk_28 = 1;
        vars->unk_24 = 0;
        /* falls through */
    case 1: {
        Hero *hero = &g_hero;

        if ((g_pad_held_flags & hero->items[0].button_mask) && !hero->item_use_locked &&
            !vars->unk_2C && ready) {
            if (weapon_spend_ammo(-1, 1)) {
                hero->move_lock_timer = 120;
                ForceClaimNotice(6, 0, 1);
                hero->item_select_unlock_timer = 0;
                start_equipped_item_animation();
                moby->state = 2;
                vars->timer = 12;
                vars->unk_28 = 0;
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
