#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/hero.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/animation.h"

extern s32 g_current_map_index __attribute__((sda));

extern int g_current_map_index __attribute__((sda));

/* Walks the level's list of mobs like level_update_moby_list_effects_us2; when the game state is 0xD and the
   list's word at +0x30 is 0 or 1 it sets the 0x7C halfword of two of the list's objects. */
/* menu_build_level_rows_l13 is in ../shared/menu_build_level_rows_l13.c; v2.00/PAL also use it in Notak. */

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_us2(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_alt_us2(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}
