#include "common.h"
#include "pvars/crawler.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "structs/checkpoint.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/math.h"

extern CheckpointState g_level_checkpoint_l08;
/* herd_animal_init_pal, the PAL copy of herd_animal_init: the same C, where unk_6C 0.25f becomes 0.3f,
   unk_70 0.116667f becomes 0.14000001f (x6/5), unk_78 0.00833333f becomes 0.012f (x36/25) and unk_74/unk_7C 0.00416667f
   becomes 0.006f (x36/25). */
#include "structs/vector.h"
#include "structs/moby.h"

extern void moby_store_ground_height(void *);
extern int g_current_map_index __attribute__((sda));
extern char g_moby_nibble_table[];

extern LevelChunks g_level_chunks_l08;
typedef struct {
    u8 pad0[0xB0];
    u8 unk_B0;
    u8 padB1;
    u16 unk_B2;
    u8 tail[0x4C];
} InitEntry;
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern void *g_path_segment_list __attribute__((section(".data")));

typedef struct {
    u8 pad0[0x10];
    void *unk_10;
    u8 pad14[0x14];
    u8 unk_28;
    u8 unk_29;
    u8 pad2a[0x6];
    float unk_30;
    u8 pad34[0x14];
    u8 unk_48;
    u8 pad49[0x1];
    u8 unk_4A;
    u8 pad4b[0x15];
    u8 unk_60;
    u8 unk_61;
    u8 unk_62;
    u8 pad63[0x3];
    u8 unk_66;
    u8 unk_67;
    u8 pad68[0x2];
    u8 unk_6A;
    u8 pad6b[0x1];
    float unk_6C;
    float unk_70;
    float unk_74;
    float unk_78;
    float unk_7C;
    float unk_80;
    float unk_84;
    u16 unk_88;
    u8 pad8a[0x2];
    float unk_8C;
    u8 pad90[0x8];
    int unk_98;
    u8 pad9c[0xC];
    float unk_A8;
    float unk_AC;
    u8 padb0[0xC];
    u8 unk_BC;
    u8 unk_BD;
    u8 unk_BE;
    u8 unk_BF;
    u8 padc0[0x2];
    u8 unk_C2;
    u8 unk_C3;
    u8 unk_C4;
    u8 padc5[0x1];
    u8 unk_C6;
    u8 padc7[0x31];
    float unk_F8;
    u8 padfc[0x24];
    float unk_120;
    u8 pad124[0xC];
    float unk_130;
    u8 pad134[0x1C];
    float unk_150;
    u8 pad154[0x8];
    int unk_15C;
    u8 pad160[0x2A4];
    int unk_404;
    u16 unk_408;
    u16 unk_40A;
    u8 unk_40C;
    u8 pad40d[0x3];
    int unk_410;
    int unk_414;
    int unk_418;
    int unk_41C;
    int unk_420;
    int unk_424;
    int unk_428;
    int unk_42C;
    int unk_430;
    float unk_434;
    u8 pad438[0x18];
    int unk_450;
} InitState;

/* Sets up a sheep or herd animal when it loads: picks its starting pose and speeds, and removes it if its save flags say it has already been dealt with (PAL: 50 Hz timings). */
void herd_animal_init_pal(Moby *object)
{
    InitState *vars = object->pvars;
    float position[4], depth;
    int linked_entry;
    unsigned short linked_flag;
    int flag_bits;
    vars->unk_48 = FloatToInt(15.0f);
    vars->unk_4A = FloatToInt(9.6f);
    vars->unk_29 = 1;
    if (g_level_chunks_l08.count) {
        if (object->position[2] < g_level_chunks_l08.plane_points[0][2] && g_level_chunks_l08.current == 1)
            return;
        if (object->position[2] > g_level_chunks_l08.plane_points[0][2] && g_level_chunks_l08.current == 0)
            return;
        if (g_level_chunks_l08.count == 2) {
            if (object->position[2] > g_level_chunks_l08.plane_points[1][2] && g_level_chunks_l08.current == 1)
                return;
            if (object->position[2] < g_level_chunks_l08.plane_points[1][2] && g_level_chunks_l08.current == 2)
                return;
        }
    }
    linked_entry = vars->unk_404;
    if (linked_entry != -1) {
        /* Entries are 0x100 bytes; the global holds their base address. */
        linked_entry = &g_moby_pool_start_l08[linked_entry];
        if (((InitEntry *)linked_entry)->unk_B0 != 255) {
            linked_flag = ((InitEntry *)linked_entry)->unk_B2;
            if (g_level_checkpoint_l08.mobys.gone[(short)linked_flag] ||
                ((flag_bits = (u8)g_moby_nibble_table[((short)linked_flag >> 1) + (g_current_map_index << 10)]),
                 (linked_flag & 1) ? (flag_bits >> 4) & 7 : flag_bits & 7)) {
                unsigned short saved_flag = (u16)object->uid;
                flag_bits = (u8)g_moby_nibble_table[((short)saved_flag >> 1) + (g_current_map_index << 10)];
                if ((saved_flag & 1) ? (flag_bits >> 4) & 7 : flag_bits & 7) {
                    DeleteMoby(object);
                    return;
                }
            }
        }
    }
    qcopy_nc((char *)vars + 0x3E0, object->position);
    moby_store_ground_height(object);
    vars->unk_408 = object->update_dist;
    vec_copy(position, object->position);
    depth = coll_point_depth_in_volumes(position, vars->unk_410, vars->unk_418, vars->unk_414, -1);
    if (depth > 0)
        object->update_dist = FloatToInt(depth + 2.0f);
    vars->unk_408 = vars->unk_40A = object->update_dist;
    vec_copy(position, object->position);
    depth = coll_point_depth_in_volumes(position, vars->unk_41C, vars->unk_424, vars->unk_420, -1);
    if (depth > 0)
        vars->unk_408 = FloatToInt(depth + 2.0f);
    if (vars->unk_428 == -1)
        path_compute_segment_lengths_l01(g_path_segment_list);
    vars->unk_88 = 0;
    vars->unk_6A = 0;
    vars->unk_98 = -1;
    vars->unk_10 = (char *)vars + 0x50;
    vars->unk_60 = 9;
    vars->unk_62 = vars->unk_61 = 12;
    vars->unk_66 = 13;
    vars->unk_67 = 10;
    vars->unk_6C = 0.3f;
    vars->unk_70 = PAL_SPEED(PER_SEC(7));
    vars->unk_78 = 0.012f;
    vars->unk_7C = vars->unk_74 = 0.006f;
    vars->unk_84 = vars->unk_80 = 0.8f;
    vars->unk_8C = 0.4f;
    vars->unk_BE = vars->unk_BC = 2;
    vars->unk_BF = vars->unk_BD = 8;
    vars->unk_C2 = 4;
    vars->unk_C3 = 14;
    vars->unk_A8 = 0.1f;
    vars->unk_AC = 0.3f;
    vars->unk_F8 = 0;
    vars->unk_28 = 1;
    vars->unk_30 = 0.2f;
    vars->unk_C6 = 0;
    vars->unk_C4 = 0;
    vars->unk_430 = 0;
    if (vars->unk_42C != -1)
        vars->unk_15C = vars->unk_42C;
    else
        vars->unk_15C = vars->unk_428;
    vars->unk_150 = DEG(5);
    vars->unk_120 = 0.7f;
    vars->unk_130 = DEG(45);
    qcopy((char *)vars + 0x3F0, object->position);
    vars->unk_450 = 0;
    switch (vars->unk_40C) {
    case 0:
        object->position[2] = vars->unk_434;
        qcopy_nc((char *)vars + 0x3E0, object->position);
        qzero_nc((char *)vars + 0x1C0);
        if (object->next_seq != 11)
            anim_start_blended(object, 11, 0, 2);
        moby_set_state(object, CRAWLER_WAITS, -1);
        object->in_view = 0;
        object->collision = 0;
        object->flags = (object->flags & 0xEFFF) | 1;
        break;
    case 1:
    case 3:
        object->position[2] = vars->unk_434;
        qcopy_nc((char *)vars + 0x3E0, object->position);
        qzero_nc((char *)vars + 0x1C0);
        if (object->next_seq != (rand() & 1))
            anim_start_blended(object, rand() & 1, 0, 2);
        moby_set_state(object, CRAWLER_WANDERS, -1);
        object->in_view = 1;
        object->flags = (object->flags | 0x1000) & 0xFFFE;
        break;
    case 2:
        qzero_nc((char *)vars + 0x1C0);
        FastVecAdd(object->position, object->position, (char *)vars + 0xD0);
        qcopy_nc((char *)vars + 0x3E0, object->position);
        if (object->next_seq != 14)
            anim_start_blended(object, 14, 0, 2);
        object->scale = object->pclass->scale * 0.5f;
        object->in_view = 1;
        object->flags = (object->flags | 0x1000) & 0xFFFE;
        moby_set_state(object, CRAWLER_LEAPS, -1);
        break;
    }
}
