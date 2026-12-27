#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/level.h"
#include "structs/ship_item.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"

extern int g_current_map_index;
extern int ui_show_help_short_l00_pal(int, int);
extern ShipItem g_ship_items_alt[];
extern Moby *g_active_effect_moby __attribute__((sda));
extern void pickup_draw_glow_sprites_pal(char *);

/* A pickup that homes on the active effect moby and, once close, adds to its slot's value, shows a
   message and removes itself; otherwise it spins and draws its glow (PAL). */
void pickup_update_homing_pal(Moby *object)
{
    char *state = object->pvars;
    float scale;

    if (g_active_effect_moby != 0) {
        scale = fast_vec_dist((void *)g_active_effect_moby->position, object->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(object->position, g_active_effect_moby->position, state + 0x40,
                         0.012800001f, 0.0048f, 1.2800001f);
        } else if (scale < 60.0f) {
            MobyClass *p = object->pclass;
            float v = p->scale * 0.022222223f * scale;

            object->scale = v;
            {
                float cap = p->scale * 0.3f;

                if (v < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, g_active_effect_moby->position, state + 0x40,
                         0.008f, 0.0024f, 0.6f);
        }
        if (scale < 0.5f) {
            int slot = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
            int add = g_ship_items_alt[slot].max_ammo;

            if (math_random_int_below(4) != 0) {
                ui_show_help_short_l00_pal(GetLocalizedString(TEXT_GOT_PARTIAL_SHIELD), -1);
                add = 0x21;
            } else {
                ui_show_help_short_l00_pal(GetLocalizedString(TEXT_GOT_FULL_SHIELD), -1);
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
    pickup_draw_glow_sprites_pal(object);
}
