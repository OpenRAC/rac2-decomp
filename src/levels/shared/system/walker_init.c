#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "pvars/hover_tank.h"

/* Its caller enemy_step_animation is in part_spawn_falling.c; this unit of its own keeps that
   call external, since PAL has enemy_step_animation in C but not this function. */

/* walker_init: the four scaled inputs differ per level (ref_). */
extern float path_get_entry_length(int);
extern int path_start_moby_on_entry(char *, int, int);
extern LevelPath *g_paths_l09[];
extern float ref_L09_003EA798_00 __attribute__((sda));
extern float ref_L09_003EA798_01 __attribute__((sda));
extern float ref_L09_003EA798_02 __attribute__((sda));
extern float ref_L09_003EA798_03 __attribute__((sda));


/* Initialises a new object's state block: copies its position and the vector at 0xF0,
   sets the tuning constants and, when it has a table entry, moves it there.
   The store order is the one sched1 (stores ending a constant's life first) and sched2
   (stores with more dependants first, 0x50 being the 34th memory reference) turn into
   retail's sequence. */
/* Sets up the starting values of a new walking enemy and moves it to its first path point. */
void walker_init(Moby *object) {
    HoverTankVars *state = object->pvars;
    char *pos = object->position;
    int entry;

    qcopy(state->last_position, pos);
    qcopy(&state->roll, object->rot);
    state->info.look_range = FloatToInt(25.0f);
    state->info.look_height = FloatToInt(19.2f);
    state->reaction.small_top_time = 4;
    state->reaction.big_top_time = 4;
    state->reaction.small_anim = 2;
    state->reaction.big_anim = 2;
    state->reaction.death_anim = 2;
    state->reaction.tumble_anim = 2;
    state->reaction.small_land_time = 8;
    state->reaction.big_land_time = 8;
    state->reaction.state = 5;
    state->reaction.death_top_time = 4;
    state->reaction.death_land_time = 8;
    state->reaction.no_motion = 1;
    state->info.weight = 3;
    state->info.unk_0F = 2;
    state->reaction.behavior = 5;
    state->reaction.drag = PER_SEC_SQ(5);
    state->reaction.gravity = 0.0025f;
    state->reaction.fall_gravity = 0.0025f;
    state->reaction.radius = 1.5f;
    state->reaction.bounce = 0.4f;
    state->info.aim_height = 1.0f;
    state->reaction.speed = 0;
    state->reaction.rise_speed = 0;
    state->reaction.height = 0;
    state->reaction.flags = 0;
    state->move.clearance = 0;
    state->move.max_step_up = 0;
    state->move.max_step_down = 0;
    state->move.gravity = 0;
    state->move.radius = 3.5f;
    state->move.max_slope = DEG(180);
    state->move.walk_angle = DEG(30);
    moby_set_controller_speed_limits(object, ref_L09_003EA798_00 * PER_SEC_SQ(1), ref_L09_003EA798_01 * PER_SEC(1),
                  ref_L09_003EA798_02 * DEG_PER_SEC_SQ(1), ref_L09_003EA798_03 * DEG_PER_SEC(1));
    state->state_flag = state->unk_374;
    path_get_entry_length(state->path);
    path_get_entry_length(state->path_index);
    entry = state->path;
    if (entry != -1) {
        qcopy(pos, (char *)g_paths_l09[entry]->points);
        path_start_moby_on_entry(object, entry, -1);
        state->is_destroyed = 0;
    } else {
        state->is_destroyed = 1;
    }
    moby_set_state(object, 1, 1);
}
