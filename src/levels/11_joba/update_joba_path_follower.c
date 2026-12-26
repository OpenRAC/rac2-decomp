#include "common.h"
#include "pvars/joba_path_follower.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern SoundVoices g_sound_state;
extern u8 g_moby_group_flags[][16];
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 *g_path_l11_table[];
extern s32 PlayMobySound(s32, s32, u8 *);
extern void snd_stop_voice(s32);
extern s32 hero_is_current_selected_id(u8 *);
extern u8 *cam_alloc_override_slot(s32);
extern void cam_end_override(u8 *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, const void *, const void *);
extern f32 fast_vec_dist(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void moby_set_byte_on_group(s32, s32);
extern s32 IsPointInCuboid(void *, s32);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void glow_flicker_update(u8 *, void *, s32);

/* Moves the entity along its path, managing its effect and sound during state changes. */
void UpdateJobaPathFollower(Moby *object) {
    f32 previous[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 rotation[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    JobaPathFollowerVars *state = object->pvars;
    u8 *position;
    s32 slot;
    *(VecQuad *)(previous) = *(VecQuad *)object->position;
    *(VecQuad *)(rotation) = *(VecQuad *)object->rot;
    if (object->behavior == 0) {
        object->behavior = 1;
        object->flags |= 0x2000;
    }
    if (object->unk_BC == 0) object->collision = 0;
    else object->collision = *(s32 *)((u8 *)object->pclass + 0x10);
    if (hero_is_current_selected_id(object)) {
        if (object->state == 0) {
            {
                VoicePoolRow *record = VOICE_ROW(state->slot);
                if ((u8 *)record->voice.moby != object || record->voice.state == VOICE_FREE)
                    state->slot = PlayMobySound(0, 4, object);
            }
            state->unk_68 = cam_alloc_override_slot(5);
            *(f32 *)(state->unk_68) = 10.0f;
            *(s16 *)(state->unk_68 + 0x1A) = 1;
            *(s32 *)(state->unk_68 + 0x3C) = 1;
            (*(u8 **)((u8 *)state + 0x68))[0x18] = 1;
            {
                u8 *record = state->unk_68 + 0x20;
                *(VecQuad *)(record) = *(VecQuad *)object->rot_rows;
                vec_scale_to_length(record, record, -1.0f);
            }
            (*(u8 **)((u8 *)state + 0x68))[0x1E] = 1;
            object->state = 1;
            if (g_moby_group_flags[g_current_map_index[0]][object->mission] & 0x80) {
                u8 *path;
                cam_end_override(state->unk_68);
                path = g_path_l11_table[state->unk_60];
                object->state = 6;
                state->unk_64 = *(s32 *)path - 1;
            }
        }
    } else if (object->state == 0) {
        slot = state->slot;
        if (slot != -1) {
            VoicePoolRow *record = VOICE_ROW(slot);
            if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
        }
        state->slot = -1;
    }
    if (object->state == 1) {
        u8 *path;
        path = g_path_l11_table[state->unk_60];
        if (state->unk_64 >= *(s32 *)path) {
            if (!hero_is_current_selected_id(object)) {
                object->state = 2;
                cam_end_override(state->unk_68);
                moby_set_byte_on_group(object->group, 0);
            }
            slot = state->slot;
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            state->slot = -1;
        } else {
            *(VecQuad *)(point) = *(VecQuad *)(path + 0x10 + state->unk_64 * 16);
            FastVecSub(step, point, (((u8 *)object->position)));
            vec_scale_to_length(step, step, 0.033333335f);
            FastVecAdd((((u8 *)object->position)), (((u8 *)object->position)), step);
            if (vec_distance_xy((((u8 *)object->position)), point) < 0.05f) ++state->unk_64;
        }
        if (IsPointInCuboid(&g_hero.motion, state->cuboid_index)) {
            moby_set_byte_on_group(object->group, 0);
            *(VecQuad *)object->position = *(VecQuad *)(path + 0x10);
            object->state = 0;
            state->unk_64 = 0;
            slot = state->slot;
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            state->slot = -1;
            cam_end_override(state->unk_68);
        }
    }
    position = ((u8 *)object->position);
    if (object->state == 2) {
        u8 *path;
        if (IsPointInCuboid(&g_hero.motion, state->cuboid_index)) {
            path = g_path_l11_table[state->unk_60];
            moby_set_byte_on_group(object->group, 0);
            *(VecQuad *)(position) = *(VecQuad *)(path + 0x10);
            object->state = 0;
            state->unk_64 = 0;
            slot = state->slot;
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            state->slot = -1;
            cam_end_override(state->unk_68);
        }
    }
    if (object->state == 3) {
        u8 *path;
        path = g_path_l11_table[state->unk_60];
        if (state->unk_64 < 0) {
            object->state = 0;
            state->unk_64 = 0;
        } else {
            *(VecQuad *)(point) = *(VecQuad *)(path + 0x10 + state->unk_64 * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.06666667f);
            FastVecAdd(position, position, step);
            if (vec_distance_xy(position, point) < 0.05f) --state->unk_64;
        }
    }
    if (object->state == 5) {
        u8 *path;
        path = g_path_l11_table[state->unk_60];
        if (state->unk_64 < 0) {
            object->state = 0;
            state->unk_64 = 0;
            slot = state->slot;
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            state->slot = -1;
        } else {
            *(VecQuad *)(point) = *(VecQuad *)(path + 0x10 + state->unk_64 * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.06666667f);
            FastVecAdd(position, position, step);
            if (fast_vec_dist(position, point) < 0.05f) --state->unk_64;
        }
    }
    if (object->state == 6) {
        u8 *path;
        path = g_path_l11_table[state->unk_60];
        if (state->unk_64 >= *(s32 *)path) {
            if (!hero_is_current_selected_id(object)) {
                object->state = 2;
                state->unk_64 = 0;
                moby_set_byte_on_group(object->group, 0);
                slot = state->slot;
                if (slot != -1) {
                    VoicePoolRow *record = VOICE_ROW(slot);
                    if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
                }
                state->slot = -1;
            }
        } else {
            *(VecQuad *)(point) = *(VecQuad *)(path + 0x10 + state->unk_64 * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.06666667f);
            FastVecAdd(position, position, step);
            if (fast_vec_dist(position, point) < 0.05f) ++state->unk_64;
        }
    }
    FastVecSub(delta, position, previous);
    mat_combine_and_store((u8 *)state + 0x20, delta, rotation, rotation);
    glow_flicker_update(object, (u8 *)state + 0x74, object->unk_BC);
}
