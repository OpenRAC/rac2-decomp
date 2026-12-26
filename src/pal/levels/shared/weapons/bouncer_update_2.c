#include "include_asm.h"

#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BouncerL06UpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 was_running;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 handle;
    /* 0x2C */ s32 timer;
} BouncerL06UpdateVars;

extern PadState g_pad_state;
extern u8 g_hoverbomb_weapon_index;
extern u8 g_bouncer_weapon_index[];
extern int g_game_l00_mode;
extern int g_bouncer_timer;
typedef struct { char pad00[0x54]; float rate; char pad58[0xE0 - 0x58]; } AimEntry;
extern WeaponRow g_weapon_l00_table[];
extern s32 hero_l00_set_move_state_pal(int a0, int a1);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern int fast_dec_word_timer(int *);
extern int fast_dec_float_timer(float *);
extern void cancel_hero_item_animation_pal(void);
extern void start_equipped_item_animation_pal(void);
extern int get_ammo(int);
extern int weapon_spend_ammo(int, int);
extern int PlayMobySound(int, int, char *);
extern void moby_compute_offset_point(char *, char *);
extern char *moby_get_private_value_0(u8 *);
extern void CalculateAimedLaunchVelocity(float, float, float, float, void *, void *, void *, void *);
extern int coll_trace_projectile_to_impact_pal(float, void *, void *, void *, void *, void *, int *, int *);
extern void part_spawn_muzzle_spark_burst_pal(void *, void *, void *);
extern int bouncer_spawn_debris(int, int, int);
struct RumbleWave;
extern struct RumbleWave g_bouncer_rumble_waves;
extern int actuator_play_waves(struct RumbleWave *);
extern void actuator_end_looping_waves(int);
extern void ref_L00_003FDE48_00(void *, void *);
extern void moby_draw_attached_effect_pal(void *);

/* Coordinate the multi-object interaction and its repeat/cooldown timers. */

/* Updates the bouncer weapon: it aims at the locked target, plays its sounds, and fires, spending ammo, while the button is held, with a repeat delay. */
void bouncer_l06_update_pal(Moby *object) {
    float origin[4];
    float aim[4];
    AimEntry *entry;
    BouncerL06UpdateVars *vars = object->pvars;
    char *target;
    s32 target_data;
    int allowed;
    int was_running;
    int handle;

    if (object->state == 0) {
        object->state = 1;
        vars->handle = -1;
        vars->was_running = 0.0f;
        vars->timer = 0;
        g_bouncer_timer = 17;
    }
    if (g_hero.state.current == HERO_STATE_LOOK) hero_l00_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (object->seq == object->next_seq && (object->anim_flags & MOBY_ANIM_ENDED)) anim_start_blended_with_flags(object, 1, 0, 2, 0);
    moby_compute_offset_point(object, (char *)origin);
    target = 0;
    if (g_hero.lock_target != 0 && (u8)(((char *)g_hero.lock_target))[0x20] != 0xFE && (u8)(((char *)g_hero.lock_target))[0x20] != 0xFD) {
        target_data = moby_get_private_value_0((u8 *)g_hero.lock_target);
        if (target_data != 0 && *(float *)target_data > 0.0f) target = g_hero.lock_target;
    }
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) allowed = 0;
    }
    else g_hero.weapon_cooldown = 33;
    CalculateAimedLaunchVelocity(1.6f, 10.0f, 0.3f, 0.00584f, aim, origin, target, 0);
    vars->unk_24 = coll_trace_projectile_to_impact_pal(0.00584f, origin, aim, vars, vars->unk_10, object, 0, 0);
    was_running = vars->was_running > 0.0f;
    fast_dec_float_timer(&vars->was_running);
    if (was_running && vars->was_running <= 0.0f && get_ammo(-1)) PlayMobySound(3, 0, object);
    if (vars->timer != 0 && fast_dec_word_timer((int *)&vars->timer)) cancel_hero_item_animation_pal();
    if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1)) {
        PlayMobySound(1, 0, object);
        g_bouncer_timer = 17;
    }
    if (g_game_l00_mode == 0 && vars->was_running == 0.0f && g_hero.item_use_locked == 0 &&
        (u8)object->seq <= 1 && (g_pad_state.held & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 19 && allowed) {
        if (get_ammo(-1)) {
            PlayMobySound(0, 0, object);
            weapon_spend_ammo(-1, 1);
            part_spawn_muzzle_spark_burst_pal(object, origin, aim);
            anim_start_blended_with_flags(object, 2, 0, 2, 0);
            bouncer_spawn_debris((int)object, (int)origin, (int)aim);
            start_equipped_item_animation_pal();
            vars->timer = 13;
            vars->handle = actuator_play_waves(&g_bouncer_rumble_waves);
        }
        if (!(g_pad_state.held & g_hero.items[0].button_mask) || !get_ammo(-1) || g_hero.item_anim_active == 0) {
            handle = vars->handle;
            if (handle >= 0) {
                actuator_end_looping_waves(handle);
                vars->handle = -1;
            }
        }
        entry = (AimEntry *)&g_weapon_l00_table[g_bouncer_weapon_index[0]].is_weapon;
        vars->was_running = 1.0f / entry->rate;
    }
    ref_L00_003FDE48_00(moby_draw_attached_effect_pal, object);
}
