#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/hero.h"
/* charging_weapon_update_pal, the PAL copy of charging_weapon_update: the same C with the 50 Hz timers and the
 * lower level test.
 *
 * It has a unit of its own for -g: the entry pointer and the
 * division are two statements, so the second one's line label sits before the
 * lwc1 and the assembler pads one nop in front of div.s (the division floor,
 * docs/build/compiler-notes.md).
 *
 * done starts at 0 and takes the timer's result after the loop. Its value is
 * then equal to i's at the loop guard and it outlives i, so cse keeps it as the
 * canonical register there: the guard tests done, and i is cleared separately.
 * count and timer share a stack record, which keeps the timer's address out of a
 * register that would be issued ahead of the list's address. g_current_game_mode_l00 is
 * declared plain: its macro load uses one register for the lui and the lw. */
#include "structs/pad.h"
#include "pvars/charging_weapon.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"

extern void moby_init_first_frame_pal(char *);
extern void ref_L00_00408E58_00(int, int);
extern void start_equipped_item_animation_pal(void);
extern char *spark_effect_spawn_pal(void *, int, char *);
extern void func_002E6EF8(void (*)(char *), char *);
extern void gfx_draw_screen_flash_fade(char *);
extern Moby *SelectBestTargetInCone(void *, void *, int *, void *, int, int, float, float, float, float, float, int, int);
extern void SetDeathBits_pal(char *, int, int);

extern struct {
    char pad0[0x1230];
    int mask;
    char pad1234[0xc];
    int level;
    char pad1244[0x104c];
    char *object;
    int state;
    char pad2298[0x24];
    unsigned char disabled;
} g_hero;


extern int g_current_game_mode_l00;
extern int g_charging_weapon_initial_value __attribute__((sda));
extern unsigned char g_charging_weapon_index __attribute__((nosda));
extern float g_beam_damping_factor_l00 __attribute__((nosda));
extern char g_charging_weapon_rumble_waves[];
extern CameraSystem g_camera_l00;

/* Per-frame update of a charging weapon: it charges, fires a pulse that damages everything in range and plays a sound for the hits. (PAL: 50 Hz timings) */
void charging_weapon_update_pal(Moby *moby)
{
    ChargingWeaponVars *vars = moby->pvars;
    int base[4] __attribute__((aligned(16)));
    int v[4] __attribute__((aligned(16)));
    int out[4] __attribute__((aligned(16)));
    char *list[32];
    struct {
        int count;
        int *timer;
    } hits;
    int i;

    moby_init_first_frame_pal(moby);
    if (g_hero.state == 1) {
        ref_L00_00408E58_00(29, 1);
    }
    if (moby->in_view) {
        g_beam_damping_factor_l00 = 0.1f;
    }
    if (moby->seq == moby->next_seq && (moby->anim_flags & 2)) {
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    }
    FastVecAdd(base, base, moby->position);
    fast_dec_float_timer(vars);
    if (moby->state == 1) {
        if (g_current_game_mode_l00 || g_hero.disabled || !(g_pad_state.pressed & g_hero.mask) || g_hero.level < 19) {
            return;
        }
        if (get_ammo(-1)) {
            start_equipped_item_animation_pal();
            vars->rumble = actuator_play_waves(g_charging_weapon_rumble_waves);
            moby->state = 2;
            vars->charging_weapon_initial = PAL_FRAMES(g_charging_weapon_initial_value);
        } else {
            PlayMobySound(4, 0, moby);
        }
        {
            WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_charging_weapon_index].is_weapon;
            *(f32 *)&vars->cooldown = 1.0f / entry->shots_per_second;
        }
    } else if (moby->state == 2) {
        if (fast_dec_word_timer(&vars->timer_10)) {
            moby->state = 4;
            vars->timer_10 = 25;
            vars->is_charging = 0;
        }
        if (vars->timer_10 == 8) {
            anim_start_blended_with_flags(moby, 2, 0, 2, 0);
            PlayMobySound(1, 0, moby);
        }
    } else if (moby->state == 4) {
        if (fast_dec_word_timer(&vars->timer_10)) {
            moby->state = 5;
            vars->is_charging = 0;
            vars->timer_10 = 25;
            anim_start_blended_with_flags(moby, 3, 0, 2, 0);
        } else if (!vars->is_charging) {
            qcopy(v, g_hero.object + 0xc0);
            vec_scale_to_length(v, v, 1.0f);
            FastVecAdd(out, base, v);
            spark_effect_spawn_pal(out, 1, moby);
            vars->is_charging = 1;
        }
    } else if (moby->state == 5) {
        if (fast_dec_word_timer(&vars->timer_08)) {
            moby->state = 3;
            vars->timer_08 = 53;
            anim_start_blended_with_flags(moby, 4, 0, 2, 0);
        } else {
            func_002E6EF8(gfx_draw_screen_flash_fade, moby);
        }
    } else if (moby->state == 3) {
        int done = 0;

        qcopy(v, g_camera_l00.matrix[0]);
        hits.timer = &vars->charging_weapon_initial;
        FastMemZero16(list, 128);
        ReleaseDeadOrExpiredSlots(moby);
        SelectBestTargetInCone(moby->position, v, &hits.count, list, 32, 0, DEG(180), DEG(60), 40.0f, 0.0f,
                      0.0f, 0, 0);
        for (i = 0; i < hits.count; i++) {
            TargetInfo *target_vars;
            int active;

            qcopy_nc(out, list[i] + 16);
            target_vars = moby_get_target_info(list[i]);
            active = 1;
            if (target_vars) {
                *(float *)((u8 *)out + 8) += target_vars->aim_height * 1.5f;
                if (target_vars->health > 100.0f) {
                    active = 0;
                }
            }
            if (list[i] && *(unsigned char *)((u8 *)list[i] + 32) != 254 && *(unsigned char *)((u8 *)list[i] + 32) != 253) {
                if (*(short *)(list[i] + 0xaa) == 0xa8d) {
                    *(unsigned char *)((u8 *)(list[i]) + 0x95) = 9;
                }
                if (*(short *)(list[i] + 0xaa) == 0xa8e) {
                    *(unsigned char *)((u8 *)(list[i]) + 0x95) = 7;
                }
                if (*(short *)(list[i] + 0xaa) == 0x1002) {
                    *(unsigned char *)((u8 *)(list[i]) + 32) = 7;
                }
            }
            if (active) {
                if ((target_vars && target_vars->morph == 1) || target_vars->morph == 2) {
                    spark_effect_spawn_pal(out, 0, 0);
                    vars->charge_frames++;
                    SetDeathBits_pal(list[i], 0, 3);
                    target_vars->morph = 2;
                } else if (target_vars && target_vars->morph != 3) {
                    spark_effect_spawn_pal(out, 0, 0);
                    vars->charge_frames++;
                    SetDeathBits_pal(list[i], 0, 3);
                    DeleteMoby(list[i]);
                }
            } else {
                target_vars->health -= 20.0f;
                if (target_vars->health < 0.0f) {
                    target_vars->health = 0.0f;
                }
            }
        }
        done = fast_dec_word_timer(hits.timer);
        if (done) {
            if (vars->charge_frames) {
                PlayMobySound(2, 0, moby);
            } else {
                PlayMobySound(3, 0, moby);
            }
            vars->charge_frames = 0;
            moby->state = 0;
            weapon_spend_ammo(-1, 1);
        }
    }
}
