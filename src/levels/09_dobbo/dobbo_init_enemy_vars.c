#include "common.h"
#include "pvars/dobbo_path_enemy.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/animation.h"
extern float g_dobbo_height_base_offset __attribute__((sda));
extern LevelPath *g_paths_l09[];

/* Runs on the object's first update: fills in its record's defaults, resolves the angles from
   degrees and, when the record names a path node, moves the object to it. */
void dobbo_init_enemy_vars(Moby *obj) {
    DobboPathEnemyVars *data = obj->pvars;
    float value;
    int one;
    data->start_z = coll_probe_ground_height_below(obj->position, 0, 0.5f);
    value = data->start_z + g_dobbo_height_base_offset;
    data->height = value;
    if (value < data->height_limit) data->height = data->height_limit;
    data->sound = -1;
    if (data->unk_260 == -1.0f) data->unk_260 = DEG(1) * math_random_signed_float_range(25.0f, 100.0f);
    else data->unk_260 *= DEG(1);
    data->info.look_range = FloatToInt(15.0f);
    data->info.look_height = FloatToInt(2.4f);
    data->reaction.state = 9;
    data->reaction.small_anim = 0;
    data->reaction.big_anim = 0;
    data->reaction.death_anim = 0;
    data->reaction.tumble_anim = 0;
    one = 1;
    data->reaction.speed = PER_SEC(6);
    data->reaction.rise_speed = PER_SEC(4);
    data->reaction.behavior = one;
    data->reaction.fall_gravity = PER_SEC_SQ(30);
    data->reaction.drag = data->reaction.gravity = PER_SEC_SQ(15);
    data->reaction.radius = 0.5f;
    data->reaction.height = g_dobbo_height_base_offset;
    data->reaction.bounce = 0.4f;
    data->reaction.death_land_time = data->reaction.death_top_time = data->reaction.big_land_time = data->reaction.big_top_time = data->reaction.small_land_time = data->reaction.small_top_time = -1;
    data->reaction.no_motion = one;
    data->move.radius = 1.0f;
    data->move.clearance = 1.1f;
    data->move.max_step_down = data->move.max_step_up = 2.8f;
    data->move.max_slope = PI;
    data->move.walk_angle = DEG(1440);
    data->move.gravity = PER_SEC_SQ(2.8f);
    if (data->unk_258 != -1) data->move.area_path = data->unk_258;
    else data->move.area_path = data->area;
    data->move.weave_max_frames = 240;
    data->move.flags |= 0x10;
    data->move.weave_angle = data->unk_260 * DEG(1);
    data->move.weave_min_frames = 120;
    moby_set_controller_speed_limits(obj, 0.006666667f, PER_SEC(4), PER_SEC(DEG(2880)), PER_SEC(DEG(2880)));
    qcopy((char *)data+0x1F0, obj->position);
    data->wander.height = 1.0f;
    data->wander.home_radius = 5.0f;
    data->wander.hero_radius = 10.0f;
    data->info.weight = 3;
    data->aim_target = data->unk_240;
    data->info.aim_height = 0;
    if (data->path != -1) {
        qcopy(obj->position, (char *)g_paths_l09[data->path]->points);
        moby_set_state(obj, 1, 0);
    } else moby_set_state(obj, DOBBO_PATH_ENEMY_WANDERS, 2);
    if (obj->next_seq) anim_start_blended(obj, 0, 0, 1);
}
