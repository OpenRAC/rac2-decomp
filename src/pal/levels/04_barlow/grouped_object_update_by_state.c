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

extern int g_grouped_object_slot_counts[8] __attribute__((sda));
extern short g_grouped_object_short_table[10] __attribute__((sda));
extern int g_grouped_object_out_value_a __attribute__((sda));
extern int g_grouped_object_out_value_b __attribute__((sda));
extern char g_water_l04_grid_data[], g_grouped_object_call_arg_b[], g_grouped_object_call_arg_c[], g_grouped_object_call_arg_d[];
extern void group_run_shared_routine(void);
extern void gfx_add_draw_callback_third(void);
extern void water_init_object_pal(void *);
extern void water_update_controller_pal(void *);
extern void water_advance_controller_state(void *);
extern void water_update_ripple_patches(void *);
extern void water_add_splash_entry(void *, float);

/* Runs the water controller of a grouped object by its state: init and update, update only, or advance (PAL). */
void grouped_object_update_by_state_pal(Moby *moby)
{
    GroupedObjectVars *state;
    Hero *globals = &g_hero;
    char *player = globals->ship_moby;
    if (player && *(short *)(player + 0xAA) == 0x45 &&
        (unsigned char)player[0x20] != 0xFE && (unsigned char)player[0x20] != 0xFD &&
        globals->state.current == HERO_STATE_RIDE) return;
    state = moby->pvars;
    if (state) {
        int index = state->group_index;
        int increment = 1;
        if (index != -1) increment = g_grouped_object_slot_counts[index];
        {
            int args[13];
            increment += state->unk_10;
            args[0] = 10;
            args[1] = increment;
            args[8] = (int)&g_grouped_object_out_value_a;
            args[9] = (int)&g_grouped_object_out_value_b;
            args[2] = (int)g_water_l04_grid_data;
            args[3] = (int)g_grouped_object_call_arg_b;
            args[4] = (int)g_grouped_object_short_table;
            args[5] = (int)g_grouped_object_slot_counts;
            args[6] = (int)g_grouped_object_call_arg_c;
            args[7] = (int)g_grouped_object_call_arg_d;
            args[11] = (int)group_run_shared_routine;
            args[12] = (int)gfx_add_draw_callback_third;
            args[10] = (int)moby;
            switch ((unsigned char)(s8)moby->state) {
            case 0:
                water_init_object_pal(args);
                water_add_splash_entry(moby, state->unk_28);
                /* Fall through. */
            case 1:
                water_update_controller_pal(args);
                break;
            case 2:
                water_advance_controller_state(args);
                break;
            }
            water_update_ripple_patches(args);
        }
    }
}
