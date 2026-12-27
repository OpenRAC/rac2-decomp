#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/swamp_monster.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/hero.h"


extern void *hit_relay_create(void *, void *, int, float, float);
extern LevelPath *g_paths_l01[];
extern float g_swamp_monster_init_param __attribute__((sda));
extern float g_swamp_monster_range_near __attribute__((sda));
extern float g_swamp_monster_limit_speed_a __attribute__((sda));
extern float g_swamp_monster_limit_angular_a __attribute__((sda));
extern float g_swamp_monster_limit_turn_a __attribute__((sda));
extern float g_swamp_monster_limit_step_a __attribute__((sda));

/* Sets up a Swamp Monster II when it first appears: its speeds, health and sizes, and its starting animation. */
void swamp_monster_init(Moby *moby)
{
    SwampMonsterVars *vars = moby->pvars;

    vars->reaction.ignores_small = 1;
    vars->reaction.state = 255;
    vars->reaction.behavior = 6;
    vars->reaction.small_anim = 19;
    vars->reaction.big_anim = 19;
    vars->reaction.death_anim = 20;
    vars->reaction.tumble_anim = 255;
    vars->reaction.speed = 0.22916667f;
    vars->reaction.rise_speed = 0.15f;
    vars->reaction.gravity = 0.01375f;
    vars->reaction.fall_gravity = PER_SEC_SQ(4.75f);
    vars->reaction.drag = PER_SEC_SQ(15);
    vars->reaction.radius = 0.5f;
    vars->reaction.height = 0.5f;
    vars->reaction.bounce = 0.15f;
    vars->reaction.small_top_time = 6;
    vars->reaction.small_land_time = 25;
    vars->reaction.area_path = vars->reaction_area;
    vars->reaction.big_top_time = -1;
    vars->reaction.big_land_time = -1;
    vars->reaction.death_top_time = -1;
    vars->reaction.death_land_time = -1;
    vars->info.look_range = FloatToInt(40.0f);
    vars->info.look_height = FloatToInt(28.0f);
    vars->info.radius = 48;
    vars->info.weight = 4;
    vars->info.is_living = 1;
    vars->info.morph = 1;
    vars->info.unk_20 = 6.0f;
    vars->info.unk_24 = 3.3f;
    vars->info.aim_height = 2.0f;
    moby->flags |= MOBY_IS_TARGET;
    vars->move.area_path = vars->move_area;
    vars->move.radius = 4.0f;
    vars->move.clearance = 0.35f;
    vars->move.max_step_up = 0.1f;
    vars->move.max_step_down = 0.1f;
    vars->move.max_slope = DEG(20);
    vars->move.walk_angle = DEG(30);
    vars->move.gravity = g_swamp_monster_init_param * PER_SEC_SQ(1);
    moby_set_controller_speed_limits(moby, g_swamp_monster_limit_speed_a * PER_SEC_SQ(1),
                 g_swamp_monster_limit_step_a * PER_SEC(1),
                 g_swamp_monster_limit_angular_a * DEG_PER_SEC_SQ(1),
                 g_swamp_monster_limit_turn_a * DEG_PER_SEC(1));
    vars->info.weight = 3;
    moby->command = 0;
    if (vars->unk_2C8 != -1) {
        path_compute_segment_lengths_l01(g_paths_l01[vars->unk_2C8]);
    }
    if (vars->move_area != -1) {
        path_compute_segment_lengths_l01(g_paths_l01[vars->move_area]);
    }
    if (vars->reaction_area != -1) {
        path_compute_segment_lengths_l01(g_paths_l01[vars->reaction_area]);
    }
    hit_relay_create(moby, moby->position, 11, 1.2f, 2.0f);
    vars->attack_stage = 1;
    vars->unk_2E0 = 0;
    vars->anim_index = 0;
    vars->base_z = moby->position[2];
    vars->near_distance = g_swamp_monster_range_near;
    moby_set_state(moby, 0, SWAMP_MONSTER_WAITS);
    moby_set_animation_and_speed(moby, 0, 0, 2);
}
