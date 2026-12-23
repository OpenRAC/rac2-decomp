#include "include_asm.h"
#include "names.h"

typedef int s32;

typedef unsigned int u32;

typedef unsigned char u8;

typedef unsigned short u16;

typedef float f32;

/* The level's ripple state, read and written through $gp: a flag byte, the clock float
   the two frame functions share, and the two row indexes the frame walks.  Their
   addresses move with the level's data, so they are named by their role. */
extern s32 g_water_ripple_damp_small_waves __attribute__((sda));
extern f32 g_water_ripple_damping __attribute__((sda));
extern s32 g_water_ripple_current_row __attribute__((sda));
extern s32 g_water_ripple_previous_row __attribute__((sda));

extern void ripple_heights_to_scratchpad(u32 patches, void *count);
extern void water_submit_patches_range(u32 patches, s32 count, s32 a2, void *a3);

/* Walks the level's ripple patches, hands the marked ones to the two helpers and then
   swaps the two row indexes and rewinds the clock.  The flag value and the row stride
   are named so that the compiler keeps them in registers, as the retail does. */
/* Updates every active water ripple patch for this frame and swaps the row buffers. */
void water_update_active_patches(void *patches, s32 count) {
    s32 i = 0;
    s32 prevRow;

    if (count > 0) {
        f32 high = 0.35f;
        s32 one = 1;
        f32 low = 0.00625f;
        u32 stride = 0x5C0;
        u8 *patch = (u8 *)patches;

        while (i < count) {
            if (*(u16 *)(patch + 0x1E) != 0) {
                if (*(u32 *)(patch + 0x48) != 0) {
                    g_water_ripple_damp_small_waves = one;
                    g_water_ripple_damping = high;
                } else {
                    g_water_ripple_damp_small_waves = 0;
                    g_water_ripple_damping = low;
                }
                ripple_heights_to_scratchpad(0x70000000, patch + (g_water_ripple_current_row * stride + 0x50));
                water_submit_patches_range(0x70000000, i, g_water_ripple_previous_row, patches);
            }
            i++;
            patch += 0x1190;
        }
    }
    prevRow = g_water_ripple_current_row;
    g_water_ripple_current_row = g_water_ripple_previous_row;
    g_water_ripple_previous_row = prevRow;
    g_water_ripple_damping = 0.00625f;
    g_water_ripple_damp_small_waves = 0;
}
