#include "common.h"
#include "units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/math.h"
#include "enums/level.h"
#include "globals/player_bolts.h"

#include "pvars/homing_pickup.h"
#include "structs/moby.h"
extern PlayerBolts g_player_bolts __attribute__((sda));
extern Moby *g_homing_pickup_target __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern unsigned short g_map_flag_word __attribute__((nosda));
extern void glow_l05_ring_draw_2(char *);
extern int subtitle_request_voice_line_us2(int, int);
extern int level_l00_call_module_handler_with_arg_9_us2(int, int);

/* Flies the object at the cached class-0xFBF moby. On arrival it plays a sound, bumps the
   player-stat counter and deletes itself; until then it keeps turning. */
void UpdateHomingPickup_us2(Moby *object)
{
    HomingPickupVars *state = object->pvars;
    float scale;

    if (g_homing_pickup_target != 0) {
        scale = fast_vec_dist((void *)g_homing_pickup_target->position, object->position);

        if (g_current_map_index[0] == LEVEL_YEEDIL) {
            vec_spring_to_target(object->position, g_homing_pickup_target->position, state->velocity,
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
            vec_spring_to_target(object->position, g_homing_pickup_target->position, state->velocity,
                         PER_SEC_SQ(20), PER_SEC_SQ(6), 0.5f);
        }
        if (scale < 0.5f) {
            if (g_player_bolts.counter == 0) {
                if (g_map_flag_word == 0 && g_current_map_index[0] == LEVEL_WUPASH_NEBULA)
                    subtitle_request_voice_line_us2(0xA3B, 0x92);
            } else {
                level_l00_call_module_handler_with_arg_9_us2(GetLocalizedString(0x1282), -1);
            }
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            g_player_bolts.counter = g_player_bolts.counter + 1;
            DeleteMoby(object);
            return;
        }
    }
    glow_l05_ring_draw_2(object);
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    object->rot[0] = FastAddRotations(object->rot[0], 0.01f);
}
