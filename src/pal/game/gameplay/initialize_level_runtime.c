/* func_PAL_002EBA30, the PAL copy of func_002EAB18: the same C, where rename func_0029D4D0 becomes func_PAL_0029DE68; rename func_0029F0C8 becomes func_PAL_0029FA60; rename func_00132828 becomes func_00132818. */
#include "common.h"
#include "structs/hero.h"

/* func_PAL_002EBA30: sets up a level after its archive is read: resets the engine
 * and class tables, decompresses the archive, uploads textures, registers the
 * moby classes and the HUD class, then lays out the moby and particle buffers
 * and the sound banks. RAC1's counterpart is initialize_level_runtime. */

typedef struct {
    char pad[0x2c0];
    int x, y;
    float time;
    char gap[0x1fc4];
    int flag;
} LoadEngine;
extern LoadEngine loadEngine __asm__("D_00189E20_9");

typedef struct {
    char pad[0x1c];
    int count; /* class slot of the HUD class */
    short mode, selected;
    char gap[8];
    short a, b;
    char gap2[8];
    unsigned long long packet;
} LoadState;
extern LoadState loadState __asm__("D_00152C00");

typedef struct {
    int texture, data, textureCount, textureInfo;
    int mobyCount, mobys, classCount, classes;
    int partCount, parts, pointCount, points;
    int classData, partData, textureData, partInfo;
    int unknown40, unknown44, sky;
    int unknown4c, unknown50, unknown54, unknown58, unknown5c, unknown60;
    int sound[5];
} ArchiveHeader;
typedef struct { int offset; unsigned short dimension, pad6; int pad8[2]; } TextureRecord;
typedef struct { int offset, id, special, padC; char map[16]; } MobyRecord;

typedef struct {
    char pad[0x18];
    ArchiveHeader *header;
    char gap[0x1c];
    char *firstClass;
    char gap2[0xc];
    char *end;
    char gap3[0x24];
    char *uiClass;
    char gap4[4];
    char *uiInfo;
} LoadBuffers;
extern LoadBuffers loadBuffers __asm__("D_001BAEC0");

typedef struct { char pad[0x17b4]; unsigned int soundState; } SoundState;
typedef struct { char pad[0x28]; int left, right; } BankVolume;

extern float g_screen_fade __attribute__((sda));
extern int g_packet_buffer_size __attribute__((sda));
extern int g_screen_flash_alpha __attribute__((sda));
extern int g_vram_clut_third __attribute__((sda));
extern int g_vram_frame_base __attribute__((sda));
extern int g_vram_cursor __attribute__((sda));
extern int g_class_count __attribute__((sda));
extern int g_class_cache_count __attribute__((sda));
extern int g_iop_block_table __attribute__((sda));
extern short g_current_texture_pack __attribute__((sda));
extern char *g_texture_data_base __attribute__((sda));
extern int g_moby_pool_start __attribute__((sda));
extern int g_moby_context_extra __attribute__((sda));
extern int g_level_load_word_b __attribute__((sda));
extern int g_particle_pool_base __attribute__((sda));
extern int g_level_load_word_a __attribute__((sda));
extern int g_load_object_cursor __attribute__((sda));
extern int g_moby_max_count __attribute__((sda));
extern unsigned char *g_moby_pool_end __attribute__((sda));
extern unsigned char *g_moby_context_aux __attribute__((sda));
extern int g_level_load_word_c __attribute__((sda));
extern int g_display_buffer_size __attribute__((sda));
extern int g_scene_sound_block_a[] __attribute__((sda));
extern int g_scene_sound_block_b[] __attribute__((sda));
extern int g_scene_sound_block_c[] __attribute__((sda));
extern int g_scene_sound_block_d[] __attribute__((sda));
extern int g_scene_sound_block_e[] __attribute__((sda));
extern int g_transition_matrix_init[] SDATA(D_001ABEC0);

extern char g_copy_setup_data[];
extern char g_sound_state[];
extern char g_tex_block_reloc_state[];
extern char g_guard_word_block[];
extern char g_light_environment[], g_dynamic_lights[], g_dynamic_light_states[];
extern unsigned long long g_tex_draw_packets[];
extern char *g_class_cache_objects[];
extern short g_class_cache_ids[];
extern char g_class_slot_lookup[];
extern int g_texture_entry_addresses[];
extern int g_class_cache_sizes[];
extern char g_class_cache_flags[];
extern char g_load_state_block[];

extern void InitMemSlots(), FastMemSet(), gfx_init_view_context(), UpdateViewContext(), gfx_reset_packet_buffer();
extern void FadeToBlack(), UploadTextureImages(), RelocateSkyDefinition(), load_register_class_cache_object(), tex_build_draw_packets();
extern void FastMemZero16(), FastMemCopy(), moby_init_instance_pal(), counter_clear_group(), load_init_random_scene();
extern int fast_decompress_pal(), log2dim();
extern int load_read_disc_sectors_blocking(int, int, int);
extern int snd_CheckLoadInProgress(int);
extern void snd_send_cmd8(void);
extern void FlushCache(int);
extern void load_copy_header_relocate_pointers(void *, void *);
extern void gfx_load_texture_upload_params(void *, int);
extern void tex_rebase_pack_fill_ranges(void *, int, void *, int);
extern void load_run_async_and_wait(void *, int *);

void InitializeLevelRuntime_pal(void)
{
    char *base, *records, *p;
    unsigned char *entry;
    ArchiveHeader *header;
    TextureRecord *textures;
    MobyRecord *moby;
    int i, j, size;
    BankVolume *bank;

    loadEngine.time = -1.0f;
    loadState.mode = 2;
    loadState.selected = -1;
    g_screen_fade = 1.0f;
    g_packet_buffer_size = 0x100000;
    loadEngine.x = 0;
    loadEngine.y = 0;
    loadEngine.flag = 0;
    g_screen_flash_alpha = 0;
    InitMemSlots();
    g_vram_cursor = g_vram_clut_third;
    g_vram_frame_base = g_vram_clut_third;
    FastMemSet(g_guard_word_block, 0x87654321, 16);
    FastMemSet(g_class_slot_lookup, -1, 0x2000);
    FastMemSet(g_class_cache_flags, -1, 0xf00);
    FastMemSet(g_class_cache_sizes, 0, 0xf0);
    gfx_init_view_context();
    UpdateViewContext();
    gfx_reset_packet_buffer();
    {
        char *disc = g_copy_setup_data;
        int *sector = (int *)(disc + 0x3e58);
        int *length = (int *)(disc + 0x3e5c);
        int index = loadState.b * 8;

        load_read_disc_sectors_blocking((int)loadBuffers.header + 0x400000,
                      *(int *)(index + (int)sector) + *(int *)(disc + 0x3e24),
                      *(int *)(index + (int)length));
    }
    FadeToBlack(5);
    snd_CheckLoadInProgress(0);
    FlushCache(0);
    size = fast_decompress_pal((int)loadBuffers.header + 0x400000, (int)loadBuffers.header);
    FlushCache(0);

    header = loadBuffers.header;
    UploadTextureImages((char *)header + header->texture, header->textureCount, 0,
                  (char *)header + header->textureInfo);
    base = (char *)header + header->data;
    records = base + header->classData;
    textures = (TextureRecord *)((char *)header + header->classes);
    g_class_count = header->classCount;
    for (i = 0; i < g_class_count; i++)
        g_texture_entry_addresses[i] = (int)records + textures[i].offset + (log2dim(textures[i].dimension) << 28);

    RelocateSkyDefinition(base + header->sky);
    moby = (MobyRecord *)((char *)header + header->mobys);
    g_class_cache_count = 0;
    for (j = 0; j < header->mobyCount; j++, moby++) {
        char *object = moby->offset ? base + moby->offset : 0;

        if (moby->special) {
            g_tex_draw_packets[0] = loadState.packet;
            g_tex_draw_packets[1] = 0xFFA0000000E0ULL;
            g_tex_draw_packets[2] = 0x0040000400004000ULL;
            load_register_class_cache_object(object, 0, g_tex_block_reloc_state, moby->id);
            g_class_cache_sizes[g_class_cache_count - 1] = 0xfffc0000;
        } else
            load_register_class_cache_object(object, (char *)header + header->classes, moby->map, moby->id);
    }

    /* The HUD class (id 0xd54) takes the next class slot. The slot is read back
     * from loadState.count after the count was bumped, as retail does. */
    {
        int n = g_class_cache_count;

        loadState.count = n;
        n++;
        g_class_cache_count = n;
        g_class_cache_objects[loadState.count] = loadBuffers.uiClass;
        g_class_cache_ids[loadState.count] = 0xd54;
        g_class_slot_lookup[0xd54] = loadState.count;
        g_class_cache_sizes[loadState.count] = 0xfffc0000;
        loadBuffers.firstClass = g_class_cache_objects[0];
    }
    if (g_iop_block_table != g_current_texture_pack)
        tex_build_draw_packets(g_current_texture_pack);
    load_copy_header_relocate_pointers((void *)g_class_cache_objects[0], (void *)loadBuffers.uiInfo);
    g_class_cache_sizes[0] = 0xfffc0000;

    g_texture_data_base = base + header->textureData;
    gfx_load_texture_upload_params((char *)header + header->points, header->pointCount);
    {
        int partData = (int)base + header->partData;
        char *parts = (char *)header + header->parts;

        tex_rebase_pack_fill_ranges((char *)header + header->partInfo, partData, parts, header->partCount);
    }

    p = (char *)loadBuffers.header + size;
    loadBuffers.end = p;
    FastMemZero16(g_dynamic_lights, 0x100);
    FastMemZero16(g_dynamic_light_states, 0x180);
    FastMemZero16(g_light_environment, 0x400);
    FastMemCopy(g_light_environment, g_transition_matrix_init, 0x40);
    g_moby_pool_start = (int)p;
    FastMemSet(p, 0, 0x4000);
    p += 0x4000;
    entry = (unsigned char *)g_moby_pool_start;
    g_load_object_cursor = (int)entry;
    moby_init_instance_pal(entry, 0);
    entry[0x20] = 0xfd;
    g_moby_pool_end = (unsigned char *)g_load_object_cursor + 0x100;
    g_moby_pool_end[0x20] = 0xff;
    g_moby_context_extra = (int)p;
    p += 0x2000;
    g_level_load_word_b = -1;
    g_particle_pool_base = (int)p;
    g_moby_context_aux = g_moby_pool_end + 0x3f00;
    g_level_load_word_a = 0;
    g_level_load_word_c = 0;
    FastMemZero16(g_load_state_block, 0x200);
    counter_clear_group();
    g_moby_max_count = 0x3c0;
    g_display_buffer_size = 0x1f4000;
    load_init_random_scene();
    {
        SoundState *sound = (SoundState *)g_sound_state;

        sound->soundState = 0xffffffffU;
    }

    bank = (BankVolume *)(base + header->sound[4] + 0x18);
    bank->left = 0xc000;
    bank->right = 0xc000;
    bank = (BankVolume *)(base + header->sound[3] + 0x18);
    bank->left = 0xc000;
    bank->right = 0xc000;
    bank = (BankVolume *)(base + header->sound[2] + 0x18);
    bank->left = 0xc000;
    bank->right = 0xc000;
    bank = (BankVolume *)(base + header->sound[1] + 0x18);
    bank->left = 0xc000;
    bank->right = 0xc000;
    bank = (BankVolume *)(base + header->sound[0] + 0x18);
    bank->left = 0xc000;
    bank->right = 0xc000;
    FlushCache(0);
    load_run_async_and_wait(base + header->sound[4], &g_scene_sound_block_e[0]);
    load_run_async_and_wait(base + header->sound[2], &g_scene_sound_block_c[0]);
    load_run_async_and_wait(base + header->sound[3], &g_scene_sound_block_d[0]);
    load_run_async_and_wait(base + header->sound[1], &g_scene_sound_block_b[0]);
    load_run_async_and_wait(base + header->sound[0], &g_scene_sound_block_a[0]);
    snd_send_cmd8();
}
