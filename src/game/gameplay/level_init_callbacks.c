#include "common.h"
#include "structs/level_memory.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* A unit of its own: at the default -G0 the sda globals are one assembler operand, the retail's
   absolute lui + load through the destination register, or one $gp store in the delay slot of
   the branch. menu_apply_pal_scale_mode reads its global itself and ignores the argument, but the retail
   sets $a0 from g_is_pal_video before calling it: the load survives only as an argument of the call. */

extern LevelMemory g_level_memory;
extern int g_current_map_index __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern UiState *g_ui __attribute__((sda));

extern void menu_apply_pal_scale_mode(int);
extern char *ui_init(int *, int);
extern void menu_no_op_a(void);
extern void resident_hud_item_bolt_draw(void);
extern void resident_hud_update_subsystems(void);
extern void menu_no_op_b(void);

/* The level object's callback table: the two slots at +0x734C and +0x7350. */
typedef struct { char pad[0x734C]; void *cb1; void *cb2; } SubBf;

/* Sets up the level object: clears its memory block and global table, then picks which pair of callbacks it uses for this level. */
void level_init_callbacks(void)
{
    LevelMemory *memory = &g_level_memory;
    char *obj;

    memset(memory->ui, 0xCD, 0x40000);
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
    obj = ui_init(ui_use_cell(0x3F490, memory->ui), 0x40000);
    g_ui = obj;
    if (g_current_map_index == 0x1F5) {
        ((SubBf *)(obj + 0x38000))->cb1 = menu_no_op_a;
        ((SubBf *)(obj + 0x38000))->cb2 = menu_no_op_b;
    } else {
        ((SubBf *)(obj + 0x38000))->cb1 = resident_hud_item_bolt_draw;
        ((SubBf *)(obj + 0x38000))->cb2 = resident_hud_update_subsystems;
    }
}
