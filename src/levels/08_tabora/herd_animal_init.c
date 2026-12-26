#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/animation.h"
#include "pvars/crawler.h"
#include "game/collision.h"
#include "game/math.h"

extern void moby_store_ground_height(void *);
extern int g_current_map_index __attribute__((sda));
extern char g_moby_nibble_table[];

typedef struct {
    int f0;
    char pad4[8];
    int fC;
    char pad10[0x18];
    float f28;
    char pad2C[12];
    float f38;
} InitContext;
extern InitContext g_init_context;
typedef struct {
    u8 pad0[0x464];
    u8 flags[0];
} InitFlags;
extern InitFlags g_moby_spawn_state_flags_b;
typedef struct {
    u8 pad0[0xB0];
    u8 fB0;
    u8 padB1;
    u16 fB2;
    u8 tail[0x4C];
} InitEntry;
extern u32 g_moby_array __attribute__((sda));
extern void *g_path_segment_list __attribute__((section(".data")));

typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[0x14];
    u8 f28;
    u8 f29;
    u8 pad2a[0x6];
    float f30;
    u8 pad34[0x14];
    u8 f48;
    u8 pad49[0x1];
    u8 f4A;
    u8 pad4b[0x15];
    u8 f60;
    u8 f61;
    u8 f62;
    u8 pad63[0x3];
    u8 f66;
    u8 f67;
    u8 pad68[0x2];
    u8 f6A;
    u8 pad6b[0x1];
    float f6C;
    float f70;
    float f74;
    float f78;
    float f7C;
    float f80;
    float f84;
    u16 f88;
    u8 pad8a[0x2];
    float f8C;
    u8 pad90[0x8];
    int f98;
    u8 pad9c[0xC];
    float fA8;
    float fAC;
    u8 padb0[0xC];
    u8 fBC;
    u8 fBD;
    u8 fBE;
    u8 fBF;
    u8 padc0[0x2];
    u8 fC2;
    u8 fC3;
    u8 fC4;
    u8 padc5[0x1];
    u8 fC6;
    u8 padc7[0x31];
    float fF8;
    u8 padfc[0x24];
    float f120;
    u8 pad124[0xC];
    float f130;
    u8 pad134[0x1C];
    float f150;
    u8 pad154[0x8];
    int f15C;
    u8 pad160[0x2A4];
    int f404;
    u16 f408;
    u16 f40A;
    u8 f40C;
    u8 pad40d[0x3];
    int f410;
    int f414;
    int f418;
    int f41C;
    int f420;
    int f424;
    int f428;
    int f42C;
    int f430;
    float f434;
    u8 pad438[0x18];
    int f450;
} InitState;

/* Sets up a sheep or herd animal when it loads: picks its starting pose and speeds, and removes it if its save flags say it has already been dealt with. */
void herd_animal_init(Moby *object)
{
    CrawlerVars *vars = object->pvars;
    float position[4], depth;
    int linked_entry;
    unsigned short linked_flag;
    int flag_bits;
    vars->info.look_range = FloatToInt(15.0f);
    vars->info.look_height = FloatToInt(9.6f);
    vars->info.unk_09 = 1;
    if (g_init_context.fC) {
        if (object->position[2] < g_init_context.f28 && g_init_context.f0 == 1)
            return;
        if (object->position[2] > g_init_context.f28 && g_init_context.f0 == 0)
            return;
        if (g_init_context.fC == 2) {
            if (object->position[2] > g_init_context.f38 && g_init_context.f0 == 1)
                return;
            if (object->position[2] < g_init_context.f38 && g_init_context.f0 == 2)
                return;
        }
    }
    linked_entry = vars->handle;
    if (linked_entry != -1) {
        /* Entries are 0x100 bytes; the global holds their base address. */
        linked_entry = g_moby_array + (linked_entry << 8);
        if (((InitEntry *)linked_entry)->fB0 != 255) {
            linked_flag = ((InitEntry *)linked_entry)->fB2;
            if (g_moby_spawn_state_flags_b.flags[(short)linked_flag] ||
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
    qcopy_nc(vars->target_position, object->position);
    moby_store_ground_height(object);
    vars->near_range = object->update_dist;
    *(VecQuad *)position = *(VecQuad *)object->position;
    depth = coll_point_depth_in_volumes(position, vars->face_box_index_410, vars->edge_box_index_418, vars->near_group, -1);
    if (depth > 0)
        object->update_dist = FloatToInt(depth + 2.0f);
    vars->near_range = vars->unk_40A = object->update_dist;
    *(VecQuad *)position = *(VecQuad *)object->position;
    depth = coll_point_depth_in_volumes(position, vars->face_box_index_41C, vars->edge_box_index_424, vars->far_group, -1);
    if (depth > 0)
        vars->near_range = FloatToInt(depth + 2.0f);
    if (vars->shape_index == -1)
        path_l01_compute_segment_lengths(g_path_segment_list);
    vars->reaction.flags = 0;
    vars->reaction.phase = 0;
    vars->reaction.behavior = -1;
    vars->blocks.reaction = &vars->reaction;
    vars->reaction.state = 9;
    vars->reaction.big_anim = vars->reaction.small_anim = 12;
    vars->reaction.death_anim = 13;
    vars->reaction.tumble_anim = 10;
    vars->reaction.speed = 0.25f;
    vars->reaction.rise_speed = 0.11666667461395264f;
    vars->reaction.fall_gravity = 0.008333333767950535f;
    vars->reaction.drag = vars->reaction.gravity = 0.004166666883975267f;
    vars->reaction.height = vars->reaction.radius = 0.8f;
    vars->reaction.bounce = 0.4f;
    vars->reaction.big_top_time = vars->reaction.small_top_time = 2;
    vars->reaction.big_land_time = vars->reaction.small_land_time = 8;
    vars->reaction.death_top_time = 4;
    vars->reaction.death_land_time = 14;
    vars->reaction.small_hit = 0.1f;
    vars->reaction.big_hit = 0.3f;
    vars->reaction.own_class_damage = 0;
    vars->info.weight = 1;
    vars->info.aim_height = 0.2f;
    vars->reaction.no_motion = 0;
    vars->reaction.unk_74 = 0;
    vars->hit_frames = 0;
    if (vars->unk_42C != -1)
        vars->move.area_path = vars->unk_42C;
    else
        vars->move.area_path = vars->shape_index;
    vars->move.walk_angle = 0.0872664749622345f;
    vars->move.radius = 0.7f;
    vars->move.max_slope = 0.7853982448577881f;
    qcopy(vars->point, object->position);
    vars->unk_450 = 0;
    switch (vars->wake_mode) {
    case 0:
        object->position[2] = vars->ground_z;
        qcopy_nc(vars->target_position, object->position);
        qzero_nc(vars->move.velocity);
        if (object->next_seq != 11)
            anim_start_blended(object, 11, 0, 2);
        moby_set_state(object, 1, -1);
        object->in_view = 0;
        object->collision = 0;
        object->flags = (object->flags & 0xEFFF) | 1;
        break;
    case 1:
    case 3:
        object->position[2] = vars->ground_z;
        qcopy_nc(vars->target_position, object->position);
        qzero_nc(vars->move.velocity);
        if (object->next_seq != (rand() & 1))
            anim_start_blended(object, rand() & 1, 0, 2);
        moby_set_state(object, 6, -1);
        object->in_view = 1;
        object->flags = (object->flags | 0x1000) & 0xFFFE;
        break;
    case 2:
        qzero_nc(vars->move.velocity);
        FastVecAdd(object->position, object->position, vars->reaction.velocity);
        qcopy_nc(vars->target_position, object->position);
        if (object->next_seq != 14)
            anim_start_blended(object, 14, 0, 2);
        object->scale = object->pclass->scale * 0.5f;
        object->in_view = 1;
        object->flags = (object->flags | 0x1000) & 0xFFFE;
        moby_set_state(object, 4, -1);
        break;
    }
}
