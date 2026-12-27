/* Level loader: unpacks the level archive, uploads textures, builds the GS template words and
 * the class/texture tables, and returns the next free heap pointer. The LD store goes before the
 * fx/fy loads so combine keeps the first GS word's low half a DI register (retail's or tie). */
#include "common.h"
#include "structs/level_chunks.h"
#include "structs/level_file.h"
#include "structs/level_memory.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "globals/player_stats.h"
#include "globals/loader_archives.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "globals/scene_trigger.h"

typedef union { unsigned char b[0x400]; short h[0x200]; unsigned short uh[0x200]; int i[0x100];
                char *p[0x100]; unsigned long long d[0x80]; VecQuad q[0x40]; } Blk;

typedef struct { char *data; int count; int pad8[2]; } MetalPart;

/* The archive of a level, as far as it is read here. */
typedef struct { int offset; int size; } FilePart;
typedef struct { FilePart code; FilePart index; FilePart pictures; FilePart others[6]; FilePart data; } CoreArchive;

/* A list of the index, from the start of the index on. */
#define LIST(name) ((char *)index + index->name)
/* Where the pixels of a texture are, with the power of two of its width in the top four bits. */
#define TEXTURE_ADDRESS(row) (g_level_memory_l00.textures + (row).pixels + (log2dim((row).width) << 28))
#define CLASS(row) ((LevelClassRow *)(row))
#define SHRUB_CLASS(row) ((LevelShrubClassRow *)(row))
/* The GS registers TEX0, TEX1 and MIPTBP1 for a picture that metal parts reflect. */
#define MIRROR_TEX0(image, palette, size_low, size_high) \
    ((int)((pixel_base + (image) * 4) >> 8) | (size_low) | ((long long)(size_high) << 19) | \
     ((long long)((clut_base + (palette)) >> 8) << 37) | 0x8000000000000000LL)
#define MIRROR_TEX1 0xFFA0000000E0ULL
#define MIRROR_MIPTBP1 0x40000400004000ULL

extern LevelMemory g_level_memory_l00;
extern LevelChunks g_level_chunks_l00;
extern LoaderArchives g_loader_archives MACRO_ADDR;
extern int g_current_map_index;
extern int g_vram_clut_third;
extern int g_vram_pixel_base;
extern unsigned char g_moby_group_flags[];
extern unsigned char g_mission_flags_l00[] MACRO_ADDR;
extern unsigned long long g_mirror_gs_regs_l00[3];
extern unsigned long long g_gif_packet_template_second[3];
extern int g_tfrag_texture_count;
extern int g_moby_texture_count_l00;
extern int g_tie_texture_count;
extern int g_shrub_texture_count;
extern int g_tfrag_texture_refs[];
extern int g_moby_texture_refs_l00[];
extern int g_tie_texture_refs[];
extern int g_shrub_texture_refs[];
extern Blk g_load_slots;
extern Blk g_hero_moby_default;
extern int g_occlusion_grid;
extern int g_sky_data_l00;
extern int g_occlusion_octants_l00;
extern int g_vis_directional_data_l00;
extern unsigned long long g_tex_draw_packets_l00[3];
extern int g_tex_block_reloc_state_l00[4] __attribute__((sda));
extern int g_moby_class_count_l00;
extern int g_class_cache_sizes_l00[];
extern short g_moby_class_ids_l00[];
extern MobyClass *g_moby_classes_l00[];
extern unsigned char g_moby_class_slots_l00[];
extern short g_current_texture_pack;
extern int g_iop_block_table;
extern int g_current_weapon_channel;
extern int g_gfx_hero_slot;
extern int g_tie_class_table[];
extern int g_shrub_l00_class_table[];
extern int g_effect_texture_data_l00;
extern VecQuad g_heightmap_origin_l00 MACRO_ADDR, g_level_quad_second MACRO_ADDR, g_level_quad_third MACRO_ADDR, g_heightmap_cell_width_l00 MACRO_ADDR;
extern int g_heightmap_data_l00;
extern int g_tfrag_count;
extern VoiceDefinition *g_level_sounds_l00;
extern int g_level_sound_count_l00;
extern char g_str_register_class_debug[];
extern char g_str_register_class_span_format[];
extern short g_load_entry_index[];
extern PlayerStats g_player_stats MACRO_ADDR;
extern SceneTrigger g_scene_trigger MACRO_ADDR;
extern Moby *g_moby_pool_start_l00 __attribute__((sda));
extern int g_moby_pool_end_l00[] MACRO_ADDR;
extern int g_level_frame_count_l00;

extern void hud_load_banks_us2(void);
extern void table_reset_entries(void);
extern void UploadTextureImages(void *, int, int, void *);
extern int fast_decompress_us2(void *, char *);
extern void initialize_tfrag_render_data(char *, void *);
extern void RelocateSkyDefinition(char *);
extern void level_relocate_header_blocks(char *);
extern void PrintMobyClassSizes(void *, int, void *);
extern void gfx_send_gs_register_packet(int);
extern void relocate_asset_entry_pointers(MobyClass *, int);
extern void RegisterObjectRenderClass(char *, void *, void *, int);
extern void ref_L00_00303990_00();
extern void RegisterShrubRenderClass(char *, void *, void *, void *, int);
extern void gfx_load_texture_upload_params_us2(void *, int);
extern void level_load_quadword_block(char *);
extern void tex_rebase_pack_fill_ranges(void *, char *, void *, int);
extern void STUB_printf(const char *, ...);
extern char *load_level_data_us2(int);
extern void level_reset_tfrag_occlusion(void);
extern void level_update_object_visibility(int);
extern void RestoreSavedHeroState(void);
extern void mem_clear_work_areas(void);
extern void moby_scale_by_difficulty(int);
extern void moby_update_live_mobys(void);

/* Loads the level archive, uploads its textures, sets up the render tables and then runs the gameplay loader. */
int LoadLevelArchiveResources_us2(int load, int resume)
{
    LevelIndex *index = (LevelIndex *)g_level_memory_l00.draw_lists[0];
    CoreArchive *archive = (CoreArchive *)g_loader_archives.archive0;
    char *base;
    char *end;
    int decompressed_size;
    int i;
    int c1, c2, c3, c4;
    int clut_base;
    int pixel_base;
    char *numbers;
    LevelTextureRow *tfrag_textures, *moby_textures, *tie_textures, *shrub_textures;
    int class_d54_slot;
    int j;
    char *sounds;
    SoundListRow *list;
    unsigned short *class_ids;
    char *class_row, *moby_row, *p;
    int seq, sound, row, k;

    if (load)
        hud_load_banks_us2();
    base = (char *)g_level_memory_l00.assets;
    if (load) {
        table_reset_entries();
        g_level_chunks_l00.current = 0;
        FastMemCopy(index, (char *)(archive->index.offset + (int)archive), archive->index.size);
        mem_copy_aligned(g_mission_flags_l00, g_moby_group_flags + g_current_map_index * 16, 16);
        UploadTextureImages((char *)(archive->pictures.offset + (int)archive), index->image_count, index->palette_count, LIST(images));
        FlushCache(0);
        decompressed_size = fast_decompress_us2((char *)(archive->data.offset + (int)archive), base);
        g_level_memory_l00.textures = (s32)base + index->texture_data;
        clut_base = g_vram_clut_third;
        pixel_base = g_vram_pixel_base;
        g_mirror_gs_regs_l00[0] = MIRROR_TEX0(index->mirror_image, index->mirror_palette, 0x1DB08000, 0xB800);
        g_mirror_gs_regs_l00[1] = MIRROR_TEX1;
        g_mirror_gs_regs_l00[2] = MIRROR_MIPTBP1;
        g_gif_packet_template_second[0] = MIRROR_TEX0(index->mirror_2_image, index->mirror_2_palette, 0x19B04000, 0xB000);
        g_gif_packet_template_second[1] = MIRROR_TEX1;
        g_gif_packet_template_second[2] = MIRROR_MIPTBP1;

        tfrag_textures = (LevelTextureRow *)LIST(tfrag_textures);
        g_tfrag_texture_count = index->tfrag_texture_count;
        for (c1 = 0; c1 < g_tfrag_texture_count; c1++)
            g_tfrag_texture_refs[c1] = TEXTURE_ADDRESS(tfrag_textures[c1]);
        moby_textures = (LevelTextureRow *)LIST(moby_textures);
        g_moby_texture_count_l00 = index->moby_texture_count;
        for (c2 = 0; c2 < g_moby_texture_count_l00; c2++) {
            int value = TEXTURE_ADDRESS(moby_textures[c2]);
            g_moby_texture_refs_l00[c2] = value;
        }
        qcopy(&g_load_slots, &moby_textures[index->item_texture]);
        g_load_slots.uh[0x10 / 2] = *(u16 *)&index->item_texture;
        tie_textures = (LevelTextureRow *)LIST(tie_textures);
        g_tie_texture_count = index->tie_texture_count;
        for (c3 = 0; c3 < g_tie_texture_count; c3++) {
            int value = TEXTURE_ADDRESS(tie_textures[c3]);
            g_tie_texture_refs[c3] = value;
        }
        shrub_textures = (LevelTextureRow *)LIST(shrub_textures);
        g_shrub_texture_count = index->shrub_texture_count;
        for (c4 = 0; c4 < g_shrub_texture_count; c4++) {
            int value = TEXTURE_ADDRESS(shrub_textures[c4]);
            g_shrub_texture_refs[c4] = value;
        }
        g_level_memory_l00.tfrags = (s32)base + index->tfrags;
        initialize_tfrag_render_data(g_level_memory_l00.tfrags, LIST(tfrag_textures));
        g_level_chunks_l00.tfrags = g_level_memory_l00.tfrags;
        if (index->occlusion != 0) {
            char *p = base + index->occlusion;
            g_level_memory_l00.occlusion = (s32)p;
            g_occlusion_grid = (int)p;
        } else {
            g_level_memory_l00.occlusion = 0;
            g_occlusion_grid = 0;
        }
        if (index->sky != 0) {
            char *p = base + index->sky;
            g_level_memory_l00.sky = (s32)p;
            RelocateSkyDefinition(p);
        } else {
            g_sky_data_l00 = 0;
            g_level_memory_l00.sky = 0;
        }
        {
            char *p = base + index->collision;
            g_level_memory_l00.collision = (s32)p;
            level_relocate_header_blocks(p);
        }
        g_level_chunks_l00.collision = g_level_memory_l00.collision;
        /* Register the moby classes. The tie and shrub classes follow further down. */
        for (i = 0, class_row = LIST(moby_classes); i < index->moby_class_count; i++, class_row += sizeof(LevelClassRow)) {
            char *p = CLASS(class_row)->data != 0 ? base + CLASS(class_row)->data : 0;
            if (CLASS(class_row)->in_item_place != 0) {
                g_tex_draw_packets_l00[0] = g_hero_moby_default.d[0x38 / 8];
                g_tex_draw_packets_l00[1] = MIRROR_TEX1;
                g_tex_draw_packets_l00[2] = MIRROR_MIPTBP1;
                load_register_class_cache_object(p, 0, g_tex_block_reloc_state_l00, CLASS(class_row)->class_id);
                g_class_cache_sizes_l00[g_moby_class_count_l00 - 1] = 0xFFFC0000;
            } else {
                load_register_class_cache_object(p, LIST(moby_textures), CLASS(class_row)->textures, CLASS(class_row)->class_id);
            }
        }
        g_level_memory_l00.moby_classes = (s32)g_moby_classes_l00[0];
        PrintMobyClassSizes(LIST(moby_classes), index->moby_class_count, LIST(tie_classes));
        {
            int count = g_moby_class_count_l00;
            g_hero_moby_default.i[0x1C / 4] = count++;
            g_class_cache_sizes_l00[g_hero_moby_default.i[0x1C / 4]] = 0xFFFC0000;
            g_moby_class_ids_l00[g_hero_moby_default.i[0x1C / 4]] = 0xD54;
            g_moby_classes_l00[g_hero_moby_default.i[0x1C / 4]] = (MobyClass *)g_level_memory_l00.ship_class;
            g_moby_class_slots_l00[0xD54] = g_hero_moby_default.i[0x1C / 4];
            g_load_slots.h[0x12 / 2] = count;
            g_moby_class_count_l00 = count + 1;
        }
        if (g_iop_block_table != g_current_texture_pack) {
            tex_build_draw_packets(g_current_texture_pack);
            g_iop_block_table = g_current_texture_pack;
        }
        load_copy_header_relocate_pointers(g_moby_classes_l00[0], g_level_memory_l00.armor_class);
        g_class_cache_sizes_l00[0] = 0xFFFC0000;
        class_d54_slot = g_moby_class_slots_l00[0xD54];
        if (class_d54_slot != 0xFF) {
            MobyClass *cls = g_moby_classes_l00[class_d54_slot];
            if (cls->metal_part_count != 0) {
                MetalPart *part = &((MetalPart *)cls->pieces)[cls->pad_07];
                char *pkt = part->data + part->count * 16;
                *(unsigned long long *)(pkt - 0x20) = g_mirror_gs_regs_l00[0];
                *(unsigned long long *)(pkt - 0x10) = g_mirror_gs_regs_l00[2];
            }
        }
        {
            int want = g_weapon_table_l00[g_item_slot_to_record[ITEM_WRENCH]].level;
            if (g_current_weapon_channel != want)
                gfx_send_gs_register_packet(want);
        }
        {
            int hero = g_moby_class_slots_l00[0x47];
            g_gfx_hero_slot = hero;
            load_copy_header_relocate_pointers(g_moby_classes_l00[hero], g_level_memory_l00.wrench_class);
        }
        g_class_cache_sizes_l00[g_gfx_hero_slot] = 0xFFFC0000;
        class_ids = (unsigned short *)LIST(resident_classes);
        while ((short)*class_ids >= 0) {
            int slot = g_moby_class_slots_l00[(short)*class_ids];
            if (slot != 0xFF)
                g_class_cache_sizes_l00[slot] = 0xFFF00000;
            class_ids++;
        }
        for (seq = 0, p = LIST(hero_sequences); seq < g_moby_classes_l00[0]->seq_count; seq++, p += 4) {
            if (*(int *)p != 0) {
                g_moby_classes_l00[0]->seqs[seq] = (AnimSeq *)(base + *(int *)p);
                relocate_asset_entry_pointers(g_moby_classes_l00[0], seq);
            }
        }
        g_level_memory_l00.hero_sequences = (s32)g_moby_classes_l00[0]->seqs[0];
        for (i = 0, class_row = LIST(tie_classes); i < index->tie_class_count; i++, class_row += sizeof(LevelClassRow))
            RegisterObjectRenderClass(base + CLASS(class_row)->data, LIST(tie_textures), CLASS(class_row)->textures, CLASS(class_row)->class_id);
        if (g_tie_class_table[0] != 0)
            g_level_memory_l00.tie_classes = g_tie_class_table[0];
        ref_L00_00303990_00(LIST(tie_classes), index->tie_class_count);
        for (i = 0, class_row = LIST(shrub_classes); i < index->shrub_class_count; i++, class_row += sizeof(LevelShrubClassRow))
            RegisterShrubRenderClass(base + CLASS(class_row)->data, LIST(shrub_textures), SHRUB_CLASS(class_row)->textures, SHRUB_CLASS(class_row)->flat_picture, CLASS(class_row)->class_id);
        if (g_shrub_l00_class_table[0] != 0)
            g_level_memory_l00.shrub_classes = g_shrub_l00_class_table[0];
        {
            char *p = base + index->effect_texture_data;
            g_level_memory_l00.effect_textures = (s32)p;
            g_effect_texture_data_l00 = (int)p;
        }
        gfx_load_texture_upload_params_us2(LIST(effect_textures), index->effect_texture_count);
        if (index->height_map != 0) {
            level_load_quadword_block(base + index->height_map);
        } else {
            qzero(&g_heightmap_origin_l00);
            qzero(&g_level_quad_second);
            qzero(&g_level_quad_third);
            qzero(&g_heightmap_cell_width_l00);
            g_heightmap_data_l00 = 0;
        }
        if (index->occlusion_octants != 0)
            g_occlusion_octants_l00 = (int)(base + index->occlusion_octants);
        else
            g_occlusion_octants_l00 = 0;
        if (index->occlusion_directions != 0)
            g_vis_directional_data_l00 = (int)(base + index->occlusion_directions);
        else
            g_vis_directional_data_l00 = 0;
        {
            char *x1 = base + index->particle_texture_data;
            char *x2;
            g_level_memory_l00.particle_textures = (s32)x1;
            x2 = LIST(particle_textures);
            tex_rebase_pack_fill_ranges(LIST(particle_definitions), x1, x2, index->particle_texture_count);
        }
        base = (char *)((unsigned int)(base + decompressed_size + 0x3F) & ~0x3F);
        if (g_tfrag_count != g_level_chunks_l00.occlusion_count) {
            char *dst;
            int size;
            do {
                g_level_chunks_l00.tfrag_textures = (s32)base;
                size = index->tfrag_texture_count;
            } while (0);
            dst = base;
            size *= 16;
            base += size;
            FastMemCopy(dst, LIST(tfrag_textures), size);
            g_level_chunks_l00.occlusion_bits = (u16 *)base;
            base = (char *)(((unsigned int)(base + g_level_chunks_l00.occlusion_count * 2) + 0x7F) & ~0x3F);
        }
        sounds = LIST(sounds);
        list = (SoundListRow *)sounds;
        {
            int count = list->count;
            g_level_sounds_l00 = (VoiceDefinition *)base;
            g_level_sound_count_l00 = count;
            mem_copy_aligned(base, sounds + list->offset, count * sizeof(VoiceDefinition));
            list++;
            base += count * sizeof(VoiceDefinition);
        }
        numbers = sounds + list->offset;
        for (sound = 0; sound < g_level_sound_count_l00; sound++) {
            if (g_level_sounds_l00[sound].number >= list->count) {
                STUB_printf(g_str_register_class_debug);
                g_level_sounds_l00[sound].number = -1;
            } else {
                g_level_sounds_l00[sound].number = *(unsigned short *)(numbers + g_level_sounds_l00[sound].number * 4);
            }
            g_level_sounds_l00[sound].bank = 0;
        }
        end = base + 0x3F;
        list++;
        for (row = 0, moby_row = LIST(moby_classes); row < index->moby_class_count; row++, list++, moby_row += sizeof(LevelClassRow)) {
            int cls = g_moby_class_slots_l00[CLASS(moby_row)->class_id];
            if (g_moby_class_ids_l00[cls] == CLASS(moby_row)->class_id) {
                if ((list->count != 0 || g_moby_classes_l00[cls]->sound_count != 0) && list->count - 1 != g_moby_classes_l00[cls]->sound_count)
                    STUB_printf(g_str_register_class_span_format, g_moby_class_ids_l00[cls], list->count - 1, g_moby_classes_l00[cls]->sound_count);
                {
                    int first;
                    numbers = sounds + list->offset;
                    first = *(int *)numbers;
                    numbers += 4;
                    for (k = 0; k < g_moby_classes_l00[cls]->sound_count; k++, numbers += 4) {
                        ((VoiceDefinition *)g_moby_classes_l00[cls]->sounds)[k].number = *(unsigned short *)numbers;
                        ((VoiceDefinition *)g_moby_classes_l00[cls]->sounds)[k].bank = first + 1;
                    }
                }
            }
        }
        base = (char *)((unsigned int)end & ~0x3F);
        g_level_memory_l00.assets_end = (s32)base;
    }
    g_level_memory_l00.end = load_level_data_us2(load);
    if (load)
        g_load_entry_index[0] = -1;
    if (g_level_chunks_l00.count != 0) {
        if (load)
            level_reset_tfrag_occlusion();
        level_update_object_visibility(g_level_chunks_l00.current);
    }
    if (resume)
        RestoreSavedHeroState();
    else
        mem_clear_work_areas();
    g_scene_trigger.unk_008 = 0;
    if (g_player_stats.enabled != 0) {
        int m;
        for (m = g_moby_pool_start_l00; m != g_moby_pool_end_l00[0]; m += 0x100)
            moby_scale_by_difficulty(m);
    }
    moby_update_live_mobys();
    g_level_frame_count_l00++;
    return 0;
}
