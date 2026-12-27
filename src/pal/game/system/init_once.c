#include "common.h"
#include "globals/request_queue.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/disc_table.h"
#include "structs/level_memory.h"
#include "globals/hero_moby_default.h"

/* func_PAL_002914E0, the PAL copy of func_00290C60 (RAC1's InitOnce): the same C, where D_001A7B90 is
   set to 1 and a switch on sceScfGetLanguage's result picks the game language first, as in RAC1. */
extern LevelMemory g_level_memory;
extern char g_ram_end[];
extern char g_free_memory_start[];
extern int iop_send_block(int source, int destination, int length);
extern void InitMemSlots(void);

extern int sceDmaReset(int);
extern void gfx_update_display_mode_from_screen_type(void);
extern void init_dma(void);
extern void SetPalMode(int);
extern void EnableCache(int);
extern int sceGsSyncVCallback(int (*)(void));
extern int timer_update_vsync_counters(void);
extern int sceCdInit(int);
extern int sce_cd_disk_ready(int);
extern int sceSifRebootIop(char *);
extern int iop_is_reset_done(void);
extern void STUB_printf(char *);
extern void sceSifInitRpc(int);
extern int iop_remote_cmd_bind_server(void);
extern int iop_loadfile_reset_state(void);
extern int sceCdMmode(int);
extern int iop_file_reset_state(void);
extern void load_start_request(int, int, void *);
extern void save_build_file_names(void *);
/* Takes an address in retail's call, though its body (src/core/libc/mem_copy_bytes_2.c) never reads it. */
extern void load_disc_table(void *);
extern int fast_decompress_pal(void *, void *);
extern int iop_remote_cmd_send3(int, int, int);
extern int iop_remote_cmd_send1(int);
extern void iop_init_remote_buffer_server(void);
extern void pad_init_ports(void);
extern void mc_show_message_on_problem(void);
extern void ResetSoundState(void);
extern void InitFileLoadSystem(void);
extern void load_clear_class_cache_table(void);
extern int console_get_region_pal(void);
extern int console_get_region(void);
extern int sceGsExecLoadImage(void *, void *);
extern void tex_load_pif_from_disc_table_pal(void);

extern char g_str_iop_reboot_image[];   /* path of the IOP reboot image */
extern char g_str_rebooted_iop[];   /* "Rebooted IOP" */
extern char g_str_loaded_irx_modules[];   /* "loaded irx modules" */
extern char g_str_stub_printf[];   /* "Unsupported language" */
extern char g_iop_send_dma_block[];
extern char g_gs_transfer_buffer[];
extern RequestQueue g_request_queue;
extern int g_widescreen_flag[] __attribute__((sda));
extern unsigned char g_language_settings[] __attribute__((sda));
extern int g_is_pal_video __attribute__((sda));
extern int g_iop_block_table[] __attribute__((sda));
extern int g_vram_iop_offset __attribute__((sda));
extern int g_vram_image_address __attribute__((sda));
extern HeroMobyDefault g_hero_moby_default;

extern DiscTable g_disc_table;

void InitOnce_pal(void)
{
    char buffer[2048];
    char *image;
    char *scratch;
    LevelMemory *memory;
    int handle;
    int mode;
    int lang;

    sceGsResetPath();
    sceDmaReset(1);
    g_widescreen_flag[0] = 0;
    g_language_settings[1] = 0;
    gfx_update_display_mode_from_screen_type();
    init_dma();
    SetPalMode(1);
    EnableCache(3);
    sceGsSyncVCallback(timer_update_vsync_counters);
    gfx_select_packet_buffer_setup();
    InitMemSlots();
    gfx_select_packet_buffer_setup();
    VU1_initChain();
    gfx_install_dma_handlers();
    ResetGsRegisters();
    sceCdInit(0);
    sce_cd_disk_ready(0);
    while (!sceSifRebootIop(g_str_iop_reboot_image)) {
    }
    while (!iop_is_reset_done()) {
    }
    STUB_printf(g_str_rebooted_iop);
    sceSifInitRpc(0);
    DIntr();
    iop_remote_cmd_bind_server();
    EIntr();
    iop_loadfile_reset_state();
    sceCdInit(0);
    sce_cd_disk_ready(0);
    sceCdMmode(2);
    iop_file_reset_state();
    load_start_request(1000, 1, buffer);
    FlushCache(0);
    g_is_pal_video = 1;
    save_build_file_names(buffer);
    VU0_loadMicroProgram(g_iop_send_dma_block);
    load_disc_table(g_ram_end - 0xFE8C);
    image = (char *)((((unsigned int)g_free_memory_start + 0x3FFF) & ~0x3FFF) + 0x2C0000);
    scratch = g_ram_end - 0x8000 - (g_disc_table.iop_modules.size << 11);
    load_start_request(g_disc_table.iop_modules.sector + g_disc_table.misc_base, g_disc_table.iop_modules.size, scratch);
    FlushCache(0);
    fast_decompress_pal(scratch, image);
    FlushCache(0);
    handle = iop_remote_cmd_send3(1, 0x55730, 0);
    iop_send_block(*(int *)(image + 0x50) + (int)image, *(int *)(image + 0x54), handle);
    iop_send_block(*(int *)(image + 0x48) + (int)image, *(int *)(image + 0x4C), handle);
    iop_send_block(*(int *)(image + 0x18) + (int)image, *(int *)(image + 0x1C), handle);
    iop_send_block(*(int *)(image + 0x20) + (int)image, *(int *)(image + 0x24), handle);
    iop_send_block(*(int *)(image + 0x28) + (int)image, *(int *)(image + 0x2C), handle);
    iop_send_block(*(int *)(image + 0x30) + (int)image, *(int *)(image + 0x34), handle);
    iop_send_block(*(int *)(image + 0x38) + (int)image, *(int *)(image + 0x3C), handle);
    iop_send_block(*(int *)(image + 0x40) + (int)image, *(int *)(image + 0x44), handle);
    iop_send_block(*(int *)(image + 0x40) + (int)image, *(int *)(image + 0x44), handle);
    iop_send_block(*(int *)(image + 0x58) + (int)image, *(int *)(image + 0x5C), handle);
    iop_remote_cmd_send1(handle);
    STUB_printf(g_str_loaded_irx_modules);
    iop_init_remote_buffer_server();
    sce_cd_disk_ready(0);
    pad_init_ports();
    memory = &g_level_memory;
    g_iop_block_table[0] = -1;
    g_iop_block_table[12] = -1;
    g_vram_iop_offset = 0;
    g_vram_image_address = 0x60000;
    g_iop_block_table[28] = 0x70000;
    g_iop_block_table[29] = 0xB0000;
    g_iop_block_table[30] = 0x140000;
    g_iop_block_table[31] = 0x1D0000;
    g_iop_block_table[32] = 0x1E0000;
    g_iop_block_table[1] = memory->armor_class;
    g_hero_moby_default.audio = -1;
    g_hero_moby_default.format = -1;
    sce_cd_disk_ready(0);
    mc_show_message_on_problem();
    gfx_init_view_context();
    UpdateViewContext();
    VU1_initChain();
    sce_cd_disk_ready(0);
    ResetSoundState();
    InitFileLoadSystem();
    load_clear_class_cache_table();
    lang = console_get_region_pal();
    switch (lang) {
    case 2:
        g_language_settings[4] = 2;
        break;
    case 4:
        g_language_settings[4] = 3;
        break;
    case 3:
        g_language_settings[4] = 4;
        break;
    case 5:
        g_language_settings[4] = 5;
        break;
    default:
        STUB_printf(g_str_stub_printf);
        /* fallthrough */
    case 1:
        g_language_settings[4] = 0;
        break;
    }
    mode = console_get_region();
    switch (mode) {
    case 1:
        g_language_settings[1] = mode;
        break;
    case 0:
    case 2:
        g_language_settings[1] = 0;
        break;
    }
    FastMemSet(g_gs_transfer_buffer, 0x80808080, 0x100);
    sceGsSetDefLoadImage(buffer, 0x3FFB, 1, 0, 0, 0, 8, 8);
    FlushCache(0);
    sceGsExecLoadImage(buffer, g_gs_transfer_buffer);
    gfx_wait_paths_idle(0, 0);
    tex_load_pif_from_disc_table_pal();
    T1_MODE = 0x82;
    T1_COUNT = 0;
    req_reset_queue(&g_request_queue);
}

void gfx_call_sync_helper(void);

/* Calls cam_init_scene_state, which fills the lighting data block. */
void credits_begin_pal(void)
{
  cam_init_scene_state();
  return;
}

/* Calls gfx_restore_draw_position. */
void credits_end_pal(void)
{
  gfx_restore_draw_position();
  return;
}
