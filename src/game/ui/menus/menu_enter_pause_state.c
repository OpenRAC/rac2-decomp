#include "names.h"
/* menu_enter_pause_state (1,372 bytes): the pause and cinema state machine. Prototype symbols (pause.cpp,
 * loaders.cpp) identify g_menu_system as the pause state and g_pause_cinema_controller as the cinema controller.
 * Own unit: -O2 -G16 -Wa,-G16 -ffunction-sections -frac2-la-funcref-weight (config/cflags.txt).
 * - qzero_nc at the two camera clears (the fresh lui for g_pause_camera_state + 0x10).
 * - The screen size and frame-buffer reads are sym+offset reads of sda pairs, g_screen_width[1] and
 *   g_vram_fb_offset[1]: a (const (plus sym off)) address has length 2, so reorg leaves the bnez slot
 *   empty and gas expands the macro to lui/lw, as retail.
 * - The last loop: g_menu_choice_table as an sda incomplete array is one `la` insn, so the src giv has
 *   no %hi pseudo and dst takes $v1, the counter $a0, src $a1, as retail.
 * - Case 8 is written in its natural order (page, next, a, b, c, upd, init, init(0)). Its five
 *   block-local values (page, c, 0x18 and the two callbacks) get retail's registers with
 *   -frac2-la-funcref-weight, which counts one more reference in local-alloc for a quantity
 *   set from a function's address (docs/build/compiler-notes.md). The switch is a per-unit
 *   model, not retail's global rule: forced on for every USA v1.01 unit it changes 13 functions.
 *   Allowed by owner ruling, 12 November 2026.
 */
#include "common.h"
#include "structs/draw.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/ui.h"
#include "vector_math.h"
#include "globals/loader_memory.h"
#include "globals/map_overlay_state.h"
#include "globals/view_params.h"
#include "structs/collision.h"
#include "globals/screen_width.h"

typedef struct {
    u8 pad0[0xB0];
    float fov;
    u8 pad1[0x218 - 0xB4];
    int i218;
    float f21C;
    u8 pad2[0x228 - 0x220];
    float f228;
    int i22C;
} View;

typedef struct {
    int a;
    int b;
    int *c;
    u8 pad[0x8C - 0xC];
    void (*init)(int);
    void (*upd)(void);
} Cutscene;

extern CollisionHit g_collision_hit;
extern MenuSystem g_menu_system;
extern ViewParams g_view_params;
extern LoaderMemory g_loader_memory;
extern MapOverlayState g_map_overlay_state;
extern Cutscene g_pause_cinema_controller;
extern int g_page_map[], g_page_planets[], g_page_save_at_end[], g_page_title[], g_page_start[], g_page_empty[], g_page_level_select[], g_menu_text_id_table[];
extern int g_menu_panel_flag[] __attribute__((sda));
extern int g_loader_state_word[] __attribute__((sda));
extern int g_packet_buffer_size[] __attribute__((sda));
extern int g_packet_buffer_offset __attribute__((sda));
extern int g_frame_counter_3[] __attribute__((sda));
extern int D_001B1598_sda __attribute__((sda));
extern int g_vram_frame_base[] __attribute__((sda));
extern int g_vram_fb_offset[] __attribute__((sda));   /* the two frame buffers */
extern ScreenWidth g_screen_width __attribute__((sda));
extern int g_menu_choice_table[] __attribute__((sda));
extern u8 g_save_at_end_action[16] __attribute__((sda));
extern u8 g_pause_camera_scale_vec[16] __attribute__((sda));
extern u8 g_pause_camera_copy_vec[16] __attribute__((sda));
extern u8 g_pause_camera_state[];
extern u8 g_camera_eye_state[];

extern void menu_draw_level_select_list(void);
extern int RebuildLevelSelectAvailability(int);
extern void menu_ring_list_step_forward(void *);
extern void cam_reset_active_position(void);
extern int sceGsSyncV(int);
extern void map_reset_cache_and_reload(void);
extern void hud_unlink_bank_group(int);
extern void LoadStashedHudBanks(int);
extern void gfx_copy_image_to_gs_blocks(int, int, int);
extern void menu_upload_pause_background_to_gs(void);

/* Sets up the pause or cutscene screen: picks the menu page for the current state, resets the camera and screen buffers, and lays out the memory areas used while paused. */
void menu_enter_pause_state(void)
{
    int queued = 0;
    int s, j, k, n, gs_base, gs_after_background;
    int *buffer_ptr;
    void (*upd)(void);

    (s32)g_collision_hit.flags |= 0x80000000;
    g_menu_system.close_locked = 0;
    g_menu_system.previous = 0;
    switch (g_menu_system.opened_as) {
    case 0:
    case 7:
    case 9:
        break;
    case MENU_MAP:
        queued = 1;
        g_menu_system.current = g_page_map;
        g_menu_system.next = g_page_map;
        break;
    case MENU_NO_PAGE:
        g_menu_system.current = 0;
        g_menu_system.next = 0;
        break;
    case MENU_PLANETS:
        g_menu_system.current = g_page_planets;
        g_menu_system.next = g_page_planets;
        queued = 1;
        menu_set_pause_scale_inverse(6.0f);
        break;
    case MENU_ASK_SAVE_AT_END:
        g_menu_system.next = g_menu_system.current = g_page_save_at_end;
        g_menu_panel_flag[0] = g_menu_system.close_locked = 1;
        g_menu_system.opened_as = MENU_SAVE_AT_END;
        menu_start_action(g_save_at_end_action);
        break;
    case MENU_SAVE_AT_END:
        g_menu_system.current = g_page_save_at_end;
        g_menu_system.next = g_page_save_at_end;
        g_menu_system.close_locked = 1;
        g_menu_panel_flag[0] = 1;
        break;
    case MENU_TITLE:
        g_menu_system.current = g_page_title;
        g_menu_system.next = g_page_title;
        break;
    case MENU_START:
        g_menu_system.current = g_page_start;
        g_menu_system.next = g_page_start;
        break;
    case MENU_EMPTY_PAGE:
        g_menu_system.current = g_page_empty;
        g_menu_system.next = g_page_empty;
        break;
    case MENU_LEVEL_SELECT:
        g_menu_system.current = g_page_level_select;
        g_menu_system.next = g_page_level_select;
        g_pause_cinema_controller.a = 0x18;
        g_pause_cinema_controller.b = 0x18;
        g_pause_cinema_controller.c = g_menu_text_id_table;
        g_pause_cinema_controller.upd = menu_draw_level_select_list;
        g_pause_cinema_controller.init = RebuildLevelSelectAvailability;
        g_pause_cinema_controller.init(0);
        menu_ring_list_step_forward(&g_pause_cinema_controller);
        break;
    }

    if (g_menu_system.return_kind != 0) {
        g_loader_state_word[0] = g_menu_system.saved_decode_mode;
        g_menu_system.current = (int *)g_menu_system.return_page;
        g_menu_system.next = (int *)g_menu_system.return_page;
        if (g_menu_system.opened_as == MENU_MAP || g_menu_system.opened_as == MENU_PLANETS) {
            map_set_current_and_refresh(g_menu_system.action_value);
            queued = 1;
            menu_update_entry_states();
        }
        g_menu_system.return_page = 0;
        g_menu_system.return_kind = 0;
    }

    {
        u8 *camera = g_pause_camera_state;
        FastVecScale(camera, g_pause_camera_scale_vec, 1.0f);
        qcopy(camera - 0x10, g_pause_camera_copy_vec);
        camera += 0x20;
        qzero_nc(camera);
    }
    qzero_nc(g_pause_camera_state + 0x10);
    qcopy((unsigned char *)g_menu_system.saved_camera_pos.i, g_camera_eye_state);
    qcopy((unsigned char *)g_menu_system.saved_camera_rot.i, g_camera_eye_state + 0x10);
    {
        float zfar = 524288.0f;
        float fog = 255.0f;
        float scale = 0.62f;
        g_menu_system.saved_fov = g_view_params.fov;
        g_view_params.fov = scale;
        g_view_params.fog_far = zfar;
        g_view_params.fog_near_value = fog;
        *(int *)&g_view_params.fog_far_value = 0;
        *(int *)&g_view_params.fog_near = 0;
    }
    UpdateViewContext();
    cam_reset_active_position();
    update_camera_view_matrices();
    VU1_syncChain(CHAIN_END);
    sceGsSyncV(0);
    D_001B1598_sda = g_frame_counter_3[0] + 1;

    if (queued) {
        int area_a, area_b, area_c, area_d;
        area_a = g_loader_memory.start + 0x30000;
        area_b = g_loader_memory.end + 0x30000;
        area_c = area_a + 0x3C000;
        area_d = area_b + 0xE0000;
        g_menu_system.free_memory = area_c + 0x11800;
        g_packet_buffer_size[0] = 0x30000;
        g_menu_system.memory = area_a;
        g_menu_system.background = area_b;
        g_menu_system.help_text_buffer = area_c;
        g_menu_system.picture_buffer = area_d;
        g_menu_system.free_memory_2 = area_d;
        menu_stream_chunk_table_init(0);
    } else {
        int area_a, area_b, area_c, area_d, area_e, area_f;
        area_a = g_loader_memory.start + 0x60000;
        area_b = g_loader_memory.end + 0x60000;
        area_b = area_b + 0xC000;
        area_a = area_a + 0xC000;
        area_c = area_a + 0x30000;
        area_d = area_b + 0xE0000;
        area_e = area_c + 0xC1000;
        area_f = area_d + 0x60800;
        g_menu_system.free_memory = area_e;
        g_packet_buffer_size[0] = 0x60000;
        g_menu_system.memory = area_a;
        g_menu_system.background = area_b;
        g_menu_system.help_text_buffer = area_c;
        g_menu_system.picture_buffer = area_d;
        g_menu_system.free_memory_2 = area_f;
        menu_stream_chunk_table_init(1);
    }
    g_packet_buffer_offset = 0x2000;
    VU1_initChain();
    if (queued) {
        map_reset_cache_and_reload();
    }
    hud_unlink_bank_group(0);
    if (queued) {
        LoadStashedHudBanks(1);
    } else {
        LoadStashedHudBanks(0);
    }
    if (g_menu_system.restored_from == 0) {
        gfx_copy_image_to_gs_blocks(g_menu_system.background, g_vram_fb_offset[1], g_screen_width.height << 11);
    } else {
        menu_upload_pause_background_to_gs();
    }
    gs_base = g_vram_frame_base[0];
    g_menu_system.saved_texture_start = gs_base;
    if (queued) {
        g_map_overlay_state.image_vram = gs_base;
        gs_after_background = gs_base + 0x40000;
        g_map_overlay_state.clut_vram = gs_after_background;
        g_vram_frame_base[0] = gs_after_background + 0x400;
        for (j = 0; j < 4; j++) {
            int buffer_addr = g_vram_frame_base[0];
            g_map_overlay_state.bufs[j] = buffer_addr;
            g_vram_frame_base[0] = buffer_addr + 0x4000;
        }
    } else {
        int buffer_index;
        g_map_overlay_state.image_vram = 0;
        g_map_overlay_state.clut_vram = 0;
        buffer_ptr = &g_map_overlay_state.bufs[3];
        for (buffer_index = 0; buffer_index < 4; buffer_index++) {
            *buffer_ptr = 0;
            buffer_ptr--;
        }
    }
    select_moby_context(1);
    for (k = 0; k < 4; k++) {
        g_menu_system.equipped[k] = g_menu_choice_table[k];
        g_menu_system.equipped_before[k] = g_menu_choice_table[k];
    }
}
