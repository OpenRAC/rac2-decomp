#include "common.h"
#include "structs/draw.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "globals/hero_moby_default.h"
#include "structs/moby.h"
#include "structs/disc_table.h"

typedef struct { long w[12]; } GsLoadImage __attribute__((aligned(16)));

typedef struct { int off, size; } UploadPair;

typedef struct { char p0[0x3e24]; int base; char p1[0x48f0-0x3e28]; UploadPair entries[1]; } UploadTable;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s16 unk_0C;
} LoadDiscTableTextureBase;

extern void tex_load_pack_to_vram_pal(int);
extern u8 *g_moby_classes_l03[];
extern unsigned char *g_level_pack_data;
extern int g_pal_stored_param[] __attribute__((sda));

/* tex_load_level_pack_pal, the PAL copy of tex_load_level_pack: the same C, where tex_load_pack_to_vram
   becomes tex_load_pack_to_vram_pal and 0x001A7290 becomes 0x001A7310. */
void tex_load_level_pack_pal(void *level)
{
    tex_load_pack_to_vram_pal(level);
    tex_build_draw_packets(level);
    load_copy_header_relocate_pointers(g_moby_classes_l03[0], g_level_pack_data);
    g_pal_stored_param[0] = (int)level;
}

extern short snd_pump_music_and_disc_read_pal(int);
extern int load_read_disc_with_pause_pal(void *, int, int);
extern int sceGsExecLoadImage(GsLoadImage *, void *);
extern DiscTable g_disc_table;
typedef struct { char p0[0x30]; int index; char p1[4]; long word; } UploadState;
extern HeroMobyDefault g_hero_moby_default;
extern int g_packet_buffer_table[];
extern int g_packet_buffer_index[] __attribute__((sda));
extern int g_vram_clut_second[] __attribute__((sda));
extern int g_vram_level_image_address[] __attribute__((sda));

/* Reads entry index of the disc table into the free one of the two buffers at
   g_packet_buffer_table, uploads its 16x16 CLUT (at +0x20) and 8-bit image (at +0x420, width
   and height at +8 and +0xC) to VRAM at the addresses in g_vram_clut_second and g_vram_level_image_address,
   and stores the image's GS TEX0 word and the index in g_hero_moby_default. */
void LoadDiscTableTexture_pal(int index)
{
    GsLoadImage packet;
    LoadDiscTableTextureBase *base;
    char *clut;
    UploadTable *table;
    int width, log;

    g_hero_moby_default.audio = index;
    VU1_syncChain(CHAIN_END);
    base = (char *)g_packet_buffer_table[1 - g_packet_buffer_index[0]];
    snd_pump_music_and_disc_read_pal(1);
    clut = (u8 *)base + 0x20;
    table = &g_disc_table;
    load_read_disc_with_pause_pal(base, table->entries[index].off + table->base, table->entries[index].size);
    sceGsSetDefLoadImage(&packet, g_vram_clut_second[0] >> 8, 1, 0, 0, 0, 16, 16);
    FlushCache(0);
    sceGsExecLoadImage(&packet, clut);
    gfx_wait_paths_idle(0, 0);
    log = log2dim(base->unk_08);
    width = base->unk_08 >> 6;
    if (width < 1)
        width = 1;
    sceGsSetDefLoadImage(&packet, g_vram_level_image_address[0] >> 8, width, 27, 0, 0, *(short *)(&base->unk_08), base->unk_0C);
    FlushCache(0);
    sceGsExecLoadImage(&packet, (u8 *)base + 0x420);
    gfx_wait_paths_idle(0, 0);
    {
        long image, tex, format, clut_base, word;

        image = (long)g_vram_level_image_address[0] >> 8;
        tex = image | ((long)width << 14);
        format = ((long)log << 26) | 0x1b00000L;
        tex |= format;
        tex |= (long)log << 30;
        clut_base = (((long)g_vram_clut_second[0] >> 8) << 37) | 0x400000000L;
        word = tex | clut_base;
        word |= 0x8000000000000000UL;
        ((Moby *)&g_hero_moby_default)->light = word;
    }
}
