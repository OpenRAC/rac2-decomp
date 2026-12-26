#include "common.h"

/* A -G8 unit (the profile from the file's name): a plain extern of at most eight bytes is then
   one assembler operand, and with its .extern only at the end of the file the assembler
   expands it to the retail's absolute lui + load through the destination register. -G0
   splits the address into a high-part register of its own. */

extern u8 g_language;
extern char Fd8e166aa_D_001B7F80[];

/* Turns the offsets in a loaded data table into real addresses so the entries can be used directly. */
void load_relocate_data_table_offsets(void)
{
    char *data = Fd8e166aa_D_001B7F80;
    int i = 0;
    int *table = *(int **)(data + 8);
    char *language_table = (char *)table + table[g_language];
    int count = *(int *)language_table;

    *(char **)(data + 0xC) = language_table + 8;
    *(int *)(data + 0x10) = count;
    for (i = 0; i < *(int *)(data + 0x10); i++) {
        char *entries = *(char **)(data + 0xC);
        char *base = entries - 8;

        *(int *)(entries + i * 16) = *(int *)(entries + i * 16) + (int)base;
    }
}
