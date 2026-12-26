#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "game/hero.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/particles.h"
typedef union { unsigned char b[0x2600]; signed char c[0x2600]; short h[0x1300]; unsigned short uh[0x1300]; int i[0x980]; unsigned int u[0x980]; float f[0x980]; char *ptr[0x980]; VecQuad q[0x260]; } HeroView;
#define PAD ((HeroView *)g_pad_state)

extern u8 g_hoverbomb_weapon_index[];
extern int g_game_l00_mode;
extern int g_hoverbomb_fire_held;
extern float g_hoverbomb_gun_offset[4] __attribute__((sda));
extern u16 g_hoverbomb_fire_delay __attribute__((sda));
extern u16 g_hoverbomb_fire_repeat __attribute__((sda));
extern void moby_init_vars_once(char *);
extern void moby_fire_shot(char *, void *);
/* The caller deliberately supplies a sixth GPR word (4) in the call slot;
 * retail overwrites it before consumption. Original return/unused-formal
 * intent remains unqualified, but the observed call prefix is preserved. */
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern void CalculateAimedLaunchVelocity(void *, void *, void *, float, float, float, float, void *);
struct RumbleWave;
extern struct RumbleWave g_bouncer_rumble_waves;

/* Coordinate the multi-object interaction and its repeat/cooldown timers. */

typedef struct { char *target; int pad04; float timer; s16 delay; s16 repeat; } BeamState;

/* Updates the Hoverbomb Gun moby: handles the button press, the delay and the repeat timer, and keeps the projectile target. */
void hoverbomb_gun_update(Moby *object) {
    float origin[4];
    WeaponRow *entry;
    BeamState *state = object->pvars;
    Moby *member;
    u32 color;
    int allowed;
    int phase;

    moby_init_vars_once(object);
    if (g_hero.state.current == HERO_STATE_LOOK) hero_l00_set_move_state(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (g_hero.lock_target != 0) g_hero.aim_target = g_hero.lock_target;
    if (object->seq == object->next_seq && (object->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(object, 1, 0, 10, 0);
    if (state->repeat != 0 && FastDecTimer(&state->repeat)) cancel_hero_item_animation();
    matrix_mul_vec3(origin, g_hoverbomb_gun_offset, object->rot_rows);
    FastVecAdd(origin, origin, object->position);
    fast_dec_float_timer(&state->timer);
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) allowed = 0;
        else {
            if (state->timer > 0.0f || !get_ammo(-1) || object->state != 1)
                color = 0x600000FF;
            else color = 0x600FFF0F;
            hud_add_moby_marker(object, 1.0f, color, 0, 31, 0.0f, -1, 90.0f, 4);
        }
    } else g_hero.weapon_cooldown = 40;
    phase = (u8)object->state;
    if (phase == 1) {
        if (g_game_l00_mode != 0 || state->timer != 0.0f || g_hero.item_use_locked != 0 ||
            (u8)object->seq > 1 || !(g_pad_state.held & g_hero.items[0].button_mask) || g_hero.items[0].ready_frames < 23 || !allowed) return;
        if (get_ammo(-1)) {
            weapon_spend_ammo(-1, 1);
            g_hoverbomb_fire_held = phase;
            anim_start_blended_with_flags(object, 2, 4, 2, 0);
            PlayMobySound(0, 0, object);
            start_equipped_item_animation();
            object->state = 2;
            state->delay = g_hoverbomb_fire_delay;
            state->repeat = g_hoverbomb_fire_repeat;
        } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_hoverbomb_fire_held == 1) {
            PlayMobySound(1, 0, object);
            g_hoverbomb_fire_held = 0;
        }
        entry = (WeaponRow *)&g_weapon_l00_table[g_hoverbomb_weapon_index[0]].is_weapon;
        state->timer = 1.0f / entry->shots_per_second;
    } else if (phase == 2) {
        if (!FastDecTimer(&state->delay)) return;
        moby_fire_shot(object, origin);
        object->state = 3;
    } else {
        member = state->target;
        if ((member == 0 || member->oclass != MOBY_CLASS_HOVERBOMB_PROJECTILE || (u8)(member->state) == 0xFE ||
             (u8)(member->state) == 0xFD) && !(g_pad_state.held & g_hero.items[0].button_mask)) {
            state->target = 0;
            object->state = 1;
        }
    }
}
