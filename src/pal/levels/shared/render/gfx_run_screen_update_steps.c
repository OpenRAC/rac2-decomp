#include "common.h"
#include "game/gameplay.h"
#include "game/render.h"

#include "structs/hero.h"
extern void gfx_send_gs_register_packet();
extern u8 g_screen_update_index;
extern s32 g_moby_classes_l08[];
extern s32 g_load_base_pointer_l08;
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern Moby *g_moby_pool_start_l08 __attribute__((sda));

/* Runs three screen-related update steps in a row for the same value. */
void gfx_run_screen_update_steps_pal(s32 value) {
    LoadPackSingleTexture(value);
    gfx_send_gs_register_packet(value);
    load_copy_header_relocate_pointers(g_moby_classes_l08[g_screen_update_index], g_load_base_pointer_l08);
}
