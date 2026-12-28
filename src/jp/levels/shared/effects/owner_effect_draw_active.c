#include "common.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/camera.h"
#include "structs/throw_target.h"
#include "game/weapons.h"
#include "structs/pickup_state.h"

extern int g_item_ammo_counts[];
extern void part_reset_effects_jp(int, int, int);
extern int g_level_frame_count_l00[] __attribute__((sda));
extern int g_pickup_sound_last_frame[] __attribute__((sda));

#define RAC2_T_VEC16_FC936841D

#ifndef RAC2_T_VEC16_FC936841D
#endif

/* Checks whether a pickup object has just added to the stock counter of its item kind: plays the
   single or multiple pickup sound, and when the amount exceeds the limit marks the object as
   used up. Returns 1 if the counter grew. */
int pickup_check_stock_increase_jp(Moby *object)
{
    PickupState *state = object->pvars;
    int old_count;
    int delta;
    int sound;
    int result;
    float overflow;

    if (object->state == 2)
        return 0;

    old_count = g_item_ammo_counts[math_return_argument_2_l00(state->item)];
    overflow = weapon_add_ammo(state->item, state->limit);
    if (old_count < g_item_ammo_counts[math_return_argument_2_l00(state->item)]) {
        delta = g_item_ammo_counts[math_return_argument_2_l00(state->item)] - old_count;
        if (delta == 1) {
            sound = (short)(&g_weapon_table_l00[g_item_slot_to_record[math_return_argument_2_l00(state->item)]])->ammo_text_one;
        } else {
            sound = (short)(&g_weapon_table_l00[g_item_slot_to_record[math_return_argument_2_l00(state->item)]])->ammo_text_many;
        }
        part_reset_effects_jp(sound, delta, -1);
        if (overflow < state->limit) {
            int elapsed;

            object->state = 2;
            object->scale *= 1.2f;
            vec_clear_128(state);
            elapsed = g_level_frame_count_l00[0] - g_pickup_sound_last_frame[0];
            state->fade_rate = PER_SEC(8);
            if (subtract_integer_with_clamp(elapsed) >= 11) {
                PlayMobySound(0, 0, object);
                g_pickup_sound_last_frame[0] = g_level_frame_count_l00[0];
            }
        }
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
