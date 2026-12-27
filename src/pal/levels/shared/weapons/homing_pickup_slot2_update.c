#include "common.h"
#include "enums/text_id.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/text.h"

extern int g_current_map_index;
extern void resident_msg_box_init_localized_pal(int, int, int);
extern int g_glow_ring_follow_moby __attribute__((sda));
extern void glow_ring_draw_3_l05_pal(char *);

/* Same shape as space_pickup_home_and_reward_a, on its own data slot and with its own tail. */
/* Flies the pickup toward the player and adds to the second counter slot when it arrives. */
void homing_pickup_slot2_update_pal(Moby *object)
{
    char *state = object->pvars;
    float distance;

    if (g_glow_ring_follow_moby != 0) {
        distance = fast_vec_dist((void *)(g_glow_ring_follow_moby + 0x10), object->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(object->position, (void *)(g_glow_ring_follow_moby + 0x10), state + 0x40,
                         0.012800001f, 0.0048f, 1.2800001f);
        } else if (distance < 60.0f) {
            MobyClass *class_data = object->pclass;
            float new_scale = class_data->scale * 0.022222223f * distance;

            object->scale = new_scale;
            {
                float cap = class_data->scale * 0.3f;

                if (new_scale < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, (void *)(g_glow_ring_follow_moby + 0x10), state + 0x40,
                         0.008f, 0.0024f, 0.6f);
        }
        if (distance < 0.5f) {
            ship_item_add_ammo(2, 10);
            resident_msg_box_init_localized_pal(TEXT_GOT_TORPEDO_AMMO, 10, -1);
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.04f);
    glow_ring_draw_3_l05_pal(object);
}
