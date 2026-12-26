#include "common.h"
#include "game/render.h"

extern s32 g_beam_slot_state[] MACRO_ADDR;
extern s32 g_beam_start_light_ids[] MACRO_ADDR;
extern s32 g_beam_end_light_ids[] MACRO_ADDR;
extern s32 g_beam_slot_key[] MACRO_ADDR;

/* beam_slot_state */
enum BeamState {
    BEAM_FREE = 0,
    BEAM_TAKEN = 1, /* has no place yet */
    BEAM_PLACED = 2, /* the next update lays out its strands */
    BEAM_RUNS = 3,
    BEAM_STALE = 4 /* drawn, and not placed again since */
};

/* clears slot a0's two state words and releases its two handles (-1 = none) */
/* rac1-decomp src/overlays/shared/follow_camera.c: release_beam_slot() */
void beam_slot_release(int i) {
    int light;
    light = g_beam_start_light_ids[i];
    g_beam_slot_state[i] = BEAM_FREE;
    g_beam_slot_key[i] = 0;
    if (light != -1) {
        gfx_free_point_light(light);
        g_beam_start_light_ids[i] = -1;
    }
    if (g_beam_end_light_ids[i] != -1) {
        gfx_free_point_light(g_beam_end_light_ids[i]);
        g_beam_end_light_ids[i] = -1;
    }
}
