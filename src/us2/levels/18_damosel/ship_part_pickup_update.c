#include "common.h"
#include "enums/text_id_us2.h"
#include "enums/progress_flag.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
/* ship_part_pickup_update_us2, the USA v2.00 copy of ship_part_pickup_update: the same C, where rename msg_box_show_short_text_id becomes msg_box_show_short_text_id_us2; rename subtitle_request_voice_line becomes subtitle_request_voice_line_us2. */
#include "pvars/ship_part_pickup.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

extern u8 g_game_flag_table[];
/* Read as g_item_owned_flags[0x37] (0x001A7B2F): an sda incomplete array with a nonzero
 * index gives retail's unsplit `lui; lbu` pair, kept out of the delay slot. */
extern u8 g_item_owned_flags[] __attribute__((sda));
extern Moby *g_moby_pool_start_l18;
extern void msg_box_show_short_text_id_us2(int, int);
extern int subtitle_request_voice_line_us2(int, int);
extern void *part_spawn_ground_effect(void *, int, int, int, int, void *, float, float, float, int);

/* State 0: unless already collected, spin and emit two particle pairs per frame;
 * within 1.5 units of g_hero.motion.pos, set the collected flag and signal the linked
 * moby (or delete itself). Otherwise, once the linked moby is in state 0xFE/0xFD
 * (or there is none), wait 41 frames, make the two closing calls and delete itself. */
void ship_part_pickup_update_us2(Moby *obj) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    ShipPartPickupVars *state = obj->pvars;
    int i, sign, n;
    float size, angle, pitch;
    if (obj->state == 0) {
        if (g_game_flag_table[PROGRESS_TRAIN_RAILS_RIDDEN] || g_item_owned_flags[ITEM_HYPNOMATIC]) {
            DeleteMoby(obj);
        } else {
            obj->rot[2] = FastAddRotations(obj->rot[2], DEG(5));
            for (i = 0; i < 2; i++) {
                size = math_random_float_range(2.0f, 5.0f);
                sign = math_random_int_below(2);
                if (!sign) sign--;
                angle = math_random_angle();
                pitch = math_random_float_range(DEG(20), DEG(88));
                vec_build_spherical_offset(velocity, math_random_float_range(0.05f, 0.1f), angle, pitch);
                qcopy(point, obj->position);
                point[0] += math_random_signed_float_range(0.0f, 0.15f);
                point[1] += math_random_signed_float_range(0.0f, 0.15f);
                point[2] += math_random_signed_float_range(0.0f, 0.15f);
                part_spawn_ground_effect(point, 3, 0x208020ff, 0, sign, velocity, size * 0.1f, size, 0.006f, 0);
                part_spawn_ground_effect(point, 3, 0x20ffffff, 1, -sign, velocity, size * 0.03f, size * 0.3f, 0.006f, 0);
            }
            if (vec_distance_xy(obj->position, g_hero.motion.pos) < 1.5f) {
                g_game_flag_table[PROGRESS_TRAIN_RAILS_RIDDEN] = 1;
                if (state->guard_index != -1) {
                    g_moby_pool_start_l18[state->guard_index].command = 1;
                    obj->in_view = 0;
                    obj->flags |= MOBY_HIDDEN;
                    moby_set_state(obj, 1, -1);
                } else {
                    DeleteMoby(obj);
                }
            }
        }
    } else if (state->guard_index == -1 || g_moby_pool_start_l18[state->guard_index].state == 0xfe ||
               g_moby_pool_start_l18[state->guard_index].state == 0xfd) {
        u32 timer = obj->state_time;
        u32 old = timer++;
        obj->state_time = timer;
        if (old > 40) {
            msg_box_show_short_text_id_us2(TEXT_YOU_GOT_A_HYPNOMATIC_PART_1293, 120);
            n = g_game_flag_table[PROGRESS_TRAIN_RAILS_RIDDEN] ? 1 : 2;
            if (g_game_flag_table[PROGRESS_MOONSTONES_TRADED]) n--;
            if (n > 0) subtitle_request_voice_line_us2(0xa0f, 0x66);
            else subtitle_request_voice_line_us2(0xa10, 0x67);
            DeleteMoby(obj);
        }
    }
}
