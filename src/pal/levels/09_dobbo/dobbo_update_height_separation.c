#include "names.h"
/* func_PAL_L09_00408290, the PAL copy of func_L09_00403398: the same delta, where 0.033333335f becomes
   0.040000003f; 0.087266475f becomes 0.10471977f; 0.026179943f becomes 0.031415932f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HeightSeparationVars {
    /* 0x00 */ u8 pad_00[0x188];
    /* 0x188 */ void *ground;
    /* 0x18C */ u8 pad_18C[0xA4];
    /* 0x230 */ void *unk_230;
    /* 0x234 */ u8 pad_234[0x30];
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ u8 pad_268[0x20];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ u8 pad_28C[0x8];
    /* 0x294 */ f32 height;
} HeightSeparationVars;

extern s32 g_max_l09_group_id __attribute__((sda));
extern u8 *g_moby_record_table MACRO_ADDR;
extern u16 *g_track_entry_table[];

extern f32 g_dobbo_height_limit_offset __attribute__((sda));
extern f32 g_dobbo_height_base_offset __attribute__((sda));
extern f32 g_dobbo_height_top_offset __attribute__((sda));
extern f32 g_dobbo_height_blend_up __attribute__((sda));
extern f32 g_dobbo_height_blend_down __attribute__((sda));
extern f32 g_dobbo_separation_range __attribute__((sda));

extern void FastVecSub(void *, void *, void *);
extern f32 FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern f32 math_square(f32);
extern void math_update_wrapped_angle_offset(u8 *, void *, void *, f32, f32, f32);
extern void moby_scale_owner_words_by_angles(u8 *, void *, void *, f32, f32, f32);

/* Keeps the object at a smooth height above the ground and pushes it away from others in its group (PAL: 50 Hz rates). */
void dobbo_update_height_separation_pal(Moby *moby)
{
    HeightSeparationVars *state = moby->pvars;
    f32 probe_pos[4] __attribute__((aligned(16)));
    f32 push[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    Moby *target_moby;
    u16 *track_ids;
    u8 *other;
    f32 goal_height, cur_height, len, weight;
    f32 height;

    state->unk_288 = moby->position[2];
    if (moby->state != 9 && moby->state != 4) {
        height = state->height - 0.040000003f;
        state->height = height;
        qcopy(probe_pos, moby->position);
        probe_pos[2] = height + (g_dobbo_height_top_offset - g_dobbo_height_base_offset);
        target_moby = state->ground;
        if (target_moby == 0 || (target_moby != g_hero.moby && target_moby->oclass != 0xD57 &&
                       target_moby->pclass->type >= 11)) {
            goal_height = state->unk_288 + g_dobbo_height_base_offset;
            cur_height = state->height;
            if (cur_height < goal_height)
                state->height = cur_height + (goal_height - cur_height) * g_dobbo_height_blend_up;
        }
        goal_height = state->unk_264 + g_dobbo_height_base_offset;
        cur_height = state->height;
        if (cur_height < goal_height)
            state->height = cur_height + (goal_height - cur_height) * g_dobbo_height_blend_up;
        if (moby->state >= 6 && moby->state <= 8) {
            goal_height = *(f32 *)(((u8 *)state->unk_230) + 0x18) + g_dobbo_height_limit_offset;
            cur_height = state->height;
            if (cur_height < goal_height)
                state->height = cur_height + (goal_height - cur_height) * g_dobbo_height_blend_down;
        }
        moby->position[2] = state->height;
        qzero_nc(push);
        track_ids = g_track_entry_table[moby->group];
        for (;
             moby->group != MOBY_NO_GROUP && moby->group <= g_max_l09_group_id && track_ids != 0 &&
             ((track_ids != 0 && (s16)track_ids[-1] >= 0) || track_ids == g_track_entry_table[moby->group]);
             track_ids++) {
            other = g_moby_record_table + ((*track_ids & 0x7FFF) << 8);
            if (other == 0)
                break;
            FastVecSub(delta, moby->position, other + 0x10);
            len = FastVecLength(delta);
            if (len > g_dobbo_separation_range)
                len = g_dobbo_separation_range;
            else if (len < 0.0f)
                len = 0.0f;
            weight = 1.0f - len / g_dobbo_separation_range;
            math_square(weight);
            vec_scale_to_length(delta, delta, len * weight);
            FastVecAdd(push, push, delta);
        }
        FastVecAdd(moby->position, moby->position, push);
        math_update_wrapped_angle_offset(moby, (u8 *)state + 0x278, (u8 *)state + 0x27C, 0.1f, 0.10471977f, moby->position[2]);
        moby_scale_owner_words_by_angles(moby, (u8 *)state + 0x280, (u8 *)state + 0x284, 0.13962635f, 0.031415932f, 0.031415932f);
    } else {
        state->height = moby->position[2];
    }
}
