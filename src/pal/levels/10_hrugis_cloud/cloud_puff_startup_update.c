#include "common.h"
#include "pal_units.h"
#include "game/particles.h"
#include "game/render.h"
#include "vector_math.h"

#include "structs/moby.h"
extern int g_cloud_puff_index __attribute__((sda));
extern u8 g_cloud_puff_data[];
extern u8 *g_spot_record_table;
extern u8 g_cloud_puff_table[];

/* Two-state start-up for a cloud puff: state 0 lays the record at +0x10 out (position
   reset, colour limits, the builder call, its handle in the $gp variable), and states 0
   and 1 both fade the +0xF8 value down; anything else goes straight to the update. */
void cloud_puff_startup_update_pal(u8 *object) {
    Moby *moby = object;
    u8 state = moby->state;
    f32 zero;

    switch (state) {
    case 0:
        moby->position[3] = 0;
        moby->state = 1;
        zero = moby->position[3];
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        moby->position[0] = 512.0f;
        moby->position[1] = 512.0f;
        moby->position[2] = 512.0f;
        g_cloud_puff_index = part_l00_alloc_effect_slot_2(moby->position, 40.0f, zero, zero, zero, 1.0f);
    case 1:
        moby->rot[2] =
            FastAddRotations(moby->rot[2], PAL_SPEED(0.009817478f));
        break;
    default:
        break;
    }
    gfx_add_draw_callback_third(g_cloud_puff_data, moby);
}
