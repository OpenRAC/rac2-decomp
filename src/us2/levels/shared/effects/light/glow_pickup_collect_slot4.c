#include "common.h"
#include "enums/text_id.h"
#include "pvars/space_pickup_d.h"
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

extern Moby *g_glow_ring_draw_target_moby __attribute__((sda));
extern int g_current_map_index;

/* Turns the object towards the global target and clamps its aim cone; a target within
   half a unit takes the fast path, the rest the slow one (an angle step and an update). */
void glow_pickup_collect_slot4_us2(Moby *object)
{
    SpacePickupDVars *state = object->pvars;
    float distance;

    if (g_glow_ring_draw_target_moby != 0) {
        char *pos = object->position;
        MobyClass *aim;
        float scaled;
        float capped;

        distance = fast_vec_dist(g_glow_ring_draw_target_moby->position, pos);
        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(pos, g_glow_ring_draw_target_moby->position, state->velocity,
                          PER_SEC_SQ(32), 0.0033333333f, PER_SEC(64));
        } else {
            if (distance < 60.0f) {
                aim = object->pclass;
                scaled = aim->scale * PER_SEC_SQ(80) * distance;
                object->scale = scaled;
                capped = aim->scale * 0.3f;
                if (capped > scaled)
                    object->scale = capped;
                vec_spring_to_target(pos, g_glow_ring_draw_target_moby->position, state->velocity,
                              PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
            }
        }
        if (distance < 0.5f) {
            ship_item_add_ammo(4, 1);
            resident_msg_box_init_localized(TEXT_GOT_NUKE_AMMO, 1, -1);
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.04f);
    glow_ring_draw_4_l05(object);
}
