#include "common.h"
#include "game/gameplay.h"
/* Reads `count` records of four words (two scaled positions and two ids) into the shared
   table of 16-byte entries, resetting the table cursor first. */
typedef struct {
    long long clear;
} Pad8;

typedef struct {
    Pad8 head;
    short b;
    short a;
    short c;
    short d;
} Entry;

extern int g_gfx_entry_count __attribute__((sda));
extern Entry g_texture_upload_params[];

/* Reads `count` records of four words into the texture upload table: two addresses or offsets
   stored in 16-byte units, then the width and height stored as base-2 logarithms. Clears each
   entry's 64-bit tag and leaves the number of records in g_gfx_entry_count. */
void gfx_load_texture_upload_params(int *records, int count) {
    for (g_gfx_entry_count = 0; g_gfx_entry_count < count; g_gfx_entry_count++) {
        int first_offset = *records++;
        int second_offset = *records++;
        int width = *records++;
        int height = *records++;
        g_texture_upload_params[g_gfx_entry_count].a = first_offset >> 4;
        g_texture_upload_params[g_gfx_entry_count].b = second_offset >> 4;
        g_texture_upload_params[g_gfx_entry_count].c = log2dim(width);
        g_texture_upload_params[g_gfx_entry_count].d = log2dim(height);
        g_texture_upload_params[g_gfx_entry_count].head.clear = 0;
    }
}

/* The sky definition (RAC1 loaders.c: relocate_sky_definition): its GIF pages
   and shells, reached through the current definition g_sky_shell_definition. */
typedef struct {
    long tag;
    short unk08;
    short unk0A;
    short log_width;
    short log_height;
} SkyPage;
/* A shell is a row of 0x20-byte records: a header holding the count, then one
   record per item whose first word is an offset to relocate. */
typedef struct {
    char *ptr;
    char pad04[0x1C];
} SkyShellItem;
typedef struct {
    int count;
    char pad04[0x1C];
} SkyShell;
typedef struct {
    int unk00;
    short unk04;
    short count;      /* 0x06: shells */
    int unk08;
    short npages;     /* 0x0C */
    short unk0E;
    SkyPage *pages;   /* 0x10 */
    char *unk14;
    char *unk18;
    char *unk1C;
    SkyShell *shells[1]; /* 0x20 */
} SkyDef;
extern SkyDef *g_sky_shell_definition __attribute__((section(".sdata")));

/* Relocates the sky definition s just loaded (its pointers are offsets from s)
   and makes it the current one: the page table and the +0x14/+0x18/+0x1C blocks
   (+0x1C only when present), then each GIF page, whose four words are rewritten
   in place as two 1/16 values, two log2dim results and a cleared tag, then
   each shell and the items in it. This unit has no strength reduction, so the
   item pointer retail walks is written out, set up behind the loop's guard. */
void RelocateSkyDefinition(SkyDef *sky)
{
    int i;

    g_sky_shell_definition = sky;
    sky->unk04 = 1;
    sky->pages = (SkyPage *)((char *)sky->pages + (int)sky);
    sky->unk14 = sky->unk14 + (int)sky;
    sky->unk18 = sky->unk18 + (int)sky;
    if (sky->unk1C != 0) {
        sky->unk1C = sky->unk1C + (int)sky;
    }
    {
        int *page_words = (int *)g_sky_shell_definition->pages;

        for (i = 0; i < g_sky_shell_definition->npages; i++) {
            int first_offset = *page_words++;
            int second_offset = *page_words++;
            int width = *page_words++;
            int height = *page_words++;

            g_sky_shell_definition->pages[i].unk0A = first_offset >> 4;
            g_sky_shell_definition->pages[i].unk08 = second_offset >> 4;
            g_sky_shell_definition->pages[i].log_width = log2dim(width);
            g_sky_shell_definition->pages[i].log_height = log2dim(height);
            g_sky_shell_definition->pages[i].tag = 0;
        }
    }
    {
        int j;

        for (j = 0; j < g_sky_shell_definition->count; j++) {
            SkyShell *shell;
            int k;

            g_sky_shell_definition->shells[j] = (SkyShell *)((char *)g_sky_shell_definition->shells[j] + (int)sky);
            shell = g_sky_shell_definition->shells[j];
            k = 0;
            if (k < shell->count) {
                SkyShellItem *item = (SkyShellItem *)shell;

                do {
                    item[1].ptr = item[1].ptr + (int)sky;
                    k++;
                    item++;
                } while (k < shell->count);
            }
        }
    }
}
