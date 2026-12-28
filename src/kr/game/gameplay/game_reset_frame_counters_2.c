#include "common.h"
#include "enums/level.h"
#include "globals/request_queue.h"
#include "structs/hero.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "structs/voice.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/math.h"
#include "game/moby.h"
#include "globals/hero_moby_default.h"
#include "globals/view_params.h"
#include "globals/player_bolts.h"
#include "globals/shop_close_table.h"
#include "globals/shop_preview_data.h"
#include "structs/disc_table.h"
#include "structs/vendor.h"
#include "structs/camera.h"
#include "structs/vector.h"

/* Applies the current cutscene camera key and returns its flag byte. */
#include "game/movie.h"
#include "globals/scene_playback_state.h"
#include "structs/cutscene_camera.h"

#undef TOC_002F5D40

extern void UpdateShopMenuInput_kr(void);

/* Runs the shop menu input handler. */
void shop_run_menu_input_kr(void)
{
    UpdateShopMenuInput_kr();
}
