#include "common.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "enums/level.h"

extern int g_hud_open_request __attribute__((sda));

extern int g_hud_open_state __attribute__((sda));

/* Starts a request if none is running yet. */
void hud_request_open(void)
{
    if (g_hud_open_request == 0)
        g_hud_open_request = 1;
}

/* Tells whether the request has reached its finished state. */
int hud_is_open_done(void)
{
    return g_hud_open_state == 3;
}

extern void load_register_disc_read_callback(void), InitMemSlots(void);
extern void text_clear_font_queue_buffer(void);
extern void part_init_update_table(void), level_grant_starting_items(void);
extern int g_vram_texture_base;
extern int g_vram_cursor[] __attribute__((sda));
extern int g_vram_frame_base, g_current_map_index, g_ship_weapon_menu_depth;
extern char g_collision_result_buffer[], g_moby_class_slots[], g_class_cache_flags[], g_class_cache_sizes[];
extern char g_tie_slot_by_class[], g_tie_material_maps[], g_tie_fixed_thresholds[], g_shrub_slot_by_class[], g_shrub_material_maps[], g_shrub_fixed_thresholds[];

/* Gets the game systems ready at the start of a level: memory, tables, graphics and the starting items. */
void level_init_systems(void)
{
    int base;
    load_register_disc_read_callback();
    gfx_select_packet_buffer_setup();
    InitMemSlots();
    base = g_vram_texture_base;
    g_vram_cursor[0] = base;
    g_vram_frame_base = base;
    FastMemSet(g_collision_result_buffer, 0x87654321, 16);
    FastMemSet(g_moby_class_slots, -1, 0x2000);
    FastMemSet(g_class_cache_flags, -1, 0xF00);
    FastMemSet(g_class_cache_sizes, 0, 0xF0);
    FastMemSet(g_tie_slot_by_class, -1, 0x2000);
    FastMemSet(g_tie_material_maps, -1, 0x800);
    FastMemSet(g_tie_fixed_thresholds, 0, 0x80);
    FastMemSet(g_shrub_slot_by_class, -1, 0x1000);
    FastMemSet(g_shrub_material_maps, -1, 0x400);
    FastMemSet(g_shrub_fixed_thresholds, 0, 0x40);
    gfx_init_view_context();
    UpdateViewContext();
    text_clear_font_queue_buffer();
    VU1_initChain();
    part_init_update_table();
    gfx_install_dma_handlers();
    level_grant_starting_items();
    if (g_current_map_index != LEVEL_ARANOS_TUTORIAL)
        moby_mark_flag_and_append_to_list(g_current_map_index % 28);
    g_ship_weapon_menu_depth = 0;
}
