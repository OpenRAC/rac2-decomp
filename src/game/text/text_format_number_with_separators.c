#include "common.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "structs/dma_regs.h"

extern int sprintf(char *, char *, ...);

extern char g_str_number_millions_format[];

extern char g_str_number_thousands_format[];

extern char g_str_number_plain_format[];

extern void spin_wait(int value);

extern int g_packet_buffer_index_l06 __attribute__((sda));

extern int g_packet_buffer_size_l06 __attribute__((sda));

extern int g_packet_buffer_offset_l06 __attribute__((sda));

extern int g_packet_buffer_table_l06[];

extern int D_L06_001B2F88_5 __attribute__((sda));

extern int g_scratch_buffer_l06 __attribute__((sda));

extern int g_scratch_buffer_end_l06 __attribute__((sda));

/* shared native body of family bc82131e */
/* Writes a number as text, with a space or comma between each group of three digits. */
void text_format_number_with_separators(char *dst, int value)
{
    if (value > 999999)
        sprintf(dst, g_str_number_millions_format, value / 1000000, (value / 1000) % 1000, value % 1000);
    else if (value >= 1000)
        sprintf(dst, g_str_number_thousands_format, value / 1000, value % 1000);
    else
        sprintf(dst, g_str_number_plain_format, value);
}


extern volatile int g_special_items_bought_flags[] __attribute__((sda));
extern void shop_mark_item_owned(int);

/* Marks each special weapon bought this visit as owned in the shop list, then clears the
   flag that triggered it. */
void shop_mark_bought_special_items_owned(void)
{
    if (g_special_items_bought_flags[0] & 1) shop_mark_item_owned(ITEM_BOMB_GLOVE);
    if (g_special_items_bought_flags[0] & 2) shop_mark_item_owned(ITEM_WALLOPER);
    if (g_special_items_bought_flags[0] & 4) shop_mark_item_owned(ITEM_DECOY_GLOVE);
    if (g_special_items_bought_flags[0] & 8) shop_mark_item_owned(ITEM_VISIBOMB);
    if (g_special_items_bought_flags[0] & 16) shop_mark_item_owned(ITEM_TESLA_CLAW);
    g_special_items_bought_flags[0] &= ~128;
}


extern int g_shop_preview_vendor_state[];

/* Stops the shop preview and clears its two active flags. */
void shop_clear_preview(void) { load_request_disc_read_break(); g_shop_preview_vendor_state[0x23] = 0; g_shop_preview_vendor_state[0x22] = 0; }


typedef struct { int key; int value; } ShopClearPreviewEntry;
extern ShopClearPreviewEntry g_lookup_key_table[];

/* Looks up a key in the table and returns its matching value, or -1 if it is not there. */
int game_lookup_table_value_by_key(int key)
{
    if (g_lookup_key_table[0].key >= 0) {
        ShopClearPreviewEntry *entry = g_lookup_key_table;
        ShopClearPreviewEntry *end = entry + 28;
        do {
            if (key == entry->key)
                return entry->value;
            entry++;
        } while (((int)entry < (int)end) & (entry->key >= 0));
    }
    return -1;
}


extern int game_lookup_table_value_by_key(int);
extern unsigned char g_game_flag_table[];
/* Checks one bit of the save byte that belongs to a key; returns 1 if it is set. */
int save_test_flag_bit_2(int key, int bit)
{
    int index = game_lookup_table_value_by_key(key);
    if (index >= 0) {
        unsigned char value = g_game_flag_table[index] & (1 << bit);
        g_game_flag_table[index] = value;
        return value != 0;
    }
    return 0;
}

/* The registers of the DMA channel to VU0. */
#define DMA_VIF0_CONTROL 0x10008000
#define DMA_VIF0_COUNT 0x10008020
#define DMA_VIF0_TAG 0x10008030
#define DMA_START_CHAIN 0x145 /* from the memory, with tags that go to the VIF too */

/* Starts a transfer on DMA channel 0 from the given list address and waits until it is done. */
/* rac1-decomp src/game/render/vuchain.c: VU0_loadMicroProgram() */
void VU0_loadMicroProgram(long *program) {
    while (HW_REG(DMA_VIF0_CONTROL) & DMA_BUSY) {
        spin_wait(16);
    }
    HW_REG(DMA_VIF0_COUNT) = 0;
    HW_REG(DMA_VIF0_TAG) = (unsigned int)program & PHYSICAL_ADDRESS;
    HW_REG(DMA_VIF0_CONTROL) = DMA_START_CHAIN;
    while (HW_REG(DMA_VIF0_CONTROL) & DMA_BUSY) {
        spin_wait(16);
    }
}

/* shared native body of family 74e6a904f3b4f71c (default profile) */
/* Switches to the other of the two packet buffers and works out where drawing into it starts. */
void VU1_swapChain(void)
{
    int nextBuffer;
    int target;
    int offset;
    int bufferStart;

    nextBuffer = 1 - g_packet_buffer_index_l06;
    target = g_packet_buffer_size_l06;
    offset = g_packet_buffer_offset_l06;
    g_packet_buffer_index_l06 = nextBuffer;
    bufferStart = g_packet_buffer_table_l06[nextBuffer];
    target = bufferStart + g_packet_buffer_size_l06;
    D_L06_001B2F88_5 = bufferStart;
    target = target - offset;
    g_scratch_buffer_l06 = target;
    g_scratch_buffer_end_l06 = target - 8192;
}
