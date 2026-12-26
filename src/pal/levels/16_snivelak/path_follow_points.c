#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakPathFollowVars {
    /* 0x00 */ u8 pad_00[0x294];
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ u8 pad_298[0xC];
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ u8 pad_2A8[0x4];
    /* 0x2AC */ s32 unk_2AC;
} SnivelakPathFollowVars;

extern s32 func_313EA0(s32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern int hero_set_control_motion_and_step(void *, void *);
extern u8 *g_beam_definition_table[] __attribute__((sda));
extern u8 g_snivelak_boss_state;
extern s32 fast_dec_word_timer(void *);
extern u8 *g_path_l16_table[];
extern s32 FloatToInt(float);
extern s32 moby_apply_damage_to_object(void *, void *, s32);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern u8 *g_moby_instance_table[] __attribute__((sda));
extern s32 g_group_id_limit[] __attribute__((sda));
extern void *moby_get_hit(void *, s32, s32);
extern s32 coll_test_point(void *, s32, void *, float);

/* Steers the object toward the next point of its path (the state's table and cursor at
   0x294/0x2A4); advances the cursor once within half a unit, and returns 1 when the path is done. */
s32 path_follow_points_pal(Moby *moby)
{
    float point[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    SnivelakPathFollowVars *state = moby->pvars;
    u8 *path = g_path_l16_table[state->unk_294];

    if (state->unk_2A4 >= *(s32 *)path)
        return 1;
    qcopy(point, path + 16 + state->unk_2A4 * 16);
    FastVecSub(step, point, moby->position);
    vec_scale_to_length(step, step, 0.24000001f);
    hero_set_control_motion_and_step(moby, step);
    if (state->unk_2AC != 0) {
        if (fast_vec_dist(moby->position, point) < 0.5f)
            (state->unk_2A4)++;
    } else {
        if (vec_distance_xy(moby->position, point) < 0.5f)
            (state->unk_2A4)++;
    }
    return 0;
}


