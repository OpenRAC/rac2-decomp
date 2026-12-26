#include "common.h"
#include "structs/moby.h"

/* func_PAL_L05_0042C044, the PAL copy of func_L05_00426658: the same C, where template sibling func_PAL_L05_0042BA94; rename-macro func_0029CC50 becomes func_PAL_0029D5E8; rename-macro func_L05_004268E8 becomes func_PAL_L05_0042C2E8; rename func_PAL_L05_0042BD38 becomes func_PAL_L05_0042C2E8; rename D_L05_001B1500 becomes D_PAL_001B1510. */
extern int g_current_map_index;
extern float fast_vec_dist(void *, void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float FastAddRotations(float, float);
extern void slot_add_value_clamped(int, int);
extern void resident_msg_box_init_localized_pal(int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void DeleteMoby(void *);
extern int g_target_object __attribute__((sda));
extern void glow_l05_ring_draw_pal(char *);

/* Same shape as func_L05_004260B8, on its own data slot and with its own tail. */
/* Pulls an L05 ring towards the target, collects it when it gets within half a unit, and otherwise spins it and draws the glow. */
void glow_l05_ring_update_pal(Moby *object)
{
    char *state = object->pvars;
    float scale;

    if (g_target_object != 0) {
        scale = fast_vec_dist((void *)(g_target_object + 0x10), object->position);

        if (g_current_map_index == 0x14) {
            vec_spring_to_target(object->position, (void *)(g_target_object + 0x10), state + 0x40,
                         0.012800001f, 0.0048f, 1.2800001f);
            goto check_scale;
        }
        if (scale < 60.0f) {
            float *params = object->pclass;
            float value = params[9] * 0.02222222276031971f * scale;

            object->scale = value;
            {
                float cap = params[9] * 0.30000001192092896f;

                if (value < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, (void *)(g_target_object + 0x10), state + 0x40,
                         0.008f, 0.0024f, 0.6f);
        }
check_scale:
        if (scale < 0.5f) {
            slot_add_value_clamped(3, 10);
            resident_msg_box_init_localized_pal(0x1287, 10, -1);
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.04f);
    glow_l05_ring_draw_pal(object);
}
