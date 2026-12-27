#include "common.h"
#include "structs/hud.h"
#include "structs/level_memory.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/moby.h"

extern int *g_level_data_ptr MACRO_ADDR;
extern int g_hud_bank_buffer_size_a[];
extern HudFile g_hud_group_size_table MACRO_ADDR;
extern char g_str_hud_alloc_file[], g_str_hud_bank_a[], g_str_hud_bank_b[], g_str_hud_bank_c[], g_str_hud_bank_d[];
extern LevelMemory g_level_memory;
extern void LinkHudBank(int, void *);

/* RAC1 loaders.c hud_load_banks supplies the arena layout and bank sequence. */
/* Loads the HUD graphics banks from the level archive into memory and sets up their tables and texture uploads. */
void hud_load_banks(void)
{
    int *root = g_level_data_ptr;
    int i, bank_size;
    unsigned int bank1_qwords, bank3_qwords, bank4_qwords, bank5_qwords;
    LevelMemory *memory;
    HudFileHeader *header;
    char *allocation_file;
    int *bank2_data;
    char *bank1_target;

    for (i = 0; i < 5; i++)
        g_hud_bank_buffer_size_a[i] = (root[9 + i * 2] + 63) & 0xffffffc0;
    allocation_file = g_str_hud_alloc_file;
    memory = &g_level_memory;
    bank_size = (root[7]+63)&0xffffffc0;
    header = hud_alloc_mem(bank_size, 0, allocation_file, 0x2ff);
    FastMemCopy(header, (void *)(root[6] + (int)root), bank_size);
    g_hud_group_size_table.header = header;
    g_hud_group_size_table.icons = (HudIcon *)((char *)header + header->icons_offset);
    bank1_target = (char *)(memory->draw_lists[1] + 0x60000);
    g_hud_group_size_table.frames = (HudFrame *)((char *)header + header->frames_offset);
    g_hud_group_size_table.palettes = (HudTexture *)((char *)header + header->palettes_offset);
    g_hud_group_size_table.images = (HudTexture *)((char *)header + header->images_offset);
    if (header->bank_size[0]) {
        bank1_qwords = ((root[9] + 63) & 0xffffffc0) >> 4;
        hud_unpack_bank_data(0, bank1_target);
        g_hud_group_size_table.header->bank_packed[0] = gfx_alloc_buffer_slot((void *)(root[8] + (int)root), bank1_qwords, bank1_qwords, g_str_hud_bank_a);
        Hud_SendResidentBank(0, bank1_target, 1);
    }
    if (g_hud_group_size_table.header->bank_size[1]) {
        bank2_data = hud_alloc_mem(g_hud_group_size_table.header->bank_size[1], 0, allocation_file, 0x327);
        hud_unpack_bank_data(1, bank2_data);
        FlushCache(0);
        LinkHudBank(1, bank2_data);
    }
    if (g_hud_group_size_table.header->bank_size[2]) {
        bank3_qwords = ((root[13] + 63) & 0xffffffc0) >> 4;
        g_hud_group_size_table.header->bank_packed[2] = gfx_alloc_buffer_slot((void *)(root[12] + (int)root), bank3_qwords, bank3_qwords, g_str_hud_bank_b);
    }
    if (g_hud_group_size_table.header->bank_size[3]) {
        bank4_qwords = ((root[15] + 63) & 0xffffffc0) >> 4;
        g_hud_group_size_table.header->bank_packed[3] = gfx_alloc_buffer_slot((void *)(root[14] + (int)root), bank4_qwords, bank4_qwords, g_str_hud_bank_c);
    }
    if (g_hud_group_size_table.header->bank_size[4]) {
        bank5_qwords = ((root[17] + 63) & 0xffffffc0) >> 4;
        g_hud_group_size_table.header->bank_packed[4] = gfx_alloc_buffer_slot((void *)(root[16] + (int)root), bank5_qwords, bank5_qwords, g_str_hud_bank_d);
    }
}
