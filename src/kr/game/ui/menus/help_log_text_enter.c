#include "common.h"
#include "structs/music.h"
#include "moby_classes.h"
#include "structs/gs_packet.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/menu.h"
#include "structs/disc_table.h"
#include "globals/subtitle_state.h"
#include "structs/ui/help_log_text_enter.h"

extern DiscTable g_disc_table;
extern DiscHeldItem g_menu_chunk_table[] MACRO_ADDR;
extern MenuSystem g_menu_system;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x24];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x14];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
} HelpLogTextEnterMenu;

/* Starts the block load: clears the loader's saved values and marks the chunk slots whose key is below the limit. */
int help_log_text_enter_kr(HelpLogTextEnterMenu *menu)
{
    int length;
    int i;
    unsigned int *key;
    unsigned int *flags;

    menu_stream_chunk_table_init(1);
    menu->unk_54 = 0;
    menu->unk_38 = 0;
    flags = &g_menu_chunk_table[0].model.sector;
    key = &g_menu_chunk_table[0].oclass;
    for (i = 0; i < 5; i++) {
        if (*key != 0 && *key < g_menu_system.picture_buffer)
            *flags |= 2;
        flags += 2;
        key += 2;
    }
    menu->unk_50 = 0;
    menu->unk_10 |= 4;
    return 0;
}
extern int g_subtitle_entries __attribute__((sda));
extern int g_block_load_object_word;

/* Finishes the loader: stops a running read, then stores the loaded block values. */
int help_log_text_leave_kr(HelpLogText *object)
{
    if (g_music_state.read_state != 0 && object->state == 3)
        load_request_disc_read_break();
    menu_stream_chunk_table_init(1);
    {
        int value = object->saved_base;
        if (value != 0) {
            g_block_load_object_word = object->saved_count;
            g_subtitle_entries = value;
        }
    }
    return 0;
}

extern unsigned char g_language MACRO_ADDR;
extern SubtitleState g_subtitle_state;
extern int g_data_header_offset_kr SDATA(g_data_header_offset_kr);

/* Advances the loader: reads the offset table, then the block for the current language, and unpacks and relocates its entries. */
int help_log_text_update_kr(char *menu)
{
    Loader *loader = (Loader *)menu;

    switch (loader->state) {
    case 4:
    case 5:
        break;
    case 0:
        g_data_header_offset_kr = 0;
        if (g_music_state.read_state == 0) {
            if (load_start_disc_read(g_menu_system.help_text_buffer, g_disc_table.help_log_pictures.sector + g_disc_table.menu_base, 1))
                loader->state = 1;
            else
                loader->state = 5;
        }
        break;
    case 1:
        if (g_music_state.read_state == 0)
            loader->state = 2;
        break;
    case 2:
        if (g_music_state.read_state == 0) {
            int data = g_menu_system.help_text_buffer;
            int offset = ((int *)data)[g_language];

            g_data_header_offset_kr = offset % 0x800;
            if (load_start_disc_read(data, g_disc_table.help_log_pictures.sector + g_disc_table.menu_base + offset / 0x800, 100))
                loader->state = 3;
            else
                loader->state = 5;
        }
        break;
    case 3:
        if (g_music_state.read_state == 0) {
            char *data = g_menu_system.help_text_buffer;
            int *header = (int *)(data + g_data_header_offset_kr);
            int count = *header++;
            int size = *header++;
            char *base;
            int i;

            mem_copy_aligned(data, header, ((size + 3) & ~3) - 8);
            loader->saved_base = g_subtitle_entries;
            loader->saved_count = g_subtitle_state.count;
            g_subtitle_state.count = count;
            base = g_menu_system.help_text_buffer;
            g_subtitle_entries = (int)base;
            for (i = 0; i < g_subtitle_state.count; i++) {
                int reloc = (int)base - 8;

                ((int *)base)[i * 4] += reloc;
            }
            loader->state = 4;
            loader->flags &= ~4;
        }
        break;
    }
    return 0;
}
