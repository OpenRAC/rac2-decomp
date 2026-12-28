#include "common.h"
#include "structs/path.h"
#include "globals/view_params.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/ui.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/collision.h"

/* When the sub-object at +0x70 gains its flag word at +0x40, clears the byte at +0x89 and
   fades the block at +0x30 to a half-turn target. */

/* rac1-decomp src/overlays/shared/vendor_00299AF0.c: func_L10_002F6E10 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a50. */

/* rac1-decomp src/overlays/shared/rocket_and_path_camera.c: func_L00_004290C0 */
/* Adapted from Lombyte's project (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a78. */

/* Sets the value at which a bar is full. */
void bar_set_max_l00_jp(UiBar *bar, int max)
{
    bar->max = max;
}
