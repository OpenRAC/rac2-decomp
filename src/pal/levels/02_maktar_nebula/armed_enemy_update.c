#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ArmedEnemyPalVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x4];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad_61[0x8];
    /* 0x69 */ u8 unk_69;
    /* 0x6A */ u8 pad_6A[0x16];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x60];
    /* 0xFC */ f32 unk_FC;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x9C];
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ u8 pad_1D8[0xE];
    /* 0x1E6 */ u8 unk_1E6;
    /* 0x1E7 */ u8 pad_1E7[0x1];
    /* 0x1E8 */ u8 unk_1E8;
    /* 0x1E9 */ u8 unk_1E9;
    /* 0x1EA */ u8 pad_1EA[0xFA];
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x8];
    /* 0x2F4 */ s16 timer;
} ArmedEnemyPalVars;

extern char g_camera_l02_position;
extern float fast_vec_dist(void *, void *);
extern int FloatToInt(float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern void moby_update_ground_check(char *);
extern void *moby_get_hit(char *, int, int);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void armed_enemy_find_partner(char *);
extern int armed_enemy_is_holding_in_attack(char *, void *);
extern void part_spawn_dust_pairs_pal(char *, int);
extern void enemy_release_effect_record(char *);
extern void armed_enemy_drop_held_and_reset_pal(char *, int, int);

/* State 0 of the actor: fills its state record (a random heading of 10 to 30 degrees, either
   sign, then about twenty constants), queues func_L02_003D2390; then, while it is drawn, the
   per-frame part (the pulse test against D_L02_001BA500, the 0x15/0x10 animation switch,
   func_PAL_L02_003D64F8 and func_L02_003D1998).
   Spelling: the signed heading is a variable of its own, set after the coin flip and stored
   first. Its pseudo then crosses no call, so sched1 ties its store to that call by an
   anti-dependence (priority 3) and the zero store at 0x2F4 goes first, as in retail; stored
   from `ang` itself, the two stores tie at priority 4 and the dying `ang` wins. The constant
   stores come out in an order of the scheduler's own (the statement order below is the
   measured one), and 0.017453294f, 1.5707965f and 0.52359885f are retail's bits. */

void armed_enemy_update_pal(Moby *self) {
    ArmedEnemyPalVars *state = self->pvars;
    float ang;
    float dir;
    char *part;

    if (self->state == 0) {
        state->unk_18 = &state->unk_100;
        state->unk_48 = FloatToInt(15.0f);
        state->unk_4A = FloatToInt(16.0f);
        ang = math_random_float_range(10.0f, 30.0f) * 0.017453294f;
        if (math_random_int_below(2) != 0)
            dir = -ang;
        else
            dir = ang;
        state->unk_2E8 = dir;
        state->unk_60 = 0x14;
        state->unk_98 = 7;
        state->unk_80 = 1.3f;
        state->unk_84 = 1.3f;
        state->unk_69 = 2;
        state->unk_1E9 = 3;
        state->unk_8C = 0.4f;
        state->unk_1E6 = 5;
        state->unk_108 = 0.3f;
        state->unk_1E8 = 2;
        state->unk_1D4 = 0.5f;
        state->unk_100 = 1.0f;
        state->unk_104 = 0.2f;
        state->unk_10C = 0.3f;
        state->unk_110 = 1.5707965f;
        state->unk_130 = 0.52359885f;
        state->timer = 0;
        state->unk_134 = 0.01f;
        state->unk_12C = 0.008f;
        state->unk_28 = 3;
        state->unk_29 = 1;
        state->unk_30 = 0.75f;
        if (math_random_int_below(2) == 0)
            self->flags |= MOBY_MIRRORED;
        state->unk_2E4 = 0;
        enemy_release_effect_record(self);
    }
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, &g_camera_l02_position) < 24.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x16;
        }
        if (self->in_view != 0 && self->state >= 3) {
            state->unk_FC = 1.0f;
            part = moby_get_hit(self, 0x10000, 1);
            if (part != 0) {
                state->unk_FC = 1.0f;
                if (armed_enemy_is_holding_in_attack(self, part) != 0) {
                    state->unk_60 = 0x13;
                    moby_apply_damage_to_object_pal(self, (char *)state + 0x50, 1);
                    state->unk_60 = 0x14;
                    if (state->unk_2E4 != 0 && state->timer == 0 &&
                        self->in_view != 0) {
                        part_spawn_dust_pairs_pal((char *)state->unk_2E4 + 0x10, 2);
                        state->timer = 0x32;
                    }
                } else {
                    moby_apply_damage_to_object_pal(self, (char *)state + 0x50, 0);
                }
            } else {
                moby_apply_damage_to_object_pal(self, (char *)state + 0x50, 0);
            }
            if (state->unk_20 <= 0.0f && self->state != 0x15) {
                moby_set_state(self, 0x15, 7);
                if (self->next_seq != 0x10)
                    anim_start_blended_pal(self, 0x10, 0, 0);
            }
            if (self->state >= 2 && state->unk_2E == 2)
                armed_enemy_drop_held_and_reset_pal(self, 1, 1);
            armed_enemy_find_partner(self);
        }
    }
}

