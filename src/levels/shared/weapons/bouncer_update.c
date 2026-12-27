#include "common.h"
#include "structs/moby_blocks.h"
#include "enums/game_mode.h"
#include "pvars/bouncer.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/hero.h"

extern u8 g_bouncer_weapon_index[];
extern int g_current_game_mode_l00;
extern int g_bouncer_timer;
/* The caller deliberately supplies a sixth GPR word (4) in the call slot;
 * retail overwrites it before consumption. Original return/unused-formal
 * intent remains unqualified, but the observed call prefix is preserved. */
extern void CalculateAimedLaunchVelocity(void *, void *, void *, float, float, float, float, void *);
extern int coll_trace_projectile_to_impact(void *, void *, void *, void *, void *, int *, int *, float);
struct RumbleWave;
extern struct RumbleWave g_bouncer_rumble_waves;
extern void ref_L00_003FDE48_00(void *, void *);

/* Coordinate the multi-object interaction and its repeat/cooldown timers. */

/* Per-frame update of the Bouncer weapon (also used by the Heavy Bouncer): aims, fires and runs the reload timer. */
void bouncer_update(Moby *object) {
    float origin[4];
    float aim[4];
    WeaponRow *entry;
    BouncerVars *state = object->pvars;
    Moby *target;
    TargetInfo *target_data;
    int allowed;
    int was_running;
    int handle;

    if (object->state == 0) {
        object->state = 1;
        state->handle = -1;
        state->was_running = 0.0f;
        state->timer = 0;
        g_bouncer_timer = 20;
    }
    if (g_hero.state.current == HERO_STATE_LOOK) hero_l00_set_move_state(HERO_STATE_LOOK_WITH_WEAPON, 1);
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
    CalculateAimedLaunchVelocity(aim, origin, target, 1.6f, 10.0f, 0.25f, 0.004055556f, 0);
    state->will_hit = coll_trace_projectile_to_impact(origin, aim, state, state->owner, object, 0, 0, 0.004055556f);
    was_running = state->was_running > 0.0f;
    fast_dec_float_timer(&state->was_running);
    if (was_running && state->was_running <= 0.0f && get_ammo(-1)) PlayMobySound(3, 0, object);
    if (state->timer != 0 && fast_dec_word_timer((int *)&state->timer)) cancel_hero_item_animation();
    if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1)) {
        PlayMobySound(1, 0, object);
        g_bouncer_timer = 20;
    }
    if (g_current_game_mode_l00 == GAME_MODE_PLAY && state->was_running == 0.0f && g_hero.item_use_locked == 0 &&
        (u8)object->seq <= 1 && (g_pad_state.held & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 23 && allowed) {
        if (get_ammo(-1)) {
            PlayMobySound(0, 0, object);
            weapon_spend_ammo(-1, 1);
            part_spawn_muzzle_spark_burst(object, origin, aim);
            anim_start_blended_with_flags(object, 2, 0, 2, 0);
            bouncer_spawn_debris((int)object, (int)origin, (int)aim);
            start_equipped_item_animation();
            state->timer = 16;
            state->handle = actuator_play_waves(&g_bouncer_rumble_waves);
        }
        if (!(g_pad_state.held & g_hero.items[0].button_mask) || !get_ammo(-1) || g_hero.item_anim_active == 0) {
            handle = state->handle;
            if (handle >= 0) {
                actuator_end_looping_waves(handle);
                state->handle = -1;
            }
        }
        entry = (WeaponRow *)&g_weapon_table_l00[g_bouncer_weapon_index[0]].is_weapon;
        state->was_running = 1.0f / entry->shots_per_second;
    }
    ref_L00_003FDE48_00(moby_draw_attached_effect, object);
}
