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

/* Keeps the object at a smooth height above the ground and pushes it away from others in its group. */
void dobbo_update_height_separation(Moby *obj)
{
    HeightSeparationVars *state = obj->pvars;
    f32 origin[4] __attribute__((aligned(16)));
    f32 push_sum[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    Moby *ground;
    u16 *group_list;
    u8 *neighbor;
    f32 limit, current, len, weight;
    f32 height;

    state->unk_288 = obj->position[2];
    if (obj->state != 9 && obj->state != 4) {
        height = state->height - 0.033333335f;
        state->height = height;
        qcopy(origin, obj->position);
        origin[2] = height + (g_dobbo_height_top_offset - g_dobbo_height_base_offset);
        ground = state->ground;
        if (ground == 0 || (ground != g_hero.moby && ground->oclass != 0xD57 /* moby class 3415 */ &&
                       ground->pclass->type >= 11)) {
            limit = state->unk_288 + g_dobbo_height_base_offset;
            current = state->height;
            if (current < limit)
                state->height = current + (limit - current) * g_dobbo_height_blend_up;
        }
        limit = state->unk_264 + g_dobbo_height_base_offset;
        current = state->height;
        if (current < limit)
            state->height = current + (limit - current) * g_dobbo_height_blend_up;
        if (obj->state >= 6 && obj->state <= 8) {
            limit = *(f32 *)(((u8 *)state->unk_230) + 0x18) + g_dobbo_height_limit_offset;
            current = state->height;
            if (current < limit)
                state->height = current + (limit - current) * g_dobbo_height_blend_down;
        }
        obj->position[2] = state->height;
        qzero_nc(push_sum);
        group_list = g_track_entry_table[obj->group];
        for (;
             obj->group != MOBY_NO_GROUP && obj->group <= g_max_l09_group_id && group_list != 0 &&
             ((group_list != 0 && (s16)group_list[-1] >= 0) || group_list == g_track_entry_table[obj->group]);
             group_list++) {
            neighbor = g_moby_record_table + ((*group_list & 0x7FFF) << 8);
            if (neighbor == 0)
                break;
            FastVecSub(offset, obj->position, neighbor + 0x10);
            len = FastVecLength(offset);
            if (len > g_dobbo_separation_range)
                len = g_dobbo_separation_range;
            else if (len < 0.0f)
                len = 0.0f;
            weight = 1.0f - len / g_dobbo_separation_range;
            math_square(weight);
            vec_scale_to_length(offset, offset, len * weight);
            FastVecAdd(push_sum, push_sum, offset);
        }
        FastVecAdd(obj->position, obj->position, push_sum);
        math_update_wrapped_angle_offset(obj, (u8 *)state + 0x278, (u8 *)state + 0x27C, 0.1f, 0.087266475f, obj->position[2]);
        moby_scale_owner_words_by_angles(obj, (u8 *)state + 0x280, (u8 *)state + 0x284, 0.13962635f, 0.026179943f, 0.026179943f);
    } else {
        state->height = obj->position[2];
    }
}
