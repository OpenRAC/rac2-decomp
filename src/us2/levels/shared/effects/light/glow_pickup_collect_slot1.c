#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"

extern int g_current_map_index;
extern void slot_add_value_clamped(int, int);
extern Moby *g_glow_ring_target_moby __attribute__((sda));
extern void glow_l05_ring_draw_3(char *);

/* Flies the pickup toward the player; on arrival adds 10 to value slot 1 and plays a sound. */
void glow_pickup_collect_slot1_us2(Moby *object)
{
    char *state = object->pvars;
    float scale;

    if (g_glow_ring_target_moby != 0) {
        scale = fast_vec_dist((void *)g_glow_ring_target_moby->position, object->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(object->position, g_glow_ring_target_moby->position, state + 0x40,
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
            vec_spring_to_target(object->position, g_glow_ring_target_moby->position, state + 0x40,
                         PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
        }
        if (scale < 0.5f) {
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            slot_add_value_clamped(1, 10);
            resident_msg_box_init_localized(0x1286, 10, -1);
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.04f);
    glow_l05_ring_draw_3(object);
}
