#include "include_asm.h"
#include "names.h"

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

extern void load_register_disc_read_callback(void), gfx_select_packet_buffer_setup(void), InitMemSlots(void);
extern void gfx_init_view_context(void), UpdateViewContext(void), text_clear_font_queue_buffer(void);
extern void gfx_reset_packet_buffer(void), part_init_update_table(void), gfx_install_dma_handlers(void), level_grant_starting_items(void);
extern void FastMemSet(void *, int, int);
extern void moby_mark_flag_and_append_to_list(int);
extern int g_vram_texture_base;
extern int g_vram_cursor[] __attribute__((sda));
extern int g_vram_frame_base, g_current_map_index, g_mission_menu_depth;
extern char g_guard_word_block[], g_class_slot_lookup[], g_class_cache_flags[], g_class_cache_sizes[];
extern char g_level_init_buffer_d[], g_level_init_buffer_f[], g_level_init_buffer_e[], g_level_init_buffer_a[], g_level_init_buffer_c[], g_level_init_buffer_b[];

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
    FastMemSet(g_guard_word_block, 0x87654321u, 16);
    FastMemSet(g_class_slot_lookup, -1, 0x2000);
    FastMemSet(g_class_cache_flags, -1, 0xF00);
    FastMemSet(g_class_cache_sizes, 0, 0xF0);
    FastMemSet(g_level_init_buffer_d, -1, 0x2000);
    FastMemSet(g_level_init_buffer_f, -1, 0x800);
    FastMemSet(g_level_init_buffer_e, 0, 0x80);
    FastMemSet(g_level_init_buffer_a, -1, 0x1000);
    FastMemSet(g_level_init_buffer_c, -1, 0x400);
    FastMemSet(g_level_init_buffer_b, 0, 0x40);
    gfx_init_view_context();
    UpdateViewContext();
    text_clear_font_queue_buffer();
    gfx_reset_packet_buffer();
    part_init_update_table();
    gfx_install_dma_handlers();
    level_grant_starting_items();
    if (g_current_map_index != 0)
        moby_mark_flag_and_append_to_list(g_current_map_index % 28);
    g_mission_menu_depth = 0;
}
