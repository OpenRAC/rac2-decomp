#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/audio.h"
/* charging_weapon_update has a unit of its own for -g: the entry pointer and the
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
#include "structs/hero.h"
#include "structs/moby_blocks.h"

extern void moby_init_first_frame(char *);
extern void ref_L00_00408E58_00(int, int);
extern char *spark_effect_spawn(void *, int, char *);
extern void func_002E6EF8(void (*)(char *), char *);
extern void gfx_draw_screen_flash_fade(char *);
extern Moby *SelectBestTargetInCone(void *, void *, float, float, int *, void *, int, int, float, float, float, int, int);


extern int g_current_game_mode_l00;
extern int g_charging_weapon_initial_value __attribute__((sda));
extern unsigned char g_charging_weapon_index __attribute__((nosda));
extern float g_beam_damping_factor_l00 __attribute__((nosda));
extern char g_charging_weapon_rumble_waves[];
extern CameraSystem g_camera_l00;

/* Per-frame update of a charging weapon: it charges, fires a pulse that damages everything in range and plays a sound for the hits. */
void charging_weapon_update(Moby *object)
{
    ChargingWeaponVars *vars = object->pvars;
    int base[4] __attribute__((aligned(16)));
    int v[4] __attribute__((aligned(16)));
    int out[4] __attribute__((aligned(16)));
    char *list[32];
    struct {
        int count;
        int *timer;
    } hits;
    int i;

    moby_init_first_frame(object);
    if (g_hero.state.current == HERO_STATE_LOOK) {
        ref_L00_00408E58_00(29, 1);
    }
    if (object->in_view) {
        g_beam_damping_factor_l00 = 0.1f;
    }
    if (object->seq == object->next_seq && (object->anim_flags & 2)) {
        anim_start_blended_with_flags(object, 1, 0, 2, 0);
    }
    FastVecAdd(base, base, object->position);
    fast_dec_float_timer(vars);
    if (object->state == 1) {
        if (g_current_game_mode_l00 || g_hero.item_use_locked || !(g_pad_state.pressed & g_hero.items[0].button_mask) || g_hero.items[0].ready_frames < 23) {
            return;
        }
        if (get_ammo(-1)) {
            start_equipped_item_animation();
            vars->rumble = actuator_play_waves(g_charging_weapon_rumble_waves);
            object->state = 2;
            vars->charging_weapon_initial = g_charging_weapon_initial_value;
        } else {
            PlayMobySound(4, 0, object);
        }
        {
            WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_charging_weapon_index].is_weapon;
            *(f32 *)&vars->cooldown = 1.0f / entry->shots_per_second;
        }
    } else if (object->state == 2) {
        if (fast_dec_word_timer(&vars->timer_10)) {
            object->state = 4;
            vars->timer_10 = 30;
            vars->is_charging = 0;
        }
        if (vars->timer_10 == 10) {
            anim_start_blended_with_flags(object, 2, 0, 3, 0);
            PlayMobySound(1, 0, object);
        }
    } else if (object->state == 4) {
        if (fast_dec_word_timer(&vars->timer_10)) {
            object->state = 5;
            vars->is_charging = 0;
            vars->timer_10 = 30;
            anim_start_blended_with_flags(object, 3, 0, 3, 0);
        } else if (!vars->is_charging) {
            qcopy(v, g_hero.moby->rot_rows);
            vec_scale_to_length(v, v, 1.0f);
            FastVecAdd(out, base, v);
            spark_effect_spawn(out, 1, object);
            vars->is_charging = 1;
        }
    } else if (object->state == 5) {
        if (fast_dec_word_timer(&vars->timer_08)) {
            object->state = 3;
            vars->timer_08 = 64;
            anim_start_blended_with_flags(object, 4, 0, 3, 0);
        } else {
            func_002E6EF8(gfx_draw_screen_flash_fade, object);
        }
    } else if (object->state == 3) {
        int done = 0;

        qcopy(v, g_camera_l00.matrix[0]);
        hits.timer = &vars->charging_weapon_initial;
        FastMemZero16(list, 128);
        ReleaseDeadOrExpiredSlots(object);
        SelectBestTargetInCone(object->position, v, DEG(180), DEG(60), &hits.count, list, 32, 0, 40.0f, 0.0f, 0.0f, 0, 0);
        for (i = 0; i < hits.count; i++) {
            TargetInfo *p;
            int active;

            qcopy_nc(out, list[i] + 16);
            p = moby_get_target_info(list[i]);
            active = 1;
            if (p) {
                *(float *)((u8 *)out + 8) += p->aim_height * 1.5f;
                if (p->health > 100.0f) {
                    active = 0;
                }
            }
            if (list[i] && *(unsigned char *)((u8 *)list[i] + 32) != 254 && *(unsigned char *)((u8 *)list[i] + 32) != 253) {
                if (*(short *)(list[i] + 0xaa) == MOBY_CLASS_SWAMP_MONSTER_I_ARM) {
                    *(unsigned char *)((u8 *)(list[i]) + 0x95) = 9;
                }
                if (*(short *)(list[i] + 0xaa) == MOBY_CLASS_SWAMP_MONSTER_I_EYE) {
                    *(unsigned char *)((u8 *)(list[i]) + 0x95) = 7;
                }
                if (*(short *)(list[i] + 0xaa) == MOBY_CLASS_DESERT_DUNE_MONSTER) {
                    *(unsigned char *)((u8 *)(list[i]) + 32) = 7;
                }
            }
            if (active) {
                if ((p && p->morph == 1) || p->morph == 2) {
                    spark_effect_spawn(out, 0, 0);
                    vars->charge_frames++;
                    SetDeathBits(list[i], 0, 3);
                    p->morph = 2;
                } else if (p && p->morph != 3) {
                    spark_effect_spawn(out, 0, 0);
                    vars->charge_frames++;
                    SetDeathBits(list[i], 0, 3);
                    DeleteMoby(list[i]);
                }
            } else {
                p->health -= 20.0f;
                if (p->health < 0.0f) {
                    p->health = 0.0f;
                }
            }
        }
        done = fast_dec_word_timer(hits.timer);
        if (done) {
            if (vars->charge_frames) {
                PlayMobySound(2, 0, object);
            } else {
                PlayMobySound(3, 0, object);
            }
            vars->charge_frames = 0;
            object->state = 0;
            weapon_spend_ammo(-1, 1);
        }
    }
}
