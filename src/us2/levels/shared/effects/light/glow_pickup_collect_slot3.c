#include "common.h"
#include "enums/text_id.h"
#include "pvars/space_pickup_c.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/text.h"
#include "game/particles.h"

extern int g_current_map_index;
extern int g_glow_ring_follow_moby __attribute__((sda));

/* Same shape as space_pickup_home_and_reward_a, on its own data slot and with its own tail. */
void glow_pickup_collect_slot3_us2(Moby *object)
{
    SpacePickupCVars *state = object->pvars;
    float scale;

    if (g_glow_ring_follow_moby != 0) {
        scale = fast_vec_dist((void *)(g_glow_ring_follow_moby + 0x10), object->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(object->position, (void *)(g_glow_ring_follow_moby + 0x10), state->velocity,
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
            vec_spring_to_target(object->position, (void *)(g_glow_ring_follow_moby + 0x10), state->velocity,
                         PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
        }
        if (scale < 0.5f) {
            ship_item_add_ammo(3, 10);
            resident_msg_box_init_localized(TEXT_GOT_MINES, 10, -1);
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.04f);
    glow_ring_draw_l05(object);
}
