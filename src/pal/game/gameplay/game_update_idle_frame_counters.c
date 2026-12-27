#include "common.h"
#include "globals/request_queue.h"
#include "pal_units.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/menu.h"
#include "structs/music.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/text.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"
#include "globals/scene_playback_state.h"
#include "globals/view_params.h"
#include "structs/level_memory.h"
extern s32 g_level_idle_frame_counts[];
extern s32 g_idle_frame_counter __attribute__((sda));
extern s32 g_frame_counter;
extern s32 g_current_map_index;
extern s32 g_level_frame_count_l06;
extern s32 g_idle_counter_check;
extern s32 g_arena_result_frame_l06;
extern s32 g_arena_challenge_index_l06;

/* Counts how many frames in a row the controller has had no input, and counts every frame played.
   While the pause is shorter than 750 frames (PAL: 50 Hz) it also adds the frame to the current slot's total. */
void game_update_idle_frame_counters_pal(void)
{
    PadState *pad = (PadState *)&g_pad_state;

    if (pad->held == 0 && pad->analog[2] == 0.0f) {
        if (pad->analog[3] == 0.0f && pad->analog[0] == 0.0f) {
            if (pad->analog[1] == 0.0f) goto match;
        }
    }
    g_idle_frame_counter = 0;
    goto gated;
match:
    g_idle_frame_counter = g_idle_frame_counter + 1;
gated:
    g_level_frame_count_l06 = g_level_frame_count_l06 + 1;
    g_frame_counter = g_frame_counter + 1;

    if (g_idle_counter_check != 0) {
        if (g_idle_frame_counter < 750) {
            g_level_idle_frame_counts[g_current_map_index] = g_level_idle_frame_counts[g_current_map_index] + 1;
        }
    }

    if (g_arena_result_frame_l06 != g_frame_counter - 1) {
        g_arena_challenge_index_l06 = -1;
    }
}

extern RequestQueue g_request_queue;
typedef struct { char pad[0xC]; unsigned char n; char padD[0x3B]; int slots[1]; } CutsceneParts;
typedef struct { char pad[0x24]; CutsceneParts *parts; } CutsceneMoby;
typedef struct { int unk0; char *moby; void *data; } CutsceneTalk;
extern ScenePlaybackState g_scene_playback_state;
extern MenuSystem g_menu_system;
extern CutsceneTalk g_dialogue_talk_state MACRO_ADDR;
extern LevelMemory g_level_memory;
extern float g_cutscene_camera_scale, g_cutscene_camera_blend, g_mode_fade_scale, g_black_fade;
extern int g_current_map_index, g_current_game_mode, g_white_fade, g_cutscene_active_flag, g_cutscene_letterbox_progress;
extern int g_packet_buffer_size[] __attribute__((sda));
extern Moby *g_moby_pool_end;
extern int g_scene_played_bits[];
extern char g_cutscene_scratch_d[] MACRO_ADDR, g_big_head_manipulator[] MACRO_ADDR, g_pulsing_glow_record_default[] MACRO_ADDR, g_pulsing_glow_record_alt[] MACRO_ADDR;
extern char g_glow_records[], g_startup_anim_slots[];
extern void req_mark_queued_in_flag_table(void *);
extern s16 snd_pump_music_and_disc_read_pal(int);
extern int load_chunk_part_from_disc_pal(int);
extern void gfx_empty_stub(void);
extern s32 UpdateSoundVoices_pal(void);
extern int sceGsSyncV(int);

/* Starts cutscene n: marks it seen, clears the cutscene state and buffers, sets
   up the resource bases and hero, then waits for the dialog stream and three
   frames. */
void cutscene_start_pal(int cutscene_id)
{
    int index, i, buffer_size;
    char *entry_ptr, *moby_ptr;

    if ((unsigned)cutscene_id < 0xB1)
        *(g_scene_played_bits + ((unsigned)cutscene_id >> 2)) |= 1 << (cutscene_id & 31);
    req_mark_queued_in_flag_table(&g_request_queue);
    index = cutscene_map_id_to_index(cutscene_id);
    if (index < 0)
        return;
    music_Pause(0);
    snd_pump_music_and_disc_read_pal(0);
    FastMemSet(&g_scene_playback_state, 0, 0x1D0);
    FastMemSet(g_cutscene_scratch_d, 0, 0x40);
    FastMemSet(g_big_head_manipulator, 0, 0x40);
    FastMemSet(g_glow_records, 0, 0x40);
    FastMemSet(g_glow_records + 0x40, 0, 0x40);
    FastMemSet(g_pulsing_glow_record_default, 0, 0x40);
    FastMemSet(g_pulsing_glow_record_alt, 0, 0x40);
    entry_ptr = g_startup_anim_slots;
    for (i = 0; i < 7; i++) {
        char *entry = entry_ptr;
        entry_ptr += 0x40;
        FastMemSet(entry, 0, 0x40);
    }
    g_cutscene_camera_scale = 1.0f;
    g_scene_playback_state.selected = index;
    g_cutscene_camera_blend = 0;
    g_scene_playback_state.frame = 0;
    g_scene_playback_state.chunk = 0;
    if (g_current_map_index == LEVEL_YEEDIL)
        buffer_size = g_packet_buffer_size[0] - 0x60000;
    else
        buffer_size = g_packet_buffer_size[0] - 0x40000;
    g_packet_buffer_size[0] = buffer_size;
    g_scene_playback_state.start = g_level_memory.draw_lists[0] + buffer_size;
    g_scene_playback_state.destination = g_level_memory.draw_lists[1] + buffer_size;
    subtitle_clear_state();
    g_black_fade = 1.0f;
    g_current_game_mode = GAME_MODE_CUTSCENE;
    g_white_fade = 0;
    g_mode_fade_scale = 0;
    if ((int)g_hero.moby) {
        stub_empty_8(0x61, 2);
        g_hero.hide_hero = 1;
        stub_empty_3();
    }
    if (g_dialogue_talk_state.moby)
        *(unsigned short *)(g_dialogue_talk_state.moby + 0x34) |= 1;
    if (g_menu_system.scene_moby)
        g_menu_system.scene_moby->flags |= 1;
    g_cutscene_active_flag = 1;
    g_cutscene_letterbox_progress = 52;
    if (g_music_state.read_state) {
        snd_pump_music_and_disc_read_pal(1);
        load_chunk_part_from_disc_pal(0);
    } else
        load_chunk_part_from_disc_pal(0);
    if (g_music_state.read_state)
        snd_pump_music_and_disc_read_pal(1);
    load_relocate_world_object_parts();
    gfx_empty_stub();
    for (moby_ptr = g_moby_pool_end; (unsigned char)moby_ptr[0x20] != 255; moby_ptr += 0x100) {
        if (!((unsigned char)moby_ptr[0x20] & 0x80) && *(short *)(moby_ptr + 0xAA) == 0xCB)
            *(unsigned short *)(moby_ptr + 0x34) |= 0x80;
    }
    g_music_state.queued_secondary_track = g_scene_playback_state.selected;
    g_music_state.queued_volume = 0;
    while (g_music_state.secondary.state != STREAM_READY || g_music_state.secondary.track >= 6000) {
        UpdateSoundVoices_pal();
        sceGsSyncV(0);
    }
    {
        int ticks = 0;

        g_scene_playback_state.wait = -3;
        snd_resume_music_stream();
        load_chunk_part_from_disc_pal(1);
        for (; g_scene_playback_state.wait < ticks; ticks--)
            sceGsSyncV(0);
    }
}

extern ViewParams g_view_params;
extern void (*g_cutscene_end_callback)(int);
extern int g_cutscene_end_callback_arg, g_requested_game_mode;
extern int g_movie_state_flags[];
extern void stub_empty_9(int);
extern void cutscene_run_dialogue_node(void *, void *, int);
extern void music_set_active_track_value(int);
extern void hero_destroy_equipment_pieces(void);

/* Ends the cutscene: restores the frame rate, camera field of view and the
   cutscene mobys, drops the hero and camera back to the ground, clears the
   talk and menu mobys and runs the pending end callback. */
void cutscene_end_pal(void)
{
    char *moby_ptr;
    float hero_ground, scene_ground;
    int i;

    if ((unsigned short)(g_music_state.secondary.state - 6) >= 2)
        g_music_state.secondary.state = STREAM_STOP;
    gfx_select_packet_buffer_setup();
    FadeToBlack(6);
    g_cutscene_active_flag = 0;
    g_cutscene_letterbox_progress = 0;
    g_white_fade = 0;
    g_mode_fade_scale = 0;
    cam_set_transition_frames(PAL_TO_USA_SPEED(6.0f));
    game_reset_frame_counters();
    g_view_params.fov = 0.62f;
    UpdateViewContext();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        CutsceneMoby *scene_moby = g_scene_playback_state.objects[i];
        if (scene_moby) {
            scene_moby->parts->n--;
            scene_moby->parts->slots[scene_moby->parts->n] = 0;
            DeleteMoby(scene_moby);
        }
    }
    for (moby_ptr = g_moby_pool_end; (unsigned char)moby_ptr[0x20] != 255; moby_ptr += 0x100) {
        if (!((unsigned char)moby_ptr[0x20] & 0x80) && *(short *)(moby_ptr + 0xAA) == 0xCB)
            *(unsigned short *)(moby_ptr + 0x34) &= 0xFF7F;
    }
    if ((int)g_hero.moby) {
        stub_empty_9(1);
        hero_ground = coll_probe_ground_height_below((&g_hero.motion), 0, 0.5f);
        if (2.0f < hero_ground) {
            if (math_fabs(g_hero.motion.pos[2] - hero_ground) < 4.5f)
                g_hero.motion.pos[2] = hero_ground;
        }
        g_hero.hide_hero = 0;
        stub_empty_4();
        if (g_scene_playback_state.restore) {
            scene_ground = coll_probe_ground_height_below(g_scene_playback_state.pos, 0, 0.5f);
            if (2.0f < scene_ground && math_fabs(g_scene_playback_state.pos[2] - scene_ground) < 2.0f)
                g_scene_playback_state.pos[2] = scene_ground;
            stub_empty_14(g_scene_playback_state.pos, g_scene_playback_state.rot, 0, 1);
        }
    }
    if (g_dialogue_talk_state.moby)
        *(unsigned short *)(g_dialogue_talk_state.moby + 0x34) &= 0xFFFE;
    if (g_menu_system.scene_moby) {
        g_menu_system.scene_moby->flags &= 0xFFFE;
        g_menu_system.scene_moby = 0;
    }
    if (g_dialogue_talk_state.moby) {
        Moby *moby = g_dialogue_talk_state.moby;
        void *data = g_dialogue_talk_state.data;
        g_dialogue_talk_state.moby = 0;
        g_dialogue_talk_state.data = 0;
        cutscene_run_dialogue_node(moby, data, 1);
    }
    music_set_active_track_value(25);
    if (g_cutscene_end_callback && !g_movie_state_flags[0] && g_requested_game_mode != GAME_MODE_CUTSCENE && g_requested_game_mode != GAME_MODE_MOVIE) {
        g_cutscene_end_callback(g_cutscene_end_callback_arg);
        g_cutscene_end_callback = 0;
        g_cutscene_end_callback_arg = 0;
    }
    hero_destroy_equipment_pieces();
}
