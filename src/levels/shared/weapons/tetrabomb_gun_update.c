#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
typedef union { unsigned char b[0x2600]; signed char c[0x2600]; short h[0x1300]; unsigned short uh[0x1300]; int i[0x980]; unsigned int u[0x980]; float f[0x980]; char *ptr[0x980]; VecQuad q[0x260]; } HeroView;
extern PadState g_pad_state;
#define PAD ((HeroView *)D_00138180)

extern u8 g_hoverbomb_weapon_index[];
extern u8 g_bouncer_weapon_index;
extern int g_game_l00_mode;
extern int g_bouncer_timer;
extern int g_tetrabomb_fire_held;
extern float g_tetrabomb_gun_origin_offset[4] __attribute__((sda));
extern u16 g_tetrabomb_gun_delay_first __attribute__((sda));
extern u16 g_tetrabomb_gun_delay_next __attribute__((sda));
extern u16 g_tetrabomb_gun_repeat __attribute__((sda));
extern int g_spread_shot_count __attribute__((sda));
typedef struct { char pad00[0x54]; float rate; char pad58[0xE0 - 0x58]; } AimEntry;
extern WeaponRow g_weapon_l00_table[];
extern void moby_init_private_data(char *);
extern s32 hero_l00_set_move_state(int, int);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern int FastDecTimer(s16 *);
extern int fast_dec_word_timer(int *);
extern int fast_dec_float_timer(float *);
extern void cancel_hero_item_animation(void);
extern void start_equipped_item_animation(void);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int get_ammo(int);
extern int weapon_spend_ammo(int, int);
/* The caller deliberately supplies a sixth GPR word (4) in the call slot;
 * retail overwrites it before consumption. Original return/unused-formal
 * intent remains unqualified, but the observed call prefix is preserved. */
extern void hud_add_moby_marker(float, float, float, void *, u32, void *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern void weapon_compute_spread_shot_velocity(char *, void *, int, void *);
extern void part_spawn_linked_effect_with_sparks(char *, void *, void *, int);
extern void moby_compute_offset_point(char *, char *);
extern char *moby_get_private_value_0(u8 *);
extern void CalculateAimedLaunchVelocity(float, float, float, float, void *, void *, void *, void *);
extern int coll_trace_projectile_to_impact(float, void *, void *, void *, void *, void *, int *, int *);
extern void part_spawn_muzzle_spark_burst(void *, void *, void *);
extern int bouncer_spawn_debris(int, int, int);
struct RumbleWave;
extern struct RumbleWave g_bouncer_rumble_waves;
extern int actuator_play_waves(struct RumbleWave *);
extern void actuator_end_looping_waves(void);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void moby_draw_attached_effect(void *);

/* Coordinate the multi-object interaction and its repeat/cooldown timers. */

typedef struct { float timer; s16 delay; s16 repeat; int index; int pad0C; char *list[0]; } BeamState;

/* Per-frame update of the Tetrabomb Gun weapon: aims, fires and runs the reload timer. */
void tetrabomb_gun_update(Moby *object) {
    float origin[4];
    float destination[4];
    AimEntry *entry;
    BeamState *state = object->pvars;
    char **list;
    char *member;
    u32 color;
    int allowed;
    int any;
    int count;
    int index;
    int i;
    int phase;

    moby_init_private_data(object);
    if (g_hero.state.current == HERO_STATE_LOOK) hero_l00_set_move_state(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (g_hero.lock_target != 0) g_hero.aim_target = g_hero.lock_target;
    if (object->seq == object->next_seq && (object->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(object, 1, 0, 6, 0);
    if (state->repeat != 0 && FastDecTimer(&state->repeat)) cancel_hero_item_animation();
    matrix_mul_vec3(origin, g_tetrabomb_gun_origin_offset, object->rot_rows);
    FastVecAdd(origin, origin, object->position);
    fast_dec_float_timer(&state->timer);
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) allowed = 0;
        else {
            if (state->timer > 0.0f || !get_ammo(-1) || object->state != 1)
                color = 0x600000FF;
            else color = 0x600FFF0F;
            hud_add_moby_marker(1.0f, 0.0f, 90.0f, object, color, 0, 31, -1, 4);
        }
    } else g_hero.weapon_cooldown = 40;
    phase = (u8)object->state;
    if (phase == 1) {
        if (g_game_l00_mode != 0 || !allowed || state->timer != 0.0f || g_hero.item_use_locked != 0 ||
            (u8)object->seq > 1 || !(g_pad_state.held & g_hero.items[0].button_mask) || g_hero.items[0].ready_frames < 23) return;
        if (get_ammo(-1)) {
            weapon_spend_ammo(-1, 1);
            g_tetrabomb_fire_held = phase;
            if (g_hero.state.current != HERO_STATE_LOOK_WITH_WEAPON) anim_start_blended_with_flags(object, 2, 0, 2, 0);
            PlayMobySound(0, 0, object);
            start_equipped_item_animation();
            object->state = 2;
            state->delay = g_tetrabomb_gun_delay_first;
            state->repeat = g_tetrabomb_gun_repeat;
            state->index = 0;
        } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_tetrabomb_fire_held == 1) {
            PlayMobySound(1, 0, object);
            g_tetrabomb_fire_held = 0;
        }
        entry = (AimEntry *)&g_weapon_l00_table[g_hoverbomb_weapon_index[0]].is_weapon;
        state->timer = 1.0f / entry->rate;
    } else if (phase == 2) {
        if (!FastDecTimer(&state->delay)) return;
        weapon_compute_spread_shot_velocity(object, destination, state->index, origin);
        part_spawn_linked_effect_with_sparks(object, origin, destination, state->index);
        index = state->index + 1;
        state->index = index;
        if (index >= g_spread_shot_count) object->state = 3;
        else state->delay = g_tetrabomb_gun_delay_next;
    } else {
        any = 0;
        count = g_spread_shot_count;
        for (i = 0; i < count; i++) {
            list = state->list + i;
            member = *list;
            if (member != 0) {
                any = 1;
                if ((*(s16 *)(member + 0xAA) != 0x5D8 || (u8)member[0x20] == 0xFE ||
                     (u8)member[0x20] == 0xFD) && !(g_pad_state.held & g_hero.items[0].button_mask)) *list = 0;
            }
        }
        if (!any) object->state = 1;
    }
}
