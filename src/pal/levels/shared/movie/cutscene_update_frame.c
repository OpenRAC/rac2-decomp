#include "common.h"
#include "globals/scene_playback_state.h"
#include "globals/request_queue.h"
#include "globals/player_stats.h"
#include "structs/music.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/render.h"
#include "moby_classes.h"
#include "globals/tutorial_probe_context.h"

#include "structs/pad.h"
#include "structs/moby.h"
typedef struct { char prefix[0x3C]; int abort; } SequencePlayback;
extern RequestQueue g_request_queue_l00;
extern float g_black_fade_l00 __attribute__((sda));
extern PlayerStats g_player_stats __attribute__((sda));
extern int g_loader_state_word __attribute__((sda)), g_current_map_index __attribute__((sda)), g_is_pal_video __attribute__((sda));
extern void req_flush_queue(void *);
extern void tutorial_probe_points_update_pal(void);
extern void hero_l00_update_frame_2_pal(void);
extern int cutscene_apply_camera_key_pal(void);
extern void render_environment_mapped_object_pal(void *);
extern void level_setup_glow_effects_pal(void *, int);
extern void update_moby_pulsing_glow_effects_pal(void *);
extern void tutorial_scene_objects_update_pal(void);
extern ScenePlaybackState g_scene_playback_state_l00;
extern s16 snd_pump_music_and_disc_read_pal(int);
extern int load_queue_level_data_chunk_pal(int);
extern s32 UpdateSoundVoices_pal(void);
extern void game_update_idle_frame_counters_pal(void);

void cutscene_update_frame_pal(void) {
    float first[4];
    float second[4];
    int ended;
    Moby *object;
    char *path;
    int abort;
    int threshold;
    int complete;
    int i;
    short id;
    if (g_scene_playback_state_l00.done) return;
    if (g_scene_playback_state_l00.end == 0) {
        req_flush_queue((SequencePlayback *)&g_request_queue_l00);
        g_scene_playback_state_l00.done = 1;
        game_mode_end(0, 0);
        return;
    }
    game_reset_frame_counters();
    tutorial_probe_points_update_pal();
    moby_update_visible_objects();
    snd_run_callbacks();
    hero_l00_update_frame_2_pal();
    part_update_all();
    { int t; ++g_scene_playback_state_l00.tick; t = ++g_scene_playback_state_l00.frame; if (t < 15) {
        ApproachValue(&g_black_fade_l00, 0.0f, PAL_SPEED(PER_SEC(10)));
        if (g_black_fade_l00 > 1.0f) g_black_fade_l00 = 1.0f;
    }
    }
    if (g_scene_playback_state_l00.wait <= g_scene_playback_state_l00.frame) snd_resume_music_stream();
    ended = g_scene_playback_state_l00.frame >= g_scene_playback_state_l00.end;
    abort = 0;
    if (g_scene_playback_state_l00.frame > 14 && g_black_fade_l00 == 0.0f) {
        if (!(((*(int *)&g_player_stats.unk_000[8] & 0xFFFF0000) == 0) && g_loader_state_word == 0 && g_current_map_index > 0) && (g_pad_state.pressed & PAD_START)) abort = 1;
        else { unsigned long long v = (((unsigned long long)((PadDwords *)&g_pad_state)->held_pressed.l) & 0x8000000000FULL) ^ 0x8000000000FULL; abort = 1; if (v) abort = 0; }
    }
    if (abort) {
        g_request_queue_l00.unk_03C = 1;
        req_flush_queue((SequencePlayback *)&g_request_queue_l00);
        g_scene_playback_state_l00.done = 1;
        game_mode_end(0, 0);
    } else {
        if (ended) {
            g_scene_playback_state_l00.done = 1;
            if (!req_launch_queued((SequencePlayback *)&g_request_queue_l00)) game_mode_end(0, 0);
        } else {
            threshold = g_is_pal_video ? 80 : 96;
            if (g_scene_playback_state_l00.tick >= threshold) {
                ++g_scene_playback_state_l00.chunk;
                if (g_music_state.read_state) snd_pump_music_and_disc_read_pal(1);
                load_relocate_world_object_parts();
                load_queue_level_data_chunk_pal(g_scene_playback_state_l00.chunk + 1);
            }
            complete = cutscene_apply_camera_key_pal();
            for (i = 0; i < g_scene_playback_state_l00.count; i++) {
                object = (void *)g_scene_playback_state_l00.objects[i];
                { int frame = g_scene_playback_state_l00.tick >> 1;
                object->next_frame = frame + 1;
                object->frame = frame; }
                update_moby_animation_state(object);
                object->anim_time = IntToFloat(g_scene_playback_state_l00.tick & 1) * 0.5f;
                if (complete && (g_scene_playback_state_l00.tick & 1)) object->anim_time = 1.0f;
                path = object->pvars;
                FastVecScale(first, path + object->frame * 16, 1.0f - object->anim_time);
                FastVecScale(second, path + object->next_frame * 16, object->anim_time);
                FastVecAdd(object->position, first, second);
                object->bounds_frame = 0xFF;
                refresh_moby_spatial_bounds(object);
                if (object->oclass == 0xD54) gfx_register_overlay_draw_callback(render_environment_mapped_object_pal, object);
                if (object->shadow_range) moby_update_ground_check(object);
                id = object->oclass;
                if (id == MOBY_CLASS_RATCHET || id == 0xF6B) level_setup_glow_effects_pal(object, 0);
                id = object->oclass;
                if (id == MOBY_CLASS_CLANK_2 || id == 0x1159 || id == MOBY_CLASS_CLANK || id == 0xD6B) update_moby_pulsing_glow_effects_pal(object);
            }
        }
    }
    tutorial_scene_objects_update_pal();
    UpdateSoundVoices_pal();
    UpdateLightingEnvironment();
    shadow_update_direction();
    game_update_idle_frame_counters_pal();
}
