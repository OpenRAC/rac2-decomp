#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int FloatToInt(float);
extern void moby_update_ground_probe(char *);
extern float coll_point_depth_in_volumes(void *, int, int, int, int);
extern float path_l01_compute_segment_lengths(void *);
extern float coll_find_ground_height_floor(void *, float, float, float);
extern void *puff_spawn_linked_child(void *);
extern void STUB_printf(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern int *g_path_list_table[];
extern char g_str_hover_init_debug[];

/* Fills the 0x68 context with its timing and animation defaults, sets the record's height from
   the sweep below it when the context has none, and updates the shared counters at +0x1F8..+0x200. */
void hover_init_defaults(Moby *moby) {
    float probe[4];
    DesertDuneMonsterVars *vars = moby->pvars;
    float floor_height;
    vars->info.look_range = FloatToInt(40.0f);
    vars->info.look_height = FloatToInt(64.0f);
    vars->info.unk_09 = 1;
    qcopy(vars->spawn_position, moby->position);
    vars->speed_208 = moby->rot[2];
    moby_update_ground_probe(moby);
    if (moby->group != MOBY_NO_GROUP && *((int *)vars->group_marker) != 0x4CB2F) {
        *(s32 *)vars->group_size = 0;
        *(s32 *)vars->attack_turn = 0;
        *(s32 *)vars->group_marker = 0x4CB2F;
    }
    vars->wake_range = moby->update_dist;
    *(VecQuad *)probe = *(VecQuad *)moby->position;
    floor_height = coll_point_depth_in_volumes(probe, vars->plane_list_index_1D0, -1, vars->face_box_index_1D4, -1);
    if (floor_height > 0.0f) moby->update_dist = FloatToInt(floor_height + 2.0f);
    vars->wake_range = vars->wander_radius = moby->update_dist;
    *(VecQuad *)probe = *(VecQuad *)moby->position;
    floor_height = coll_point_depth_in_volumes(probe, vars->plane_list_index_1D8, vars->corner_box_index, vars->face_box_index_1DC, -1);
    if (floor_height > 0.0f) vars->wake_range = FloatToInt(floor_height + 2.0f);
    if (vars->patrol_path != -1) path_l01_compute_segment_lengths(g_path_list_table[vars->patrol_path]);
    vars->reaction.state = 5;
    vars->reaction.behavior = -1;
    vars->reaction.small_anim = 8;
    vars->reaction.big_anim = 8;
    vars->reaction.death_anim = 10;
    vars->reaction.tumble_anim = 11;
    vars->reaction.speed = 0.38333335518836975f;
    vars->reaction.rise_speed = 0.23333334922790527f;
    vars->reaction.gravity = 0.004166666883975267f;
    vars->reaction.fall_gravity = 0.008333333767950535f;
    vars->reaction.drag = 0.0027777778450399637f;
    vars->reaction.radius = 2.75f;
    vars->reaction.height = 0.0f;
    vars->reaction.bounce = 0.4f;
    vars->reaction.small_top_time = 7;
    vars->reaction.small_land_time = 24;
    vars->reaction.big_top_time = 6;
    vars->reaction.big_land_time = 13;
    vars->reaction.death_top_time = 7;
    vars->reaction.death_land_time = 14;
    vars->reaction.no_motion = 1;
    vars->reaction.unk_74 = 0;
    vars->reaction.no_repeat = 0;
    vars->reaction.ignores_small = 1;
    vars->reaction.area_path = vars->patrol_path;
    vars->info.morph = 3;
    vars->info.weight = 1;
    vars->info.aim_height = 0.0f;
    vars->sweep_direction = 1.0f;
    qzero_nc(vars->movement);
    qcopy(vars->wander_point, moby->position);
    qzero_nc(vars->push);
    if (vars->height == 0.0f) {
        float height = coll_find_ground_height_floor(moby->position, moby->position[2] + 20.0f, vars->reaction.min_height, vars->reaction.min_height);
        vars->height = height;
        vars->target_z = height <= vars->spawn_position[2] ? height : vars->spawn_position[2];
    }
    if (vars->height > 0.0f) moby->position[2] = vars->height - 0.5f;
    *(s32 *)&vars->child = puff_spawn_linked_child(moby);
    vars->burrow_frames = 0;
    if (vars->index_in_group == 1 || vars->index_in_group == 4) {
        STUB_printf(g_str_hover_init_debug, moby->uid, vars->index_in_group, vars->index_in_group + 1);
        vars->index_in_group += 1;
    }
    qcopy(vars->spawn_position, moby->position);
    moby->flags &= ~MOBY_IS_TARGET;
    moby_set_state(moby, 1, -1);
    if (moby->next_seq) anim_start_blended(moby, 0, 0, 2);
    moby->collision = 0;
    moby->in_view = 0;
    moby->flags |= MOBY_HIDDEN;
    vars->wake_range = moby->draw_dist < vars->wake_range ? vars->wake_range : moby->draw_dist;
    if (moby->group != MOBY_NO_GROUP) {
        if (vars->turn_in_group < *((int *)vars->group_size)) vars->turn_in_group = *((u8 *)vars->group_size);
        *(s32 *)vars->group_size += 1;
    }
}
