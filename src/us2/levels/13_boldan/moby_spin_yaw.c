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

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_us2(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_alt_us2(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}
