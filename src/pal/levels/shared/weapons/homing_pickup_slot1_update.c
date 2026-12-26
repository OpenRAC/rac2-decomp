#include "common.h"
#include "structs/moby.h"

extern int g_current_map_index;
extern float fast_vec_dist(void *, void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float FastAddRotations(float, float);
extern void slot_add_value_clamped(int, int);
extern void resident_msg_box_init_localized_pal(int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void DeleteMoby(void *);
extern int g_glow_ring_target_moby __attribute__((sda));
extern void glow_ring_draw_pulsing_sprites_2_pal(char *);

/* Flies the pickup toward the player and adds to the first counter slot when it arrives. */
void homing_pickup_slot1_update_pal(Moby *object)
{
    char *state = object->pvars;
    float distance;

    if (g_glow_ring_target_moby != 0) {
        distance = fast_vec_dist((void *)(g_glow_ring_target_moby + 0x10), object->position);

        if (g_current_map_index == 0x14) {
            vec_spring_to_target(object->position, (void *)(g_glow_ring_target_moby + 0x10), state + 0x40,
                         0.012800001f, 0.0048f, 1.2800001f);
            goto check_scale;
        }
        if (distance < 6e+01f) {
            float *class_data = object->pclass;
            float new_scale = class_data[9] * 0.02222222276031971f * distance;

            object->scale = new_scale;
            {
                float cap = class_data[9] * 0.3f;

                if (new_scale < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, (void *)(g_glow_ring_target_moby + 0x10), state + 0x40,
                         0.008f, 0.0024f, 0.6f);
        }
    check_scale:
        if (distance < 0.5f) {
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            slot_add_value_clamped(1, 10);
            resident_msg_box_init_localized_pal(0x1286, 10, -1);
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.04f);
    glow_ring_draw_pulsing_sprites_2_pal(object);
}
