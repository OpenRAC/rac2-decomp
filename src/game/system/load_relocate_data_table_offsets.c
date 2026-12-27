#include "common.h"

/* A -G8 unit (the profile from the file's name): a plain extern of at most eight bytes is then
   one assembler operand, and with its .extern only at the end of the file the assembler
   expands it to the retail's absolute lui + load through the destination register. -G0
   splits the address into a high-part register of its own. */

extern u8 g_language;
extern char g_fading_text_style[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 *table;
    /* 0x0C */ u8 *entries;
    /* 0x10 */ s32 count;
} LoadRelocateDataTableOffsetsData;

/* Turns the offsets in a loaded data table into real addresses so the entries can be used directly. */
void load_relocate_data_table_offsets(void)
{
    LoadRelocateDataTableOffsetsData *data = g_fading_text_style;
    int i = 0;
    int *table = data->table;
    char *language_table = (char *)table + table[g_language];
    int count = *(int *)language_table;

    data->entries = language_table + 8;
    data->count = count;
    for (i = 0; i < data->count; i++) {
        char *entries = data->entries;
        char *base = entries - 8;

        *(int *)(entries + i * 16) = *(int *)(entries + i * 16) + (int)base;
    }
}
