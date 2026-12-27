#include "common.h"
#include "enums/text_id.h"
#include "structs/gs_packet.h"
#include "enums/game_mode.h"
#include "game/save.h"
#include "game/render.h"


/* -G8 sibling for src/game/ui/menus/menu_always_return_true.c: the two argument words go out through
   $gp, so this body needs the small-data addressing mode. */


extern void SetBackgroundColor(int, int, int);

extern int g_scene_switch_moby __attribute__((sda));
extern int g_moby_hide_mode_b __attribute__((sda));

extern int g_world_draw_callback_count[] __attribute__((sda));
extern char *g_moby_pool_start;
extern char *g_moby_pool_last;

extern char *g_dma_packet_cursor;
extern int g_shadow_pass_table[2] __attribute__((sda));
extern char g_shadow_packet_records[];
extern void shadow_draw_pass(int, int);

/* moby_show_all is here for the compiler, not for $gp: the SDK compiler of
   src/game/ui/menus/menu_always_return_true.c does not rotate the loop the way retail does. The first
   call returns a word the original keeps in $v0, which is what puts the base
   pointer in $v1. */

/* The globals this function reads are above the resident data: their addresses
   differ from program to program, so they have no address in their names. */
extern int g_moby_show_background_params[];
extern char *g_moby_show_pool_end;
extern char *g_moby_show_pool_start;

/* Shows every game object again by clearing the hidden mark on each one. */
void moby_show_all(void)
{
    char *start;
    char *end;
    char *p;

    game_mode_end(0, 0);
    SetBackgroundColor(g_moby_show_background_params[0x8F], g_moby_show_background_params[0x90], g_moby_show_background_params[0x91]);
    start = g_moby_show_pool_start;
    end = g_moby_show_pool_end;
    for (p = start; p < end; p += 0x100) {
        *(unsigned short *)(p + 0x34) &= 0xFF7F;
    }
}

/* Adds a shadow drawing step to the packet list and starts it. */
void gfx_shadow_submit_packet(int pass, int tableIndex, int recordIndex)
{
    DMA_WORD_TAG(g_dma_packet_cursor) = DMA_REF(3);
    DMA_WORD_ADDR(g_dma_packet_cursor) = (int)(g_shadow_packet_records + recordIndex * 0x30);
    DMA_WORD_VIF0(g_dma_packet_cursor) = 0x13000000;
    DMA_WORD_VIF1(g_dma_packet_cursor) = VIF_DIRECT(3);
    g_dma_packet_cursor = g_dma_packet_cursor + 0x10;
    shadow_draw_pass(pass, g_shadow_pass_table[tableIndex]);
}

/* Hides every game object by setting a hidden mark on each one, and remembers the two arguments. */
void moby_hide_all(int firstArg, int secondArg)
{
    char *start;
    char *end;
    char *p;

    game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK, 0, 0, 0);
    g_moby_hide_mode_b = secondArg;
    g_scene_switch_moby = firstArg;
    g_world_draw_callback_count[0] = 0;
    SetBackgroundColor(0, 0, 0);
    start = g_moby_pool_start;
    end = g_moby_pool_last;
    for (p = start; p < end; p += 0x100) {
        *(unsigned short *)(p + 0x34) |= 0x80;
    }
}

extern char *g_dma_list_tail;
extern int g_dma_list_max_size __attribute__((section(".sdata")));
extern void *g_vram_cursor __attribute__((sda));
extern char g_str_display_list_size[];
extern int BuildShrubTextureDma(void *);
extern void STUB_printf(const char *, ...);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 g_dma_packet_cursor;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} GfxLinkDisplayListsTrackSizeSaved;

/* Links the two graphics packet lists together, checks how big the frame got, warns if it is too large and keeps the biggest size seen. */
void gfx_link_display_lists_track_size(void)
{
    char *other = g_dma_list_tail;
    GfxLinkDisplayListsTrackSizeSaved *saved = g_dma_packet_cursor;
    char *next;
    int size;
    g_dma_packet_cursor = (u8 *)saved + 16;
    *(unsigned int *)other = 0x20000000;
    DMA_WORD_ADDR(g_dma_list_tail) = (int)g_dma_packet_cursor;
    DMA_WORD_VIF0(g_dma_list_tail) = 0;
    DMA_WORD_VIF1(g_dma_list_tail) = 0;
    size = BuildShrubTextureDma(g_vram_cursor);
    gfx_append_vu1_preset_a();
    if (size > 0x400000)
        STUB_printf(g_str_display_list_size);
    if (g_dma_list_max_size < size)
        g_dma_list_max_size = size;
    DMA_WORD_TAG(g_dma_packet_cursor) = 0x20000000;
    next = g_dma_list_tail + 16;
    DMA_WORD_ADDR(g_dma_packet_cursor) = (int)next;
    DMA_WORD_VIF0(g_dma_packet_cursor) = 0;
    DMA_WORD_VIF1(g_dma_packet_cursor) = 0;
    g_dma_packet_cursor = g_dma_packet_cursor + 16;
    *(unsigned int *)saved = 0x20000000;
    saved->g_dma_packet_cursor = (int)g_dma_packet_cursor;
    saved->unk_08 = 0;
    saved->unk_0C = 0;
}

extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern const char g_str_two_string_fmt[];
extern const char g_str_localized_text_fmt[];
extern struct { int text; int pad; } g_menu_text_id_table[];

/* Builds the text for a location name into the buffer. Most locations get a prefix word first. */
char *text_format_location_name(char *buf, int kind) {
    int flag;

    switch (kind) {
    case 2:
    case 5:
    case 10:
    case 23:
    case 24:
    case 25:
    case 26:
        flag = 0;
        break;
    default:
        flag = 1;
        break;
    }
    if (flag) {
        sprintf(buf, g_str_two_string_fmt, GetLocalizedString(TEXT_PLANET), GetLocalizedString(g_menu_text_id_table[kind].text));
    } else {
        sprintf(buf, g_str_localized_text_fmt, GetLocalizedString(g_menu_text_id_table[kind].text));
    }
    return buf;
}
