#include "names.h"
/* func_L00_00408E58 has a unit of its own for -g: the entry pointer and the
 * division are two statements, so the second one's line label sits before the
 * lwc1 and the assembler pads one nop in front of div.s (the division floor,
 * docs/build/compiler-notes.md).
 *
 * done starts at 0 and takes the timer's result after the loop. Its value is
 * then equal to i's at the loop guard and it outlives i, so cse keeps it as the
 * canonical register there: the guard tests done, and i is cleared separately.
 * count and timer share a stack record, which keeps the timer's address out of a
 * register that would be issued ahead of the list's address. D_L00_001A8F00 is
 * declared plain: its macro load uses one register for the lui and the lw. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ChargingWeaponVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 charging_weapon_initial;
    /* 0x08 */ s32 timer_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} ChargingWeaponVars;

extern void moby_init_first_frame(char *);
extern void ref_L00_00408E58_00(int, int);
extern void anim_start_blended_with_flags(char *, int, int, int, int);
extern void FastVecAdd(void *, void *, void *);
extern int fast_dec_float_timer(void *);
extern void FastMemZero16(void *, int);
extern int fast_dec_word_timer(void *);
extern int get_ammo(int);
extern void start_equipped_item_animation(void);
extern int actuator_play_waves(void *);
extern int PlayMobySound(int, int, char *);
extern void vec_scale_to_length(void *, void *, float);
extern char *spark_effect_spawn(void *, int, char *);
extern void func_002E6EF8(void (*)(char *), char *);
extern void gfx_draw_screen_flash_fade(char *);
extern void ReleaseDeadOrExpiredSlots(char *);
extern char *SelectBestTargetInCone(void *, void *, int *, void *, int, int, float, float, float, float, float, int, int);
extern char *moby_get_private_value_0(char *);
extern void SetDeathBits(char *, int, int);
extern void func_00310440(char *);
extern int weapon_spend_ammo(int, int);


typedef struct {
    char pad[0x54];
    float rate;
    char pad58[0xe0 - 0x58];
} RateEntry;

extern int g_game_l00_mode;
extern int g_pad_held_flags __attribute__((nosda));
extern int g_charging_weapon_initial_value __attribute__((sda));
extern unsigned char g_charging_weapon_index __attribute__((nosda));
extern WeaponRow g_weapon_l00_table[];
extern float g_weapon_effect_scale __attribute__((nosda));
extern char g_charging_weapon_rumble_waves[];
extern char g_cam_follow_matrix[];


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
    if (*(unsigned char *)((u8 *)object + 0x31)) {
        g_weapon_effect_scale = 0.1f;
    }
    if (*(unsigned char *)((u8 *)object + 0x42) == *(unsigned char *)((u8 *)object + 0x43) && (*(unsigned char *)((u8 *)object + 0x60) & 2)) {
        anim_start_blended_with_flags(object, 1, 0, 2, 0);
    }
    FastVecAdd(base, base, object->position);
    fast_dec_float_timer(vars);
    if (*(unsigned char *)((u8 *)object + 32) == 1) {
        if (g_game_l00_mode || g_hero.item_use_locked || !(g_pad_held_flags & g_hero.items[0].button_mask) || g_hero.items[0].ready_frames < 23) {
            return;
        }
        if (get_ammo(-1)) {
            start_equipped_item_animation();
            vars->unk_18 = actuator_play_waves(g_charging_weapon_rumble_waves);
            *(unsigned char *)((u8 *)object + 32) = 2;
            vars->charging_weapon_initial = g_charging_weapon_initial_value;
        } else {
            PlayMobySound(4, 0, object);
        }
        {
            RateEntry *entry = (RateEntry *)&g_weapon_l00_table[g_charging_weapon_index].is_weapon;
            vars->unk_00 = 1.0f / entry->rate;
        }
    } else if (*(unsigned char *)((u8 *)object + 32) == 2) {
        if (fast_dec_word_timer(&vars->timer_10)) {
            *(unsigned char *)((u8 *)object + 32) = 4;
            vars->timer_10 = 30;
            vars->unk_14 = 0;
        }
        if (vars->timer_10 == 10) {
            anim_start_blended_with_flags(object, 2, 0, 3, 0);
            PlayMobySound(1, 0, object);
        }
    } else if (*(unsigned char *)((u8 *)object + 32) == 4) {
        if (fast_dec_word_timer(&vars->timer_10)) {
            *(unsigned char *)((u8 *)object + 32) = 5;
            vars->unk_14 = 0;
            vars->timer_10 = 30;
            anim_start_blended_with_flags(object, 3, 0, 3, 0);
        } else if (!vars->unk_14) {
            qcopy(v, g_hero.moby->rot_rows);
            vec_scale_to_length(v, v, 1.0f);
            FastVecAdd(out, base, v);
            spark_effect_spawn(out, 1, object);
            vars->unk_14 = 1;
        }
    } else if (*(unsigned char *)((u8 *)object + 32) == 5) {
        if (fast_dec_word_timer(&vars->timer_08)) {
            *(unsigned char *)((u8 *)object + 32) = 3;
            vars->timer_08 = 64;
            anim_start_blended_with_flags(object, 4, 0, 3, 0);
        } else {
            func_002E6EF8(gfx_draw_screen_flash_fade, object);
        }
    } else if (*(unsigned char *)((u8 *)object + 32) == 3) {
        int done = 0;

        qcopy(v, g_cam_follow_matrix);
        hits.timer = (int *)&vars->charging_weapon_initial;
        FastMemZero16(list, 128);
        ReleaseDeadOrExpiredSlots(object);
        SelectBestTargetInCone(object->position, v, &hits.count, list, 32, 0, 3.1415929794311523f, 1.047197699546814f, 40.0f, 0.0f,
                      0.0f, 0, 0);
        for (i = 0; i < hits.count; i++) {
            char *p;
            int active;

            qcopy_nc(out, list[i] + 16);
            p = moby_get_private_value_0(list[i]);
            active = 1;
            if (p) {
                *(float *)((u8 *)out + 8) += *(float *)((u8 *)p + 16) * 1.5f;
                if (*(float *)((u8 *)p + 0) > 100.0f) {
                    active = 0;
                }
            }
            if (list[i] && *(unsigned char *)((u8 *)(list[i]) + 32) != 254 && *(unsigned char *)((u8 *)(list[i]) + 32) != 253) {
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
                if ((p && *(unsigned char *)((u8 *)p + 14) == 1) || *(unsigned char *)((u8 *)p + 14) == 2) {
                    spark_effect_spawn(out, 0, 0);
                    vars->unk_1C++;
                    SetDeathBits(list[i], 0, 3);
                    *(unsigned char *)((u8 *)p + 14) = 2;
                } else if (p && *(unsigned char *)((u8 *)p + 14) != 3) {
                    spark_effect_spawn(out, 0, 0);
                    vars->unk_1C++;
                    SetDeathBits(list[i], 0, 3);
                    func_00310440(list[i]);
                }
            } else {
                *(float *)((u8 *)p + 0) -= 20.0f;
                if (*(float *)((u8 *)p + 0) < 0.0f) {
                    *(float *)((u8 *)p + 0) = 0.0f;
                }
            }
        }
        done = fast_dec_word_timer(hits.timer);
        if (done) {
            if (vars->unk_1C) {
                PlayMobySound(2, 0, object);
            } else {
                PlayMobySound(3, 0, object);
            }
            vars->unk_1C = 0;
            *(unsigned char *)((u8 *)object + 32) = 0;
            weapon_spend_ammo(-1, 1);
        }
    }
}
