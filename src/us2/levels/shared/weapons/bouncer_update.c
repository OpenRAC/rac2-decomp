#include "common.h"
#include "structs/moby_blocks.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/math.h"

/* bouncer_update_us2, the USA v2.00 copy of bouncer_update: the same C, where the repeat
   timer moves from vars + 0x20 to a global, and a new bouncer clears that timer only when it
   lies outside the current entry's period, instead of always clearing it. */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/render.h"
#include "pvars/bouncer.h"
extern u8 g_bouncer_weapon_index[];
extern int g_current_game_mode_l00;
extern int g_bouncer_timer;
extern s32 hero_set_move_state_l00_us2(int a0, int a1);
extern void CalculateAimedLaunchVelocity(float, float, float, float, void *, void *, void *, void *);
extern int coll_trace_projectile_to_impact(float, void *, void *, void *, void *, void *, int *, int *);
struct RumbleWave;
extern struct RumbleWave g_bouncer_rumble_waves;

/* Coordinate the multi-bouncer interaction and its repeat/cooldown timers. */

extern float g_timer_remaining __attribute__((sda));

/* Updates the Bouncer: aims the launch, fires debris while the button is held and runs the repeat and cooldown timers (US2 copy of bouncer_update). */
void bouncer_update_us2(Moby *object) {
    float origin[4];
    float aim[4];
    WeaponRow *limit_entry;
    WeaponRow *entry;
    BouncerVars *vars = object->pvars;
    Moby *target;
    TargetInfo *target_data;
    int allowed;
    int was_running;
    int handle;
    float period;

    if (object->state == 0) {
        object->state = 1;
        limit_entry = (WeaponRow *)&g_weapon_table_l00[g_bouncer_weapon_index[0]].is_weapon;
        period = 1.0f / limit_entry->shots_per_second;
        if (period < g_timer_remaining || g_timer_remaining < 0.0f) g_timer_remaining = 0.0f;
        vars->timer = 0;
        vars->handle = -1;
        g_bouncer_timer = 20;
    }
    if (g_hero.state.current == HERO_STATE_LOOK) hero_set_move_state_l00_us2(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (object->seq == object->next_seq && (object->anim_flags & MOBY_ANIM_ENDED)) anim_start_blended_with_flags(object, 1, 0, 2, 0);
    moby_compute_offset_point(object, origin);
    target = 0;
    if (g_hero.lock_target != 0 && (u8)(((char *)g_hero.lock_target))[0x20] != 0xFE && (u8)(((char *)g_hero.lock_target))[0x20] != 0xFD) {
        target_data = moby_get_target_info(g_hero.lock_target);
        if ((s32)target_data != 0 && target_data->health > 0.0f) target = g_hero.lock_target;
    }
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) allowed = 0;
    }
    else g_hero.weapon_cooldown = 40;
    CalculateAimedLaunchVelocity(1.6f, 10.0f, 0.25f, 0.004055556f, aim, origin, target, 0);
    vars->will_hit = coll_trace_projectile_to_impact(0.004055556f, origin, aim, vars, vars->owner, object, 0, 0);
    was_running = g_timer_remaining > 0.0f;
    fast_dec_float_timer(&g_timer_remaining);
    if (was_running && g_timer_remaining <= 0.0f && get_ammo(-1)) PlayMobySound(3, 0, object);
    if (vars->timer != 0 && fast_dec_word_timer(&vars->timer)) cancel_hero_item_animation();
    if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1)) {
        PlayMobySound(1, 0, object);
        g_bouncer_timer = 20;
    }
    if (g_current_game_mode_l00 == GAME_MODE_PLAY && g_timer_remaining == 0.0f && g_hero.item_use_locked == 0 &&
        (u8)object->seq <= 1 && (g_pad_state.held & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 23 && allowed) {
        if (get_ammo(-1)) {
            PlayMobySound(0, 0, object);
            weapon_spend_ammo(-1, 1);
            part_spawn_muzzle_spark_burst(object, origin, aim);
            anim_start_blended_with_flags(object, 2, 0, 2, 0);
            bouncer_spawn_debris((int)object, (int)origin, (int)aim);
            start_equipped_item_animation();
            vars->timer = 16;
            vars->handle = actuator_play_waves(&g_bouncer_rumble_waves);
        }
        if (!(g_pad_state.held & g_hero.items[0].button_mask) || !get_ammo(-1) || g_hero.item_anim_active == 0) {
            handle = vars->handle;
            if (handle >= 0) {
                actuator_end_looping_waves(handle);
                vars->handle = -1;
            }
        }
        entry = (WeaponRow *)&g_weapon_table_l00[g_bouncer_weapon_index[0]].is_weapon;
        g_timer_remaining = 1.0f / entry->shots_per_second;
    }
    gfx_register_overlay_draw_callback(moby_draw_attached_effect, object);
}
