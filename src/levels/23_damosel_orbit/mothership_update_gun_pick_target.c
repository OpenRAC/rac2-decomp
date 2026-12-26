#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MothershipVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 pad_58[0x2A8];
    /* 0x300 */ f32 damage;
    /* 0x304 */ f32 shot_damage;
    /* 0x308 */ u8 pad_308[0x2C];
    /* 0x334 */ s16 unk_334;
    /* 0x336 */ s16 unk_336;
    /* 0x338 */ u8 pad_338[0x2];
    /* 0x33A */ s16 unk_33A;
    /* 0x33C */ s16 unk_33C;
    /* 0x33E */ u8 pad_33E[0x42];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ u8 pad_384[0x12];
    /* 0x396 */ s16 unk_396;
    /* 0x398 */ u8 pad_398[0x48];
    /* 0x3E0 */ f32 unk_3E0[4];
    /* 0x3F0 */ u8 pad_3F0[0x81];
    /* 0x471 */ u8 unk_471;
    /* 0x472 */ u8 pad_472[0x1];
    /* 0x473 */ u8 unk_473;
    /* 0x474 */ u8 pad_474[0x8];
    /* 0x47C */ f32 unk_47C;
    /* 0x480 */ u8 pad_480[0xC];
    /* 0x48C */ f32 unk_48C;
    /* 0x490 */ f32 active_fade_490;
    /* 0x494 */ f32 active_fade_494;
    /* 0x498 */ f32 active_fade_498;
    /* 0x49C */ f32 unk_49C;
    /* 0x4A0 */ f32 unk_4A0[4];
    /* 0x4B0 */ u8 pad_4B0[0x1];
    /* 0x4B1 */ u8 unk_4B1;
    /* 0x4B2 */ u8 pad_4B2[0xC6];
    /* 0x578 */ f32 unk_578;
    /* 0x57C */ u8 pad_57C[0x14];
    /* 0x590 */ s32 unk_590;
    /* 0x594 */ s32 unk_594;
    /* 0x598 */ s32 timer_598;
    /* 0x59C */ s32 unk_59C;
    /* 0x5A0 */ u8 pad_5A0[0xC];
    /* 0x5AC */ s32 unk_5AC;
    /* 0x5B0 */ s32 unk_5B0;
    /* 0x5B4 */ u8 pad_5B4[0xC];
    /* 0x5C0 */ f32 unk_5C0;
    /* 0x5C4 */ s32 timer_5C4;
    /* 0x5C8 */ s32 unk_5C8;
    /* 0x5CC */ s32 unk_5CC;
    /* 0x5D0 */ u8 pad_5D0[0xC];
    /* 0x5DC */ s32 unk_5DC;
} MothershipVars;

/* func_L23_004183F0 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */


extern float g_gun_direction_scale __attribute__((sda));

extern VecQuad g_gun_joint_position __attribute__((sda));

extern char g_gun_aim_offset[16] __attribute__((sda));

extern volatile int g_gun_trail_effect_a;

extern volatile int g_gun_trail_effect_b;

extern volatile int g_enemy_relocate_count;

extern volatile int g_selected_moby;

extern char *g_mothership_crowd_mobys[];


extern void moby_transform_joint_point(char *, int, char *);

extern void FastVecScale(char *, char *, float);

extern void FastVecAdd(char *, char *, char *);

extern int fast_dec_word_timer(char *);

extern void DeleteMoby(int);

extern int weapon_get_targetable_point(char *, float *);

extern void moby_select_play_anim(char *);

extern void mothership_fire_gun_at_target(char *);

/* Updates the gun: follows its joint, ends the shot when the timer runs out, and picks the nearest visible target to fire at. */
void mothership_update_gun_pick_target(Moby *moby) {
    MothershipVars *state = moby->pvars;
    float backOffset[4];
    float jointPos[4];
    float jointMatrix[16];
    float dist;
    char *best;
    float bestDist;
    char **objPtr;
    int i;
    int j;
    int effectA;
    int effectB;
    int visible;

    if (state->unk_59C != 0) {
        moby_transform_joint_to_world(moby, state->unk_594 + 0x1E, (char *)jointPos);
        g_gun_joint_position = *(VecQuad *)jointPos;
        FastVecScale(g_gun_aim_offset, moby->rot_rows[2], g_gun_direction_scale);
        FastVecAdd(g_gun_aim_offset, g_gun_aim_offset, (char *)state->unk_59C + 0x10);
        moby_transform_joint_point(moby, state->unk_594 + 0x1E, (char *)jointMatrix);
        FastVecScale((char *)backOffset, (char *)(jointMatrix + 8), -16.0f);
        FastVecAdd((char *)jointPos, (char *)jointPos, (char *)backOffset);
        fast_dec_word_timer(&state->timer_598);
        if (state->timer_598 == 0) {
            state->unk_59C = 0;
            *(int *)((char *)state + 0x594) = (state->unk_594 + 1) % 4;
            effectA = g_gun_trail_effect_a;
            if (effectA != 0) {
                DeleteMoby(effectA);
                g_gun_trail_effect_a = 0;
            }
            effectB = g_gun_trail_effect_b;
            if (effectB != 0) {
                DeleteMoby(effectB);
                g_gun_trail_effect_b = 0;
            }
        }
    }
    g_enemy_relocate_count = 0;
    objPtr = g_mothership_crowd_mobys;
    i = 24;
    do {
        i--;
        if (!(*(unsigned short *)(*objPtr + 0x34) & 1))
            g_enemy_relocate_count = g_enemy_relocate_count + 1;
        objPtr++;
    } while (i >= 0);
    best = 0;
    bestDist = 3000.0f;
    if (g_selected_moby == 0) {
        for (j = 0; j < 25; j++) {
            Moby *obj = g_mothership_crowd_mobys[j];

            visible = !(obj->flags & MOBY_HIDDEN);
            if (visible && weapon_get_targetable_point(obj, &dist) != 0) {
                if (best == 0) {
                    best = obj;
                    bestDist = dist;
                } else if (dist < bestDist) {
                    best = obj;
                    bestDist = dist;
                }
            }
        }
    }
    if (best != 0)
        moby_select_play_anim(best);
    if (state->unk_590 != 0 && state->timer_598 <= 0)
        mothership_fire_gun_at_target(moby);
}
