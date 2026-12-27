#include "common.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/math.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "structs/level_memory.h"

#include "structs/music.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "globals/hero_moby_default.h"
typedef struct {
    Moby *object;
    char pad4[4];
    int field8;
    char padC[20];
    short mode;
    short slot;
    char pad24[6];
    short active;
    char pad2C[64];
    int field6C;
} TransitionContext;
extern HeroMobyDefault g_hero_moby_default;
extern ScenePlaybackState g_scene_playback_state;
extern LevelMemory g_level_memory;
extern char g_big_head_manipulator[] MACRO_ADDR;
extern char g_glow_records[];
extern char g_pulsing_glow_record_default[] MACRO_ADDR;
extern int g_packet_buffer_size;
extern float g_black_fade;
extern int g_white_fade __attribute__((sda));
extern Moby *g_moby_pool_end;
extern void load_parts_set_from_disc(int, int);
extern int sceGsSyncV(int);

/* Starts the scene that plays between two levels, for the given mode (USA v2.00). */
void level_transition_scene_start_us2(int mode)
{
    Moby *p;
    Moby *object;
    int offset;
    int state;
    int music;
    int channel;

    ((TransitionContext *)&g_hero_moby_default)->field6C = 0;
    g_hero_moby_default.mode = mode;
    g_hero_moby_default.unk_008 = 0;
    g_hero_moby_default.frame = -1;
    FastMemSet(&g_scene_playback_state, 0, 0x1D0);
    FastMemSet(&g_big_head_manipulator, 0, 0x40);
    FastMemSet(g_glow_records, 0, 0x40);
    FastMemSet(g_glow_records + 0x40, 0, 0x40);
    FastMemSet(&g_pulsing_glow_record_default, 0, 0x40);
    gfx_select_packet_buffer_setup();

    offset = g_packet_buffer_size - 0x60000;
    g_scene_playback_state.start = g_level_memory.draw_lists[0] + offset;
    g_scene_playback_state.destination = g_level_memory.draw_lists[1] + offset;
    g_black_fade = 1.0f;
    g_packet_buffer_size = offset;
    g_white_fade = 0;
    stub_empty_8(0x61, 2);
    g_hero.hide_hero = 1;
    stub_empty_3();

    object = g_hero_moby_default.object;
    p = g_moby_pool_end;
    object->flags |= 1;
    for (; p->state != 255; p++) {
        if (!(p->state & 0x80) && (p->oclass == MOBY_CLASS_MINE || p->oclass == MOBY_CLASS_DECOY))
            p->flags |= 0x80;
    }

    if (mode == 0) {
        state = g_hero.pack_disabled ? 5 : 2;
        music = g_hero.pack_disabled ? 3 : 1;
        load_parts_set_from_disc(music, 6);
    } else {
        state = g_hero.pack_disabled ? 3 : 0;
        music = g_hero.pack_disabled ? 2 : 0;
        if (!g_hero_moby_default.active)
            state++;
        channel = g_hero_moby_default.active ? 0 : 2;
        load_parts_set_from_disc(music, channel);
    }

    g_music_state.queued_secondary_track = state + 5000;
    g_music_state.queued_volume = 0;
    load_select_segment_update_world(0);
    while (g_music_state.secondary.state != STREAM_READY || g_music_state.secondary.track >= 6000) {
        UpdateSoundVoices();
        sceGsSyncV(0);
    }
    snd_resume_music_stream();
}
