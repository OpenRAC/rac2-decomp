#include "common.h"
#include "structs/draw.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "structs/disc_table.h"

/* tex_load_pack_to_vram_us2, the USA v2.00 copy of tex_load_pack_to_vram: the same C, where the
   four pack flags sit 8 bytes higher. */

typedef struct { long w[12]; } GsLoadImage __attribute__((aligned(16)));
extern int sceGsExecLoadImage(GsLoadImage *, void *);
extern DiscTable g_disc_table;
extern unsigned long long g_tex_fill_table[] __attribute__((sda));

/* Boot data words reached at their fixed addresses, which gives the retail
   code's absolute (lui) addressing. */
#define LOAD_BUFFER (*(int **)0x001A7294)
#define LOAD_COUNT (*(int *)0x001A7298)
#define CLUT_VRAM (*(int *)0x001A72E8)
#define IMAGE_VRAM (*(int *)0x001A72F8)
#define PACK_FLAG_5 (*(unsigned char *)0x001A7A52)
#define PACK_FLAG_6 (*(unsigned char *)0x001A7A51)
#define PACK_FLAG_7 (*(unsigned char *)0x001A7A53)
#define PACK_FLAG_8 (*(unsigned char *)0x001A7A4A)

/* A texture record of the pack: width and height, a 16x16 CLUT and the 8-bit
   image after it. */
typedef struct {
    int pad00[2];
    int width;       /* 0x08 */
    int height;      /* 0x0C */
    int pad10[4];
    char clut[0x400]; /* 0x20 */
    char pixels[1];   /* 0x420 */
} TextureRecord;

/* Loads the texture pack of a program: see tex_load_pack_to_vram. */
void tex_load_pack_to_vram_us2(int pack)
{
    GsLoadImage work;
    TextureRecord *record;
    char *clut;
    int *buffer;
    int *cursor;
    int i;
    int clut_page;
    int image_page;
    int tbw;
    int n;
    int clut_vram;
    int image_vram;
    unsigned long long tag;
    unsigned long long f;
    unsigned long long a;

    VU1_syncChain(CHAIN_END);
    buffer = LOAD_BUFFER;
    snd_pump_music_and_disc_read(1);

    if (PACK_FLAG_6)
        pack = 6;
    else if (PACK_FLAG_8)
        pack = 8;
    else if (PACK_FLAG_7)
        pack = 7;
    else if (PACK_FLAG_5)
        pack = 5;

    cursor = buffer + 1;
    load_read_disc_with_pause(buffer, g_disc_table.armor[pack].textures.sector + g_disc_table.skins_base,
                  g_disc_table.armor[pack].textures.size);

    image_vram = IMAGE_VRAM;
    LOAD_COUNT = buffer[0];
    clut_vram = CLUT_VRAM;

    for (i = 0; i < LOAD_COUNT; i++) {
        record = (TextureRecord *)((char *)buffer + *cursor);
        clut_page = clut_vram >> 8;
        clut = record->clut;
        sceGsSetDefLoadImage(&work, clut_page, 1, 0, 0, 0, 16, 16);
        FlushCache(0);
        sceGsExecLoadImage(&work, clut);
        gfx_wait_paths_idle(0, 0);
        clut_vram += 0x400;
        n = log2dim(record->width);
        tbw = record->width >> 6;
        if (tbw < 1)
            tbw = 1;
        image_page = image_vram >> 8;
        sceGsSetDefLoadImage(&work, image_page, tbw, 0x1B, 0, 0, record->width, record->height);
        FlushCache(0);
        sceGsExecLoadImage(&work, record->pixels);
        gfx_wait_paths_idle(0, 0);
        a = ((unsigned long long)n << 26) | 0x1B00000;
        tag = (unsigned long long)image_page | ((unsigned long long)tbw << 14);
        tag |= a;
        tag |= (unsigned long long)n << 30;
        f = ((unsigned long long)clut_page << 37) | 0x400000000ULL;
        tag |= f;
        g_tex_fill_table[i] = tag | 0x8000000000000000ULL;
        image_vram += record->width * record->height * 4;
        cursor++;
    }

    load_read_disc_with_pause(buffer, g_disc_table.armor[pack].model.sector + g_disc_table.skins_base,
                  g_disc_table.armor[pack].model.size);
}
