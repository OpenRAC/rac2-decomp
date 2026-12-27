#include "common.h"
#include "structs/level_memory.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern LevelMemory g_level_memory;
extern int g_current_map_index __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern UiState *g_ui __attribute__((sda));
extern void menu_apply_pal_scale_mode(int);
extern char *ui_init_pal(int *, int);
extern void menu_no_op_a(void);
extern void menu_draw_hud_bolt_pal(void);
extern void menu_draw_hud_subsystems_pal(void);
extern void menu_no_op_b(void);
typedef struct { char pad[0x7A84]; void *cb1; void *cb2; } SubBf;

/* Sets up the level object: clears its memory block and global table, then picks which pair of callbacks it uses for this level (PAL). */
void level_init_callbacks_pal(void)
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
    obj = ui_init_pal(ui_use_cell(0x3FBD0, memory->ui), 0x40000);
    g_ui = obj;
    if (g_current_map_index == 0x1F5) {
        ((SubBf *)(obj + 0x38000))->cb1 = menu_no_op_a;
        ((SubBf *)(obj + 0x38000))->cb2 = menu_no_op_b;
    } else {
        ((SubBf *)(obj + 0x38000))->cb1 = menu_draw_hud_bolt_pal;
        ((SubBf *)(obj + 0x38000))->cb2 = menu_draw_hud_subsystems_pal;
    }
}
