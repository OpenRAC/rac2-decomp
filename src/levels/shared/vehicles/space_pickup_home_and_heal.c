#include "common.h"
#include "structs/ship_item.h"
#include "pvars/space_pickup_home_and_heal.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/math.h"

extern int g_current_map_index;
extern ShipItem g_ship_items_space[];
extern int g_active_effect_moby __attribute__((sda));

extern void space_pickup_draw_red_glow(char *);

/* Flies the pickup toward the player, shrinking as it nears, and heals the player when it is
   collected. */
void space_pickup_home_and_heal(Moby *object)
{
    SpacePickupHomeAndHealVars *state = object->pvars;
    float scale;

    if (g_active_effect_moby != 0) {
        scale = fast_vec_dist((void *)(g_active_effect_moby + 0x10), object->position);

        if (g_current_map_index == 0x14) {
            vec_spring_to_target(object->position, (void *)(g_active_effect_moby + 0x10), state->velocity,
                         0.008888889104127884f, 0.0033333334140479565f, 1.0666667222976685f);
        } else if (scale < 60.0f) {
            float *p = object->pclass;
            float v = p[9] * 0.02222222276031971f * scale;

            object->scale = v;
            {
                float cap = p[9] * 0.30000001192092896f;

                if (v < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, (void *)(g_active_effect_moby + 0x10), state->velocity,
                         0.0055555556900799274f, 0.0016666667070239782f, 0.5f);
        }
        if (scale < 0.5f) {
            int slot = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
            int add = g_ship_items_space[slot].max_ammo;

            if (math_random_int_below(4) != 0) {
                thrown_object_update(GetLocalizedString(0x1283), -1);
                add = 0x21;
            } else {
                thrown_object_update(GetLocalizedString(0x1284), -1);
            }
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            g_ship_items_space[slot].ammo += add;
            if (g_ship_items_space[slot].max_ammo < g_ship_items_space[slot].ammo)
                g_ship_items_space[slot].ammo = g_ship_items_space[slot].max_ammo;
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    space_pickup_draw_red_glow(object);
}
