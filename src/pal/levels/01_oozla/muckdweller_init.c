#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
/* muckdweller_init_pal, the PAL copy of muckdweller_init: the same C, where rename anim_start_blended becomes anim_start_blended_pal. */
#include "structs/moby.h"
#include "pvars/muckdweller.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* Raises the measured flag on every record of the table the object's selector names. */

/* Tilting lift: initializes its height range, moves while the hero rides it,
 * and tilts toward the hero's offset projected on the object's axes. */
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern LevelPath *g_paths_l01[] NOT_SDA;
extern u8 g_muckdweller_init_data[] SDATA(D_L01_001B0900);

/* Sets up a Muckdweller's tuning values, paths and starting state (PAL copy). */
void muckdweller_init_pal(Moby *obj) {
    MuckdwellerVars *vars = obj->pvars;
    s32 idx;

    vars->blocks.move = ((u8 *)&vars->move.radius);
    vars->info.look_range = FloatToInt(10.0f);
    vars->info.look_height = FloatToInt(9.6f);
    vars->reaction.behavior = 5;
    vars->reaction.tumble_anim = 11;
    vars->reaction.speed = PAL_SPEED(0.2f);
    vars->reaction.rise_speed = PAL_SPEED(0.1f);
    vars->reaction.gravity = 0.0088f;
    vars->reaction.fall_gravity = PAL_ACCEL(PER_SEC_SQ(37));
    vars->reaction.drag = 0.016f;
    vars->reaction.bounce = 0.4f;
    vars->reaction.state = 0;
    vars->reaction.small_anim = 10;
    vars->reaction.big_anim = 10;
    vars->reaction.death_anim = 10;
    vars->reaction.radius = 0.5f;
    vars->reaction.height = 0.5f;
    vars->reaction.small_top_time = 6;
    vars->reaction.small_land_time = 10;
    vars->reaction.big_top_time = 6;
    vars->reaction.big_land_time = 10;
    vars->reaction.flags = 0;
    vars->info.weight = 0;
    vars->reaction.death_top_time = 6;
    vars->reaction.death_land_time = 10;
    vars->info.is_living = 1;
    vars->info.aim_height = 0.5f;
    vec_copy(vars->home, obj->position);
    vars->timer_3D8 = 0;
    if (vars->chase_path != -1) {
        path_compute_segment_lengths_l01(g_paths_l01[vars->chase_path]);
    }
    idx = vars->start_path;
    if (idx != -1) {
        path_compute_segment_lengths_l01(g_paths_l01[idx]);
    }
    qcopy(vars->target_2B0, obj->position);
    vars->unk_2C0 = 0.3f;
    vars->unk_2CC = 5.0f;
    vars->move.max_step_up = 0.2f;
    vars->move.clearance = 0.1f;
    vars->unk_2D0 = 5.0f;
    vars->move.radius = 0.3f;
    vars->move.max_step_down = 0.2f;
    vars->move.max_slope = DEG(50);
    vars->move.walk_angle = DEG(30);
    vars->move.gravity = 0.008f;
    vars->move.area_path = vars->start_path;
    vars->move.weave_angle = math_random_signed_float_range(25.0f, 35.0f) * DEG(1);
    vars->move.weave_min_frames = 100;
    vars->move.weave_max_frames = 150;
    moby_set_controller_speed_limits(obj, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), 0.00307178f, PAL_SPEED(DEG_PER_SEC(660)));
    vars->scale = obj->scale;
    vars->aim_height = vars->info.aim_height;
    vars->unk_0C0 = g_muckdweller_init_data;
    obj->rot[1] = 0;
    *(s32 *)obj->rot = 0;
    qzero_nc(vars->move.ground_normal);
    vars->move.ground_normal[2] = 1.0f;
    if (obj->group != 255) {
        *(s32 *)vars->group_stage = 0;
        *(s32 *)vars->target_uid = -1;
    }
    if (!vars->starts_hidden) {
        if (vars->starts_on_land) {
            if (vars->path_a != -1) vars->aim_target = vars->path_a;
            else if ((idx = vars->path_b) != -1) vars->aim_target = idx;
            else vars->aim_target = vars->path_c;
            if (vars->starts_waiting) {
                moby_set_state(obj, 0, MUCKDWELLER_WAITS);
            } else {
                moby_set_state(obj, 1, MUCKDWELLER_IS_ON_LAND);
            }
        } else {
            if (vars->path_b != -1) vars->aim_target = vars->path_b;
            else if ((idx = vars->path_a) != -1) vars->aim_target = idx;
            else vars->aim_target = vars->path_c;
            moby_set_state(obj, 1, MUCKDWELLER_IS_ON_LAND);
        }
        if (vars->linked_moby != -1) {
            if (obj->next_seq != 7) anim_start_blended_pal(obj, 7, 0, math_random_int_range(2, 10));
        } else if (obj->next_seq != 0) {
            anim_start_blended_pal(obj, 0, 0, math_random_int_range(2, 10));
        }
    } else {
        if (vars->path_a != -1) vars->aim_target = vars->path_a;
        else if ((idx = vars->path_b) != -1) vars->aim_target = idx;
        else vars->aim_target = vars->path_c;
        obj->collision = 0;
        obj->in_view = 0;
        obj->flags |= MOBY_HIDDEN;
        obj->position[2] -= 2.0f;
        moby_set_state(obj, 0, MUCKDWELLER_WAITS);
        if (obj->next_seq != 0) anim_start_blended_pal(obj, 0, 0, math_random_int_range(2, 10));
    }
}
