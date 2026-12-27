#include "common.h"
#include "missions.h"
#include "structs/path.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/joba_path_follower.h"
extern u8 g_saved_mission_flags[];
extern s32 g_current_map_index[] __attribute__((sda));
extern LevelPath *g_paths_l11[];
extern u8 *cam_alloc_override_slot_pal(s32);
extern void glow_flicker_update_pal(u8 *, void *, s32);

/* Moves the entity along its path, managing its effect and sound during state changes. */
void joba_path_follower_update_pal(Moby *object) {
    f32 previous[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 rotation[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    JobaPathFollowerVars *state = object->pvars;
    u8 *position;
    s32 slot;
    vec_copy((previous), object->position);
    vec_copy((rotation), object->rot);
    if (object->behavior == 0) {
        object->behavior = 1;
        object->flags |= 0x2000;
    }
    if (object->command == 0) object->collision = 0;
    else object->collision = object->pclass->collision;
    if (hero_is_current_selected_id(object)) {
        if (object->state == 0) {
            {
                VoicePoolRow *record = VOICE_ROW(state->slot);
                if ((u8 *)record->voice.moby != object || record->voice.state == VOICE_FREE)
                    state->slot = PlayMobySound(0, 4, object);
            }
            state->camera = cam_alloc_override_slot_pal(5);
            *(f32 *)(state->camera) = 10.0f;
            *(s16 *)(*(u8 **)((u8 *)state + 0x68) + 0x1A) = 1;
            *(s32 *)(*(u8 **)((u8 *)state + 0x68) + 0x3C) = 1;
            (*(u8 **)((u8 *)state + 0x68))[0x18] = 1;
            {
                u8 *record = *(u8 **)((u8 *)state + 0x68) + 0x20;
                vec_copy((record), object->rot_rows);
                vec_scale_to_length(record, record, -1.0f);
            }
            (*(u8 **)((u8 *)state + 0x68))[0x1E] = 1;
            object->state = 1;
            if (MISSION_IS_DONE_ON(g_current_map_index[0], object->mission)) {
                LevelPath *path;
                cam_end_override(state->camera);
                path = (unsigned char *)g_paths_l11[state->path];
                object->state = 6;
                state->point = path->count - 1;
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
        path = (unsigned char *)g_paths_l11[state->path];
        if (state->point >= *(s32 *)path) {
            if (!hero_is_current_selected_id(object)) {
                object->state = 2;
                cam_end_override(state->camera);
                moby_set_group_command(object->group, 0);
            }
            slot = state->slot;
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            state->slot = -1;
        } else {
            vec_copy((point), path + 0x10 + state->point * 16);
            FastVecSub(step, point, ((object->position)));
            vec_scale_to_length(step, step, 0.040000003f);
            FastVecAdd(((object->position)), ((object->position)), step);
            if (vec_distance_xy(((object->position)), point) < 0.05f) ++state->point;
        }
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index)) {
            moby_set_group_command(object->group, 0);
            vec_copy(object->position, path + 0x10);
            object->state = 0;
            state->point = 0;
            slot = state->slot;
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            state->slot = -1;
            cam_end_override(state->camera);
        }
    }
    position = ((u8 *)object->position);
    if (object->state == 2) {
        u8 *path;
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index)) {
            path = (unsigned char *)g_paths_l11[state->path];
            moby_set_group_command(object->group, 0);
            vec_copy((position), path + 0x10);
            object->state = 0;
            state->point = 0;
            slot = state->slot;
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            state->slot = -1;
            cam_end_override(state->camera);
        }
    }
    if (object->state == 3) {
        u8 *path;
        path = (unsigned char *)g_paths_l11[state->path];
        if (state->point < 0) {
            object->state = 0;
            state->point = 0;
        } else {
            vec_copy((point), path + 0x10 + state->point * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.080000006f);
            FastVecAdd(position, position, step);
            if (vec_distance_xy(position, point) < 0.05f) --state->point;
        }
    }
    if (object->state == 5) {
        u8 *path;
        path = (unsigned char *)g_paths_l11[state->path];
        if (state->point < 0) {
            object->state = 0;
            state->point = 0;
            slot = state->slot;
            if (slot != -1) {
                VoicePoolRow *record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
            }
            state->slot = -1;
        } else {
            vec_copy((point), path + 0x10 + state->point * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.080000006f);
            FastVecAdd(position, position, step);
            if (fast_vec_dist(position, point) < 0.05f) --state->point;
        }
    }
    if (object->state == 6) {
        u8 *path;
        path = (unsigned char *)g_paths_l11[state->path];
        if (state->point >= *(s32 *)path) {
            if (!hero_is_current_selected_id(object)) {
                object->state = 2;
                state->point = 0;
                moby_set_group_command(object->group, 0);
                slot = state->slot;
                if (slot != -1) {
                    VoicePoolRow *record = VOICE_ROW(slot);
                    if ((u8 *)record->voice.moby == object && record->voice.state) snd_stop_voice(slot);
                }
                state->slot = -1;
            }
        } else {
            vec_copy((point), path + 0x10 + state->point * 16);
            FastVecSub(step, point, position);
            vec_scale_to_length(step, step, 0.080000006f);
            FastVecAdd(position, position, step);
            if (fast_vec_dist(position, point) < 0.05f) ++state->point;
        }
    }
    FastVecSub(delta, position, previous);
    moby_ride_from_poses(state->ride.turn, delta, rotation, rotation);
    glow_flicker_update_pal(object, (u8 *)state + 0x74, object->command);
}
