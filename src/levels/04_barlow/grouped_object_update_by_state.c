#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GroupedObjectVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 group_index;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ f32 unk_28;
} GroupedObjectVars;

/* Eight group counts and ten signed slot indices, addressed through $gp. */
extern int g_grouped_object_slot_counts[8] __attribute__((sda));
extern short g_grouped_object_short_table[10] __attribute__((sda));
extern int g_grouped_object_out_value_a __attribute__((sda));
extern int g_grouped_object_out_value_b __attribute__((sda));
extern char g_water_l04_grid_data[], g_grouped_object_call_arg_b[], g_grouped_object_call_arg_c[], g_grouped_object_call_arg_d[];
extern void group_run_shared_routine(void);
extern void gfx_add_draw_callback_third(void);
extern void water_init_object(void *);
extern void water_update_controller(void *);
extern void water_advance_controller_state(void *);
extern void water_update_ripple_patches(void *);
extern void water_add_splash_entry(void *, float);

/* Runs the shared per-frame code for an object that belongs to a group, calling a different routine for each of its states. */
void grouped_object_update_by_state(Moby *moby)
{
    GroupedObjectVars *vars;
    Hero *globals = &g_hero;
    char *player = globals->ship_moby;
    if (player && *(short *)(player + 0xAA) == 0x45 &&
        (unsigned char)player[0x20] != 0xFE && (unsigned char)player[0x20] != 0xFD &&
        globals->state.current == HERO_STATE_RIDE) return;
    vars = moby->pvars;
    if (vars) {
        int groupIndex = vars->group_index;
        int slotCount = 1;
        if (groupIndex != -1) slotCount = g_grouped_object_slot_counts[groupIndex];
        {
            int callArgs[13];
            slotCount += vars->unk_10;
            callArgs[0] = 10;
            callArgs[1] = slotCount;
            callArgs[8] = (int)&g_grouped_object_out_value_a;
            callArgs[9] = (int)&g_grouped_object_out_value_b;
            callArgs[2] = (int)g_water_l04_grid_data;
            callArgs[3] = (int)g_grouped_object_call_arg_b;
            callArgs[4] = (int)g_grouped_object_short_table;
            callArgs[5] = (int)g_grouped_object_slot_counts;
            callArgs[6] = (int)g_grouped_object_call_arg_c;
            callArgs[7] = (int)g_grouped_object_call_arg_d;
            callArgs[11] = (int)group_run_shared_routine;
            callArgs[12] = (int)gfx_add_draw_callback_third;
            callArgs[10] = (int)moby;
            switch ((unsigned char)(s8)moby->state) {
            case 0:
                water_init_object(callArgs);
                water_add_splash_entry(moby, vars->unk_28);
                /* Fall through. */
            case 1:
                water_update_controller(callArgs);
                break;
            case 2:
                water_advance_controller_state(callArgs);
                break;
            }
            water_update_ripple_patches(callArgs);
        }
    }
}
