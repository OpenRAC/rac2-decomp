#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/collision.h"
#include "structs/particle.h"
#include "pvars/feltzin_projectile.h"
#include "pvars/space_pickup_c.h"
#include "pvars/space_pickup_d.h"
#include "pvars/projectile4482.h"
#include "pvars/space_pickup_home_and_reward_a.h"
#include "pvars/space_pickup_home_and_reward_b.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/text.h"
#include "game/weapons.h"

extern void msg_box_show_text_id_jp(int first, int second, int third);

extern Moby *g_glow_effect_target_moby __attribute__((sda));

extern Moby *g_glow_ring_draw_target_moby __attribute__((sda));

extern int g_current_map_index;

/* Flies the pickup toward the player and gives a reward when it arrives. */
void space_pickup_home_and_reward_a_jp(Moby *moby)
{
    SpacePickupHomeAndRewardAVars *pvars = moby->pvars;
    float distance;

    if (g_glow_effect_target_moby != 0) {
        distance = fast_vec_dist(g_glow_effect_target_moby->position, moby->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(moby->position, g_glow_effect_target_moby->position, pvars->velocity,
                         PER_SEC_SQ(32), 0.0033333334f, PER_SEC(64));
        } else if (distance < 60.0f) {
            MobyClass *class_data = moby->pclass;
            float size = class_data->scale * PER_SEC_SQ(80) * distance;

            moby->scale = size;
            {
                float min_size = class_data->scale * 0.3f;

                if (size < min_size)
                    moby->scale = min_size;
            }
            vec_spring_to_target(moby->position, g_glow_effect_target_moby->position, pvars->velocity,
                         PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
        }
        if (distance < 0.5f) {
            ship_item_add_ammo(2, 10);
            msg_box_show_text_id_jp(TEXT_GOT_TORPEDO_AMMO, 10, -1);
            snd_play_from_class_bank(0xC, 0, moby, 0xFBF);
            DeleteMoby(moby);
            return;
        }
    }
    moby->rot[2] = FastAddRotations(moby->rot[2], 0.04f);
    glow_ring_draw_sprites(moby);
}

extern int g_glow_ring_follow_moby __attribute__((sda));

extern Moby *g_glow_ring_target_moby __attribute__((sda));

/* Flies the pickup toward the player and gives a reward when it arrives. */
void space_pickup_home_and_reward_b_jp(Moby *moby)
{
    SpacePickupHomeAndRewardBVars *pvars = moby->pvars;
    float distance;

    if (g_glow_ring_target_moby != 0) {
        distance = fast_vec_dist(g_glow_ring_target_moby->position, moby->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(moby->position, g_glow_ring_target_moby->position, pvars->velocity,
                         PER_SEC_SQ(32), 0.0033333334f, PER_SEC(64));
        } else if (distance < 60.0f) {
            MobyClass *class_data = moby->pclass;
            float size = class_data->scale * PER_SEC_SQ(80) * distance;

            moby->scale = size;
            {
                float min_size = class_data->scale * 0.3f;

                if (size < min_size)
                    moby->scale = min_size;
            }
            vec_spring_to_target(moby->position, g_glow_ring_target_moby->position, pvars->velocity,
                         PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
        }
        if (distance < 0.5f) {
            snd_play_from_class_bank(0xC, 0, moby, 0xFBF);
            ship_item_add_ammo(1, 10);
            msg_box_show_text_id_jp(TEXT_GOT_SHIP_MISSILE_AMMO, 10, -1);
            DeleteMoby(moby);
            return;
        }
    }
    moby->rot[2] = FastAddRotations(moby->rot[2], 0.04f);
    glow_ring_draw_3_l05(moby);
}

/* Same shape as space_pickup_home_and_reward_a_jp, on its own data slot and with its own tail. */
/* Flies the pickup toward the player and gives a reward when it arrives. */
void space_pickup_home_and_reward_c_jp(Moby *moby)
{
    SpacePickupCVars *pvars = moby->pvars;
    float distance;

    if (g_glow_ring_follow_moby != 0) {
        distance = fast_vec_dist((void *)(g_glow_ring_follow_moby + 0x10), moby->position);

        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(moby->position, (void *)(g_glow_ring_follow_moby + 0x10), pvars->velocity,
                         PER_SEC_SQ(32), 0.0033333334f, PER_SEC(64));
        } else if (distance < 60.0f) {
            MobyClass *class_data = moby->pclass;
            float size = class_data->scale * PER_SEC_SQ(80) * distance;

            moby->scale = size;
            {
                float min_size = class_data->scale * 0.3f;

                if (size < min_size)
                    moby->scale = min_size;
            }
            vec_spring_to_target(moby->position, (void *)(g_glow_ring_follow_moby + 0x10), pvars->velocity,
                         PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
        }
        if (distance < 0.5f) {
            ship_item_add_ammo(3, 10);
            msg_box_show_text_id_jp(TEXT_GOT_MINES, 10, -1);
            snd_play_from_class_bank(0xC, 0, moby, 0xFBF);
            DeleteMoby(moby);
            return;
        }
    }
    moby->rot[2] = FastAddRotations(moby->rot[2], 0.04f);
    glow_ring_draw_l05(moby);
}

/* Turns the object towards the global target and clamps its aim cone; a target within
   half a unit takes the fast path, the rest the slow one (an angle step and an update). */
/* Flies the pickup toward the player and gives a reward when it arrives. */
void space_pickup_home_and_reward_d_jp(Moby *moby)
{
    SpacePickupDVars *pvars = moby->pvars;
    float distance;

    if (g_glow_ring_draw_target_moby != 0) {
        char *position = moby->position;
        MobyClass *class_data;
        float size;
        float min_size;

        distance = fast_vec_dist(g_glow_ring_draw_target_moby->position, position);
        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(position, g_glow_ring_draw_target_moby->position, pvars->velocity,
                          PER_SEC_SQ(32), 0.0033333333f, PER_SEC(64));
        } else {
            if (distance < 60.0f) {
                class_data = moby->pclass;
                size = class_data->scale * PER_SEC_SQ(80) * distance;
                moby->scale = size;
                min_size = class_data->scale * 0.3f;
                if (min_size > size)
                    moby->scale = min_size;
                vec_spring_to_target(position, g_glow_ring_draw_target_moby->position, pvars->velocity,
                              PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
            }
        }
        if (distance < 0.5f) {
            ship_item_add_ammo(4, 1);
            msg_box_show_text_id_jp(TEXT_GOT_NUKE_AMMO, 1, -1);
            snd_play_from_class_bank(0xC, 0, moby, 0xFBF);
            DeleteMoby(moby);
            return;
        }
    }
    moby->rot[2] = FastAddRotations(moby->rot[2], 0.04f);
    glow_ring_draw_4_l05(moby);
}

/* End of a shot's flight: the optional burst, then the object is removed. */
static __inline__ void ShotEndFlight(Moby *object, Projectile4482Vars *state)
{
    if (state->has_trail) {
        if (state->is_large)
            part_spawn_shockwave_burst(object->position, 0, 50, 30, 30, 30, 40, 1, 1, 1, 1, 2.0f);
        space_explosion_allocate_slot(object->position, 0, 0);
    }
    DeleteMoby(object);
}
