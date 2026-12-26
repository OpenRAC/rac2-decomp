#include "common.h"
#include "structs/pad.h"

/* A unit of its own: at the default -G0 the sda globals are one assembler operand, the retail's
   absolute lui + load through the destination register, or one $gp store in the delay slot of
   the branch. func_0029CD20 reads its global itself and ignores the argument, but the retail
   sets $a0 from D_001A7B90 before calling it: the load survives only as an argument of the call. */

extern char g_loader_memory[];
extern PadState g_pad_state;
extern int g_current_map_index __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern char *g_resident_data_base __attribute__((sda));

extern void *memset(void *, int, int); /* memset */
extern void menu_apply_pal_scale_mode(int);
extern int *ui_return_second_arg(int, int);
extern char *menu_system_init(int *, int);
extern void menu_no_op_a(void);
extern void resident_hud_item_bolt_draw(void);
extern void resident_hud_update_subsystems(void);
extern void menu_no_op_b(void);

/* The level object's callback table: the two slots at +0x734C and +0x7350. */
typedef struct { char pad[0x734C]; void *cb1; void *cb2; } SubBf;

/* Sets up the level object: clears its memory block and global table, then picks which pair of callbacks it uses for this level. */
void level_init_callbacks(void)
{
    char *state = g_loader_memory;
    char *obj;

    memset(*(void **)(state + 0x80), 0xCD, 0x40000);
    g_pad_state.held = 0;
    g_pad_state.pressed = 0;
    g_pad_state.released = 0;
    g_pad_state.prev_held = 0;
    g_pad_state.raw_held = 0;
    g_pad_state.raw_pressed = 0;
    g_pad_state.raw_released = 0;
    g_pad_state.prev_raw_held = 0;
    g_pad_state.held_unmasked = 0;
    g_pad_state.pressed_unmasked = 0;
    g_pad_state.released_unmasked = 0;
    g_pad_state.mode = 0;
    menu_apply_pal_scale_mode(g_is_pal_video[0]);
    obj = menu_system_init(ui_return_second_arg(0x3F490, *(int *)(state + 0x80)), 0x40000);
    g_resident_data_base = obj;
    if (g_current_map_index == 0x1F5) {
        ((SubBf *)(obj + 0x38000))->cb1 = menu_no_op_a;
        ((SubBf *)(obj + 0x38000))->cb2 = menu_no_op_b;
    } else {
        ((SubBf *)(obj + 0x38000))->cb1 = resident_hud_item_bolt_draw;
        ((SubBf *)(obj + 0x38000))->cb2 = resident_hud_update_subsystems;
    }
}
