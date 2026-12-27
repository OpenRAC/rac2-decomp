#include "common.h"
#include "kill_counts.h"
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
extern char g_moby_kill_counts[];

extern LevelChunks g_level_chunks_l08;
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern void *g_path_segment_list __attribute__((section(".data")));

/* Sets up a sheep or herd animal when it loads: picks its starting pose and speeds, and removes it if its save flags say it has already been dealt with (PAL: 50 Hz timings). */
void herd_animal_init_pal(Moby *object)
{
    CrawlerVars *vars = object->pvars;
    float position[4], depth;
    int linked_entry;
    unsigned short linked_flag;
    int flag_bits;
    vars->info.look_range = FloatToInt(15.0f);
    vars->info.look_height = FloatToInt(9.6f);
    vars->info.is_living = 1;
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
    linked_entry = vars->handle;
    if (linked_entry != -1) {
        /* Entries are 0x100 bytes; the global holds their base address. */
        linked_entry = &g_moby_pool_start_l08[linked_entry];
        if (((Moby *)linked_entry)->mission != 255) {
            linked_flag = ((Moby *)linked_entry)->uid;
            if (g_level_checkpoint_l08.mobys.gone[(short)linked_flag] ||
                ((flag_bits = (u8)KILL_COUNT_BYTE(linked_flag)),
                 (linked_flag & 1) ? (flag_bits >> 4) & 7 : flag_bits & 7)) {
                unsigned short saved_flag = (u16)object->uid;
                flag_bits = (u8)KILL_COUNT_BYTE(saved_flag);
                if KILL_COUNT_IN(flag_bits, saved_flag) {
                    DeleteMoby(object);
                    return;
                }
            }
        }
    }
    qcopy_nc(vars->target_position, object->position);
    moby_store_ground_height(object);
    vars->near_range = object->update_dist;
    vec_copy(position, object->position);
    depth = coll_point_depth_in_volumes(position, vars->face_box_index_410, vars->edge_box_index_418, vars->near_group, -1);
    if (depth > 0)
        object->update_dist = FloatToInt(depth + 2.0f);
    vars->near_range = vars->unk_40A = object->update_dist;
    vec_copy(position, object->position);
    depth = coll_point_depth_in_volumes(position, vars->face_box_index_41C, vars->edge_box_index_424, vars->far_group, -1);
    if (depth > 0)
        vars->near_range = FloatToInt(depth + 2.0f);
    if (vars->shape_index == -1)
        path_compute_segment_lengths_l01(g_path_segment_list);
    vars->reaction.flags = 0;
    vars->reaction.phase = 0;
    vars->reaction.behavior = -1;
    vars->blocks.reaction = &vars->reaction;
    vars->reaction.state = 9;
    vars->reaction.big_anim = vars->reaction.small_anim = 12;
    vars->reaction.death_anim = 13;
    vars->reaction.tumble_anim = 10;
    vars->reaction.speed = 0.3f;
    vars->reaction.rise_speed = PAL_SPEED(PER_SEC(7));
    vars->reaction.fall_gravity = 0.012f;
    vars->reaction.drag = vars->reaction.gravity = 0.006f;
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
    vars->move.walk_angle = DEG(5);
    vars->move.radius = 0.7f;
    vars->move.max_slope = DEG(45);
    qcopy(vars->point, object->position);
    vars->unk_450 = 0;
    switch (vars->wake_mode) {
    case 0:
        object->position[2] = vars->ground_z;
        qcopy_nc(vars->target_position, object->position);
        qzero_nc(vars->move.velocity);
        if (object->next_seq != 11)
            anim_start_blended(object, 11, 0, 2);
        moby_set_state(object, CRAWLER_WAITS, -1);
        object->in_view = 0;
        object->collision = 0;
        object->flags = (object->flags & ~MOBY_IS_TARGET) | 1;
        break;
    case 1:
    case 3:
        object->position[2] = vars->ground_z;
        qcopy_nc(vars->target_position, object->position);
        qzero_nc(vars->move.velocity);
        if (object->next_seq != (rand() & 1))
            anim_start_blended(object, rand() & 1, 0, 2);
        moby_set_state(object, CRAWLER_WANDERS, -1);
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
        moby_set_state(object, CRAWLER_LEAPS, -1);
        break;
    }
}
