#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/mini_nuke.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/camera.h"
#include "globals/nuke_aim_query_config.h"
#include "structs/rumble.h"
#include "game/render.h"

#define PAD ((PadState *)g_pad_state)
extern NukeAimQueryConfig g_nuke_aim_query_config_l00;
extern RumbleWave g_mini_nuke_rumble_waves[];
extern unsigned char g_gravity_bomb_weapon_index[];
extern float g_nuke_launch_speed_l00 __attribute__((sda));
extern float g_nuke_launch_angle __attribute__((sda));
extern float g_nuke_move_speed __attribute__((sda));
extern float g_nuke_fall_speed __attribute__((sda));
extern int g_nuke_fire_held;
extern Moby *SelectBestTargetInCone(void *, void *, void *, float, float, int, int, int, float, float, float, int, NukeAimQueryConfig *);
extern void CalculateAimedLaunchVelocity(void *, void *, void *, int, float, float, float, float);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, void *, int, int, float);
extern void cancel_hero_item_animation_pal(void);
extern void start_equipped_item_animation_pal(void);
extern char *mini_nuke_projectile_spawn_pal(int, char *, char *);
extern void moby_apply_active_effect_pal(void *);

/* Mini-Nuke launcher held by the player: aims at the best target in the cone, fires the nuke projectile while the button is held and ammo lasts, and releases the sound slot afterwards (PAL version). */
void mini_nuke_update_l04_pal(Moby *moby) {
    MiniNukeVars *vars = moby->pvars;
    Moby *aimTarget;
    TargetInfo *targetInfo;
    Vec4 position;
    NukeAimQueryConfig config;
    Vec4 scratch;
    int allowed;
    moby_transform_joint_to_world(moby, 0, &position);
    if (moby->seq == moby->next_seq && (moby->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    aimTarget = 0;
    if (g_hero.lock_target && g_hero.lock_target->state != MOBY_FREE && g_hero.lock_target->state != MOBY_DELETED) {
        targetInfo = (char *)moby_get_target_info(g_hero.lock_target);
        if (targetInfo && targetInfo->health > 0.0f)
            aimTarget = g_hero.lock_target;
    }
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.state.current == HERO_STATE_LOOK) {
        if (fast_dec_word_timer(&g_hero.weapon_cooldown) == 0)
            allowed = 0;
    } else {
        g_hero.weapon_cooldown = 0x21;
        if (!aimTarget) {
            config = g_nuke_aim_query_config_l00;
            aimTarget = SelectBestTargetInCone(&position, g_hero.facing, &scratch, 0.3926991f, (PI / 4),
                                  0, 0, 0, 11.1f, 0.0f, 0.0f, 0, &config);
        }
    }
    CalculateAimedLaunchVelocity(&config, &position, aimTarget, 0, g_nuke_launch_angle, g_nuke_launch_speed_l00,
                   g_nuke_fall_speed * PAL_SPEED(PER_SEC(1)), g_nuke_move_speed * PAL_ACCEL(PER_SEC_SQ(1)));
    vars->has_hit = coll_trace_projectile_to_impact_pal(&position, &config, vars, vars->normal, moby, 0, 0,
                                          g_nuke_move_speed * PAL_ACCEL(PER_SEC_SQ(1)));
    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->rumble = -1;
        vars->timer = 0.0f;
        vars->unk_28 = 0;
    case 1:
        if (g_hero.item_anim_frames >= 18)
            cancel_hero_item_animation_pal();
        if (allowed && vars->timer == 0.0f && !g_hero.item_use_locked && (g_pad_state.held & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 19) {
            if (weapon_spend_ammo(-1, 1)) {
                g_nuke_fire_held = 1;
                start_equipped_item_animation_pal();
                vars->rumble = actuator_play_waves(g_mini_nuke_rumble_waves);
                anim_start_blended_with_flags(moby, 2, 0, 2, 0);
                mini_nuke_projectile_spawn_pal((int)moby, (char *)&position, (char *)&config);
                PlayMobySound(0, 0, moby);
                {
                WeaponRow *tuning = (WeaponRow *)&g_weapon_table_l00[g_gravity_bomb_weapon_index[0]].is_weapon;
                vars->timer = 1.0f / tuning->shots_per_second;
            }
            } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_nuke_fire_held == 1) {
                PlayMobySound(1, 0, moby);
                g_nuke_fire_held = 0;
            }
            if (!(g_pad_state.held & g_hero.items[0].button_mask) || !get_ammo(-1) || !g_hero.item_anim_active) {
                if (vars->rumble >= 0) {
                    actuator_end_looping_waves(vars->rumble);
                    vars->rumble = -1;
                }
            }
        }
    }
    fast_dec_float_timer(&vars->timer);
    gfx_register_overlay_draw_callback(moby_apply_active_effect_pal, moby);
}
