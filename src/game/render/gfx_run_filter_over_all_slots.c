#include "common.h"
#include "structs/point_light.h"
#include "globals/request_queue.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/math.h"
#include "game/ui.h"
#include "structs/disc_table.h"
#include "structs/level_memory.h"
#include "globals/hero_moby_default.h"

extern LevelMemory g_level_memory;
extern char g_ram_end[];
extern int g_packet_buffer_size[] __attribute__((sda));
extern char g_free_memory_start[];
extern char g_memory_areas_top[];

typedef struct {
    unsigned long long words[2];
} __attribute__((aligned(16))) ParserScratch;

extern unsigned char g_light_part_records[];
extern unsigned short *list_ties_in_light(unsigned short *, unsigned short *, int, ParserScratch *);
extern unsigned short *list_shrubs_in_light(unsigned short *, unsigned short *, int, ParserScratch *);
extern unsigned short *list_tfrags_in_light(unsigned short *, unsigned short *, int, ParserScratch *);

extern int help_is_id_value_in_mapping_range(int a, char *b);

/* Qwen draft (branch qwen/autonomy, d969a356), checked by tools/check.py */
void cam_init_scene_state(void);

/* loops 56 times calling a two-argument helper and, unless the current index is zero, a second one-argument helper with that index. */
void gfx_run_filter_over_all_slots(char *query)
{
    int i;

    for (i = 0; i < 56; i++) {
        if (help_is_id_value_in_mapping_range(i, query) == 0)
            continue;
        if (i != 0)
            help_store_id_in_slot_list(i);
    }
}

typedef struct { int source, length, destination, flags; } Request;
extern int iop_load_module_buffer_no_result(int, int, int);

/* Sends a block of memory to the IOP with a DMA request and waits until it is done. Returns 1 on success, 0 on failure. */
int iop_send_block(int source, int destination, int length)
{
    Request request;
    int handle;
    int result = 1;
    request.source = source;
    request.destination = destination;
    request.length = length;
    request.flags = 0;
    handle = sceSifSetDma(&request, 1);
    if (handle) {
        while (sceSifDmaStat(handle) >= 0) {}
        if (iop_load_module_buffer_no_result(length, 0, 0) < 0)
            result = 0;
    }
    return result;
}

/* Works out where each big memory area starts and stores the addresses in one table. */
void InitMemSlots(void)
{
    LevelMemory *memory = &g_level_memory;
    unsigned int start, size;

    memset(memory, 0, 0x9C);
    memory->ram_start = 0;
    memory->program = 0x100000;
    start = ((unsigned int)g_free_memory_start + 0x3FFF) & ~0x3FFF;
    memory->start = start;
    memory->draw_lists[0] = start;
    size = g_packet_buffer_size[0];
    memory->draw_lists[1] = memory->draw_lists[0] + size;
    memory->work = memory->draw_lists[1] + size;
    memory->assets = memory->work + memory->program;
    memory->ui_end = (unsigned int)g_memory_areas_top - 0x8000;
    memory->ui = memory->ui_end - 0x40000;
    memory->unk_7C = memory->ui - 0x64000;
    memory->armor_class = memory->unk_7C - 0x2C000;
    memory->wrench_class = memory->armor_class - 0x8000;
    memory->end = memory->assets;
    memory->stack = (unsigned int)g_ram_end - 0x4000;
    memory->ship_class = memory->wrench_class - 0x14000;
    memory->classes = memory->ship_class;
    memory->debug[0] = 0x07000000;
    memory->debug[1] = 0x07100000;
    memory->debug[2] = 0x07180000;
    memory->debug[3] = 0x07200000;
}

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
extern int iop_remote_cmd_send3(int, int, int);
extern int iop_remote_cmd_send1(int);
extern void iop_init_remote_buffer_server(void);
extern void pad_init_ports(void);
extern void mc_show_message_on_problem(void);
extern void ResetSoundState(void);
extern void InitFileLoadSystem(void);
extern void load_clear_class_cache_table(void);
extern int console_get_region(void);
extern int sceGsExecLoadImage(void *, void *);
extern void tex_load_pif_from_disc_table(void);

extern char g_str_iop_reboot_image[];   /* path of the IOP reboot image */
extern char g_str_rebooted_iop[];   /* "Rebooted IOP" */
extern char g_str_loaded_irx_modules[];   /* "loaded irx modules" */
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

/* The boot's one-time setup, RAC1's InitOnce: reboots the IOP, sets up video and the VU, loads
   the compressed module table from the disc and starts the IOP modules in it, sets up the
   memory areas and sound, and clears a small image. */
void InitOnce(void)
{
    char buffer[2048];
    char *image;
    char *scratch;
    LevelMemory *memory;
    int handle;
    int mode;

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
    g_is_pal_video = 0;
    save_build_file_names(buffer);
    VU0_loadMicroProgram(g_iop_send_dma_block);
    load_disc_table(g_ram_end - 0xFE8C);
    image = (char *)((((unsigned int)g_free_memory_start + 0x3FFF) & ~0x3FFF) + 0x2C0000);
    scratch = g_ram_end - 0x8000 - (g_disc_table.iop_modules.size << 11);
    load_start_request(g_disc_table.iop_modules.sector + g_disc_table.misc_base, g_disc_table.iop_modules.size, scratch);
    FlushCache(0);
    fast_decompress(scratch, image);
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
    tex_load_pif_from_disc_table();
    T1_MODE = 0x82;
    T1_COUNT = 0;
    req_reset_queue(&g_request_queue);
}

/* Calls cam_init_scene_state, which fills the lighting data block. */
void credits_begin(void)
{
  cam_init_scene_state();
  return;
}

extern void gfx_restore_draw_position(void);

/* Calls gfx_restore_draw_position. */
void credits_end(void) {
    gfx_restore_draw_position();
}

/* Does nothing. */
void gfx_empty_stub(void)
{
}

typedef struct {
    float color[3];
    float radius;
    float position[3];
    float range;
} LightDef;

typedef struct {
    char pad0[0xC];
    char *buffer;
    int active;
    char pad14[0x30 - 0x14];
} LightSlot;

extern char g_light_buffers[];
extern PointLight g_point_lights[];
extern char g_point_light_states[];

/* Adds a point light with the given position, range, radius and color. Returns its slot number, or -1 if all 8 slots are used. */
int gfx_add_point_light(float *position, float range, float radius, int color)
{
    LightDef *def;
    LightSlot *slot;
    int i;

    for (i = 0; i < 8; i++) {
        if (((LightSlot *)g_point_light_states)[i].active == 0) {
            break;
        }
    }
    if (i == 8) {
        return -1;
    }
    def = (LightDef *)&g_point_lights[i];
    slot = (LightSlot *)(g_point_light_states + i * 0x30);
    qcopy(def->position, position);
    def->range = range;
    def->color[0] = IntToFloat(color & 0xFF) * 0.0078125f;
    def->color[1] = IntToFloat((color >> 8) & 0xFF) * 0.0078125f;
    def->color[2] = IntToFloat((color >> 16) & 0xFF) * 0.0078125f;
    def->radius = radius;
    FastMemZero16(slot, 0x30);
    slot->active = 1;
    slot->buffer = g_light_buffers + (i << 10);
    return i;
}

extern char g_point_light_states[];

/* Frees a point light slot and clears its data. */
void gfx_free_point_light(int index) {
    if ((unsigned int)index >= 8)
        return;
    gfx_flush_light_part_indices(index);
    FastMemZero16(&g_point_lights[index], 0x20);
    FastMemZero16((void *)(g_point_light_states + index * 0x30), 0x30);
}

/* Splits the light's data into its three sections and records where each one starts and how long it is. */
void CreatePointLight(int index)
{
    unsigned char *record = g_light_part_records + index * 0x30;
    unsigned short *position = *(unsigned short **)(record + 0xC);
    unsigned short *end = position + 0x200;
    LightDef *def = (LightDef *)&g_point_lights[index];
    ParserScratch *scratch = (ParserScratch *)def->position;
    ParserScratch scratchCopy;
    qcopy(&scratchCopy, scratch);

    if (position < end) {
        *(short *)record = 0;
        position = list_ties_in_light(position, end, index, scratch);
        *(short *)(record + 2) = (position - *(unsigned short **)(record + 0xC));
        if (position < end) {
            *(short *)(record + 4) = (position - *(unsigned short **)(record + 0xC));
            position = list_shrubs_in_light(position, end, index, scratch);
            *(short *)(record + 6) = (position - *(unsigned short **)(record + 0xC)) - *(unsigned short *)(record + 4);
            if (position < end) {
                *(short *)(record + 8) = (position - *(unsigned short **)(record + 0xC));
                position = list_tfrags_in_light(position, end, index, scratch);
                *(short *)(record + 0xA) = (position - *(unsigned short **)(record + 0xC)) - *(unsigned short *)(record + 8);
            }
        }
    }
}
