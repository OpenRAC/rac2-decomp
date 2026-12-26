#include "common.h"
#include "pvars/space_pickup_home_and_heal.h"
#include "structs/moby.h"

extern int g_current_map_index;
extern float fast_vec_dist(void *, void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float FastAddRotations(float, float);
extern int func_L05_0037AAC8(int);
extern int math_random_int_below(int);
extern int func_0030CBA8(int);
extern void thrown_object_update(int, int);
typedef struct L05Slot40 {
    int state;
    int next;
    int pad08[2];
    int limit;
    int value;
    int pad18[4];
} L05Slot40;
extern L05Slot40 g_slot_value_table[];
extern void resident_msg_box_init_localized(int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void DeleteMoby(void *);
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
            vec_spring_to_target(object->position, (void *)(g_active_effect_moby + 0x10), state->unk_40,
                         0.008888889104127884f, 0.0033333334140479565f, 1.0666667222976685f);
            goto check_scale;
        }
        if (scale < 60.0f) {
            float *p = object->pclass;
            float v = p[9] * 0.02222222276031971f * scale;

            object->scale = v;
            {
                float cap = p[9] * 0.30000001192092896f;

                if (v < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, (void *)(g_active_effect_moby + 0x10), state->unk_40,
                         0.0055555556900799274f, 0.0016666667070239782f, 0.5f);
        }
    check_scale:
        if (scale < 0.5f) {
            int slot = func_L05_0037AAC8(6);
            int add = g_slot_value_table[slot].limit;

            if (math_random_int_below(4) != 0) {
                thrown_object_update(func_0030CBA8(0x1283), -1);
                add = 0x21;
            } else {
                thrown_object_update(func_0030CBA8(0x1284), -1);
            }
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            g_slot_value_table[slot].value += add;
            if (g_slot_value_table[slot].limit < g_slot_value_table[slot].value)
                g_slot_value_table[slot].value = g_slot_value_table[slot].limit;
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    space_pickup_draw_red_glow(object);
}

