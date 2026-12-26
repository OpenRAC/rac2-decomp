#include "common.h"
#include "pvars/gravity_bomb_launcher.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"

/* func_L00_003EE4C0: aim-assist target query for the held weapon. HeroView fields go through the
 * union view; the cooldown lookup takes its table entry through a pointer local. Its own unit
 * for -g: the line label before the cooldown division gives retail's pre-div.s nop. */
typedef struct { unsigned int words[5]; } AimQueryConfig;
typedef struct { char prefix[0x54]; float cooldown; char suffix[0xE0-0x58]; } AimTuning;
typedef union { unsigned char b[0x2600]; short h[0x1300]; int i[0x980]; unsigned int u[0x980]; float f[0x980]; unsigned char *ptr[0x980]; } HeroView;
#define PAD ((HeroView *)D_00138180)
typedef struct RumbleWave {
    unsigned char b0,b1,b2,b3;
    unsigned short s4,s6,s8,s10,s12;
    unsigned char e,f;
} RumbleWave;
extern AimQueryConfig g_gravity_bomb_aim_config;
extern WeaponRow g_weapon_l00_table[];
extern RumbleWave g_gravity_bomb_rumble_waves[];
extern PadState g_pad_state;
extern unsigned char g_gravity_bomb_weapon_index[];
extern float g_gravity_bomb_aim_param_a __attribute__((sda));
extern float g_gravity_bomb_aim_param_b __attribute__((sda));
extern float g_gravity_bomb_speed __attribute__((sda));
extern float g_gravity_bomb_launch_time __attribute__((sda));
extern int g_gravity_bomb_fire_held;
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern char *moby_get_private_value_0(unsigned char *);
extern int fast_dec_word_timer(void *);
extern unsigned char *SelectBestTargetInCone(void *, void *, void *, float, float, int, int, int, float, float, float, int, AimQueryConfig *);
extern void CalculateAimedLaunchVelocity(void *, void *, void *, int, float, float, float, float);
extern int coll_trace_projectile_to_impact(void *, void *, void *, void *, void *, int, int, float);
extern void cancel_hero_item_animation(void);
extern int weapon_spend_ammo(int, int);
extern void start_equipped_item_animation(void);
extern int actuator_play_waves(RumbleWave *);
extern int PlayMobySound(int, int, char *);
extern char *gravity_bomb_spawn_projectile(int, char *, char *);
extern int get_ammo(int);
extern void actuator_end_looping_waves(int);
extern int fast_dec_float_timer(void *);
extern void weapon_draw_aim_effect(void *);
extern void ref_L00_003EE4C0_00(void (*)(void *), void *);

/* Updates the Gravity Bomb launcher held by the hero: it picks an aim target, and when fire is pressed it launches a bomb and starts the cooldown. */
void gravity_bomb_launcher_update(Moby *object) {
    GravityBombLauncherVars *state = object->pvars;
    unsigned char *target;
    char *info;
    Vec4 position;
    AimQueryConfig config;
    Vec4 scratch;
    int allowed;
    moby_transform_joint_to_world((char *)object, 0, (char *)&position);
    if (object->seq == object->next_seq && (object->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(object, 1, 0, 2, 0);
    target = 0;
    if (g_hero.lock_target && g_hero.lock_target->state != 0xFE && g_hero.lock_target->state != 0xFD) {
        info = (char *)moby_get_private_value_0(g_hero.lock_target);
        if (info && *(float *)info > 0.0f)
            target = g_hero.lock_target;
    }
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.state.current == HERO_STATE_LOOK) {
        if (fast_dec_word_timer(&g_hero.weapon_cooldown) == 0)
            allowed = 0;
    } else {
        g_hero.weapon_cooldown = 0x28;
        if (!target) {
            config = g_gravity_bomb_aim_config;
            target = SelectBestTargetInCone(&position, g_hero.facing, &scratch, 0.392699093f, 0.785398185f,
                                  0, 0, 0, 11.1f, 0.0f, 0.0f, 0, &config);
        }
    }
    CalculateAimedLaunchVelocity(&config, &position, target, 0, g_gravity_bomb_aim_param_b, g_gravity_bomb_aim_param_a,
                   g_gravity_bomb_launch_time * 0.016666668f, g_gravity_bomb_speed * 0.00027777778f);
    state->will_hit = coll_trace_projectile_to_impact(&position, &config, state, state->normal, object, 0, 0,
                                          g_gravity_bomb_speed * 0.00027777778f);
    switch (object->state) {
    case 0:
        object->state = 1;
        state->rumble = -1;
        state->timer = 0.0f;
    case 1:
        if (g_hero.item_anim_frames >= 21)
            cancel_hero_item_animation();
        if (state->timer == 0.0f && !g_hero.item_use_locked && (g_pad_state.held & g_hero.items[0].button_mask) && allowed && g_hero.items[0].ready_frames >= 23) {
            if (weapon_spend_ammo(-1, 1)) {
                g_gravity_bomb_fire_held = 1;
                start_equipped_item_animation();
                state->rumble = actuator_play_waves(g_gravity_bomb_rumble_waves);
                anim_start_blended_with_flags(object, 2, 0, 2, 0);
                gravity_bomb_spawn_projectile((int)object, (char *)&position, (char *)&config);
                PlayMobySound(0, 0, (char *)object);
                {
                AimTuning *tu = (AimTuning *)&g_weapon_l00_table[g_gravity_bomb_weapon_index[0]].is_weapon;
                state->timer = 1.0f / tu->cooldown;
            }
            } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_gravity_bomb_fire_held == 1) {
                PlayMobySound(1, 0, (char *)object);
                g_gravity_bomb_fire_held = 0;
            }
            if (!(g_pad_state.held & g_hero.items[0].button_mask) || !get_ammo(-1) || !g_hero.item_anim_active) {
                if (state->rumble >= 0) {
                    actuator_end_looping_waves(state->rumble);
                    state->rumble = -1;
                }
            }
            object->state = 1;
        }
    }
    fast_dec_float_timer(&state->timer);
    ref_L00_003EE4C0_00(weapon_draw_aim_effect, object);
}
