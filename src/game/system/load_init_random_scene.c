#include "common.h"
#include "game/render.h"
#include "game/math.h"
#include "globals/scene_playback_state.h"
#include "structs/level_memory.h"

/* The loading-scene state: the variant drawn at random and a counter. */
typedef struct { char pad[0x64]; int variant; int counter; } SceneState;
extern SceneState g_hero_moby_default;
extern ScenePlaybackState g_scene_playback_state;
/* The scene arena cursor (RAC1 current_vu_chain), read and written as an absolute word. */
extern int g_packet_buffer_size MACRO_ADDR;

/* The loaded level archive and its header, after RAC1 space.c initialize_level_runtime. */
typedef struct { int pad0; int data_offset; char pad[0x48]; int scenes[5]; } SceneHeader;
typedef struct { int offset; int size; } SceneChunk;
extern LevelMemory g_level_memory;
extern unsigned int ref_L00_003646F8_00 __attribute__((sda));
extern unsigned int ref_L00_003646F8_01 __attribute__((sda));
extern char g_big_head_manipulator[] MACRO_ADDR;
extern char g_pulsing_glow_record_default[] MACRO_ADDR;

/* Draws one of four loading-scene variants, clears the scene context, moves the
   scene arena cursor down by 0x60000 and lists the variant's archive chunks (at most
   70, up to the first empty one). The header is read only after the cursor is
   stored: that source order is what gives retail's allocation and schedule. */
/* Sets up a loading scene: picks one of four scenes at random and lists the data chunks it needs. */
void load_init_random_scene(void) {
    SceneHeader *header;
    int data_base;
    SceneChunk *scene_chunk;
    int k;
    int workspace_offset;

    g_hero_moby_default.variant = (rand() >> 16) & 3;
    g_hero_moby_default.counter = 0;
    qcopy(&ref_L00_003646F8_00, &ref_L00_003646F8_01);
    FastMemSet(&g_scene_playback_state, 0, 0x1D0);
    FastMemSet(g_big_head_manipulator, 0, 0x40);
    FastMemSet(g_pulsing_glow_record_default, 0, 0x40);
    workspace_offset = g_packet_buffer_size - 0x60000;
    g_scene_playback_state.start = g_level_memory.draw_lists[0] + workspace_offset;
    g_scene_playback_state.destination = g_level_memory.draw_lists[1] + workspace_offset;
    g_packet_buffer_size = workspace_offset;
    header = g_level_memory.assets;
    data_base = (int)header + header->data_offset;
    scene_chunk = (SceneChunk *)(data_base + header->scenes[g_hero_moby_default.variant]);
    for (k = 0; k < 70 && scene_chunk->size != 0; k++) {
        {
            int chunk_offset = scene_chunk->offset + 0x800;
            g_scene_playback_state.entries[k] = (char *)(data_base + header->scenes[g_hero_moby_default.variant] + chunk_offset);
        }
        scene_chunk++;
    }
    load_select_segment_update_world(0);
}
