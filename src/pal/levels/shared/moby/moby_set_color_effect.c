#include "names.h"
/* func_PAL_L18_003FDE80, the PAL copy of func_L18_003F9DA0: the same C, where func_L00_002D70A0
   becomes func_PAL_L00_002D7850. */
#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "pvars/damosel_group_trigger.h"

extern s32 g_color_effect_freed_flag NOT_SDA;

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
extern void cam_end_override(void *);

/* While D_L18_001C9D40 is clear: allocates the vector at +0x80 of the object's state block
   (func_PAL_L00_002D7850(5)) when it has none, else sets it to the constant triple of MODE (1, 2 or
   any other). Once D_L18_001C9D40 is set: frees the vector and clears the pointer. */
void moby_set_color_effect_pal(Moby *a0, s32 mode)
{
    DamoselGroupTriggerVars *state = a0->pvars;

    if (g_color_effect_freed_flag == 0) {
        if ((float *)state->unk_080 == 0) {
            state->unk_080 = cam_alloc_override_slot_pal(5);
        } else {
            switch (mode) {
            case 1:
                ((float *)state->unk_080)[0] = g_color_b_r;
                ((float *)state->unk_080)[1] = g_color_b_g;
                ((float *)state->unk_080)[2] = g_color_b_b;
                break;
            case 2:
                ((float *)state->unk_080)[0] = g_color_c_r;
                ((float *)state->unk_080)[1] = g_color_c_g;
                ((float *)state->unk_080)[2] = g_color_c_b;
                break;
            default:
                ((float *)state->unk_080)[0] = g_color_a_r;
                ((float *)state->unk_080)[1] = g_color_a_g;
                ((float *)state->unk_080)[2] = g_color_a_b;
                break;
            }
        }
    } else {
        cam_end_override((void *)state->unk_080);
        *(int *)&state->unk_080 = 0;
    }
}
