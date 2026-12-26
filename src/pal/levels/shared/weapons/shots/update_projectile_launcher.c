#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateProjectileLauncherVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
} UpdateProjectileLauncherVars;

typedef struct AnalysisOwner {
    unsigned char prefix_00[0x68];
    void *context_68;
} AnalysisOwner;
extern unsigned int g_pad_pressed_flags;
extern void CalculateAimedLaunchVelocity(void *, void *, void *, float, float, float, float, void *);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, void *, int, int, float);
extern int fast_dec_word_timer(int *), weapon_spend_ammo(int, int);
extern void cancel_hero_item_animation_pal(void), start_equipped_item_animation_pal(void);
extern int PlayMobySound(int, int, char *);
extern char *decoy_create_projectile(char *, char *);
extern void ref_L00_0039D110_00(void *, void *);
extern void decoy_glove_draw_projectile_pal(AnalysisOwner *);

/* func_L00_0039B288 is defined in L00_0039B288-g8.c. */


/* Aims and launches the actor's projectile in response to the shared input gate. */
void UpdateProjectileLauncher_pal(Moby *actor)
{
    UpdateProjectileLauncherVars *state = actor->pvars;
    char position[16], direction[16];
    int ready;
    moby_transform_joint_to_world(actor, 0, position);
    CalculateAimedLaunchVelocity(direction, position, 0, 1.5f, g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 5.0f, 0.20000002f, 0.0044f, 0);
    ready = 1;
    state->unk_24 = coll_trace_projectile_to_impact_pal(position, direction, state, state->unk_10, actor, 0, 0, 0.0044f);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) ready = 0;
    }
    else g_hero.weapon_cooldown = 33;
    switch (actor->state) {
    case 0:
        actor->state = 1;
        state->unk_24 = 0;
    case 1:
        if ((g_pad_pressed_flags & g_hero.items[0].button_mask) == 0 || g_hero.item_use_locked || g_hero.items[0].ready_frames < 8 || !ready) break;
        if (weapon_spend_ammo(-1, 1)) {
            start_equipped_item_animation_pal();
            actor->state = 2;
            state->timer = 17;
            break;
        }
        PlayMobySound(2, 0, actor);
        break;
    case 2:
        if (!fast_dec_word_timer((int *)&state->timer)) break;
        *(char **)(decoy_create_projectile(position, direction) + 0xB8) = actor;
        cancel_hero_item_animation_pal();
        actor->state = 3;
        state->timer = 8;
        break;
    case 3:
        if (fast_dec_word_timer((int *)&state->timer)) actor->state = 1;
        break;
    }
    ref_L00_0039D110_00(decoy_glove_draw_projectile_pal, actor);
}
