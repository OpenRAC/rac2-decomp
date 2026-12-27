#include "common.h"
#include "structs/ui.h"
#include "structs/collision.h"

extern UiState *g_ui_l00;

extern void UpdateBoltCounter(int);

extern void DrawBoltCounterDeltas(int);

/* Calls the bolt counter update only when the level has the counter enabled. */
void hud_update_bolt_counter_if_enabled(int argument)
{
    if ((int)g_ui_l00 != 0) {
        UpdateBoltCounter(argument);
    }
}

/* Calls the bolt counter delta drawing only when the level has the counter enabled. */
void hud_draw_bolt_counter_deltas_if_enabled(int argument)
{
    if ((int)g_ui_l00 != 0) {
        DrawBoltCounterDeltas(argument);
    }
}

typedef struct LoadSlots {
    char pad00[0x34];
    int slot[4];
} LoadSlots;

extern LoadSlots g_load_slots;
extern int g_active_load_slot __attribute__((sda));

/* The level's copy of the load-slot release: same body as load_release_class_cache_slot with the slot cursor in the level's small data. */
void load_release_slot(int *entry, int doRelease)
{
    if (doRelease != 0) {
        if (entry[1] >= 0) {
            g_load_slots.slot[entry[1]] = entry[0];
            if (entry[1] == g_active_load_slot) {
                g_active_load_slot = entry[1] ^ 1;
            }
        }
    }
    *entry = -1;
}

/* A relocatable pointer block: `count` items whose `ptr` fields hold offsets from the block start. */
typedef struct RelocItem {
    int pad00[3];
    int ptr;
} RelocItem;

typedef struct RelocBlock {
    int count;
    int pad04[3];
    RelocItem items[1];
} RelocBlock;

extern CollisionHit g_collision_hit_l00;

/* The same two pointers under two names: the stores of 0 are absolute `lui $at` stores in retail, the others $gp-relative. */
extern RelocBlock *g_reloc_block_first __attribute__((section(".sdata")));

extern RelocBlock *g_reloc_block_second __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} LevelRelocateHeaderBlocksHeader;

/* Publishes the three blocks a header's offsets select and relocates the second and third. */
void level_relocate_header_blocks(u8 *header)
{
    if (*(int *)header != 0)
        (u32)g_collision_hit_l00.mesh = (u32)(header + *(int *)header);
    if (((LevelRelocateHeaderBlocksHeader *)header)->unk_04 != 0) {
        int i;

        g_reloc_block_first = (RelocBlock *)(header + ((LevelRelocateHeaderBlocksHeader *)header)->unk_04);
        for (i = 0; i < g_reloc_block_first->count; i++)
            g_reloc_block_first->items[i].ptr = (int)g_reloc_block_first + g_reloc_block_first->items[i].ptr;
    } else {
        g_reloc_block_first = 0;
    }
    if (((LevelRelocateHeaderBlocksHeader *)header)->unk_08 != 0) {
        int i;

        g_reloc_block_second = (RelocBlock *)(header + ((LevelRelocateHeaderBlocksHeader *)header)->unk_08);
        for (i = 0; i < g_reloc_block_second->count; i++)
            g_reloc_block_second->items[i].ptr = (int)g_reloc_block_second + g_reloc_block_second->items[i].ptr;
    } else {
        g_reloc_block_second = 0;
    }
}

typedef struct {
    unsigned long long data;
    unsigned long long tag1;
    unsigned long long tag2;
} Packet;

extern unsigned long long g_gs_packet_data;
extern unsigned int g_current_weapon_channel;
extern void *g_load_base_pointer_l00[];
extern Packet g_tex_draw_packets_l00[];
extern unsigned long long g_gs_register_packet_data_l00 __attribute__((sda));
extern void tex_relocate_render_groups(void *, int, void *);

/* Writes a GS register packet from the given value and sends it for drawing. */
void gfx_send_gs_register_packet(unsigned int value)
{
    g_current_weapon_channel = value;
    g_tex_draw_packets_l00[0].data = g_gs_packet_data;
    g_tex_draw_packets_l00[0].tag1 = 0x0000FFA0000000E0ULL;
    g_tex_draw_packets_l00[0].tag2 = 0x0040000400004000ULL;
    tex_relocate_render_groups(g_load_base_pointer_l00[0], 0, &g_gs_register_packet_data_l00);
}
