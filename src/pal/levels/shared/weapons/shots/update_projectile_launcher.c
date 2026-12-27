#include "common.h"
#include "pal_units.h"
#include "structs/pad.h"
#include "pvars/projectile_launcher.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/render.h"

#define THROW_STATE 29 /* HeroState.state in which the throw is faster and has to wait (assumed) */
#define THROW_GRAVITY PER_SEC_SQ(11)

extern void CalculateAimedLaunchVelocity(void *, void *, void *, float, float, float, float, void *);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, void *, int, int, float);
extern void cancel_hero_item_animation_pal(void), start_equipped_item_animation_pal(void);
extern char *decoy_create_projectile(char *, char *);
extern void decoy_glove_draw_projectile_pal(Moby *);

/* Aims and launches the actor's projectile in response to the shared input gate. */
void UpdateProjectileLauncher_pal(Moby *moby)
{
    ProjectileLauncherVars *vars = moby->pvars;
    char position[16], direction[16];
    int is_ready;

    moby_transform_joint_to_world(moby, 0, position);
    CalculateAimedLaunchVelocity(direction, position, 0, 1.5f, g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 5.0f, PAL_SPEED(PER_SEC(10)), 0.0044f, 0);
    is_ready = 1;
    vars->unk_24 = coll_trace_projectile_to_impact_pal(position, direction, vars, vars->unk_10, moby, 0, 0, 0.0044f);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) is_ready = 0;
    }
    else g_hero.weapon_cooldown = 33;
    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->unk_24 = 0;
    case 1:
        if ((g_pad_state.held & g_hero.items[0].button_mask) == 0 || g_hero.item_use_locked || g_hero.items[0].ready_frames < 8 || !is_ready) break;
        if (weapon_spend_ammo(-1, 1)) {
            start_equipped_item_animation_pal();
            moby->state = 2;
            vars->timer = 17;
            break;
        }
        PlayMobySound(2, 0, moby);
        break;
    case 2:
        if (!fast_dec_word_timer((int *)&vars->timer)) break;
        *(char **)(decoy_create_projectile(position, direction) + 0xB8) = moby;
        cancel_hero_item_animation_pal();
        moby->state = 3;
        vars->timer = 8;
        break;
    case 3:
        if (fast_dec_word_timer((int *)&vars->timer)) moby->state = 1;
        break;
    }
    gfx_register_overlay_draw_callback(decoy_glove_draw_projectile_pal, moby);
}
