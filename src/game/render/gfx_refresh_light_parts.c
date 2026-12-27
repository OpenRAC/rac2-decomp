#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/level_memory.h"
#include "structs/draw.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/loader_archives.h"
#include "structs/disc_table.h"
#include "globals/hero_moby_default.h"
#include "structs/gs_packet.h"
#include "structs/texture_record.h"

extern void VU1_syncChain(int);
extern int gfx_wait_paths_idle(int, int);
extern int load_is_class_cached(int value);
extern void load_select_segment_update_world(int index);

typedef struct { unsigned char count[4]; int groups, runs; } RenderHeader;
extern LevelMemory g_level_memory;
extern void tex_draw_batches(int *, char *, unsigned char *, int);

extern int *g_level_data_ptr __attribute__((section(".sdata")));
extern char g_load_memory_ceiling[];
extern int load_read_disc_sectors_blocking(int, int, int);

extern int g_tex_pack_range_index __attribute__((sda));
extern char g_tex_pack_data_buffer[];
extern int g_particle_texture_table[];

typedef struct { long w[12]; } GsLoadImage __attribute__((aligned(16)));
extern int sceGsExecLoadImage(GsLoadImage *, void *);
extern DiscTable g_disc_table;
extern unsigned long long g_tex_fill_table[] __attribute__((sda));

extern int snd_StreamSafeCdBreak(void);
extern int sceCdGetError(void);
extern void snd_print_status(void);
extern void snd_load_first_bank(void);
extern void snd_load_bank_entry(int);
/* The callee at 0x00132828 (the catalogue names it snd_ResolveBankXREFS). */
/* As in RAC1: the disc wait-frame count, a flag set once the load has
   been stepped back, and a mode word that is 1 until then. */
extern int g_cd_error_retry_count __attribute__((sda));
extern int g_cd_error_seen __attribute__((sda));
extern int g_load_read_mode __attribute__((sda));
extern LoaderArchives g_loader_archives __attribute__((sda));
extern int g_archive_end_address;
extern short g_load_header_flag[];
/* The two sound bank statuses: -1 while a load is pending. */
extern unsigned int g_load_relocate_a, g_load_relocate_b;

/* The class cache header: VRAM offsets of the slot's image (in words) and
   CLUT, the one material map entry and the slot. */
typedef struct {
    int image_offset;           /* 0x00 */
    short pad04[3];
    unsigned short clut_offset; /* 0x0A */
    short pad0C[2];
    short map;                  /* 0x10 */
    short slot;                 /* 0x12 */
} ClassCache;
extern ClassCache g_load_slots;
/* A loaded class: the count of its 32-byte entries at 0x0D and the table of
   them at 0x28. */
typedef struct {
    char pad00[0x1C];
    int f1C;
} ClassEntry;
/* The decode buffer; a texture part starts with a type word, has its width
   at 0x18 and its CLUT and pixels at 0x30 and 0x430. */
typedef struct { int type; } DecodeHeader;
extern DecodeHeader g_decode_header;
extern int g_decoded_image_width;
extern char g_decoded_image_buffer[];
extern char g_decoded_pixels[];
extern char g_str_class_cache_format[];
extern int g_vram_clut_third __attribute__((sda));
extern int g_vram_pixel_base __attribute__((sda));
extern int g_moby_class_count __attribute__((sda));
extern int g_class_cache_sizes[];
extern MobyClass *g_moby_classes[];
extern unsigned char g_moby_class_slots[];
extern int snd_send_cmd4a(void);
extern int snd_send_cmd4b(void);
extern void STUB_printf(const char *, ...);

extern int F46b43b72_FUN_002B7B18(int value, char *target);

extern int F46b43b72_D_001B8840[];

extern int F46b43b72_D_0014B540[];

typedef struct Table1 { char pad[19264]; DiscHeldItem slots[48]; } Table1;

typedef struct Table2 { char pad[52]; s32 slots[4]; } Table2;

extern Table1 Fee2b87d1_D_0014B540;

extern Table2 Fee2b87d1_D_00152CD0;

/* Frees the old part data of a light and rebuilds its sections. */
/* rac1-decomp src/core/kernel/exit.c: Exit() */
void gfx_refresh_light_parts(int status) {
    gfx_flush_light_part_indices();
    light_list_parts(status);
}

/* One slot of the moby-part table the loader walks: six 16-bit indices into a
   shared index array, and the array itself. The table's address differs from
   program to program, so it carries no address in its name. */
typedef struct {
    short idx0;
    short idx1;
    short idx2;
    short idx3;
    short idx4;
    short idx5;
    short *index;
    char pad[0x30 - 0x10];
} Part;

extern Part g_light_part_slots[];

extern int light_part_release_first(short *, short *, int);
extern int light_part_release_second(short *, short *, int);
extern int remove_light_from_tfrags_any(short *, short *, int);

/* Hands the three index pairs of one part-table entry to the routines that
   consume them and clears the indices. The index is a 32-bit one: the table
   holds eight entries. The three routines live at another address in every
   program, so they carry no address in their names. */
void gfx_flush_light_part_indices(int index)
{
    Part *part = g_light_part_slots + index;

    if (part->index) {
        light_part_release_first(part->index + part->idx0, part->index + part->idx0 + part->idx1, index);
        part->idx0 = 0;
        part->idx1 = 0;
        light_part_release_second(part->index + part->idx2, part->index + part->idx2 + part->idx3, index);
        part->idx2 = 0;
        part->idx3 = 0;
        remove_light_from_tfrags_any(part->index + part->idx4, part->index + part->idx4 + part->idx5, index);
        part->idx4 = 0;
        part->idx5 = 0;
    }
}

/* Texture ranges: the particle renderer (PartProc) hands this table to
   the toSPR DMA channel; C only ever writes it. */
typedef struct { int a, b; } TextureRange;
extern volatile TextureRange g_texture_ranges[];

/* Rebases the offset table of a loaded pack onto the copy of its data in
   g_tex_pack_data_buffer, then fills the texture range table from count four-word list
   entries. */
void tex_rebase_pack_fill_ranges(int *hdr, int base, int *list, int count)
{
    int n = hdr[0];
    int data_off = hdr[2];
    int data_size = hdr[3];
    int *entry = hdr + 4;
    int i;

    for (i = 0; i < n; i++, entry++) {
        if (*entry == 0)
            g_particle_texture_table[i] = (int)g_tex_pack_data_buffer;
        else
            g_particle_texture_table[i] = *entry - (data_off - (int)g_tex_pack_data_buffer);
    }
    mem_copy_aligned(g_tex_pack_data_buffer, (char *)hdr + data_off, data_size);
    for (g_tex_pack_range_index = 0; g_tex_pack_range_index < count; g_tex_pack_range_index++) {
        int src_page = base + *list++;
        int src_offset = *list++;
        int dst_page = base + *list++;
        int dst_size = *list++;

        g_texture_ranges[g_tex_pack_range_index].a = (src_page << 4) + src_offset;
        g_texture_ranges[g_tex_pack_range_index].b = (dst_page << 4) + log2dim(dst_size);
    }
}

/* Boot data words reached at their fixed addresses, which gives the retail
   code's absolute (lui) addressing. */
#define LOAD_BUFFER (*(int **)0x001A7294)
#define LOAD_COUNT (*(int *)0x001A7298)
#define CLUT_VRAM (*(int *)0x001A72E8)
#define IMAGE_VRAM (*(int *)0x001A72F8)
#define PACK_FLAG_5 (*(unsigned char *)0x001A7A4A)
#define PACK_FLAG_6 (*(unsigned char *)0x001A7A49)
#define PACK_FLAG_7 (*(unsigned char *)0x001A7A4B)
#define PACK_FLAG_8 (*(unsigned char *)0x001A7A42)

/* Loads the texture pack of a program (the caller passes the level number;
   four boot flags replace it with packs 5 to 8) from the disc table: the
   pack's second part into the load buffer, whose first word is a count and
   whose next words are offsets of texture records. Each record's 16x16 CLUT
   (at +0x20) and 8-bit image (at +0x420, width and height at +8 and +0xC)
   are uploaded to VRAM, the CLUT from the address in CLUT_VRAM and the
   image from the one in IMAGE_VRAM, and the record's TEX0 word is stored in
   g_tex_fill_table. The pack's first part then replaces the buffer's contents.
   The buffer, the count, the VRAM cursors and the flags are words addressed
   absolutely. */
void tex_load_pack_to_vram(int pack)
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

extern void tex_load_pack_to_vram(int);
extern void tex_build_draw_packets(void *);
extern u8 *g_moby_classes_l03[];
extern void load_copy_header_relocate_pointers(u8 *, u8 *);
extern unsigned char *g_level_pack_data;

/* Loads the texture pack of a level and its draw packets, then remembers the level number. */
void tex_load_level_pack(void *level)
{
    tex_load_pack_to_vram(level);
    tex_build_draw_packets(level);
    load_copy_header_relocate_pointers(g_moby_classes_l03[0], g_level_pack_data);
    *(int *)0x001A7290 = (int)level;
}

typedef struct { int off, size; } UploadPair;
typedef struct { char p0[0x3e24]; int base; char p1[0x48f0-0x3e28]; UploadPair entries[1]; } UploadTable;
extern HeroMobyDefault g_hero_moby_default;
extern int g_packet_buffer_table[];
extern int g_packet_buffer_index[] __attribute__((sda));
extern int g_vram_clut_second[] __attribute__((sda));
extern int g_vram_level_image_address[] __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s16 unk_0C;
} LoadDiscTableTextureBase;

/* Reads entry index of the disc table into the free one of the two buffers at
   g_packet_buffer_table, uploads its 16x16 CLUT (at +0x20) and 8-bit image (at +0x420, width
   and height at +8 and +0xC) to VRAM at the addresses in g_vram_clut_second and g_vram_level_image_address,
   and stores the image's GS TEX0 word and the index in g_hero_moby_default. */
void LoadDiscTableTexture(int index)
{
    GsLoadImage packet;
    LoadDiscTableTextureBase *base;
    char *clut;
    UploadTable *table;
    int width, log;

    g_hero_moby_default.audio = index;
    VU1_syncChain(CHAIN_END);
    base = (char *)g_packet_buffer_table[1 - g_packet_buffer_index[0]];
    snd_pump_music_and_disc_read(1);
    clut = (u8 *)base + 0x20;
    table = &g_disc_table;
    load_read_disc_with_pause(base, table->entries[index].off + table->base, table->entries[index].size);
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

extern long g_mirror_gs_regs[];

extern long g_tex_draw_packets[];

extern long g_fallback_render_packet_alt[];

#define GS_TEX1_SMOOTH_NEAR 0x20 /* TEX1: the texture is smooth when it is close */
#define GS_TEX1_LEVELS 0x1C /* TEX1: how many smaller copies there are */
/* TexturePacket.texture: a mirror picture of the world (assumed). */
#define TEXTURE_NONE (-1)
#define TEXTURE_MIRROR_2 (-3)
#define DUMMY_TEX0 0x80000004CC007FFBL /* 8 by 8 pixels at the end of the memory */

/* Fills four A+D qwords (low dwords only) at out: a TEX1-style word
   (MXL bits from the second word of row arg5 of the 3-dword table
   g_tex_draw_packets, MMAG 1, MMIN arg2, K arg1), then arg3 | arg4 << 2 |
   arg5 << 24, then the row's first and third words. A negative arg5 has
   no row: -2 and -3 take the rows g_mirror_gs_regs and g_fallback_render_packet_alt (and 5 for
   the second word), -1 a fixed constant and 0. The row is read before
   the sign test, as in retail. The OR operands are named locals so fold
   does not move the 0x20 to the end of the chain. */
/* rac1-decomp src/game/system/loaders.c: SetUpVisGifViewer() */
void tex_build_packet_words(long *packet, int lod_constant, int filter, int clamp_x, int clamp_y, int texture) {
    long tex0 = g_tex_draw_packets[texture * 3];
    long tex1 = g_tex_draw_packets[texture * 3 + 1];
    long miptbp1 = g_tex_draw_packets[texture * 3 + 2];

    if (texture >= 0) {
        long filter_bits = ((long)filter << 6) | GS_TEX1_SMOOTH_NEAR;

        *packet = (tex1 & GS_TEX1_LEVELS) | filter_bits | ((long)lod_constant << 32);
        packet += 2;
        *packet = clamp_x | ((long)clamp_y << 2) | ((long)texture << 24);
        packet += 2;
        *packet = tex0;
        packet[2] = miptbp1;
    } else if (texture < TEXTURE_NONE) {
        long *special = g_mirror_gs_regs;

        if (texture == TEXTURE_MIRROR_2) {
            special = g_fallback_render_packet_alt;
        }
        {
            long filter_bits = (long)filter << 6;
            long other_bits = ((long)lod_constant << 32) | GS_TEX1_SMOOTH_NEAR;
            *packet = filter_bits | other_bits;
        }
        packet += 2;
        *packet = GS_CLAMP_EDGE;
        packet += 2;
        *packet = special[0];
        packet[2] = special[2];
    } else {
        {
            long filter_bits = (long)filter << 6;
            long other_bits = ((long)lod_constant << 32) | GS_TEX1_SMOOTH_NEAR;
            *packet = filter_bits | other_bits;
        }
        packet += 2;
        *packet = GS_CLAMP_EDGE;
        packet += 2;
        *packet = DUMMY_TEX0;
        packet[2] = 0;
    }
}

/* Turns the offsets stored in one asset block into real addresses. */
/* rac1-decomp src/game/system/loaders.c: relocate_moby_sequence() */
void relocate_asset_entry_pointers(MobyClass *pclass, int number) {
    AnimSeq *seq;
    int *frame;
    int i;
    seq = pclass->seqs[number];
    if (seq->triggers != 0) {
        seq->triggers = (int)((char *)seq + seq->triggers);
    }
    if (seq->nframes != 0) {
        i = 0;
        frame = (int *)seq->frames;
        do {
            *frame = (int)((char *)seq + *frame);
            i++;
            frame++;
        } while (i < seq->nframes);
    }
}

/* Relocate render groups and remap each run's texture selectors. */
void tex_relocate_render_groups(RenderHeader *base, char *textures, unsigned char *map)
{
    int count = base->count[0] + base->count[1] + base->count[2];
    int *groups = (int *)((char *)base + base->groups);
    int *p = groups;
    int *runs = (int *)((char *)base + base->runs);

    if (count) {
        int n = count;
        do {
            int off = p[0];
            if (off < g_level_memory.start) {
                p[0] = off + (int)base;
                p[2] += (int)base;
            }
            n--;
            p += 4;
        } while (n);
    }
    {
        int *r = runs;
        for (;;) {
            unsigned char *sel = (unsigned char *)r;
            r[3] += (int)base;
            if (*sel != 255) {
                do {
                    *sel = map[*sel];
                    sel++;
                } while (*sel != 255);
            }
            if (r[3] < 0)
                break;
            r += 4;
        }
    }
    tex_draw_batches(groups, textures, map, count);
}

typedef struct {
    /* 0x00 */ u8 *unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 pad_08[0x18];
    /* 0x20 */ u8 *unk_20;
} LoadCopyHeaderRelocatePointersDest;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} LoadCopyHeaderRelocatePointersSrc;

/* Copies four header bytes and turns two stored offsets into real addresses. */
void load_copy_header_relocate_pointers(u8 *dest, u8 *src) {
    ((LoadCopyHeaderRelocatePointersDest *)dest)->unk_04 = *(u8 *)src;
    ((LoadCopyHeaderRelocatePointersDest *)dest)->unk_05 = ((LoadCopyHeaderRelocatePointersSrc *)src)->unk_01;
    ((LoadCopyHeaderRelocatePointersDest *)dest)->unk_06 = ((LoadCopyHeaderRelocatePointersSrc *)src)->unk_02;
    ((LoadCopyHeaderRelocatePointersDest *)dest)->unk_07 = ((LoadCopyHeaderRelocatePointersSrc *)src)->unk_03;
    ((LoadCopyHeaderRelocatePointersDest *)dest)->unk_00 = src + ((LoadCopyHeaderRelocatePointersSrc *)src)->unk_04;
    ((LoadCopyHeaderRelocatePointersDest *)dest)->unk_20 = src + ((LoadCopyHeaderRelocatePointersSrc *)src)->unk_08;
}

/* RAC1 loaders.c: load_level_chunk_from_disc. Reads the level's data from the
   disc table into the top of memory, below g_load_memory_ceiling; the ceiling is a linker
   address, so alignment is applied after subtracting the read size. */
int LoadLevelChunkFromDisc(void)
{
    int sectors = g_disc_table.level_common.size;
    int bytes = ((sectors << 11) + 0x1057) & 0xFFFFF000;
    int addr = ((int)g_load_memory_ceiling - bytes) & -16;

    g_level_data_ptr = (int *)addr;
    *(unsigned int *)addr = 0x60;
    load_read_disc_sectors_blocking((int)g_level_data_ptr + *g_level_data_ptr, g_disc_table.level_common.sector + g_disc_table.misc_base, g_disc_table.level_common.size);
    return 1;
}

/* RAC1 loaders.c: service_level_archive_load. One step of the level archive
   load: while the disc is busy, counts frames and after 720 at full speed
   drops to the slower mode and steps back a stage; a read error does the
   same once. Then by stage: reads the two archives of the disc table below
   the top of memory (the second one highest), waits for the reads, starts
   the sound bank loads and waits for each bank's status. Returns 1 when the
   load is done. */
int ServiceLevelArchiveLoad(void)
{
    snd_release_command_batches();
    snd_Pump();
    if (snd_CheckLoadInProgress(1)) {
        ++g_cd_error_retry_count;
        if (g_load_read_mode == 1 && g_cd_error_retry_count > 720) {
            g_cd_error_seen = 1;
            g_load_read_mode = 0;
            if (g_loader_archives.stage < 3)
                g_loader_archives.stage--;
            snd_StreamSafeCdBreak();
        }
        return 0;
    }
    if (sceCdGetError() && !g_cd_error_seen) {
        g_cd_error_seen = 1;
        g_load_read_mode = 0;
        if (g_loader_archives.stage < 3)
            g_loader_archives.stage--;
    }
    switch (g_loader_archives.stage) {
    case 0: {
        unsigned int bytes;

        bytes = ((g_disc_table.level_gameplay.size << 11) + 4095) & 0xFFFFF000;
        g_loader_archives.archive1 = g_archive_end_address - bytes;
        bytes = ((g_disc_table.level_core.size << 11) + 4095) & 0xFFFFF000;
        g_loader_archives.archive0 = g_loader_archives.archive1 - bytes;
        g_load_header_flag[0] = 0;
        load_read_disc_sectors_blocking(g_loader_archives.archive0, g_disc_table.level_core.sector + g_disc_table.level_base, g_disc_table.level_core.size);
        g_loader_archives.stage++;
        break;
    }
    case 1:
        load_read_disc_sectors_blocking(g_loader_archives.archive1, g_disc_table.level_gameplay.sector + g_disc_table.level_base,
                      g_disc_table.level_gameplay.size);
        g_loader_archives.stage++;
        break;
    case 2:
        if (g_loader_archives.busy)
            return 0;
        snd_print_status();
        snd_load_first_bank();
        g_loader_archives.stage++;
        break;
    case 3:
        snd_Pump();
        if (g_load_relocate_a != -1)
            g_loader_archives.stage++;
        break;
    case 4:
        snd_load_bank_entry(0);
        g_loader_archives.stage++;
        break;
    case 5:
        snd_Pump();
        if (g_load_relocate_b != -1) {
            snd_ResolveBankXREFS();
            return 1;
        }
        break;
    }
    return 0;
}

/* Reads the part of the current chunk between this entry and the next one from the disc, when it is not empty. Always returns 1. */
int load_chunk_part_from_disc(int index)
{
    int nextIndex = index + 1;
    int *state = F46b43b72_D_001B8840;
    int *toc = F46b43b72_D_0014B540;
    int *offsetTable = (int *)((char *)toc + 0x6348);
    int size = state[12] * 332;
    int buffer = state[28];
    int nextOffset = nextIndex * 4;
    int startOffset = *(int *)((char *)offsetTable + (size + index * 4));
    int endOffset = *(int *)((char *)offsetTable + (nextOffset + size));

    size = endOffset - startOffset;
    if (size > 0) {
        F46b43b72_FUN_002B7B18(buffer, (char *)(startOffset + toc[6341]));
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}

/* The streamed parts table: the base sector at 0x3E24 and a sector/size
   pair per set of parts. */
typedef struct { int sector, size; } PartsFile;
typedef struct {
    char pad0[0x3E24];
    int base;              /* 0x3E24 */
    PartsFile files[1];    /* 0x3E28 */
} PartsToc;
extern PartsToc parts_toc __asm__("D_0014B540");
/* The record a part load reads: per part, its offset and a count. */
typedef struct { int offset, count; } PartEntry;
extern ScenePlaybackState g_scene_playback_state;

/* Loads a set of parts from the disc into the record buffer and points each part at its data. */
void load_parts_set_from_disc(int index, int flag)
{
    PartEntry *entry;
    int i;

    load_start_disc_read((int)g_scene_playback_state.destination, parts_toc.files[index].sector + parts_toc.base,
                  parts_toc.files[index].size);
    if (flag != 0) {
        snd_pump_music_and_disc_read(0);
        FadeToBlack(flag);
    }
    g_scene_playback_state.selected = index;
    snd_pump_music_and_disc_read(1);
    for (i = 0, entry = g_scene_playback_state.destination; i < 0x46 && entry->count != 0; i++, entry++) {
        int offset = entry->offset + 0x800;
        g_scene_playback_state.entries[i] = (int)g_scene_playback_state.destination + offset;
    }
}

typedef struct SegTable {
    int pad[0x1C];
    int cur;
    int entry[1];
} SegTable;

extern SegTable g_scene_playback_part_table;
extern int g_map_scratch_buffer;
extern int g_packet_buffer_size __attribute__((sda));

/* Copy one entry of the segment table into its current slot, let the world
   update run, then store the sum of the two counters there. */
void load_select_segment_update_world(int index)
{
    g_scene_playback_part_table.cur = g_scene_playback_part_table.entry[index];
    load_relocate_world_object_parts();
    g_scene_playback_part_table.cur = g_map_scratch_buffer + g_packet_buffer_size;
}

/* Clears the class cache table and marks all its slots as empty. */
void load_clear_class_cache_table(void)
{
    Table2 *table = &Fee2b87d1_D_00152CD0;
    int i;
    FastMemSet((unsigned int *)table, 0, 0x35840);
    *(short *)((char *)table + 0x14) = -1;
    for (i = 2; i >= 0; --i)
        table->slots[i] = -1;
}

extern s32 load_start_disc_entry(int, int, void *, int);

/* Looks the id up in the class table and starts loading it into the given cache slot if it is not already there. */
void load_class_into_cache_slot(int id, int index)
{
    int i = 0;
    if (Fee2b87d1_D_0014B540.slots[0].oclass != id) {
        while (++i < 48) {
            if (Fee2b87d1_D_0014B540.slots[i].oclass == id) break;
        }
    }
    if (i == 48) return;
    if (Fee2b87d1_D_00152CD0.slots[index] == i) return;
    load_start_disc_entry(i, index, ((char *)&Fee2b87d1_D_00152CD0 + 0x40 + index * 0xC800), 0);
}

extern void load_class_into_cache_slot(int a0, int a1);

/* Loads a class into a cache slot, waiting for pending disc reads before and after. */
void load_class_into_cache_slot_synced(void *id, void *slotIndex)
{
    snd_pump_music_and_disc_read(1);
    load_class_into_cache_slot(id, slotIndex);
    snd_pump_music_and_disc_read(1);
}

/* Checks whether the class with this id is already in one of the three cache slots. Returns 1 if it is unknown or loaded. */
s32 load_is_class_cached(s32 value) {
    s32 i = 0;
    if (Fee2b87d1_D_0014B540.slots[0].oclass != value) {
        while (++i < 48) {
            if (Fee2b87d1_D_0014B540.slots[i].oclass == value) break;
        }
    }
    if (i == 48) return 1;
    value = 0;
    if (Fee2b87d1_D_00152CD0.slots[0] != i) {
        while (++value < 3) {
            if (Fee2b87d1_D_00152CD0.slots[value] == i) break;
        }
    }
    return value != 3;
}

/* Loads one cached moby class: an optional texture part (data[2], when
   data[3] is set), decompressed into the decode buffer and, when it is a
   16x16-CLUT 8-bit image, uploaded to VRAM; then the class itself data[0],
   decompressed into the same buffer and prepared by register_moby_class with the
   slot's one-entry material map and with g_moby_class_count set to the slot for the
   call. The offsets in data are relative to slot index's disc sector. Each
   of the loaded class's 32-byte entries (count at +13, table at +0x28) then
   gets 4 at +0x1C, and STUB_printf prints the values of snd_send_cmd4a and
   snd_send_cmd4b. The image transfer and the material map share one buffer. */
void load_cached_moby_class(int id, int index, int *data)
{
    union { GsLoadImage image; unsigned char map[16]; } work;
    int saved, i;
    MobyClass *loaded;

    if (data[3]) {
        char *src = (char *)data + data[2] - (g_disc_table.held_items[index].model.sector << 11);

        FlushCache(0);
        fast_decompress(src, &g_decode_header);
        FlushCache(0);
        if (g_decode_header.type == 1) {
            int tbw, width, offset;
            char *pixels;

            sceGsSetDefLoadImage(&work.image, (g_vram_clut_third >> 8) + g_load_slots.clut_offset, 1, 0, 0, 0, 16, 16);
            FlushCache(0);
            sceGsExecLoadImage(&work.image, g_decoded_image_buffer);
            gfx_wait_paths_idle(0, 0);
            offset = g_load_slots.image_offset << 2;
            width = g_decoded_image_width;
            tbw = width >> 6;
            pixels = g_decoded_pixels;
            if (tbw < 1)
                tbw = 1;
            sceGsSetDefLoadImage(&work.image, (g_vram_pixel_base + offset) >> 8, tbw, 0x1B, 0, 0, width, width);
            FlushCache(0);
            sceGsExecLoadImage(&work.image, pixels);
            gfx_wait_paths_idle(0, 0);
        }
    }
    {
        char *src = (char *)data + data[0] - (g_disc_table.held_items[index].model.sector << 11);

        FlushCache(0);
        fast_decompress(src, &g_decode_header);
        FlushCache(0);
    }

    saved = g_moby_class_count;
    work.map[0] = g_load_slots.map;
    g_moby_class_count = g_load_slots.slot;
    register_moby_class(&g_decode_header, (char *)&g_load_slots - (g_load_slots.map << 4), work.map, id);
    g_class_cache_sizes[g_load_slots.slot] = 0xFFF00000;
    loaded = g_moby_classes[g_moby_class_slots[id]];
    g_moby_class_count = saved;
    for (i = 0; i < loaded->sound_count; i++)
        ((ClassEntry *)loaded->sounds)[i].f1C = 4;
    {
        char *format = g_str_class_cache_format;
        int first = snd_send_cmd4a();
        int second = snd_send_cmd4b();

        STUB_printf(format, first, second);
    }
}
