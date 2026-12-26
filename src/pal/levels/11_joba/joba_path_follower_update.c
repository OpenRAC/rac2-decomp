#include "include_asm.h"

#include "common.h"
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
extern u8 *cam_alloc_override_slot_pal(s32);
extern void cam_end_override(u8 *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, const void *, const void *);
extern f32 fast_vec_dist(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void moby_set_byte_on_group(s32, s32);
extern s32 IsPointInCuboid(void *, s32);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void glow_flicker_update_pal(u8 *, void *, s32);

/* Moves the entity along its path, managing its effect and sound during state changes. */
void joba_path_follower_update_pal(Moby *object) {
    f32 previous[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 rotation[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    u8 *state = object->pvars;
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
                VoicePoolRow *record = VOICE_ROW(*(s32 *)(state + 0x70));
                if ((u8 *)record->voice.moby != object || record->voice.state == VOICE_FREE)
                    *(s32 *)(state + 0x70) = PlayMobySound(0, 4, object);
            }
            *(u8 **)(state + 0x68) = cam_alloc_override_slot_pal(5);
            *(f32 *)(*(u8 **)(state + 0x68)) = 10.0f;
            *(s16 *)(*(u8 **)(state + 0x68) + 0x1A) = 1;
            *(s32 *)(*(u8 **)(state + 0x68) + 0x3C) = 1;
            (*(u8 **)(state + 0x68))[0x18] = 1;
            {
                u8 *record = *(u8 **)(state + 0x68) + 0x20;
                *(VecQuad *)(record) = *(VecQuad *)object->rot_rows;
                vec_scale_to_length(record, record, -1.0f);
            }
            (*(u8 **)(state + 0x68))[0x1E] = 1;
            object->state = 1;
            if (g_moby_group_flags[g_current_map_index[0]][object->mission] & 0x80) {
                u8 *path;
                cam_end_override(*(u8 **)(state + 0x68));
                path = g_path_l11_table[*(s32 *)(state + 0x60)];
                object->state = 6;
                *(s32 *)(state + 0x64) = *(s32 *)path - 1;
            }
        }
    } else if (object->state == 0) {
        slot = *(s32 *)(state + 0x70);
        if (slot != -1) {
            VoicePoolRow *record = VOICE_ROW(slot);
            if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
        }
        *(s32 *)(state + 0x70) = -1;
    }
    if (object->state == 1) {
        u8 *path;
        path = g_path_l11_table[*(s32 *)(state + 0x60)];
        if (*(s32 *)(state + 0x64) >= *(s32 *)path) {
            if (!hero_is_current_selected_id(object)) {
                object->state = 2;
                cam_end_override(*(u8 **)(state + 0x68));
                moby_set_byte_on_group(object->group, 0);
            }
            slot = *(s32 *)(state + 0x70);
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            *(s32 *)(state + 0x70) = -1;
        } else {
            *(VecQuad *)(point) = *(VecQuad *)(path + 0x10 + *(s32 *)(state + 0x64) * 16);
            FastVecSub(step, point, (((u8 *)object->position)));
            vec_scale_to_length(step, step, 0.040000003f);
            FastVecAdd((((u8 *)object->position)), (((u8 *)object->position)), step);
            if (vec_distance_xy((((u8 *)object->position)), point) < 0.05f) ++*(s32 *)(state + 0x64);
        }
        if (IsPointInCuboid(&g_hero.motion, *(s32 *)(state + 0x6C))) {
            moby_set_byte_on_group(object->group, 0);
            *(VecQuad *)object->position = *(VecQuad *)(path + 0x10);
            object->state = 0;
            *(s32 *)(state + 0x64) = 0;
            slot = *(s32 *)(state + 0x70);
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            *(s32 *)(state + 0x70) = -1;
            cam_end_override(*(u8 **)(state + 0x68));
        }
    }
    position = ((u8 *)object->position);
    if (object->state == 2) {
        u8 *path;
        if (IsPointInCuboid(&g_hero.motion, *(s32 *)(state + 0x6C))) {
            path = g_path_l11_table[*(s32 *)(state + 0x60)];
            moby_set_byte_on_group(object->group, 0);
            *(VecQuad *)(position) = *(VecQuad *)(path + 0x10);
            object->state = 0;
            *(s32 *)(state + 0x64) = 0;
            slot = *(s32 *)(state + 0x70);
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            *(s32 *)(state + 0x70) = -1;
            cam_end_override(*(u8 **)(state + 0x68));
        }
    }
    if (object->state == 3) {
        u8 *path;
        path = g_path_l11_table[*(s32 *)(state + 0x60)];
        if (*(s32 *)(state + 0x64) < 0) {
            object->state = 0;
            *(s32 *)(state + 0x64) = 0;
        } else {
            *(VecQuad *)(point) = *(VecQuad *)(path + 0x10 + *(s32 *)(state + 0x64) * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.080000006f);
            FastVecAdd(position, position, step);
            if (vec_distance_xy(position, point) < 0.05f) --*(s32 *)(state + 0x64);
        }
    }
    if (object->state == 5) {
        u8 *path;
        path = g_path_l11_table[*(s32 *)(state + 0x60)];
        if (*(s32 *)(state + 0x64) < 0) {
            object->state = 0;
            *(s32 *)(state + 0x64) = 0;
            slot = *(s32 *)(state + 0x70);
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            *(s32 *)(state + 0x70) = -1;
        } else {
            *(VecQuad *)(point) = *(VecQuad *)(path + 0x10 + *(s32 *)(state + 0x64) * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.080000006f);
            FastVecAdd(position, position, step);
            if (fast_vec_dist(position, point) < 0.05f) --*(s32 *)(state + 0x64);
        }
    }
    if (object->state == 6) {
        u8 *path;
        path = g_path_l11_table[*(s32 *)(state + 0x60)];
        if (*(s32 *)(state + 0x64) >= *(s32 *)path) {
            if (!hero_is_current_selected_id(object)) {
                object->state = 2;
                *(s32 *)(state + 0x64) = 0;
                moby_set_byte_on_group(object->group, 0);
                slot = *(s32 *)(state + 0x70);
                if (slot != -1) {
                    VoicePoolRow *record = VOICE_ROW(slot);
                    if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
                }
                *(s32 *)(state + 0x70) = -1;
            }
        } else {
            *(VecQuad *)(point) = *(VecQuad *)(path + 0x10 + *(s32 *)(state + 0x64) * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.080000006f);
            FastVecAdd(position, position, step);
            if (fast_vec_dist(position, point) < 0.05f) ++*(s32 *)(state + 0x64);
        }
    }
    FastVecSub(delta, position, previous);
    mat_combine_and_store(state + 0x20, delta, rotation, rotation);
    glow_flicker_update_pal(object, state + 0x74, object->unk_BC);
}
