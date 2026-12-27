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
#include "game/render.h"

#define THROW_STATE 29 /* HeroState.state in which the throw is faster and has to wait (assumed) */
#define THROW_GRAVITY PER_SEC_SQ(11)
#define ANGLE_22_5 0.3926991f /* 22.5 degrees */
#define ANGLE_45 (PI / 4) /* 45 degrees */
typedef struct {
    float values[3];
} QuerySettings;

extern void CalculateAimedLaunchVelocity(void *, void *, void *, float, float, float, float, void *);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, void *, int, int, float);
extern void cancel_hero_item_animation_pal(void), start_equipped_item_animation_pal(void);
extern QuerySettings g_fin_query_settings;
extern Moby *SelectBestTargetInCone(void *, void *, int *, void *, int, int, float, float, float, float, float, int, void *);
extern char *part_spawn_spinning_debris_l00_pal(char *, char *);
extern void bomb_glove_draw_projectile_pal(Moby *);

/* Selects an aim target before advancing the projectile launcher state. */
void UpdateAimedProjectileLauncher_pal(Moby *moby)
{
    AimedProjectileLauncherVars *vars = moby->pvars;
    f32 position[4];
    QuerySettings settings;
    char direction[16];
    int found_count;
    Moby *target;
    int is_ready;

    moby_transform_joint_to_world(moby, 0, position);
    settings = g_fin_query_settings;
    target = SelectBestTargetInCone(moby->position, g_hero.facing, &found_count, 0, 0, 0,
                          0.3926991f, 0.7853982f, 11.1f, 0.0f, 0.0f, 0, &settings);
    CalculateAimedLaunchVelocity(direction, position, target, 1.5f, g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 10.0f, PAL_SPEED(PER_SEC(10)), 0.0044f, 0);
    is_ready = 1;
    vars->unk_24 = coll_trace_projectile_to_impact_pal(position, direction, vars, vars->unk_10, moby, 0, 0, 0.0044f);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) is_ready = 0;
    }
    else g_hero.weapon_cooldown = 33;
    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->unk_24 = 0;
    case 1:
        if ((g_pad_state.held & g_hero.items[0].button_mask) == 0 || g_hero.item_use_locked || g_hero.items[0].ready_frames < 19 || !is_ready) break;
        if (weapon_spend_ammo(-1, 1)) {
            start_equipped_item_animation_pal();
            moby->state = 2;
            vars->timer = 17;
            break;
        }
        if (g_pad_state.pressed & g_hero.items[0].button_mask) {
            PlayMobySound(2, 0, moby);
        }
        break;
    case 2:
        if (!fast_dec_word_timer(&vars->timer)) break;
        *(char **)(part_spawn_spinning_debris_l00_pal(position, direction) + 0xB8) = moby;
        cancel_hero_item_animation_pal();
        moby->state = 3;
        vars->timer = 8;
        break;
    case 3:
        if (fast_dec_word_timer(&vars->timer)) moby->state = 1;
        break;
    }
    gfx_register_overlay_draw_callback(bomb_glove_draw_projectile_pal, moby);
}

extern void part_draw_spinning_billboard_pair_pal(float scale, ThrowTarget *target,
                                    float *vector, int mode);

void bomb_glove_draw_projectile_pal(Moby *moby)
{
    ThrowTarget *target = moby->pvars;
    if (target->will_hit) {
        part_draw_spinning_billboard_pair_pal(1.0f, target, target->normal, 0);
    }
}
