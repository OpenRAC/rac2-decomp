/* level_transition_scene_start_pal, the PAL copy of level_transition_scene_start: the same C, where rename stub_empty_8 becomes func_PAL_0026F5B8; rename stub_empty_3 becomes stub_empty_4; rename load_parts_set_from_disc becomes load_parts_set_from_disc_pal; rename UpdateSoundVoices becomes UpdateSoundVoices_pal; lit 6 becomes 5. */
#include "common.h"
#include "moby_classes.h"
#include "structs/music.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/render.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/scene_playback_state.h"
#include "globals/loader_memory.h"
#include "globals/hero_moby_default.h"

/* Measured partial layouts for the transition's objects and shared contexts. */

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
extern LoaderMemory g_loader_memory;
extern char g_cutscene_scratch_a[] MACRO_ADDR;
extern char g_cutscene_scratch_state[];
extern char g_cutscene_scratch_b[] MACRO_ADDR;
extern int g_packet_buffer_size;
extern float g_screen_fade;
extern int g_screen_flash_alpha __attribute__((sda));
extern Moby *g_moby_pool_end;

extern void load_parts_set_from_disc_pal(int, int);
extern int UpdateSoundVoices_pal(void);
/* The callee ignores a0; retain the caller's explicit zero argument. */
extern int sceGsSyncV(int);

/* Sets up the scene for a screen transition: clears work areas, hides some objects, chooses the music and starting state, then waits until the scene is ready (PAL). */
void level_transition_scene_start_pal(int mode)
{
    Moby *pool_moby;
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
    FastMemSet(&g_cutscene_scratch_a, 0, 0x40);
    FastMemSet(g_cutscene_scratch_state, 0, 0x40);
    FastMemSet(g_cutscene_scratch_state + 0x40, 0, 0x40);
    FastMemSet(&g_cutscene_scratch_b, 0, 0x40);
    gfx_select_packet_buffer_setup();

    offset = g_packet_buffer_size - 0x60000;
    g_scene_playback_state.start = g_loader_memory.start + offset;
    g_scene_playback_state.destination = g_loader_memory.end + offset;
    g_screen_fade = 1.0f;
    g_packet_buffer_size = offset;
    g_screen_flash_alpha = 0;
    stub_empty_8(0x61, 2);
    g_hero.hide_hero = 1;
    stub_empty_3();

    object = g_hero_moby_default.object;
    pool_moby = g_moby_pool_end;
    object->flags |= 1;
    for (; pool_moby->state != 255; pool_moby++) {
        if (!(pool_moby->state & 0x80) && (pool_moby->oclass == 0x4A || pool_moby->oclass == MOBY_CLASS_DECOY))
            pool_moby->flags |= 0x80;
    }

    if (mode == 0) {
        state = g_hero.pack_disabled ? 5 : 2;
        music = g_hero.pack_disabled ? 3 : 1;
        load_parts_set_from_disc_pal(music, 5);
    } else {
        state = g_hero.pack_disabled ? 3 : 0;
        music = g_hero.pack_disabled ? 2 : 0;
        if (!g_hero_moby_default.active)
            state++;
        channel = g_hero_moby_default.active ? 0 : 2;
        load_parts_set_from_disc_pal(music, channel);
    }

    g_music_state.queued_secondary_track = state + 5000;
    g_music_state.queued_volume = 0;
    load_select_segment_update_world(0);
    while (g_music_state.secondary.state != STREAM_READY || g_music_state.secondary.track >= 6000) {
        UpdateSoundVoices_pal();
        sceGsSyncV(0);
    }
    snd_resume_music_stream();
}
