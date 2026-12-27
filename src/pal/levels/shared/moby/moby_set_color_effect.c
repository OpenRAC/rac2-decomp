#include "common.h"
#include "structs/level_chunks.h"
#include "game/camera.h"
/* moby_set_color_effect_pal, the PAL copy of moby_set_color_effect: the same C, where cam_alloc_override_slot
   becomes cam_alloc_override_slot_pal. */
#include "structs/moby.h"
#include "pvars/damosel_group_trigger.h"

extern LevelChunks g_level_chunks_l18 NOT_SDA;

extern const float g_color_a_r __attribute__((sda));
extern const float g_color_a_g __attribute__((sda));
extern const float g_color_a_b __attribute__((sda));
extern const float g_color_b_r __attribute__((sda));
extern const float g_color_b_g __attribute__((sda));
extern const float g_color_b_b __attribute__((sda));
extern const float g_color_c_r __attribute__((sda));
extern const float g_color_c_g __attribute__((sda));
extern const float g_color_c_b __attribute__((sda));
extern void *cam_alloc_override_slot_pal(s32);

/* While g_level_chunks_l18 is clear: allocates the vector at +0x80 of the object's state block
   (cam_alloc_override_slot_pal(5)) when it has none, else sets it to the constant triple of MODE (1, 2 or
   any other). Once g_level_chunks_l18 is set: frees the vector and clears the pointer. */
void moby_set_color_effect_pal(Moby *a0, s32 mode)
{
    DamoselGroupTriggerVars *state = a0->pvars;

    if (g_level_chunks_l18.current == 0) {
        if ((float *)state->color == 0) {
            state->color = cam_alloc_override_slot_pal(5);
        } else {
            switch (mode) {
            case 1:
                ((float *)state->color)[0] = g_color_b_r;
                ((float *)state->color)[1] = g_color_b_g;
                ((float *)state->color)[2] = g_color_b_b;
                break;
            case 2:
                ((float *)state->color)[0] = g_color_c_r;
                ((float *)state->color)[1] = g_color_c_g;
                ((float *)state->color)[2] = g_color_c_b;
                break;
            default:
                ((float *)state->color)[0] = g_color_a_r;
                ((float *)state->color)[1] = g_color_a_g;
                ((float *)state->color)[2] = g_color_a_b;
                break;
            }
        }
    } else {
        cam_end_override((void *)state->color);
        state->color = 0;
    }
}
