#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpiderbotGloveUpdateVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} SpiderbotGloveUpdateVars;

extern int fast_dec_word_timer(char *);
extern void CalculateAimedLaunchVelocity(void *, void *, int, int, float, float, float, float);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, void *, char **, int *, float);
extern int weapon_get_group(int);
extern void moby_get_facing_direction(void *, void *);
extern float FastVecDot(void *, void *);
extern int weapon_spend_ammo(int, int);
extern int ForceClaimNotice(int, int, int);
extern void start_equipped_item_animation_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern int PlayMobySound(int, int, void *);
extern char *spider_bot_spawn(void *, void *);
extern void ref_L00_003B7D48_00(void (*)(void *), void *);
extern void helper_update_hit_test_pal(void *);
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

/* Updates the Spiderbot Glove pickup: checks that the hero may use it, lets the hero grab it with the button, and plays its use effect (PAL). */
void spiderbot_glove_update_pal(Moby *moby) {
    float pos[4], sweep_storage[4], normal[4];
    float *sweep;
    char *hit;
    int aux;
    SpiderbotGloveUpdateVars *moby_vars = moby->pvars;
    int result, state, ready;
    float height;

    {
        Hero *hero = &g_hero;

        if (hero->items[0].state == HERO_ITEM_RELEASED)
            g_active_pickup_object = 0;
        moby_transform_joint_to_world(moby, 0, pos);
        moby_vars->unk_2C = 0;
        sweep = sweep_storage;
        height = (hero->state.current == HERO_STATE_LOOK_WITH_WEAPON) ? 11.0f : 4.5f;
        CalculateAimedLaunchVelocity(sweep, pos, 0, 0, 1.6f, height, 0.16000001f, 0.0044f);
    }
    moby_vars->unk_24 = coll_trace_projectile_to_impact_pal(pos, sweep, moby_vars, moby_vars->unk_10, moby, &hit, &aux, 0.0044f);
    result = weapon_get_group(aux);
    if (g_game_l00_mode || g_input_lock_state != -2)
        moby_vars->unk_2C = 1;
    if (g_hero_action_blocked_flag && moby_vars->unk_08 < 462.42999267578125f)
        moby_vars->unk_2C = 1;
    if (result || !moby_vars->unk_24 || !moby_vars->unk_28)
        goto blocked;
    {
        Hero *hero = &g_hero;

        state = hero->state.current;
        if (state == 40 || state == 62 || state == 39 || state == 41 || state == 42 || state == 6 ||
            state == 116 || state == 129)
            goto blocked;
        if (hero->ground_moby && (hero->ground_moby->oclass == MOBY_CLASS_TAXI ||
                                      hero->ground_moby->oclass == 0xB21))
            goto blocked;
        if (hit && (*(short *)(hit + 0xAA) == 0xB21 || *(short *)(hit + 0xAA) == 0xB5B))
            goto blocked;
    }
    moby_get_facing_direction(moby_vars, normal);
    if (!(FastVecDot(moby_vars->unk_10, normal) < 0.75f))
        goto timer;
blocked:
    moby_vars->unk_2C = 1;
timer:
    {
        Hero *hero = &g_hero;

        ready = 1;
        if (hero->state.current == HERO_STATE_LOOK_WITH_WEAPON) {
            if (!fast_dec_word_timer(&hero->weapon_cooldown))
                ready = 0;
        } else
            hero->weapon_cooldown = 33;
    }
    switch (moby->state) {
    case 0:
        g_active_pickup_object = (OBJ2 *)moby;
        moby->state = 1;
        moby_vars->unk_28 = 1;
        moby_vars->unk_24 = 0;
        /* falls through */
    case 1: {
        Hero *hero = &g_hero;

        if ((g_pad_held_flags & hero->items[0].button_mask) && !hero->item_use_locked &&
            !moby_vars->unk_2C && ready) {
            if (weapon_spend_ammo(-1, 1)) {
                hero->move_lock_timer = 120;
                ForceClaimNotice(6, 0, 1);
                hero->item_select_unlock_timer = 0;
                start_equipped_item_animation_pal();
                moby->state = 2;
                moby_vars->timer = 10;
                moby_vars->unk_28 = 0;
            } else
                PlayMobySound(0, 0, moby);
        }
        break;
    }
    case 2:
        if (fast_dec_word_timer(&moby_vars->timer)) {
            char *effect_moby = spider_bot_spawn(pos, sweep);

            if (effect_moby)
                *(char **)(effect_moby + 0xB8) = moby;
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
