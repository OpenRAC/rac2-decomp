#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/mini_nuke.h"

/* func_L04_003EE7C0: the level-04 copy of func_L00_003C2FC8 (aim-assist target query),
 * over level 04's tuning block and tables. Same -g unit reasons as the twin. */
typedef int AimWord128 __attribute__((mode(TI)));
typedef union { AimWord128 word; float f[4]; } AimVector;
typedef struct { unsigned int words[5]; } AimQueryConfig;
typedef struct { char prefix[0x54]; float cooldown; char suffix[0xE0-0x58]; } AimTuning;
typedef union { unsigned char b[0x2600]; short h[0x1300]; int i[0x980]; unsigned int u[0x980]; float f[0x980]; unsigned char *ptr[0x980]; } HeroView;
#define PAD ((HeroView *)D_00138180)
typedef struct RumbleWave {
    unsigned char b0,b1,b2,b3;
    unsigned short s4,s6,s8,s10,s12;
    unsigned char e,f;
} RumbleWave;
extern AimQueryConfig g_nuke_l04_aim_query_config;
extern AimTuning g_item_l04_record_table[];
extern RumbleWave g_mini_nuke_l04_rumble_waves[];
extern unsigned char g_pad_state[];
extern unsigned char g_gravity_bomb_weapon_index[];
extern float g_nuke_launch_param_b __attribute__((sda));
extern float g_nuke_launch_param_a __attribute__((sda));
extern float g_nuke_l04_launch_speed __attribute__((sda));
extern float g_nuke_launch_height __attribute__((sda));
extern int g_nuke_pressed_flag;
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
extern char *mini_nuke_projectile_spawn(int, char *, char *);
extern int get_ammo(int);
extern void actuator_end_looping_waves(int);
extern int fast_dec_float_timer(void *);
extern void moby_apply_active_effect(void *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);

/* Updates the player's Mini-Nuke: finds an aim target and, when the fire button is pressed, launches the shot and starts its sound. */
void mini_l04_nuke_update(Moby *moby) {
    MiniNukeVars *vars = moby->pvars;
    unsigned char *aimTarget;
    char *targetInfo;
    AimVector position;
    AimQueryConfig config;
    AimVector scratch;
    int allowed;
    moby_transform_joint_to_world((char *)moby, 0, (char *)&position);
    if (moby->seq == moby->next_seq && (moby->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    aimTarget = 0;
    if (g_hero.lock_target && g_hero.lock_target->state != 0xFE && g_hero.lock_target->state != 0xFD) {
        targetInfo = (char *)moby_get_private_value_0(g_hero.lock_target);
        if (targetInfo && *(float *)targetInfo > 0.0f)
            aimTarget = g_hero.lock_target;
    }
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.state.current == HERO_STATE_LOOK) {
        if (fast_dec_word_timer(&g_hero.weapon_cooldown) == 0)
            allowed = 0;
    } else {
        g_hero.weapon_cooldown = 0x28;
        if (!aimTarget) {
            config = g_nuke_l04_aim_query_config;
            aimTarget = SelectBestTargetInCone(&position, g_hero.facing, &scratch, 0.392699093f, 0.785398185f,
                                  0, 0, 0, 11.1f, 0.0f, 0.0f, 0, &config);
        }
    }
    CalculateAimedLaunchVelocity(&config, &position, aimTarget, 0, g_nuke_launch_param_a, g_nuke_launch_param_b,
                   g_nuke_launch_height * 0.016666668f, g_nuke_l04_launch_speed * 0.00027777778f);
    vars->unk_24 = coll_trace_projectile_to_impact(&position, &config, vars, vars->normal, moby, 0, 0,
                                          g_nuke_l04_launch_speed * 0.00027777778f);
    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->unk_2C = -1;
        vars->timer = 0.0f;
        vars->unk_28 = 0;
    case 1:
        if (g_hero.item_anim_frames >= 21)
            cancel_hero_item_animation();
        if (allowed && vars->timer == 0.0f && !g_hero.item_use_locked && (PAD->u[0x1A0 / 4] & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 23) {
            if (weapon_spend_ammo(-1, 1)) {
                g_nuke_pressed_flag = 1;
                start_equipped_item_animation();
                vars->unk_2C = actuator_play_waves(g_mini_nuke_l04_rumble_waves);
                anim_start_blended_with_flags(moby, 2, 0, 2, 0);
                mini_nuke_projectile_spawn((int)moby, (char *)&position, (char *)&config);
                PlayMobySound(0, 0, (char *)moby);
                {
                AimTuning *tuning = &g_item_l04_record_table[g_gravity_bomb_weapon_index[0]];
                vars->timer = 1.0f / tuning->cooldown;
            }
            } else if ((PAD->u[0x1A4 / 4] & g_hero.items[0].button_mask) || g_nuke_pressed_flag == 1) {
                PlayMobySound(1, 0, (char *)moby);
                g_nuke_pressed_flag = 0;
            }
            if (!(PAD->u[0x1A0 / 4] & g_hero.items[0].button_mask) || !get_ammo(-1) || !g_hero.item_anim_active) {
                if (vars->unk_2C >= 0) {
                    actuator_end_looping_waves(vars->unk_2C);
                    vars->unk_2C = -1;
                }
            }
        }
    }
    fast_dec_float_timer(&vars->timer);
    gfx_add_draw_callback_third(moby_apply_active_effect, moby);
}
