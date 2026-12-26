#include "names.h"
/* func_PAL_L18_004450C8, the PAL copy of func_L18_0043FC70: the same C, where rename func_002B0A18 becomes func_PAL_002B1588; rename func_00288E18 becomes func_PAL_00289730. */
#include "common.h"
#include "pvars/ship_part_pickup.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

extern u8 g_game_flag_table[];
/* Read as D_001A7AF8[0x37] (0x001A7B2F): an sda incomplete array with a nonzero
 * index gives retail's unsplit `lui; lbu` pair, kept out of the delay slot. */
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 *g_moby_l18_table;
extern float FastAddRotations(float, float), math_random_float_range(float, float), math_random_angle(void), math_random_signed_float_range(float, float), vec_distance_xy(void *, void *);
extern int math_random_int_below(int);
extern void moby_set_state(void *, int, int);
extern void vec_build_spherical_offset(void *, float, float, float), DeleteMoby(void *), value_set_entry_by_index_pal(int, int);
extern int subtitle_request_voice_line_pal(int, int);
extern void *part_spawn_ground_effect(void *, int, int, int, int, void *, float, float, float, int);

/* State 0: unless already collected, spin and emit two particle pairs per frame;
 * within 1.5 units of g_hero.motion.pos, set the collected flag and signal the linked
 * moby (or delete itself). Otherwise, once the linked moby is in state 0xFE/0xFD
 * (or there is none), wait 41 frames, make the two closing calls and delete itself. */
void ship_part_pickup_update_pal(Moby *obj) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    ShipPartPickupVars *state = obj->pvars;
    int i, sign, parts_left;
    float size, angle, pitch;
    if (obj->state == 0) {
        if (g_game_flag_table[0x86] || g_item_owned_flags[ITEM_HYPNOMATIC]) {
            DeleteMoby(obj);
        } else {
            obj->rot[2] = FastAddRotations(obj->rot[2], 0.087266475f);
            for (i = 0; i < 2; i++) {
                size = math_random_float_range(2.0f, 5.0f);
                sign = math_random_int_below(2);
                if (!sign) sign--;
                angle = math_random_angle();
                pitch = math_random_float_range(0.3490659f, 1.5358898639678955f);
                vec_build_spherical_offset(velocity, math_random_float_range(0.05f, 0.1f), angle, pitch);
                qcopy(point, obj->position);
                point[0] += math_random_signed_float_range(0.0f, 0.15f);
                point[1] += math_random_signed_float_range(0.0f, 0.15f);
                point[2] += math_random_signed_float_range(0.0f, 0.15f);
                part_spawn_ground_effect(point, 2, 0x208020ff, 0, sign, velocity, size * 0.1f, size, 0.006f, 0);
                part_spawn_ground_effect(point, 2, 0x20ffffff, 1, -sign, velocity, size * 0.03f, size * 0.3f, 0.006f, 0);
            }
            if (vec_distance_xy(obj->position, g_hero.motion.pos) < 1.5f) {
                g_game_flag_table[0x86] = 1;
                if (state->guard_index != -1) {
                    g_moby_l18_table[(state->guard_index << 8) + 0xbc] = 1;
                    obj->in_view = 0;
                    obj->flags |= MOBY_HIDDEN;
                    moby_set_state(obj, 1, -1);
                } else {
                    DeleteMoby(obj);
                }
            }
        }
    } else if (state->guard_index == -1 || g_moby_l18_table[(state->guard_index << 8) + 0x20] == 0xfe ||
               g_moby_l18_table[(state->guard_index << 8) + 0x20] == 0xfd) {
        u32 timer = obj->state_time;
        u32 old = timer++;
        obj->state_time = timer;
        if (old > 33) {
            value_set_entry_by_index_pal(0x1293, 100);
            parts_left = g_game_flag_table[0x86] ? 1 : 2;
            if (g_game_flag_table[0x89]) parts_left--;
            if (parts_left > 0) subtitle_request_voice_line_pal(0xa0f, 0x66);
            else subtitle_request_voice_line_pal(0xa10, 0x67);
            DeleteMoby(obj);
        }
    }
}
