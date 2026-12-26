#include "common.h"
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

#define PAD ((PadState *)g_pad_state)
extern NukeAimQueryConfig g_nuke_l00_aim_query_config;
extern RumbleWave g_mini_nuke_rumble_waves[];
extern unsigned char g_gravity_bomb_weapon_index[];
extern float g_nuke_l00_launch_speed __attribute__((sda));
extern float g_nuke_launch_angle __attribute__((sda));
extern float g_nuke_move_speed __attribute__((sda));
extern float g_nuke_fall_speed __attribute__((sda));
extern int g_nuke_fire_held;
extern unsigned char *SelectBestTargetInCone(void *, void *, void *, float, float, int, int, int, float, float, float, int, NukeAimQueryConfig *);
extern void CalculateAimedLaunchVelocity(void *, void *, void *, int, float, float, float, float);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, void *, int, int, float);
extern void cancel_hero_item_animation_pal(void);
extern void start_equipped_item_animation_pal(void);
extern char *mini_nuke_projectile_spawn_pal(int, char *, char *);
extern void moby_apply_active_effect_pal(void *);
extern void ref_L00_003C2FC8_00(void (*)(void *), void *);

/* Mini-Nuke launcher held by the player: aims at the best target in the cone, fires the nuke projectile while the button is held and ammo lasts, and releases the sound slot afterwards (PAL version). */
void mini_l04_nuke_update_pal(Moby *object) {
    MiniNukeVars *state = object->pvars;
    unsigned char *target;
    char *info;
    Vec4 position;
    NukeAimQueryConfig config;
    Vec4 scratch;
    int allowed;
    moby_transform_joint_to_world((char *)object, 0, (char *)&position);
    if (object->seq == object->next_seq && (object->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(object, 1, 0, 2, 0);
    target = 0;
    if (g_hero.lock_target && g_hero.lock_target->state != MOBY_FREE && g_hero.lock_target->state != MOBY_DELETED) {
        info = (char *)moby_get_target_info(g_hero.lock_target);
        if (info && *(float *)info > 0.0f)
            target = g_hero.lock_target;
    }
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.state.current == HERO_STATE_LOOK) {
        if (fast_dec_word_timer(&g_hero.weapon_cooldown) == 0)
            allowed = 0;
    } else {
        g_hero.weapon_cooldown = 0x21;
        if (!target) {
            config = g_nuke_l00_aim_query_config;
            target = SelectBestTargetInCone(&position, g_hero.facing, &scratch, 0.3926991f, (PI / 4),
                                  0, 0, 0, 11.1f, 0.0f, 0.0f, 0, &config);
        }
    }
    CalculateAimedLaunchVelocity(&config, &position, target, 0, g_nuke_launch_angle, g_nuke_l00_launch_speed,
                   g_nuke_fall_speed * PAL_SPEED(PER_SEC(1)), g_nuke_move_speed * PAL_ACCEL(PER_SEC_SQ(1)));
    state->has_hit = coll_trace_projectile_to_impact_pal(&position, &config, state, state->normal, object, 0, 0,
                                          g_nuke_move_speed * PAL_ACCEL(PER_SEC_SQ(1)));
    switch (object->state) {
    case 0:
        object->state = 1;
        state->rumble = -1;
        state->timer = 0.0f;
        state->unk_28 = 0;
    case 1:
        if (g_hero.item_anim_frames >= 18)
            cancel_hero_item_animation_pal();
        if (allowed && state->timer == 0.0f && !g_hero.item_use_locked && (g_pad_state.held & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 19) {
            if (weapon_spend_ammo(-1, 1)) {
                g_nuke_fire_held = 1;
                start_equipped_item_animation_pal();
                state->rumble = actuator_play_waves(g_mini_nuke_rumble_waves);
                anim_start_blended_with_flags(object, 2, 0, 2, 0);
                mini_nuke_projectile_spawn_pal((int)object, (char *)&position, (char *)&config);
                PlayMobySound(0, 0, (char *)object);
                {
                WeaponRow *tuning = (WeaponRow *)&g_weapon_l00_table[g_gravity_bomb_weapon_index[0]].is_weapon;
                state->timer = 1.0f / tuning->shots_per_second;
            }
            } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_nuke_fire_held == 1) {
                PlayMobySound(1, 0, (char *)object);
                g_nuke_fire_held = 0;
            }
            if (!(g_pad_state.held & g_hero.items[0].button_mask) || !get_ammo(-1) || !g_hero.item_anim_active) {
                if (state->rumble >= 0) {
                    actuator_end_looping_waves(state->rumble);
                    state->rumble = -1;
                }
            }
        }
    }
    fast_dec_float_timer(&state->timer);
    ref_L00_003C2FC8_00(moby_apply_active_effect_pal, object);
}
