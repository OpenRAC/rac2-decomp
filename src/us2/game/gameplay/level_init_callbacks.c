#include "common.h"
#include "structs/level_memory.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern LevelMemory g_level_memory;
extern int g_current_map_index __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern UiState *g_ui __attribute__((sda));
extern void menu_apply_pal_scale_mode(int);
extern char *ui_init_us2(int *, int);
extern void hud_empty_hook_us2(void);
extern void hud_item_bolt_draw_call_us2(void);
extern void hud_update_subsystems_call_us2(void);
extern void menu_no_op_b(void);
typedef struct { char pad[0x79D4]; void *cb1; void *cb2; } SubBf;

/* Sets up the level callbacks (USA v2.00 version of level_init_callbacks). */
void level_init_callbacks_us2(void)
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
    obj = ui_init_us2(ui_use_cell(0x3FB20, memory->ui), 0x40000);
    g_ui = obj;
    if (g_current_map_index == 0x1F5) {
        ((SubBf *)(obj + 0x38000))->cb1 = hud_empty_hook_us2;
        ((SubBf *)(obj + 0x38000))->cb2 = menu_no_op_b;
    } else {
        ((SubBf *)(obj + 0x38000))->cb1 = hud_item_bolt_draw_call_us2;
        ((SubBf *)(obj + 0x38000))->cb2 = hud_update_subsystems_call_us2;
    }
}
