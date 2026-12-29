#include "common.h"
#include "enums/text_id_us2.h"
#include "pvars/space_pickup_home_and_heal.h"
#include "units.h"
#include "enums/level.h"
#include "structs/ship_item.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/vehicles.h"

extern int g_current_map_index;
extern int ui_show_help_short_l00_us2(int, int);
extern ShipItem g_ship_items_alt[];
extern Moby *g_active_effect_moby __attribute__((sda));

/* Flies the pickup toward the player; on arrival shows a random message and adds to a value slot, clamped to its limit (v2.00 version). */
void space_pickup_home_and_heal_us2(Moby *object)
{
    SpacePickupHomeAndHealVars *state = object->pvars;
    float scale;

    if (g_active_effect_moby != 0) {
        scale = fast_vec_dist((void *)g_active_effect_moby->position, object->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(object->position, g_active_effect_moby->position, state->velocity,
                         PER_SEC_SQ(32), 0.0033333334f, PER_SEC(64));
        } else if (scale < 60.0f) {
            MobyClass *class_data = object->pclass;
            float scaled = class_data->scale * PER_SEC_SQ(80) * scale;

            object->scale = scaled;
            {
                float cap = class_data->scale * 0.3f;

                if (scaled < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, g_active_effect_moby->position, state->velocity,
                         PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
        }
        if (scale < 0.5f) {
            int slot = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
            int add = g_ship_items_alt[slot].max_ammo;

            if (math_random_int_below(4) != 0) {
                ui_show_help_short_l00_us2(GetLocalizedString(TEXT_GOT_PARTIAL_SHIELD), -1);
                add = 0x21;
            } else {
                ui_show_help_short_l00_us2(GetLocalizedString(TEXT_GOT_FULL_SHIELD), -1);
            }
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            g_ship_items_alt[slot].ammo += add;
            if (g_ship_items_alt[slot].max_ammo < g_ship_items_alt[slot].ammo)
                g_ship_items_alt[slot].ammo = g_ship_items_alt[slot].max_ammo;
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    space_pickup_draw_red_glow(object);
}
