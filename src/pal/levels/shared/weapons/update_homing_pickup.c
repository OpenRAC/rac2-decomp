#include "common.h"
#include "enums/text_id_pal.h"
#include "moby_classes.h"
#include "pal_units.h"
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
extern void glow_ring_draw_pulsing_sprites_pal(char *);
extern int subtitle_request_voice_line_pal(int, int);
extern int ui_show_help_short_l00_pal(int, int);

/* Flies the object at the cached class-0xFBF moby. On arrival it plays a sound, bumps the
   player-stat counter and deletes itself; until then it keeps turning. */
void UpdateHomingPickup_pal(Moby *object)
{
    HomingPickupVars *state = object->pvars;
    float distance;

    if (g_homing_pickup_target != 0) {
        distance = fast_vec_dist((void *)g_homing_pickup_target->position, object->position);

        if (g_current_map_index[0] == LEVEL_YEEDIL) {
            vec_spring_to_target(object->position, g_homing_pickup_target->position, state->velocity,
                         PAL_ACCEL(PER_SEC_SQ(32)), PAL_ACCEL(0.0033333334f), PAL_SPEED(PER_SEC(64)));
        } else if (distance < 60.0f) {
            MobyClass *class_data = object->pclass;
            float new_scale = class_data->scale * PER_SEC_SQ(80) * distance;

            object->scale = new_scale;
            {
                float min_scale = class_data->scale * 0.3f;

                if (new_scale < min_scale)
                    object->scale = min_scale;
            }
            vec_spring_to_target(object->position, g_homing_pickup_target->position, state->velocity,
                         PAL_ACCEL(PER_SEC_SQ(20)), PAL_ACCEL(PER_SEC_SQ(6)), PAL_SPEED(0.5f));
        }
        if (distance < 0.5f) {
            if (g_player_bolts.counter == 0) {
                if (g_map_flag_word == 0 && g_current_map_index[0] == LEVEL_WUPASH_NEBULA)
                    subtitle_request_voice_line_pal(0xA3B, 0x92);
            } else {
                ui_show_help_short_l00_pal(GetLocalizedString(TEXT_GOT_RARITANIUM), -1);
            }
            snd_play_from_class_bank(0xC, 0, object, MOBY_CLASS_EQUIPMENT_HOLDER);
            g_player_bolts.counter = g_player_bolts.counter + 1;
            DeleteMoby(object);
            return;
        }
    }
    glow_ring_draw_pulsing_sprites_pal(object);
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    object->rot[0] = FastAddRotations(object->rot[0], 0.01f);
}
