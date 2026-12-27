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

/* bouncer_update_l06_us2, the USA v2.00 copy of bouncer_update: the same C, where the
 * per-object timer at state + 0x20 becomes one shared global, clamped when an object starts. */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
extern u8 g_bouncer_weapon_index[];
extern float ref_US2_L06_00446438_00 __attribute__((sda));
extern int g_current_game_mode_l00;
extern int g_bouncer_timer;
typedef struct { float f00[4]; float f10[4]; char pad20[4]; int result; int handle; int timer; } AimState;
extern s32 hero_l00_set_move_state_us2(int a0, int a1);
extern void CalculateAimedLaunchVelocity(float, float, float, float, void *, void *, void *, void *);
extern int coll_trace_projectile_to_impact(float, void *, void *, void *, void *, void *, int *, int *);
struct RumbleWave;
extern struct RumbleWave g_bouncer_rumble_waves;
extern void ref_L00_003FDE48_00(void *, void *);

/* Coordinate the multi-object interaction and its repeat/cooldown timers. */

/* Bouncer weapon update: aims, fires on button press while ammo lasts, and manages the reload timer and fire sound (v2.00). */
void bouncer_update_l06_us2(Moby *object) {
    float origin[4];
    float aim[4];
    WeaponRow *current_entry;
    WeaponRow *first_entry;
    AimState *state = object->pvars;
    Moby *target;
    TargetInfo *target_data;
    int allowed;
    int was_running;
    int handle;
    float rate;

    if (object->state == 0) {
        object->state = 1;
        first_entry = (WeaponRow *)&g_weapon_table_l00[g_bouncer_weapon_index[0]].is_weapon;
        rate = 1.0f / first_entry->shots_per_second;
        if (rate < ref_US2_L06_00446438_00 || ref_US2_L06_00446438_00 < 0.0f) ref_US2_L06_00446438_00 = 0.0f;
        state->timer = 0;
        state->handle = -1;
        g_bouncer_timer = 20;
    }
    if (g_hero.state.current == HERO_STATE_LOOK) hero_l00_set_move_state_us2(HERO_STATE_LOOK_WITH_WEAPON, 1);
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
    state->result = coll_trace_projectile_to_impact(0.004055556f, origin, aim, state, state->f10, object, 0, 0);
    was_running = ref_US2_L06_00446438_00 > 0.0f;
    fast_dec_float_timer(&ref_US2_L06_00446438_00);
    if (was_running && ref_US2_L06_00446438_00 <= 0.0f && get_ammo(-1)) PlayMobySound(3, 0, object);
    if (state->timer != 0 && fast_dec_word_timer(&state->timer)) cancel_hero_item_animation();
    if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1)) {
        PlayMobySound(1, 0, object);
        g_bouncer_timer = 20;
    }
    if (g_current_game_mode_l00 == GAME_MODE_PLAY && ref_US2_L06_00446438_00 == 0.0f && g_hero.item_use_locked == 0 &&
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
        current_entry = (WeaponRow *)&g_weapon_table_l00[g_bouncer_weapon_index[0]].is_weapon;
        ref_US2_L06_00446438_00 = 1.0f / current_entry->shots_per_second;
    }
    ref_L00_003FDE48_00(moby_draw_attached_effect, object);
}
