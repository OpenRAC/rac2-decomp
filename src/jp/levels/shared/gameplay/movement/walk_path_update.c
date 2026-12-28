#include "common.h"
#include "structs/space_ship_ammo.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/space_ship.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/math.h"
#include "globals/ship_path_entry.h"
#include "structs/gameplay/walk_path_update.h"
#include "structs/random_path.h"

extern void ui_update_help_box_l00_jp(void);

/* Calls a level helper and always says it worked. */
int level_call_helper_return_true_jp(void) {
    ui_update_help_box_l00_jp();
    return 1;
}
