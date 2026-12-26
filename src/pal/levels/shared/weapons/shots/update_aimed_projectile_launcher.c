#include "common.h"
#include "pal_units.h"
#include "pvars/aimed_projectile_launcher.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/hero.h"
#include "structs/throw_target.h"

extern void CalculateAimedLaunchVelocity(void *, void *, void *, float, float, float, float, void *);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, void *, int, int, float);
extern void cancel_hero_item_animation_pal(void), start_equipped_item_animation_pal(void);
typedef struct { float value[3]; } QuerySettings;
extern QuerySettings g_fin_query_settings;
extern char *SelectBestTargetInCone(void *, void *, int *, void *, int, int, float, float, float, float, float, int, void *);
extern char *part_l00_spawn_spinning_debris_pal(char *, char *);
extern void ref_L00_00397E60_00(void *, void *);
extern void bomb_glove_draw_projectile_pal(Moby *);

/* Selects an aim target before advancing the projectile launcher state. */
void UpdateAimedProjectileLauncher_pal(Moby *actor)
{
    AimedProjectileLauncherVars *state = actor->pvars;
    char position[16];
    QuerySettings settings;
    char direction[16];
    int found_count;
    char *target;
    int ready;
    moby_transform_joint_to_world(actor, 0, position);
    settings = g_fin_query_settings;
    target = SelectBestTargetInCone(actor->position, g_hero.facing, &found_count, 0, 0, 0,
                          0.3926991f, 0.7853982f, 11.1f, 0.0f, 0.0f, 0, &settings);
    CalculateAimedLaunchVelocity(direction, position, target, 1.5f, g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 10.0f, PAL_SPEED(PER_SEC(10)), 0.0044f, 0);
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
        if ((g_pad_state.held & g_hero.items[0].button_mask) == 0 || g_hero.item_use_locked || g_hero.items[0].ready_frames < 19 || !ready) break;
        if (weapon_spend_ammo(-1, 1)) {
            start_equipped_item_animation_pal();
            actor->state = 2;
            state->timer = 17;
            break;
        }
        if (g_pad_state.pressed & g_hero.items[0].button_mask) PlayMobySound(2, 0, actor);
        break;
    case 2:
        if (!fast_dec_word_timer((int *)&state->timer)) break;
        *(char **)(part_l00_spawn_spinning_debris_pal(position, direction) + 0xB8) = actor;
        cancel_hero_item_animation_pal();
        actor->state = 3;
        state->timer = 8;
        break;
    case 3:
        if (fast_dec_word_timer((int *)&state->timer)) actor->state = 1;
        break;
    }
    ref_L00_00397E60_00(bomb_glove_draw_projectile_pal, actor);
}

extern void part_draw_spinning_billboard_pair_pal(float scale, ThrowTarget *target,
                                    float *vector, int mode);
extern void bomb_glove_draw_projectile(Moby *);

void bomb_glove_draw_projectile_pal(Moby *owner)
{
    ThrowTarget *target = owner->pvars;
    if (target->will_hit) {
        part_draw_spinning_billboard_pair_pal(1.0f, target, target->normal, 0);
    }
}
