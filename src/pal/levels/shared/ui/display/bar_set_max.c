#include "common.h"
#include "structs/ui_pal.h"

/* rac1-decomp src/overlays/shared/vendor_00299AF0.c: func_L10_002F6E10 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a50. */
/* rac1-decomp src/overlays/shared/rocket_and_path_camera.c: func_L00_004290C0 */
/* Adapted from Lombyte's project (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a78. */
/* rac1-decomp src/overlays/shared/music_box_voices.c: func_L00_0042B038 */

/* Sets the value at which a bar is full. */
void bar_set_max_l00_pal(UiBar *bar, int max)
{
    bar->max = max;
}
