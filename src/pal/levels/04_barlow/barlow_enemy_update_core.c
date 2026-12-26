#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowEnemyVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0xA];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x33];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x20];
    /* 0xCC */ s8 unk_CC;
    /* 0xCD */ s8 unk_CD;
    /* 0xCE */ s8 unk_CE;
    /* 0xCF */ s8 unk_CF;
    /* 0xD0 */ u8 pad_D0[0x2];
    /* 0xD2 */ s8 unk_D2;
    /* 0xD3 */ s8 unk_D3;
    /* 0xD4 */ u8 pad_D4[0x1C];
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ u8 pad_F8[0x18];
    /* 0x110 */ f32 unk_110[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x8];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ u8 pad_154[0x18];
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ u8 pad_174[0xDC];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0x38];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 pad_2A2[0xA];
    /* 0x2AC */ void *unk_2AC;
    /* 0x2B0 */ u8 pad_2B0[0xC];
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 pad_2C4[0x8];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 pad_2D4[0xC];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ f32 unk_2E4;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 pad_2F4[0xC];
    /* 0x300 */ s16 unk_300;
} BarlowEnemyVars;

typedef int TI128 __attribute__((mode(TI)));
typedef struct {
    char pad[0x30];
    TI128 position;
    char tail[0x40];
} PositionRecord;
extern float coll_probe_ground_height_below(void *, int, float);
extern int FloatToInt(float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int math_random_int_range(int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern char *moby_get_hit(void *, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void gfx_free_point_light(int);
extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void object_set_linked_states(unsigned char *, int, int, int, int);
extern void find_point_across_line(void *, void *);
extern void object_release_linked_pal(unsigned char *);
extern void moby_l04_set_group_alert_flag(void *);
extern char *g_linked_record_table __attribute__((sda));
extern char g_camera_l04_position[];

/* Barlow enemy core: sets the creature up on its first frame, handles hits and death, and picks aim targets; returns 1 when it should be removed (PAL). */
int barlow_enemy_update_core_pal(Moby *moby)
{
    BarlowEnemyVars *vars = moby->pvars;
    char *hit;
    int result;
    float scale;

    if (moby->state == 0) {
        float ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);

        vars->unk_18 = &vars->unk_140;
        moby->position[2] = ground;
        vars->unk_2D0 = 0;
        vars->unk_48 = FloatToInt(20.0f);
        result = FloatToInt(11.2f);
        vars->unk_A8 = 3;
        vars->unk_90 = 0.5f;
        vars->unk_94 = 0.5f;
        vars->unk_9C = 0.4f;
        ((unsigned char *)vars)[0xD7] = 1;
        vars->unk_148 = 0.5f;
        vars->unk_14C = 0.5f;
        vars->unk_CC = -1;
        vars->unk_CD = -1;
        vars->unk_CE = -1;
        vars->unk_CF = -1;
        vars->unk_D2 = -1;
        ((unsigned char *)vars)[0x4A] = result;
        ((unsigned char *)vars)[0x70] = 22;
        ((unsigned char *)vars)[0x71] = 11;
        ((unsigned char *)vars)[0x72] = 11;
        ((unsigned char *)vars)[0x76] = 13;
        ((unsigned char *)vars)[0x77] = 14;
        vars->unk_7C = 0.120000005f;
        vars->unk_80 = 0.080000006f;
        vars->unk_84 = 0.006f;
        vars->unk_88 = 0.012f;
        vars->unk_D3 = -1;
        vars->unk_8C = 0.006f;
        vars->unk_140 = 1.0f;
        vars->unk_144 = 0.25f;
        vars->unk_150 = 1.483530f;
        vars->unk_170 = 0.52359885f;
        vars->unk_16C = 0.008f;
        moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        qcopy(vars->unk_110, moby->position);
        scale = 1.25f;
        vars->unk_120 = scale;
        vars->unk_12C = vars->unk_2C0;
        vars->unk_130 = 10.0f;
        result = math_random_int_range(100, 583);
        ((unsigned char *)vars)[0x28] = 3;
        ((unsigned char *)vars)[0x29] = 1;
        ((unsigned char *)vars)[0x2E] = 1;
        vars->unk_2BC = result;
        vars->unk_2E4 = ((unsigned char *)vars)[0x34];
        vars->unk_2E8 = ((unsigned char *)vars)[0x34];
        vars->unk_30 = 0.75f;
        moby_set_state(moby, 1, 0);
        if (vars->unk_2F0 != -1) {
            moby->scale = moby->pclass->scale * 0.4f;
            ((unsigned char *)vars)[0x306] = 0;
            *(TI128 *)((unsigned char *)vars + 0x280) = *(TI128 *)moby->position =
                ((PositionRecord *)g_linked_record_table)[vars->unk_2F0].position;
            object_set_linked_states(moby, 1, 1,
                math_random_int_below(*(unsigned char *)(((char *)moby->pclass->seqs[1]) + 0x10)), 8);
            vars->unk_300 = ((s32)(math_random_int_range(1200, 3000)) * 5 + 2) / 6;
            moby_set_state(moby, 5, 0);
            vars->unk_140 *= 0.4f;
            ((unsigned char *)vars)[0x307] = 0;
            vars->unk_144 = vars->unk_140 + 0.01f;
        } else {
            object_set_linked_states(moby, 4, 1,
                math_random_int_below(*(unsigned char *)(((char *)moby->pclass->seqs[4]) + 0x10)), 0);
            moby->anim_speed = math_random_float_range(0.5f, scale);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l04_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    if (((unsigned char *)vars)[0x2E] == 2) {
        object_release_linked_pal(moby);
        return 1;
    }
    if (vars->unk_2F0 != -1) {
        hit = moby_get_hit(moby, 0x10000, 1);
        if (moby->state == 22 || ((unsigned char *)vars)[0x307]) {
            moby->hit_slot = MOBY_NO_HIT;
        } else if (hit) {
            find_point_across_line(moby, (unsigned char *)vars + 0x280);
            *(float *)(hit + 0x2C) = vars->unk_24 * 0.3f;
        }
        if (((unsigned char *)vars)[0x307]) {
            ((unsigned char *)vars)[0x307]--;
        }
    }
    result = moby_apply_damage_to_object_pal(moby, (unsigned char *)vars + 0x60, 0);
    if (result) {
        vars->unk_2D0 = 0;
        if (vars->unk_2E0 >= 0) {
            gfx_free_point_light(vars->unk_2E0);
            vars->unk_2E0 = -1;
        }
        if (result == 5) {
            vars->unk_F0 = 0;
            vars->unk_F4 = 1.0053098f;
        }
        if (vars->unk_2AC) {
            switch (result) {
            case 2:
            case 3:
                anim_start_blended_pal(vars->unk_2AC, 8, 0, 2);
                break;
            case 4:
            case 5:
                anim_start_blended_pal(vars->unk_2AC, 9, 0, 2);
                *(int *)(*(char **)(((char *)vars->unk_2AC) + 0x68) + 0x27C) = 0;
                break;
            case 1:
            default:
                break;
            }
        }
        moby_l04_set_group_alert_flag(moby);
        if (!moby->behavior) {
            if (vars->unk_2CC != -1) {
                moby_set_state(moby, 9, 1);
                object_set_linked_states(moby, 4, 3, 0, 10);
            } else {
                moby_set_state(moby, 8, 1);
                vars->unk_2A0 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
                object_set_linked_states(moby, 6, 5, 0, 8);
            }
        }
    }
    if (vars->unk_2F0 != -1) {
        vars->unk_20 = vars->unk_24;
    }
    vars->unk_258 = weapon_select_aim_target(moby, vars->unk_250, vars->unk_298, 10.0f, 0, 0);
    vars->unk_25C = weapon_select_aim_target(moby, vars->unk_254, vars->unk_29C, 10.0f, 0, 0);
    return 0;
}
