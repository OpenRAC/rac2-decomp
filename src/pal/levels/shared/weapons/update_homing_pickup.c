#include "include_asm.h"

#include "common.h"
#include "pvars/homing_pickup.h"
#include "structs/moby.h"
typedef struct { int bolts; int counter; u8 suffix[0x38]; } PlayerStatBlock;
extern PlayerStatBlock g_player_bolts __attribute__((sda));
extern int g_homing_pickup_target __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern unsigned short g_map_flag_word __attribute__((nosda));
extern float fast_vec_dist(void *, void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float FastAddRotations(float, float);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void DeleteMoby(void *);
extern void glow_ring_draw_pulsing_sprites_pal(char *);
extern int subtitle_request_voice_line_pal(int, int);
extern char *GetLocalizedString(int);
extern int level_l00_call_module_handler_with_arg_9_pal(int, int);

/* Flies the object at the cached class-0xFBF moby. On arrival it plays a sound, bumps the
   player-stat counter and deletes itself; until then it keeps turning. */
void UpdateHomingPickup_pal(Moby *object)
{
    HomingPickupVars *state = object->pvars;
    float distance;

    if (g_homing_pickup_target != 0) {
        distance = fast_vec_dist((void *)(g_homing_pickup_target + 0x10), object->position);

        if (g_current_map_index[0] == 0x14) {
            vec_spring_to_target(object->position, (void *)(g_homing_pickup_target + 0x10), state->velocity,
                         0.012800001f, 0.0048f, 1.2800001f);
        } else if (distance < 6e+01f) {
            float *class_data = object->pclass;
            float new_scale = class_data[9] * 0.02222222276031971f * distance;

            object->scale = new_scale;
            {
                float cap = class_data[9] * 0.3f;

                if (new_scale < cap)
                    object->scale = cap;
            }
            vec_spring_to_target(object->position, (void *)(g_homing_pickup_target + 0x10), state->velocity,
                         0.008f, 0.0024f, 0.6f);
        }
        if (distance < 0.5f) {
            if (g_player_bolts.counter == 0) {
                if (g_map_flag_word == 0 && g_current_map_index[0] == 0x19)
                    subtitle_request_voice_line_pal(0xA3B, 0x92);
            } else {
                level_l00_call_module_handler_with_arg_9_pal(GetLocalizedString(0x1282), -1);
            }
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            g_player_bolts.counter = g_player_bolts.counter + 1;
            DeleteMoby(object);
            return;
        }
    }
    glow_ring_draw_pulsing_sprites_pal(object);
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    object->rot[0] = FastAddRotations(object->rot[0], 0.01f);
}
