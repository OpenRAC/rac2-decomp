#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BeamSlotsDrawVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} BeamSlotsDrawVars;

extern float g_beam_phases[] __attribute__((sda));
extern int g_beam_slot_key[] __attribute__((sda));
extern int g_beam_slot_state[] __attribute__((sda));
extern char g_slot_pane_points[];
extern void DrawGlowBillboardPair(int, int);
extern void DrawRibbonStrips(int, int, void *, int, int, int, int);

/* The spawner's per-frame draw callback: each live slot past state 1 scrolls its phase
   (wrapping at -8) and has its two 0x140-byte strips drawn. */
void beam_slots_draw_pal(Moby *spawner) {
    char *vars = spawner->pvars;
    int i;

    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    for (i = 0; i < 3; i++) {
        float *phase = &g_beam_phases[i];
        int first_strip, second_strip, x, y;
        char *strip2;

        if (!g_beam_slot_key[i] || g_beam_slot_state[i] < 2) continue;
        first_strip = i * 2;
        second_strip = first_strip + 1;
        if (level_is_resident_flag_clear()) {
            *phase -= 0.24000001f;
            if (*phase <= -8.0f) *phase += 8.0f;
        }
        strip2 = g_slot_pane_points + second_strip * 0x140;
        DrawGlowBillboardPair(g_beam_slot_key[i], i);
        y = *(int *)(vars + 4) + 63;
        x = *(int *)vars + 63;
        DrawRibbonStrips(y, x, g_slot_pane_points + first_strip * 0x140, 128, 64, i, -1);
        DrawRibbonStrips(y, x, strip2, 48, 16, i, math_random_int_range(1, 20));
    }
    gfx_append_vectors_to_packet(2, 0x47, 0x5340B, 0x42, 0x8000000044ULL);
}
