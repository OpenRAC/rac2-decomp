#include "names.h"
#include "structs/cuboid.h"
#include "enums/level.h"
#include "structs/disc_table.h"
/* LoadLevelData_pal: the level gameplay loader. It relocates the level file's
 * sections (ties, shrubs, mobys, moby groups, paths, occlusion) into the aligned level
 * heap and returns the heap cursor. RAC1 counterpart: load_level_gameplay
 * (rac1-decomp src/overlays/shared/level_gameplay_loading.c), whose source shapes
 * this follows: the function-scope scratch int `tmp`, sequential record reads through
 * char pointers, and header words read as ints (RAC1 reads them as struct members).
 * The cameras are copied by an explicit goto loop: a do loop has its four
 * cursor advances turned into address givs by this cc1 (docs/build/compiler-notes.md).
 *
 * The PAL copy: the two tables by number are not the one of g_scratch_buffer_l00 but the last 64 KB of
 * the second packet buffer, and each user has its own local for it, and cam_set_transition_frames takes 7.0f.
 */
#include "common.h"
#include "structs/path.h"
#include "structs/point_light.h"
#include "structs/camera.h"
#include "structs/level_file.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/camera.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/collision.h"
#include "structs/collision.h"
#include "globals/loader_archives.h"
#include "globals/camera_def_entry.h"
#include "globals/hud_float_params.h"
#include "globals/tutorial_prompt_state.h"
#include "globals/shrub_class_entry.h"
#include "globals/rail_entry.h"
#include "structs/level_chunks.h"
#include "globals/level_reloc_record.h"
#include "globals/region_group_entry.h"
#include "structs/level_memory.h"
#include "globals/level_text_entry.h"
#include "structs/checkpoint.h"

/* Reads the next value of the file at p. */
#define TAKE(type, into) \
    (into) = *(type *)p; \
    p += 4
#define TAKE_VECTOR(vector_x, vector_y, vector_z) \
    (vector_x) = ((float *)p)[0];                 \
    (vector_y) = ((float *)p)[1];                 \
    (vector_z) = ((float *)p)[2];                 \
    p += 12

/* An occlusion number that is seen from everywhere. */
#define OCCLUSION_ALWAYS_VISIBLE 0x7F80
/* The number of a bit becomes the byte that has it in the high half, and the bit in the low half. */
#define OCCLUSION_BIT(number) ((((number) >> 3) << 8) | (1 << ((number) & 7)))

/* The next multiple of 64: the DMA sends whole lines of the cache. */
#define ALIGN64(address) ((char *)(((int)(address) + 0x3F) & 0xFFFFFFC0))
/* The part of the level file at the offset with this name. */
#define PART(name) ((char *)file + file->name)
#define SAVE_CELL(uid) g_moby_nibble_table[((uid) >> 1) + (g_current_map_index << 10)]

typedef struct { void *hero; char pad04[0x3C]; int i40; int i44; int i48; } Sel00618;
typedef struct { char pad00[8]; int i8; char pad0C[0x84]; } SoundInstance;
typedef struct {
    Vec4 bounds;              /* 0x00 */
    unsigned short occlusion;
    short index;
    unsigned short h14;
    short h16;
    short h18;
    unsigned short h1A;
    unsigned char draw_distance;
    unsigned char class_slot;            /* class index */
    unsigned char b1E;
    unsigned char b1F;
} TieInstance;                       /* 0x20 */

typedef struct { Vec4 row[4]; } InstanceMatrix;   /* 0x40 */

typedef struct {
    char pad00[0x20];
    TieInstance *first_instance;              /* 0x20 */
    char pad24[0xC];
    char *instance_data;                  /* 0x30 */
    char pad34[4];
    short h38;
    char pad3A[4];
    unsigned short instance_count;
    float scale;
    char pad44[0xC];
    Vec4 sphere;              /* 0x50: centreXYZ and radius */
} TieClass;

typedef struct {
    Vec4 bounds;              /* 0x00 */
    float draw_distance;
    char pad14[3];
    unsigned char b17;
    short index;
    unsigned char class_slot;            /* class index */
    unsigned char b1B;
    unsigned short h1C;
    unsigned short h1E;
} ShrubInstance;

typedef struct {
    short h0, h2, h4, h6, h8;
    char pad0A[2];
    int iC, i10, i14, i18, i1C;
    char pad20[0x10];
} AreaEntry;
extern LevelRelocRecord g_instance_groups MACRO_ADDR;
extern int g_area_members_l00 MACRO_ADDR;
extern RegionGroupEntry *g_areas_l00 MACRO_ADDR;
extern char *g_clip_volumes MACRO_ADDR;   /* clip volumes, 0x90 bytes each */
extern int g_clip_volume_count MACRO_ADDR;
extern Cuboid *g_cuboids_l00 MACRO_ADDR;   /* cuboids */
extern int g_cuboid_count MACRO_ADDR;
extern Cuboid *g_spheres_l00 MACRO_ADDR;   /* spheres */
extern int g_sphere_count MACRO_ADDR;
extern Cuboid *g_cylinders MACRO_ADDR;   /* cylinders */
extern int g_cylinder_count MACRO_ADDR;
extern int g_path_count MACRO_ADDR;     /* path count */
extern char *g_path_data MACRO_ADDR;   /* 0x20 */
extern RailEntry *g_rails_l00 MACRO_ADDR;
extern int g_rail_count MACRO_ADDR;
extern char *g_particle_pool_l00 MACRO_ADDR;
extern int g_particle_pool_word_a_l00 MACRO_ADDR;
extern int g_particle_pool_word_b_l00 MACRO_ADDR;
extern int g_particle_pool_word_c_l00 MACRO_ADDR;

extern LevelMemory g_level_memory_l00;
extern DiscTable g_disc_table;
extern LoaderArchives g_loader_archives MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern char g_moby_animation_slots[];
extern int g_is_pal_video MACRO_ADDR;
extern float g_frame_rate_scale MACRO_ADDR;
extern CollisionHit g_collision_hit_l00;
extern char g_collision_result_pointer[];
extern char g_collision_result_buffer_l00[];
extern char g_coll_cell_grid[];
extern char g_coll_cell_slot_bitmap[];
extern HudFloatParams g_view_params_l00;
extern unsigned char g_fog_color_red_l00 MACRO_ADDR;
extern unsigned char g_fog_color_green_l00 MACRO_ADDR;
extern unsigned char g_fog_color_blue_l00 MACRO_ADDR;
extern float g_fog_near_l00 MACRO_ADDR;
extern float g_fog_far_l00 MACRO_ADDR;
extern float g_fog_near_intensity_l00 MACRO_ADDR;
extern float g_fog_far_intensity_l00 MACRO_ADDR;
extern int g_spherical_world_l00 MACRO_ADDR;
extern float g_death_height MACRO_ADDR;
extern float g_spherical_world_center_l00 MACRO_ADDR;
extern float g_level_float_param_first MACRO_ADDR;
extern float g_level_float_param_second MACRO_ADDR;
extern float g_level_float_param_third MACRO_ADDR;
extern Sel00618 g_hero_moby_default;
extern LevelChunks g_level_chunks_l00;
extern int g_global_sound_count_l00 MACRO_ADDR;
extern int g_particle_draw_distance_l00 MACRO_ADDR;
extern float g_tfrag_draw_distance MACRO_ADDR;
extern float g_shrub_draw_distance MACRO_ADDR;
extern int g_moby_draw_distance_l00 MACRO_ADDR;
extern int g_tie_draw_distance_l00 MACRO_ADDR;
extern char g_gfx_dma_chain_buffer[];
extern PointLight g_point_lights_l00[];
extern char g_point_light_states_l00[];
extern char g_directional_lights_l00[];
extern char g_str_startup_message[];
extern int g_environment_zone_count MACRO_ADDR;
extern char g_environment_zone_spheres[];
extern char g_environment_zone_lights_l00[];
extern int g_tfrag_count MACRO_ADDR;
typedef struct { char pad00[0x36]; unsigned short h36; char pad38[2]; unsigned short h3A; char pad3C; unsigned char b3D; char pad3E[2]; } TfragInstance;   /* 0x40 */
extern char *g_tfrag_render_data MACRO_ADDR;
extern TutorialPromptState g_subtitle_state_l00;
extern unsigned char g_option_toggle_b[] MACRO_ADDR; extern LevelTextEntry *g_subtitle_entries_l00 MACRO_ADDR;
extern int g_tie_count MACRO_ADDR;
extern TieInstance *g_tie_table_l00 MACRO_ADDR;
extern TieInstance *g_tie_table_end MACRO_ADDR;
extern InstanceMatrix *g_tie_matrix_table_l00 MACRO_ADDR;
extern int g_level_value_word MACRO_ADDR;
extern int g_level_zero_word_first MACRO_ADDR;
extern int g_level_zero_word_second MACRO_ADDR;
extern int g_level_zero_word_third MACRO_ADDR;
extern int g_render_class_slot_count MACRO_ADDR;
extern TieClass *g_tie_class_table[];
extern unsigned char g_tie_slot_by_class_l00[];
extern ShrubInstance *g_shrub_table MACRO_ADDR;
extern int g_shrub_count MACRO_ADDR;
extern InstanceMatrix *g_shrub_matrix_table MACRO_ADDR;
extern unsigned char *g_shrub_data_table MACRO_ADDR;
extern ShrubInstance *g_shrub_table_end MACRO_ADDR;
extern int g_level_l00_pointer_table[];
extern ShrubClassEntry *g_shrub_l00_class_table[];
extern unsigned char g_shrub_slot_by_class_l00[];
extern CameraDefEntry *g_camera_defs_l00 MACRO_ADDR;
extern int g_camera_def_count MACRO_ADDR;
extern int g_collectible_value_table[][3];
extern int g_collectible_bonus_table[][3];
extern Moby *g_moby_pool_start_l00[] MACRO_ADDR; /* moby array start (array: in-struct for alias analysis) */
extern Moby *g_moby_spare_start_l00 MACRO_ADDR;
extern Moby *g_moby_pool_end_l00 MACRO_ADDR;
extern Moby *g_moby_pool_last_l00 MACRO_ADDR;
extern char *g_moby_memory_end_l00 MACRO_ADDR;
extern short g_moby_index_table[];
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_moby_group_flags[];
extern unsigned char g_moby_nibble_table[];
extern CheckpointState g_level_l00_checkpoint;
extern unsigned char g_mission_flags_l00[] MACRO_ADDR;
extern int g_moby_group_lists_l00[];
extern int g_moby_group_count_l00 MACRO_ADDR;
extern LevelPath *g_paths_l00[];
extern char *g_camera_collision_grid MACRO_ADDR;
extern char *g_circle_zones MACRO_ADDR;
extern int g_circle_zone_count MACRO_ADDR;
extern char *g_environment_samples MACRO_ADDR;
extern int g_environment_sample_count MACRO_ADDR;
extern char g_particle_pool_bitmap_l00[];
extern int g_occlusion_grid MACRO_ADDR;
extern int g_packet_buffer_table[];
extern int g_packet_buffer_size MACRO_ADDR;
extern int g_occlusion_mode_l00 MACRO_ADDR;
extern short g_level_counter_a NOT_SDA;
extern short g_moby_index_list_head NOT_SDA;
extern short g_homing_moby_index_list MACRO_ADDR;
extern short g_decoy_moby_index_list_l00 MACRO_ADDR;
extern short g_dark_sheep_moby_index_list_l00 MACRO_ADDR;
extern int g_equipment_pieces_l00[];
extern int g_level_frame_count_l00 MACRO_ADDR;
extern Moby *g_nanotech_ball_moby MACRO_ADDR;
extern int g_render_state_word MACRO_ADDR;
extern char g_level_blob_a[] __attribute__((sda));
extern char g_underwater_tint_default[] __attribute__((sda));
extern char *g_setup_heap_pointer MACRO_ADDR;
extern char *g_underwater_tint_l00 MACRO_ADDR;

extern void moby_clear_object_slots(void);
extern void SetFrameTimingMode(int);
extern void STUB_printf(const char *, ...);
extern void LightShrubs(void *);
extern void resolve_lookup_record(void *);
extern void level_store_value_in_table_slot(void *, int);
extern void counter_clear_group(void);
extern int fast_decompress_pal(void *, void *);
extern int load_read_disc_with_pause_pal(void *, int, int);
extern void moby_init_instance_pal(void *, int);
extern void cam_update_state_pal(void);
extern void InitializeHero_pal(void);
extern void hero_reset_to_idle(void);
extern void SetupLevelCameras(void);
extern void level_init_object_tables(void);
extern void menu_reset_state_pal(void);
extern void level_clear_slot_table(void);
extern void level_l00_clear_counter_list(void);
extern void level_l00_clear_counter_list_2(void);
extern void moby_clear_fading_list(void);
extern void gfx_enable_draw_flag(void);
extern void sheep_clear_active_list(void);
extern void pickup_update_interactive(unsigned char *);

/* Loads the level gameplay data (ties, shrubs, mobys, paths) into the level heap and returns the next free heap address. */
char *LoadLevelData_pal(int reload)
{
    LevelFile *file = (LevelFile *)g_level_memory_l00.draw_lists[0];
    char *heap = (char *)g_level_memory_l00.assets_end;
    float *start_pos;
    short *idx = g_moby_index_table; /* moby index by file order, rebuilt at each use */
    int tmp; /* scratch int: the data of the groups of shrubs, a group's offset and end flag in the group loop */
    char *p;

    /* `file` is the decompressed level image; it starts with a table of section offsets, which
       PART reads. */
    if (!reload) {
        load_read_disc_with_pause_pal(heap, g_disc_table.level_gameplay.sector + g_disc_table.level_base, g_disc_table.level_gameplay.size);
        g_loader_archives.archive1 = (int)heap;
    }
    FlushCache(0);
    fast_decompress_pal((void *)g_loader_archives.archive1, file);
    FlushCache(0);
    FastMemSet(&g_hero, 0, 0x2540);
    FastMemSet(&g_camera_l00, 0, 0x410);
    FastMemSet(g_moby_animation_slots, 0, 0x180);
    moby_clear_object_slots();
    srand(1234);
    if (g_is_pal_video) {
        if (g_frame_rate_scale == 1.0f)
            SetFrameTimingMode(1);
    } else {
        if (g_frame_rate_scale != 1.0f)
            SetFrameTimingMode(0);
    }
    g_collision_hit_l00.memory = g_collision_result_pointer;
    g_collision_hit_l00.mobys = g_collision_result_buffer_l00;
    g_collision_hit_l00.next_moby = 0;
    g_collision_hit_l00.flags = 0;
    g_collision_hit_l00.next_message = 0;
    FastMemZero16(g_coll_cell_grid, 0x1C000);
    FastMemZero16(g_coll_cell_slot_bitmap, 0xC0);

    /* The settings of the level. */
    p = PART(settings);
    TAKE(int, g_view_params_l00.background_r);
    TAKE(int, g_view_params_l00.background_g);
    TAKE(int, g_view_params_l00.background_b);
    TAKE(unsigned char, g_fog_color_red_l00);
    TAKE(unsigned char, g_fog_color_green_l00);
    TAKE(unsigned char, g_fog_color_blue_l00);
    g_fog_near_l00 = *(float *)p;
    g_fog_far_l00 = *(float *)(p + 4);
    g_fog_near_intensity_l00 = *(float *)(p + 8);
    g_fog_far_intensity_l00 = *(float *)(p + 0xC);
    g_death_height = *(float *)(p + 0x10);
    g_spherical_world_l00 = 0;
    p += 0x14;
    if (*(int *)p) {
        g_spherical_world_l00 = 1;
        g_spherical_world_center_l00 = *(float *)(p + 4);
        g_level_float_param_first = *(float *)(p + 8);
        g_level_float_param_second = *(float *)(p + 0xC);
        g_level_float_param_third = 1.0f;
    }
    start_pos = (float *)(p + 0x10);
    p += 0x20;
    g_hero_moby_default.i40 = *(int *)p;
    g_hero_moby_default.i44 = *(int *)(p + 4);
    g_hero_moby_default.i48 = *(int *)(p + 8);
    g_level_chunks_l00.count = 0;
    p += 0x10;
    if (*(int *)(p + 0xC)) {
        int i;

        g_level_chunks_l00.count = *(int *)(p + 0xC);
        for (i = 0; i < g_level_chunks_l00.count; i++) {
            LevelChunks *entry = (LevelChunks *)((char *)&g_level_chunks_l00 + (i << 4));

            entry->plane_points[0][0] = *(float *)p;
            entry->plane_points[0][1] = *(float *)(p + 4);
            entry->plane_points[0][2] = *(float *)(p + 8);
            entry->plane_normals[0][0] = *(float *)(p + 0x10);
            entry->plane_normals[0][1] = *(float *)(p + 0x14);
            entry->plane_normals[0][2] = *(float *)(p + 0x18);
            p += 0x20;
        }
    } else {
        p += 0x20;
    }
    g_global_sound_count_l00 = *(int *)p;
    UpdateFog();
    g_tfrag_draw_distance = 983040.0f;
    g_shrub_draw_distance = 500.0f;
    g_tie_draw_distance_l00 = 0x3C0;
    g_moby_draw_distance_l00 = 0x3C0;
    g_particle_draw_distance_l00 = 0x1F4000;
    SetBackgroundColor(g_view_params_l00.background_r, g_view_params_l00.background_g, g_view_params_l00.background_b);
    VU0_loadMicroProgram(g_gfx_dma_chain_buffer);
    FastMemZero16(g_point_lights_l00, 0x100);
    FastMemZero16(g_point_light_states_l00, 0x180);
    FastMemZero16(g_directional_lights_l00, 0x400);

    /* The directional lights, 12 at most: number 11 is the one for "none". */
    {
        char *section = PART(directional_lights);
        int n = *(int *)section;

        section += PART_HEAD_SIZE;
        if (n >= 12) {
            STUB_printf(g_str_startup_message);
            n = 12;
        }
        if (n)
            mem_copy_aligned(g_directional_lights_l00, section, n << 6);
    }

    /* The environment zones. */
    if (file->environment_zones) {
        char *section = PART(environment_zones);
        int n = *(int *)section;

        section += PART_HEAD_SIZE;
        g_environment_zone_count = n;
        if (n) {
            char *entries;

            mem_copy_aligned(g_environment_zone_spheres, section, n << 4);
            entries = g_environment_zone_lights_l00;
            mem_copy_aligned(entries, section + (g_environment_zone_count << 4), g_environment_zone_count << 7);
            if (g_environment_zone_count > 0) {
                char *entry = entries;
                int left = g_environment_zone_count;

                do {
                    if (*(int *)(entry + 0x48) < 0)
                        *(int *)(entry + 0x48) = 11;
                    if (*(int *)(entry + 0x4C) < 0)
                        *(int *)(entry + 0x4C) = 11;
                    entry += 0x80;
                } while (--left);
            }
        }
    } else {
        g_environment_zone_count = 0;
    }
    if (g_tfrag_count > 0) {
        char *entry = g_tfrag_render_data + 0x36;
        int left = g_tfrag_count;

        do {
            *(unsigned short *)entry = 0xFFFF;
            entry += 0x40;
        } while (--left);
    }
    {
        int i = 0;

        while (i < g_tfrag_count) {
            unsigned short *q = (unsigned short *)0x70003000;
            int k = 0;

            while (k < 0x3FF && i < g_tfrag_count) {
                *q++ = i;
                k++;
                i++;
            }
            *q = 0xFFFF;
            LightTfrags((void *)0x70003000);
        }
    }
    g_level_memory_l00.help_texts = (s32)heap;

    /* The help texts of the current language (g_option_toggle_b[2]). */
    if (file->help_texts[0]) {
        int lang = g_option_toggle_b[2] * 4;
        char *section = (char *)file + *(int *)((char *)file + lang + 16);
        int size;
        int i;

        g_subtitle_state_l00.count = *(int *)section;
        section += 4;
        size = *(int *)section;
        section += 4;
        g_subtitle_entries_l00 = (LevelTextEntry *)heap;
        size += 3;
        size &= ~3;
        size -= 8;
        mem_copy_aligned(heap, section, size);
        for (i = 0; i < g_subtitle_state_l00.count; i++) {
            int delta = (int)g_subtitle_entries_l00 - 8;

            g_subtitle_entries_l00[i].offset += delta;
        }
        heap = ALIGN64(heap + size);
    }
    g_level_memory_l00.ties = (s32)heap;

    /* The ties. */
    {
        char *section = PART(ties);
        int n = *(int *)section;
        char *instance_data;
        int last;
        int i;

        section += PART_HEAD_SIZE;
        g_tie_count = n;
        if (n >= 0x1000)
            g_tie_count = 0xFFF;
        g_tie_table_l00 = (TieInstance *)heap;
        g_level_value_word = g_level_memory_l00.work;
        heap += g_tie_count << 5;
        g_level_zero_word_first = 0;
        g_level_zero_word_second = 0;
        g_level_zero_word_third = 0;
        if (g_tie_count)
            FastMemSet(g_tie_table_l00, 0, g_tie_count << 5);
        heap = ALIGN64(heap);
        g_tie_matrix_table_l00 = (InstanceMatrix *)heap;
        heap += g_tie_count << 6;
        if (g_tie_count)
            FastMemSet(g_tie_matrix_table_l00, 0, g_tie_count << 6);
        instance_data = heap;
        last = -1;
        g_tie_table_end = g_tie_table_l00 + g_tie_count;
        for (i = 0; i < g_tie_count; i++) {
            LevelTieRecord *record = (LevelTieRecord *)section;
            TieInstance *tie = g_tie_table_l00 + i;
            InstanceMatrix *m = g_tie_matrix_table_l00 + i;
            int draw_distance;
            int occlusion_id;
            float scale;

            tie->class_slot = g_tie_slot_by_class_l00[record->class_id];
            if (tie->class_slot != last) {
                g_tie_class_table[tie->class_slot]->first_instance = tie;
                g_tie_class_table[tie->class_slot]->instance_count = 0;
                g_tie_class_table[tie->class_slot]->instance_data = instance_data;
                last = tie->class_slot;
            }
            g_tie_class_table[tie->class_slot]->instance_count++;
            instance_data += ((g_tie_class_table[tie->class_slot]->h38 + 3) >> 1) << 2;
            draw_distance = record->draw_distance >> 4;
            if (draw_distance >= 0x100)
                draw_distance = 0xFF;
            tie->h18 = 0;
            tie->h1A = 0xFFFF;
            tie->h16 = 0;
            tie->h14 = 0xFFFF;
            tie->draw_distance = draw_distance;
            tie->b1F = 0xFF;
            occlusion_id = record->occlusion;
            qcopy(m->row, record->matrix[0]);
            qcopy(&m->row[1], record->matrix[1]);
            qcopy(&m->row[2], record->matrix[2]);
            qcopy(&m->row[3], record->matrix[3]);
            tie->occlusion = occlusion_id;
            section += sizeof(LevelTieRecord);
            tie->index = i;
            m->row[3].f[3] = g_tie_class_table[tie->class_slot]->scale;
            matrix_mul_vec3(tie, &g_tie_class_table[tie->class_slot]->sphere, m);
            scale = FastVecLength(m->row);
            scale = math_max_float(scale, FastVecLength(&m->row[1]));
            tie->bounds.f[3] = g_tie_class_table[tie->class_slot]->sphere.f[3] * math_max_float(scale, FastVecLength(&m->row[2]));
            scale_vector(tie, tie, m->row[3].f[3]);
            FastVecAdd(tie, tie, &m->row[3]);
            (g_tie_matrix_table_l00 + i)->row[0].f[3] = 1.0f / FastVecLength(&(g_tie_matrix_table_l00 + i)->row[0]);
            (g_tie_matrix_table_l00 + i)->row[1].f[3] = 1.0f / FastVecLength(&(g_tie_matrix_table_l00 + i)->row[1]);
            (g_tie_matrix_table_l00 + i)->row[2].f[3] = 1.0f / FastVecLength(&(g_tie_matrix_table_l00 + i)->row[2]);
            tie->h18 = *(unsigned short *)section;
            section += 0x10;
        }
        if (g_render_class_slot_count >= 0x80)
            g_render_class_slot_count = 0x7F;
        heap = ALIGN64(instance_data);
    }

    /* The colours of the ties, for each a number and its colours. */
    if (file->tie_colors) {
        short *section = (short *)PART(tie_colors);
        int idx = *section++;

        while (idx != -1) {
            if (idx < g_tie_count) {
                TieInstance *tie = g_tie_table_l00 + idx;
                TieClass *cls = g_tie_class_table[tie->class_slot];

                mem_copy_aligned(cls->instance_data + ((((cls->h38 + 3) >> 1) * (tie - cls->first_instance)) << 2), section + 1, *section << 1);
            }
            section += *section + 1;
            idx = *section++;
        }
    }

    /* The groups of ties. */
    {
        int *section = (int *)PART(tie_groups);
        int n = *section++;
        int size = *section++;
        int *offsets;
        char *base;

        section += 2;
        offsets = section;
        g_instance_groups.unk_000 = (int)heap;
        heap += n << 2;
        heap = ALIGN64(heap);
        section += (n + 3) & ~3;
        base = heap;
        heap += size;
        heap = ALIGN64(heap);
        if (n) {
            int i;

            for (i = 0; i < n; i++) {
                if (offsets[i] != -1) {
                    g_instance_groups.unk_004 = i + 1;
                    ((int *)g_instance_groups.unk_000)[i] = (int)(base + offsets[i]);
                } else {
                    ((int *)g_instance_groups.unk_000)[i] = 0;
                }
            }
        }
        if (size)
            FastMemCopy(base, (char *)(((int)section + 0xF) & ~0xF), size);
    }
    g_level_memory_l00.shrubs = (s32)heap;

    /* The shrubs. */
    {
        char *section = PART(shrubs);
        int n = *(int *)section;
        int last;
        int i;

        g_shrub_table = (ShrubInstance *)heap;
        section += PART_HEAD_SIZE;
        g_shrub_count = n;
        heap += n << 5;
        if (n)
            FastMemSet(g_shrub_table, 0, n << 5);
        heap = ALIGN64(heap);
        g_shrub_matrix_table = (InstanceMatrix *)heap;
        heap += g_shrub_count << 6;
        if (g_shrub_count)
            FastMemSet(g_shrub_matrix_table, 0, g_shrub_count << 6);
        g_shrub_data_table = (unsigned char *)heap;
        heap += g_shrub_count * 0x60;
        heap = ALIGN64(heap);
        if (g_shrub_count)
            FastMemSet(g_shrub_data_table, 0, g_shrub_count * 0x60);
        last = -1;
        g_level_l00_pointer_table[1] = (int)g_shrub_data_table;
        g_shrub_table_end = g_shrub_table + g_shrub_count;
        for (i = 0; i < g_shrub_count; i++) {
            LevelShrubRecord *record = (LevelShrubRecord *)section;
            int cls = g_shrub_slot_by_class_l00[record->class_id];
            ShrubInstance *shrub = g_shrub_table + i;
            InstanceMatrix *m = g_shrub_matrix_table + i;
            float raw_distance, a, b, scale;
            int w, h, r, g, blue;

            shrub->class_slot = cls;
            if (cls != last) {
                last = cls;
                g_shrub_l00_class_table[cls]->first_instance = shrub;
                g_shrub_l00_class_table[cls]->instance_count = 0;
            }
            g_shrub_l00_class_table[cls]->instance_count++;
            shrub->index = i;
            raw_distance = record->draw_distance;
            shrub->draw_distance = raw_distance;
            if (raw_distance < 16.0f)
                shrub->draw_distance = 16.0f;
            shrub->b1B = 0;
            shrub->h1E = 0xFFFF;
            if (g_shrub_l00_class_table[cls]->mip_packet) {
                float t;

                shrub->b17 = FloatToInt(*g_shrub_l00_class_table[cls]->mip_packet);
                t = IntToFloat(shrub->b17) + 24.0f;
                if (shrub->draw_distance < t)
                    shrub->draw_distance = t;
            }
            qcopy(m->row, record->matrix[0]);
            qcopy(&m->row[1], record->matrix[1]);
            qcopy(&m->row[2], record->matrix[2]);
            qcopy(&m->row[3], record->matrix[3]);
            section += sizeof(LevelShrubRecord);
            m->row[3].f[3] = g_shrub_l00_class_table[cls]->scale_020;
            a = (FastVecLength(m->row) + FastVecLength(&m->row[1])) * 0.5f;
            b = FastVecLength(&m->row[2]);
            w = FloatToInt(a * 4096.0f);
            h = FloatToInt(b * 4096.0f);
            if (h > 0x10000)
                h = 0x10000;
            if (w > 0x10000)
                w = 0x10000;
            m->row[2].i[3] = w | (h << 16);
            r = *(int *)section;
            section += 4;
            g = *(int *)section;
            section += 4;
            blue = *(int *)section;
            section += 8;
            g = (g << 8) | 0x80000000;
            m->row[0].i[3] = (blue << 16) | g | r;
            shrub->h1C = *(unsigned short *)section;
            section += 0x10;
            matrix_mul_vec3(shrub, g_shrub_l00_class_table[cls], m);
            scale = FastVecLength(m->row);
            scale = math_max_float(scale, FastVecLength(&m->row[1]));
            shrub->bounds.f[3] = g_shrub_l00_class_table[cls]->radius * math_max_float(scale, FastVecLength(&m->row[2]));
            scale_vector(shrub, shrub, m->row[3].f[3]);
            FastVecAdd(shrub, shrub, &m->row[3]);
        }
    }
    {
        unsigned short *q = (unsigned short *)0x70000000;
        int i;

        for (i = 0; i < g_shrub_count; i++)
            *q++ = i;
        *q = 0xFFFF;
        LightShrubs((void *)0x70000000);
    }
    {
        int i;

        for (i = 0; i < g_shrub_count; i++) {
            unsigned char *q = g_shrub_data_table + i * 0x60;
            int r = 0;
            int g = 0;
            int b = 0;
            int n = 24;
            int j;

            for (j = 0; j < n; j++) {
                r += q[0];
                g += q[1];
                b += q[2];
                q += 4;
            }
            g /= n;
            b /= n;
            r /= n;
            *(int *)((char *)g_shrub_matrix_table + i * 0x40 + 0x1C) = (b << 16) | (g << 8) | r;
        }
    }

    /* The groups of shrubs. */
    {
        int *section = (int *)PART(shrub_groups);
        int n = *section++;
        int size = *section++;
        int *offsets;

        section += 2;
        offsets = section;
        g_instance_groups.p1_c = (int)heap;
        heap += n << 2;
        heap = ALIGN64(heap);
        section += n;
        tmp = (int)heap;
        heap += size;
        heap = ALIGN64(heap);
        if (n) {
            int i;

            for (i = 0; i < n; i++) {
                if (offsets[i] != -1) {
                    g_instance_groups.unk_00C = i + 1;
                    ((int *)g_instance_groups.p1_c)[i] = tmp + offsets[i];
                } else {
                    ((int *)g_instance_groups.p1_c)[i] = 0;
                }
            }
        }
        if (size)
            FastMemCopy((char *)tmp, (char *)(((int)section + 0xF) & ~0xF), size);
    }

    /* The cameras. */
    if (file->cameras) {
        char *section = PART(cameras);
        int n = *(int *)section;

        g_camera_defs_l00 = (CameraDefEntry *)heap;
        section += PART_HEAD_SIZE;
        g_camera_def_count = n;
        heap += n << 5;
        if (n)
            FastMemSet(g_camera_defs_l00, 0, n << 5);
        heap = ALIGN64(heap);
        if (g_camera_def_count > 0) {
            CameraDefEntry *entry = g_camera_defs_l00;
            int left = g_camera_def_count;

        copy_record:
            entry->i_c = *(int *)section;
            section += 4;
            entry->unk_000 = ((float *)section)[0];
            entry->unk_004 = ((float *)section)[1];
            entry->unk_008 = ((float *)section)[2];
            section += 0xC;
            entry->unk_010 = ((float *)section)[0];
            entry->unk_014 = ((float *)section)[1];
            entry->unk_018 = ((float *)section)[2];
            section += 0xC;
            entry->ent = *(int *)section;
            section += 4;
            entry++;
            if (--left)
                goto copy_record;
        }
    }

    /* The sound boxes. */
    if (file->sound_boxes) {
        char *section = PART(sound_boxes);
        int n = *(int *)section;

        section += PART_HEAD_SIZE;
        g_sound_state.updater_count = n;
        if (n) {
            int size = n * 0x90;
            int i;

            g_sound_state.updaters = (SoundInstance *)heap;
            heap += size;
            heap = ALIGN64(heap);
            FastMemSet((SoundInstance *)g_sound_state.updaters, 0, size);
            for (i = 0; i < g_sound_state.updater_count; i++) {
                SoundInstance *entry = (SoundInstance *)g_sound_state.updaters + i;

                mem_copy_aligned(entry, section, 0x90);
                section += 0x90;
                resolve_lookup_record(entry);
            }
        } else {
            g_sound_state.updaters = 0;
        }
    }

    /* The mobys. */
    g_level_memory_l00.mobys = (s32)heap;
    {
        char *p = PART(mobys);
        int group_flags = (int)g_moby_group_flags;
        int n2;
        int count = 0;
        int n;
        char *next;
        int i;

        TAKE(int, n);
        n2 = *(int *)p;
        p += 0xC;
        g_moby_pool_start_l00[0] = (Moby *)heap;
        FastMemSet(heap, 0, (n + n2) << 8);
        FastMemSet(g_collectible_value_table, 0, 0xC0);
        FastMemSet(g_collectible_bonus_table, 0, 0xC0);
        for (i = 0; i < n; i++) {
            int mission;
            int bolt_source;
            int flags;
            int uid;
            int bolts;
            int bolts_after;
            int xp;
            int xp_after;
            int challenge;
            int bolts_given;
            int xp_given;
            char skip = 0;

            next = p + ((*(int *)p >> 2) << 2);
            p += 4;
            TAKE(int, mission);
            TAKE(int, bolt_source);
            TAKE(int, flags);
            TAKE(int, uid);
            TAKE(int, bolts);
            TAKE(int, bolts_after);
            TAKE(int, xp);
            TAKE(int, xp_after);
            TAKE(int, challenge);
            bolts_given = bolts;
            xp_given = xp;
            /* `mission` and `bolt_source` select a collectible group and `challenge` is probably the level that
               the moby belongs to. A moby skipped because the group has not reached it still
               adds its bolts and XP to the group's totals. */
            if (mission >= 0 && challenge > 0) {
                int k = mission + g_current_map_index * 16;
                int group_level = (*(unsigned char *)(k + group_flags) >> (bolt_source * 2)) & 3;

                if (group_level == 0)
                    group_level = level_get_difficulty_scaled(mission);
                if (*(int *)p == 0x1F5 || *(int *)p == 0x200) {
                    skip = challenge < group_level;
                } else if (group_level < challenge) {
                    g_collectible_value_table[mission][bolt_source] += xp_given;
                    g_collectible_bonus_table[mission][bolt_source] += bolts_given;
                    skip = 1;
                }
            }
            if (!skip && flags) {
                if (g_level_l00_checkpoint.mobys.gone[uid]) {
                    skip = 1;
                } else if (flags & (MOBY_SPAWN_UNTIL_MISSION | MOBY_SPAWN_AFTER_MISSION)) {
                    if (g_mission_flags_l00[mission] & 0x80) {
                        if (flags & MOBY_SPAWN_AFTER_MISSION) {
                            int odd = uid & 1;
                            int c = SAVE_CELL(uid);

                            if (!(odd ? (c >> 4) & 8 : c & 8)) {
                                unsigned char *cell = &SAVE_CELL(uid);
                                int c2 = *cell;
                                int v = odd ? c2 | 0x80 : c2 | 8;
                                int c3;
                                int w;

                                *cell = v;
                                c3 = *cell;
                                w = odd ? c3 & 0x8F : c3 & 0xF8;
                                *cell = w;
                            }
                            bolts_given = bolts_after;
                            xp_given = xp_after;
                        } else {
                            skip = 1;
                        }
                    } else {
                        skip = !(flags & MOBY_SPAWN_UNTIL_MISSION);
                    }
                } else if (flags & MOBY_SPAWN_ONCE_A_VISIT) {
                    if (reload) {
                        int odd = uid & 1;
                        unsigned char *cell = &SAVE_CELL(uid);
                        int c = *cell;
                        int w = odd ? c & 0x8F : c & 0xF8;

                        *cell = w;
                    } else {
                        int odd = uid & 1;
                        int c = SAVE_CELL(uid);

                        if (odd ? (c >> 4) & 7 : c & 7)
                            skip = 1;
                    }
                } else if ((flags & (MOBY_SPAWN_UNTIL_KILLED | MOBY_SPAWN_ONCE_A_VISIT)) == MOBY_SPAWN_UNTIL_KILLED) {
                    int odd = uid & 1;
                    int c = SAVE_CELL(uid);

                    if (odd ? (c >> 4) & 7 : c & 7)
                        skip = 1;
                }
            }
            if (skip) {
                idx[i] = -1;
            } else {
                Moby *m;
                int snap_to_ground;
                float ground_offset;
                int pvar_index;
                int r;
                int g;
                int b;
                int light;

                idx[i] = count;
                m = g_moby_pool_start_l00[0] + count;
                moby_init_instance_pal(m, *(int *)p);
                p += 4;
                m->uid = uid;
                m->mission = mission;
                m->bolt_source = bolt_source & 0xF;
                if (flags == 0)
                    m->bolt_source |= 0x80;
                m->bolts = bolts_given;
                m->full_bolts = xp_given;
                if (m->pclass)
                    m->scale = m->pclass->scale * *(float *)p;
                p += 4;
                TAKE(unsigned short, m->draw_dist);
                m->update_dist = *(unsigned char *)p;
                p += 0xC;
                TAKE_VECTOR(m->position[0], m->position[1], m->position[2]);
                TAKE_VECTOR(m->rot[0], m->rot[1], m->rot[2]);
                TAKE(unsigned char, m->group);
                TAKE(int, snap_to_ground);
                TAKE(float, ground_offset);
                if (snap_to_ground) {
                    float h = coll_probe_ground_height_below(m->position, 0, 0.5f);

                    if (0.0f < h)
                        m->position[2] = h + ground_offset;
                }
                p += 4;
                pvar_index = *(int *)p;
                m->occlusion = OCCLUSION_ALWAYS_VISIBLE;
                p += 4;
                *(int *)&m->pvars = pvar_index;
                if (*(int *)p == 0)
                    m->occlusion = 0;
                p += 4;
                if (m->pclass)
                    m->pclass->flags |= *(unsigned short *)p;
                m->flags |= *(unsigned short *)p;
                p += 4;
                if (m->pclass)
                    refresh_moby_spatial_bounds(m);
                TAKE(int, r);
                TAKE(int, g);
                TAKE(int, b);
                TAKE(int, light);
                gfx_pack_render_command_fields(m, (b << 16) + (g << 8) + r, 0, 0, 0);
                *(int *)&m->light = light;
                m->unk_7E &= 0xFE;
                if (g_current_map_index >= 0 && *(int *)p != -1)
                    level_store_value_in_table_slot(m, *(int *)p);
                count++;
            }
            p = next;
        }
        {
            Moby *tail = g_moby_pool_start_l00[0] + count;
            int total = (count + n2) << 8;

            g_moby_spare_start_l00 = tail;
            moby_init_instance_pal(tail, 0);
            heap += total;
            tail->state = 0xFD;
            g_moby_pool_end_l00 = g_moby_spare_start_l00 + 1;
            g_moby_pool_end_l00->state = 0xFF;
            g_moby_memory_end_l00 = heap;
            heap += n2 << 7;
            heap = ALIGN64(heap);
            g_level_memory_l00.moby_vars = (s32)heap;
            g_moby_pool_last_l00 = (Moby *)((char *)g_moby_pool_start_l00[0] + total - 0x100);
        }
    }

    /* The variables of the mobys, cameras and sound boxes. */
    if (file->var_data) {
        char *data = PART(var_data);
        VarPart *table = (VarPart *)PART(var_table);
        int i;
        Moby *m;

        for (i = 0; i < g_camera_def_count; i++) {
            int row = g_camera_defs_l00[i].ent;

            if (row < 0) {
                g_camera_defs_l00[i].ent = 0;
            } else {
                int size = table[row].size;
                char *src = data + table[row].offset;

                g_camera_defs_l00[i].ent = (int)heap;
                FastMemCopy(heap, src, size);
                table[row].offset = (int)heap;
                heap += size;
            }
        }
        for (i = 0; i < g_sound_state.updater_count; i++) {
            int row = ((SoundInstance *)g_sound_state.updaters)[i].i8;

            if (row < 0) {
                ((SoundInstance *)g_sound_state.updaters)[i].i8 = 0;
            } else {
                int size = table[row].size;
                char *src = data + table[row].offset;

                ((SoundInstance *)g_sound_state.updaters)[i].i8 = (int)heap;
                FastMemCopy(heap, src, size);
                table[row].offset = (int)heap;
                heap += size;
            }
        }
        for (m = g_moby_pool_start_l00[0]; m != g_moby_pool_end_l00; m++) {
            if (m->oclass == 0) {
                m->pvars = 0;
            } else {
                int row = (int)m->pvars;

                if (row < 0) {
                    m->pvars = 0;
                } else {
                    int size = table[row].size;
                    char *src = data + table[row].offset;

                    *(int *)&m->pvars = (int)heap;
                    FastMemCopy(heap, src, size);
                    table[row].offset = (int)heap;
                    heap += size;
                }
            }
        }
        heap = ALIGN64(heap);
    }
    g_level_memory_l00.moby_groups = (s32)heap;

    /* Variables that hold the number of a moby get the one it has now. */
    if (file->moby_links) {
        VarFixup *fixup = (VarFixup *)PART(moby_links);
        VarPart *table = (VarPart *)PART(var_table);

        while (fixup->row >= 0) {
            int vars = table[fixup->row].offset;
            int offset = fixup->offset;

            if (vars >= g_level_memory_l00.assets) {
                int *link = (int *)(vars + offset);

                if (*link >= 0)
                    *link = idx[*link];
            }
            fixup++;
        }
    }

    /* Variables that point to others get their address. */
    if (file->var_pointers) {
        VarFixup *fixup = (VarFixup *)PART(var_pointers);
        VarPart *table = (VarPart *)PART(var_table);

        while (fixup->row >= 0) {
            int vars = table[fixup->row].offset;
            int offset = fixup->offset;

            if (vars >= g_level_memory_l00.assets) {
                int *link = (int *)(vars + offset);

                *link += vars;
            }
            fixup++;
        }
    }

    /* The groups of mobys. */
    if (file->moby_groups) {
        char *q = PART(moby_groups);
        char *base = heap;
        int *offsets;
        int n;
        int size;
        int i;

        n = *(int *)q;
        q += 4;
        size = *(int *)q;
        offsets = (int *)(q + 0xC);
        heap += size;
        q = (char *)offsets + (n << 2);
        heap = ALIGN64(heap);
        if (size)
            FastMemCopy(base, q, size);
        FastMemSet(g_moby_group_lists_l00, 0, 0x3C0);
        for (i = 0; i < n; i++, offsets++) {
            tmp = *offsets;
            if (tmp >= 0) {
                int g = (int)(base + tmp);
                unsigned short *src;
                short *dst;

                g_moby_group_lists_l00[i] = g;
                src = (unsigned short *)g;
                dst = (short *)src;
                g_moby_group_count_l00 = i + 1;
                do {
                    int id = *src;
                    short t;

                    tmp = *(short *)src;
                    g = (id & 0x7FFF) << 1; /* the entry's slot in the moby index, in two steps */
                    g += (int)idx;
                    tmp &= 0x8000;
                    t = *(short *)g;
                    if (t >= 0)
                        *dst++ = t;
                    if (tmp) {
                        if (g_moby_group_lists_l00[i] < (int)dst)
                            dst[-1] |= 0x8000;
                        else
                            g_moby_group_lists_l00[i] = 0;
                        break;
                    }
                    src++;
                } while (!tmp);
            }
        }
    }

    /* The data that several mobys share. */
    if (file->shared_vars) {
        char *q = PART(shared_vars);
        char *base = heap;
        VarPart *table;
        int size;
        int n;
        int i;

        size = *(int *)q;
        q += 4;
        n = *(int *)q;
        q += 0xC;
        heap += size;
        heap = ALIGN64(heap);
        if (size)
            FastMemCopy(base, q, size);
        q += size;
        table = (VarPart *)PART(var_table);
        for (i = 0; i < n; i++) {
            int w = *(int *)q;
            int hi = w >> 16;
            int vars = table[w & 0xFFFF].offset;

            if (vars >= g_level_memory_l00.assets)
                *(int *)(vars + hi) = (int)(base + *(int *)(q + 4));
            q += 8;
        }
    }

    /* The paths. */
    if (file->paths) {
        char *q = PART(paths);
        char *src;
        int size;
        int i;

        g_path_count = *(int *)q;
        src = q + *(int *)(q + 4);
        size = *(int *)(q + 8);
        g_path_data = heap;
        heap += size;
        q += PART_HEAD_SIZE;
        heap = ALIGN64(heap);
        if (size)
            FastMemCopy(g_path_data, src, size);
        for (i = 0; i < g_path_count; i++) {
            g_paths_l00[i] = g_path_data + *(int *)q;
            q += 4;
        }
    }

    /* The rails. */
    if (file->rails) {
        char *q = PART(rails);
        char *src;
        char *rail_data;
        int n;
        int size;
        int i;

        n = *(int *)q;
        g_rail_count = n;
        src = q + *(int *)(q + 4);
        size = *(int *)(q + 8);
        g_rails_l00 = (RailEntry *)heap;
        heap += n << 5;
        q += PART_HEAD_SIZE;
        heap = ALIGN64(heap);
        if (n > 0) {
            RailEntry *entry = g_rails_l00;

            i = n;
            do {
                qcopy(entry, q);
                q += PART_HEAD_SIZE;
                entry->mode = *(int *)q;
                q += PART_HEAD_SIZE;
                entry++;
            } while (--i != 0);
        }
        rail_data = heap;
        heap += size;
        heap = ALIGN64(heap);
        if (size)
            FastMemCopy(rail_data, src, size);
        for (i = 0; i < g_rail_count; i++) {
            g_rails_l00[i].path = rail_data + *(int *)q;
            q += 4;
        }
    }

    /* The clip volumes, 0x90 bytes each from 0x80 in the file. */
    if (file->clip_volumes) {
        char *q = PART(clip_volumes);
        int n = *(int *)q;
        int i;

        g_clip_volumes = heap;
        g_clip_volume_count = n;
        q += PART_HEAD_SIZE;
        heap += n * 0x90;
        heap = ALIGN64(heap);
        if (n)
            FastMemSet(g_clip_volumes, 0, n * 0x90);
        for (i = 0; i < g_clip_volume_count; i++) {
            mem_copy_aligned(g_clip_volumes + i * 0x90, q, 0x90);
            q += 0x80;
        }
    }

    /* sections 0x68, 0x6C, 0x70: cuboids, spheres and cylinders */
    if (file->cuboids) {
        char *q = PART(cuboids);
        int n = *(int *)q;
        int i;

        g_cuboids_l00 = heap;
        q += PART_HEAD_SIZE;
        g_cuboid_count = n;
        heap += n << 7;
        heap = ALIGN64(heap);
        if (n)
            FastMemSet(g_cuboids_l00, 0, n << 7);
        for (i = 0; i < g_cuboid_count; i++) {
            mem_copy_aligned(&g_cuboids_l00[i], q, 0x80);
            q += 0x80;
        }
    }
    if (file->spheres) {
        char *q = PART(spheres);
        int n = *(int *)q;
        int i;

        g_spheres_l00 = heap;
        q += PART_HEAD_SIZE;
        g_sphere_count = n;
        heap += n << 7;
        heap = ALIGN64(heap);
        if (n)
            FastMemSet(g_spheres_l00, 0, n << 7);
        for (i = 0; i < g_sphere_count; i++) {
            mem_copy_aligned(&g_spheres_l00[i], q, 0x80);
            q += 0x80;
        }
    }
    if (file->cylinders) {
        char *q = PART(cylinders);
        int n = *(int *)q;
        int i;

        g_cylinders = heap;
        q += PART_HEAD_SIZE;
        g_cylinder_count = n;
        heap += n << 7;
        heap = ALIGN64(heap);
        if (n)
            FastMemSet(g_cylinders, 0, n << 7);
        for (i = 0; i < g_cylinder_count; i++) {
            mem_copy_aligned(&g_cylinders[i], q, 0x80);
            q += 0x80;
        }
    }

    /* The collision for the camera. */
    if (file->camera_collision_grid) {
        char *section = PART(camera_collision_grid);
        int size = *(int *)section;

        g_camera_collision_grid = heap;
        section += PART_HEAD_SIZE;
        size += 0x4000;
        heap += size;
        mem_copy_aligned(g_camera_collision_grid, section, size);
        heap = ALIGN64(heap);
    }

    /* The circle zones. */
    if (file->circle_zones) {
        char *section = PART(circle_zones);
        int n = *(int *)section;

        g_circle_zones = heap;
        section += PART_HEAD_SIZE;
        g_circle_zone_count = n;
        heap = (char *)(((int)heap + (n << 4) + 0x83F) & 0xFFFFFFC0);
        if (n)
            mem_copy_aligned(g_circle_zones, section, (n << 4) + 0x800);
        else
            mem_copy_aligned(g_circle_zones, section, 0x800);
    }

    /* The environment samples. */
    if (file->environment_samples) {
        char *section = PART(environment_samples);
        int n = *(int *)section;

        g_environment_samples = heap;
        section += PART_HEAD_SIZE;
        g_environment_sample_count = n;
        heap += n << 5;
        heap = ALIGN64(heap);
        if (n)
            mem_copy_aligned(g_environment_samples, section, n << 5);
    }
    g_particle_pool_l00 = heap;
    g_level_memory_l00.particles = (s32)heap;
    heap += 0x20000;
    g_particle_pool_word_b_l00 = -1;
    g_particle_pool_word_a_l00 = 0;
    g_particle_pool_word_c_l00 = 0;
    FastMemZero16(g_particle_pool_bitmap_l00, 0x200);

    if (g_current_map_index >= 0) {
        g_hero_moby_default.hero = 0;
        if (0.0f < start_pos[0]) {
            Moby *m = CreateMoby(0xD54);

            m->position[0] = start_pos[0];
            m->position[1] = start_pos[1];
            m->position[2] = start_pos[2];
            m->rot[2] = start_pos[3];
            m->draw_dist = 0xFF;
            m->update_dist = 0x10;
            m->update = pickup_update_interactive;
            m->flags &= 0xFFFD;
            if (m->metal_dist)
                m->metal_dist = 8;
            refresh_moby_spatial_bounds(m);
            g_hero_moby_default.hero = m;
            level_store_value_in_table_slot(m, 0);
        }
    }
    heap = (char *)(((int)heap + 0xF) & ~0xF);

    /* The areas: a record and its five tables. */
    {
        char *section;
        int size;
        int i;

        section = PART(areas);
        g_areas_l00 = (RegionGroupEntry *)heap;
        size = *(int *)section;
        heap += size;
        mem_copy_aligned(g_areas_l00, section + 4, size);
        if (g_areas_l00->unk_004)
            g_areas_l00->unk_004 += (int)g_areas_l00;
        else
            g_areas_l00->unk_004 = 0;
        if (g_areas_l00->unk_008)
            g_areas_l00->unk_008 += (int)g_areas_l00;
        else
            g_areas_l00->unk_008 = 0;
        if (g_areas_l00->p_c)
            g_areas_l00->p_c += (int)g_areas_l00;
        else
            g_areas_l00->p_c = 0;
        if (g_areas_l00->unk_010)
            g_areas_l00->unk_010 += (int)g_areas_l00;
        else
            g_areas_l00->unk_010 = 0;
        if (g_areas_l00->unk_014)
            g_areas_l00->unk_014 += (int)g_areas_l00;
        else
            g_areas_l00->unk_014 = 0;
        for (i = 0; i < g_areas_l00->count; i++) {
            AreaEntry *entry;

            entry = (AreaEntry *)g_areas_l00 + i;
            if (entry[1].h0)
                entry[1].iC += (int)g_areas_l00->unk_004;
            else
                entry[1].iC = 0;
            entry = (AreaEntry *)g_areas_l00 + i;
            if (entry[1].h2)
                entry[1].i10 += (int)g_areas_l00->unk_008;
            else
                entry[1].i10 = 0;
            entry = (AreaEntry *)g_areas_l00 + i;
            if (entry[1].h4)
                entry[1].i14 += (int)g_areas_l00->p_c;
            else
                entry[1].i14 = 0;
            entry = (AreaEntry *)g_areas_l00 + i;
            if (entry[1].h6)
                entry[1].i18 += (int)g_areas_l00->unk_010;
            else
                entry[1].i18 = 0;
            entry = (AreaEntry *)g_areas_l00 + i;
            if (entry[1].h8)
                entry[1].i1C += (int)g_areas_l00->unk_014;
            else
                entry[1].i1C = 0;
        }
        {
            int bytes;

            g_area_members_l00 = (int)heap;
            bytes = g_areas_l00->count * 0x1C;
            heap += bytes;
            FastMemSet((void *)g_area_members_l00, 0, bytes);
        }
        {
            int j;

            for (j = 0; j < g_areas_l00->count; j++)
                *(int *)((j << 2) + g_area_members_l00) = g_area_members_l00 + (g_areas_l00->count << 2) + j * 0x18;
        }
    }

    if (g_occlusion_grid && file->occlusion) {
        int *q = (int *)PART(occlusion);
        int *occlusion_data;
        int n1;
        int n2;
        int n3;
        int tfrag_mismatch = 1;
        int tie_mismatch;

        occlusion_data = q;
        /* The three counts are for the occlusion entries of tfrags, ties and mobys, each entry
           being a bit index and an id. */
        n1 = q[0];
        n2 = q[1];
        n3 = q[2];
        q += 4;
        if (g_level_chunks_l00.count) {
            q += n1 * 2;
            if (g_level_chunks_l00.occlusion_count == n1)
                tfrag_mismatch = 0;
            g_level_chunks_l00.use_occlusion = tfrag_mismatch == 0;
        } else if (g_tfrag_count == n1) {
            int i;

            tfrag_mismatch = 0;
            for (i = 0; i < n1; i++) {
                if (((TfragInstance *)g_tfrag_render_data)[i].b3D != q[1])
                    tfrag_mismatch = 1;
                q += 2;
            }
        } else {
            q += n1 * 2;
        }
        tie_mismatch = 1;
        if (g_tie_table_end - g_tie_table_l00 == n2) {
            int i;

            tie_mismatch = 0;
            for (i = 0; i < n2; i++) {
                int id = (unsigned short)q[1];

                if (g_tie_table_l00[i].occlusion != id)
                    tie_mismatch = 1;
                q += 2;
            }
        } else {
            q += n2 * 2;
        }
        {
            Moby *m;
            int i;
            unsigned short *occlusion_by_id;

            occlusion_by_id = (unsigned short *)(g_packet_buffer_table[1] + g_packet_buffer_size - 0x10000);
            FastMemSet(occlusion_by_id, -1, 0x10000);
            for (i = 0; i < n3; i++) {
                if ((unsigned)(q[i * 2 + 1] + 0x4000) < 0x8000)
                    occlusion_by_id[q[i * 2 + 1] + 0x4000] = q[i * 2];
            }
            for (m = g_moby_pool_start_l00[0]; m->state != 0xFF; m++) {
                if (m->occlusion != OCCLUSION_ALWAYS_VISIBLE) {
                    if ((unsigned)(m->uid + 0x4000) < 0x8000) {
                        short v = occlusion_by_id[m->uid + 0x4000];

                        if (v < 0)
                            m->occlusion = OCCLUSION_ALWAYS_VISIBLE;
                        else
                            m->occlusion = OCCLUSION_BIT(v);
                    } else {
                        m->occlusion = OCCLUSION_ALWAYS_VISIBLE;
                    }
                }
            }
        }
        if (tfrag_mismatch) {
            if (g_tfrag_count > 0) {
                unsigned short *entry = (unsigned short *)(g_tfrag_render_data + 0x3A);
                int left = g_tfrag_count;

                do {
                    *entry = OCCLUSION_ALWAYS_VISIBLE;
                    entry = (unsigned short *)((char *)entry + 0x40);
                } while (--left);
            }
        } else if (g_level_chunks_l00.count) {
            int i;

            q = occlusion_data + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                g_level_chunks_l00.occlusion_bits[i] = OCCLUSION_BIT(w);
                q += 2;
            }
        } else {
            int i;

            q = occlusion_data + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                ((TfragInstance *)g_tfrag_render_data)[i].h3A = OCCLUSION_BIT(w);
                q += 2;
            }
        }
        if (tie_mismatch) {
            TieInstance *t;
            int i;
            unsigned short *occlusion_by_id;

            occlusion_by_id = (unsigned short *)(g_packet_buffer_table[1] + g_packet_buffer_size - 0x10000);
            q = &occlusion_data[n1 * 2 + 4];
            FastMemSet(occlusion_by_id, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((unsigned)q[i * 2 + 1] < 0x4000)
                    occlusion_by_id[q[i * 2 + 1]] = q[i * 2];
            }
            for (t = g_tie_table_l00; t != g_tie_table_end; t++) {
                int id = t->occlusion;

                if ((unsigned)id < 0x4000) {
                    short v = occlusion_by_id[id];

                    if (v < 0)
                        t->occlusion = OCCLUSION_ALWAYS_VISIBLE;
                    else
                        t->occlusion = OCCLUSION_BIT(v);
                } else {
                    t->occlusion = OCCLUSION_ALWAYS_VISIBLE;
                }
            }
        } else {
            int i;

            q = &occlusion_data[n1 * 2 + 4];
            for (i = 0; i < n2; i++) {
                int w = q[0];

                g_tie_table_l00[i].occlusion = OCCLUSION_BIT(w);
                q += 2;
            }
        }
        g_occlusion_mode_l00 = 2;
    } else {
        Moby *moby;
        TieInstance *tie;

        for (moby = g_moby_pool_start_l00[0]; moby != g_moby_pool_last_l00; moby++)
            moby->occlusion = OCCLUSION_ALWAYS_VISIBLE;
        for (tie = g_tie_table_l00; tie != g_tie_table_end; tie++)
            tie->occlusion = OCCLUSION_ALWAYS_VISIBLE;
        if (g_tfrag_count > 0) {
            unsigned short *entry = (unsigned short *)(g_tfrag_render_data + 0x3A);
            int left = g_tfrag_count;

            do {
                *entry = OCCLUSION_ALWAYS_VISIBLE;
                entry = (unsigned short *)((char *)entry + 0x40);
            } while (--left);
        }
        g_occlusion_mode_l00 = 0;
        g_level_chunks_l00.use_occlusion = 0;
    }
    counter_clear_group();
    InitializeHero_pal();
    hero_reset_to_idle();
    SetupLevelCameras();
    cam_update_state_pal();
    pad_clear_port_state();
    level_init_object_tables();
    menu_reset_state_pal();
    level_clear_slot_table();
    level_l00_clear_counter_list();
    level_l00_clear_counter_list_2();
    moby_clear_fading_list();
    gfx_enable_draw_flag();
    g_level_counter_a = 0;
    g_moby_index_list_head = 0;
    g_homing_moby_index_list = 0;
    g_decoy_moby_index_list_l00 = 0;
    g_dark_sheep_moby_index_list_l00 = 0;
    sheep_clear_active_list();
    {
        int i;

        for (i = 0x13; i >= 0; i--)
            g_equipment_pieces_l00[i] = 0;
    }
    g_level_frame_count_l00 = 0;
    g_nanotech_ball_moby = 0;
    g_render_state_word = 0xE0;
    if (g_hero_moby_default.hero) {
        Moby *m = g_hero_moby_default.hero;

        m->light = g_hero.moby->light;
    }
    cam_set_transition_frames(7.0f);
    switch (g_current_map_index) {
    case LEVEL_MAKTAR_NEBULA:
    case LEVEL_FELTZIN_SYSTEM:
    case LEVEL_NOTAK:
    case LEVEL_SIBERIUS:
    case LEVEL_TABORA:
    case LEVEL_HRUGIS_CLOUD:
        g_setup_heap_pointer = g_level_blob_a;
        break;
    default:
        g_setup_heap_pointer = g_underwater_tint_default;
        break;
    }
    g_underwater_tint_l00 = g_setup_heap_pointer;
    return heap;
}
