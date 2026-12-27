/* InitializeLevelRuntime_pal, the PAL copy of InitializeLevelRuntime: the same C, where rename fast_decompress becomes fast_decompress_pal; rename moby_init_instance becomes moby_init_instance_pal; rename func_00132828 becomes snd_ResolveBankXREFS. */
#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/disc_table.h"

/* InitializeLevelRuntime_pal: sets up a level after its archive is read: resets the engine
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
extern LoadEngine g_hero_state_scene_view;

typedef struct {
    char pad[0x1c];
    int count; /* class slot of the HUD class */
    short mode, selected;
    char gap[8];
    short a, b;
    char gap2[8];
    unsigned long long packet;
} LoadState;
extern LoadState g_hero_moby_default;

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
extern LoadBuffers g_level_memory;

typedef struct { char pad[0x28]; int left, right; } BankVolume;

extern float g_black_fade __attribute__((sda));
extern int g_packet_buffer_size __attribute__((sda));
extern int g_white_fade __attribute__((sda));
extern int g_vram_clut_third __attribute__((sda));
extern Moby *g_vram_frame_base __attribute__((sda));
extern int g_vram_cursor __attribute__((sda));
extern int g_moby_texture_count __attribute__((sda));
extern int g_moby_class_count __attribute__((sda));
extern int g_iop_block_table __attribute__((sda));
extern short g_current_texture_pack __attribute__((sda));
extern char *g_effect_texture_data __attribute__((sda));
extern Moby *g_moby_pool_start __attribute__((sda));
extern int g_moby_memory_end __attribute__((sda));
extern int g_particle_pool_word_b __attribute__((sda));
extern int g_particle_pool __attribute__((sda));
extern int g_particle_pool_word_a __attribute__((sda));
extern Moby *g_moby_spare_start __attribute__((sda));
extern int g_moby_draw_distance __attribute__((sda));
extern Moby *g_moby_pool_end __attribute__((sda));
extern unsigned char *g_moby_pool_last __attribute__((sda));
extern int g_particle_pool_word_c __attribute__((sda));
extern int g_particle_draw_distance __attribute__((sda));
extern int g_scene_sound_block_a[] __attribute__((sda));
extern int g_scene_sound_block_b[] __attribute__((sda));
extern int g_scene_sound_block_c[] __attribute__((sda));
extern int g_scene_sound_block_d[] __attribute__((sda));
extern int g_scene_sound_block_e[] __attribute__((sda));
extern int g_transition_matrix_init[] SDATA(D_001ABEC0);

extern DiscTable g_disc_table;
extern char g_tex_block_reloc_state[];
extern char g_collision_result_buffer[];
extern char g_directional_lights[], g_point_lights[], g_point_light_states[];
extern unsigned long long g_tex_draw_packets[];
extern char *g_moby_classes[];
extern short g_moby_class_ids[];
extern char g_moby_class_slots[];
extern int g_moby_texture_refs[];
extern int g_class_cache_sizes[];
extern char g_class_cache_flags[];
extern char g_particle_pool_bitmap[];

extern void InitMemSlots();
extern void UploadTextureImages(), RelocateSkyDefinition();
extern void moby_init_instance_pal(), counter_clear_group(), load_init_random_scene();
extern int fast_decompress_pal();
extern int load_read_disc_sectors_blocking(int, int, int);
extern void tex_rebase_pack_fill_ranges(void *, int, void *, int);
extern void load_run_async_and_wait(void *, int *);

void InitializeLevelRuntime_pal(void)
{
    char *base, *records, *p;
    Moby *entry;
    ArchiveHeader *header;
    TextureRecord *textures;
    MobyRecord *moby;
    int i, j, size;
    BankVolume *bank;

    g_hero_state_scene_view.time = -1.0f;
    g_hero_moby_default.mode = 2;
    g_hero_moby_default.selected = -1;
    g_black_fade = 1.0f;
    g_packet_buffer_size = 0x100000;
    g_hero_state_scene_view.x = 0;
    g_hero_state_scene_view.y = 0;
    g_hero_state_scene_view.flag = 0;
    g_white_fade = 0;
    InitMemSlots();
    g_vram_cursor = g_vram_clut_third;
    g_vram_frame_base = g_vram_clut_third;
    FastMemSet(g_collision_result_buffer, 0x87654321, 16);
    FastMemSet(g_moby_class_slots, -1, 0x2000);
    FastMemSet(g_class_cache_flags, -1, 0xf00);
    FastMemSet(g_class_cache_sizes, 0, 0xf0);
    gfx_init_view_context();
    UpdateViewContext();
    VU1_initChain();
    {
        DiscTable *disc = &g_disc_table;
        int *sector = &disc->transitions[0].sector;
        int *length = &disc->transitions[0].size;
        int index = g_hero_moby_default.b * sizeof(DiscFile);

        load_read_disc_sectors_blocking((int)g_level_memory.header + 0x400000,
                      *(int *)(index + (int)sector) + disc->scene_base,
                      *(int *)(index + (int)length));
    }
    FadeToBlack(5);
    snd_CheckLoadInProgress(0);
    FlushCache(0);
    size = fast_decompress_pal((int)g_level_memory.header + 0x400000, (int)g_level_memory.header);
    FlushCache(0);

    header = g_level_memory.header;
    UploadTextureImages((char *)header + header->texture, header->textureCount, 0,
                  (char *)header + header->textureInfo);
    base = (char *)header + header->data;
    records = base + header->classData;
    textures = (TextureRecord *)((char *)header + header->classes);
    g_moby_texture_count = header->classCount;
    for (i = 0; i < g_moby_texture_count; i++)
        g_moby_texture_refs[i] = (int)records + textures[i].offset + (log2dim(textures[i].dimension) << 28);

    RelocateSkyDefinition(base + header->sky);
    moby = (MobyRecord *)((char *)header + header->mobys);
    g_moby_class_count = 0;
    for (j = 0; j < header->mobyCount; j++, moby++) {
        char *object = moby->offset ? base + moby->offset : 0;

        if (moby->special) {
            g_tex_draw_packets[0] = g_hero_moby_default.packet;
            g_tex_draw_packets[1] = 0xFFA0000000E0ULL;
            g_tex_draw_packets[2] = 0x0040000400004000ULL;
            load_register_class_cache_object(object, 0, g_tex_block_reloc_state, moby->id);
            g_class_cache_sizes[g_moby_class_count - 1] = 0xfffc0000;
        } else
            load_register_class_cache_object(object, (char *)header + header->classes, moby->map, moby->id);
    }

    /* The HUD class (id 0xd54) takes the next class slot. The slot is read back
     * from g_hero_moby_default.count after the count was bumped, as retail does. */
    {
        int n = g_moby_class_count;

        g_hero_moby_default.count = n;
        n++;
        g_moby_class_count = n;
        g_moby_classes[g_hero_moby_default.count] = g_level_memory.uiClass;
        g_moby_class_ids[g_hero_moby_default.count] = 0xd54;
        g_moby_class_slots[0xd54] = g_hero_moby_default.count;
        g_class_cache_sizes[g_hero_moby_default.count] = 0xfffc0000;
        g_level_memory.firstClass = g_moby_classes[0];
    }
    if (g_iop_block_table != g_current_texture_pack)
        tex_build_draw_packets(g_current_texture_pack);
    load_copy_header_relocate_pointers(g_moby_classes[0], g_level_memory.uiInfo);
    g_class_cache_sizes[0] = 0xfffc0000;

    g_effect_texture_data = base + header->textureData;
    gfx_load_texture_upload_params((char *)header + header->points, header->pointCount);
    {
        int partData = (int)base + header->partData;
        char *parts = (char *)header + header->parts;

        tex_rebase_pack_fill_ranges((char *)header + header->partInfo, partData, parts, header->partCount);
    }

    p = (char *)g_level_memory.header + size;
    g_level_memory.end = p;
    FastMemZero16(g_point_lights, 0x100);
    FastMemZero16(g_point_light_states, 0x180);
    FastMemZero16(g_directional_lights, 0x400);
    FastMemCopy(g_directional_lights, g_transition_matrix_init, 0x40);
    g_moby_pool_start = p;
    FastMemSet(p, 0, 0x4000);
    p += 0x4000;
    entry = g_moby_pool_start;
    g_moby_spare_start = entry;
    moby_init_instance_pal(entry, 0);
    entry->state = 0xfd;
    g_moby_pool_end = (u8 *)g_moby_spare_start + 0x100;
    ((u8 *)g_moby_pool_end)[0x20] = 0xff;
    g_moby_memory_end = p;
    p += 0x2000;
    g_particle_pool_word_b = -1;
    g_particle_pool = p;
    g_moby_pool_last = (u8 *)g_moby_pool_end + 0x3f00;
    g_particle_pool_word_a = 0;
    g_particle_pool_word_c = 0;
    FastMemZero16(g_particle_pool_bitmap, 0x200);
    counter_clear_group();
    g_moby_draw_distance = 0x3c0;
    g_particle_draw_distance = 0x1f4000;
    load_init_random_scene();
    {
        SoundVoices *sound = &g_sound_state;

        *(unsigned int *)((u8 *)sound + 0x17B4) = 0xffffffff;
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
    load_run_async_and_wait(base + header->sound[4], g_scene_sound_block_e);
    load_run_async_and_wait(base + header->sound[2], g_scene_sound_block_c);
    load_run_async_and_wait(base + header->sound[3], g_scene_sound_block_d);
    load_run_async_and_wait(base + header->sound[1], g_scene_sound_block_b);
    load_run_async_and_wait(base + header->sound[0], g_scene_sound_block_a);
    snd_ResolveBankXREFS();
}
