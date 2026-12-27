#include "common.h"
#include "enums/text_id.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/text.h"

/* glow_ring_update_l05_pal, the PAL copy of space_pickup_home_and_reward_c: the same C, where template sibling homing_pickup_slot2_update_pal; rename-macro resident_msg_box_init_localized becomes resident_msg_box_init_localized_pal; rename-macro glow_ring_draw_l05 becomes glow_ring_draw_l05_pal; rename glow_ring_draw_3_l05_pal becomes glow_ring_draw_l05_pal; rename g_glow_ring_follow_moby becomes D_PAL_001B1510. */
extern int g_current_map_index;
extern void resident_msg_box_init_localized_pal(int, int, int);
extern int g_target_object __attribute__((sda));
extern void glow_ring_draw_l05_pal(char *);

/* Same shape as space_pickup_home_and_reward_a, on its own data slot and with its own tail. */
/* Pulls an L05 ring towards the target, collects it when it gets within half a unit, and otherwise spins it and draws the glow. */
void glow_ring_update_l05_pal(Moby *object)
{
    char *state = object->pvars;
    float scale;

    if (g_target_object != 0) {
        scale = fast_vec_dist((void *)(g_target_object + 0x10), object->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(object->position, (void *)(g_target_object + 0x10), state + 0x40,
                         0.012800001f, 0.0048f, 1.2800001f);
        } else if (scale < 60.0f) {
            MobyClass *params = object->pclass;
            float value = params->scale * 0.022222223f * scale;

            object->scale = value;
            {
                float cap = params->scale * 0.3f;

                if (value < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, (void *)(g_target_object + 0x10), state + 0x40,
                         0.008f, 0.0024f, 0.6f);
        }
        if (scale < 0.5f) {
            ship_item_add_ammo(3, 10);
            resident_msg_box_init_localized_pal(TEXT_GOT_MINES, 10, -1);
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.04f);
    glow_ring_draw_l05_pal(object);
}
