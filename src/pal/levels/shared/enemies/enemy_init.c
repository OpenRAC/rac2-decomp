#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/math.h"

#include "enums/level.h"
#include "pvars/chickenbot.h"
#include "structs/moby.h"
#include "structs/area.h"

extern void anim_start_blended_pal(void *, int, int, int);
extern int g_spherical_world_l02 __attribute__((sda));
extern CameraSystem g_camera_l02;
extern int g_current_map_index[] __attribute__((sda));
extern AreaList *g_areas_l02 __attribute__((sda));
extern char g_spherical_world_center_l02[] __attribute__((sda));
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void moby_set_group_alert_flag_l02(void *);
extern int weapon_select_aim_target(void *, int, float, float, int, int);

/* Sets up an enemy when it first appears, with its speed, size and turn limits. Then it checks
   hits and plays its starting animation. */
void enemy_init_pal(Moby *obj) {
    ChickenbotVars *vars = obj->pvars;
    AreaList *entry;
    int hit;
    if (obj->state == 0) {
        if (g_current_map_index[0] == LEVEL_JAMMING_ARRAY) {
            if (g_spherical_world_l02 == 0) return;
            coll_get_ground_distance_below(obj->position, obj, obj->position);
            vars->on_planet = 1;
            obj->ray_collision = 3;
            obj->flags |= MOBY_OWN_MATRIX;
            vars->reaction.min_height = fast_vec_dist(obj->position, g_spherical_world_center_l02) - 1.5f;
        } else {
            obj->ray_collision = 12;
            vars->reaction.min_height = obj->position[2] - 1.0f;
        }
        if (vars->aim_target == -1) {
            DeleteMoby(obj);
            return;
        }
        entry = AREA_LIST_AT(g_areas_l02, vars->aim_target);
        if (entry->areas[0].path_count) {
            vars->move.area_path = vars->path = entry->areas[0].paths[0];
        } else vars->path = -1;
        vars->body_scale = math_random_float_range(1.0f, 1.333f);
        obj->scale = obj->pclass->scale * vars->body_scale;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(6.4f);
        vars->reaction.behavior = 3;
        vars->reaction.radius = 0.2f;
        vars->reaction.height = 0.2f;
        vars->reaction.bounce = 0.4f;
        vars->move.max_step_up = 0.4f;
        vars->move.arrive_distance = 0.05f;
        vars->reaction.state = 11;
        vars->info.weight = 3;
        vars->info.aim_height = 0.333f;
        vars->move.clearance = vars->body_scale * 0.2f;
        vars->move.radius = vars->body_scale * 0.3f;
        vars->move.max_step_down = 0.4f;
        vars->move.max_slope = DEG(90);
        vars->move.walk_angle = DEG(30);
        vars->move.flags |= 0x280;
        vars->move.weave_angle = math_random_signed_float_range(18.0f, 22.0f) * DEG(1);
        vars->move.weave_min_frames = 100;
        vars->move.weave_max_frames = 150;
        vars->move.walk_anim = 7;
        vars->move.run_anim = 6;
        vars->move.max_anim_speed = 3.0f;
        vars->move.anim_base_speed = PAL_SPEED(PER_SEC(4));
        vars->angle = math_random_angle();
        if (vars->unk_214) {
            obj->collision = 0;
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xefff;
            moby_set_state(obj, 13, 4);
            if (obj->next_seq != 10) anim_start_blended_pal(obj, 10, 0, 0);
        } else {
            moby_set_state(obj, CHICKENBOT_STANDS, CHICKENBOT_IS_CALM);
            if (obj->next_seq) anim_start_blended_pal(obj, 0, 0, 0);
        }
        qcopy(vars->path_pos, obj->position);
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l02.pos) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    hit = moby_apply_damage_to_object_pal(obj, &vars->reaction.fade.timer, 0);
    if (hit) {
        moby_set_group_alert_flag_l02(obj);
        if (hit >= 4) moby_set_state(obj, 12, -1);
    }
    if ((unsigned int)(obj->behavior - 3) >= 2)
        vars->sees_target = weapon_select_aim_target(obj, vars->aim_target, 16.0f, 0.0f, 0, 0);
    if (vars->on_planet) gravity_get_up_direction(obj->position, vars->up, 0);
}

extern void value_set_and_smooth_pal(void *, void *, int, float, int);

/* Clears the two angle words at +0x310 and +0x312 and counts up the +0x96 word, then runs the
   two placement helpers on the sub-object at +0x260. */
void moby_reset_turn_place_pal(Moby *moby) {
    char *vars = moby->pvars;
    char *sub_obj;
    unsigned short counter;

    FastDecTimer(vars + 0x310);
    FastDecTimer(vars + 0x312);
    counter = moby->state_time;
    if (counter <= 0xFFFE)
        moby->state_time = counter + 1;
    sub_obj = vars + 0x260;
    joint_turn_update(moby, sub_obj, 0, 0.0432f, PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(moby, sub_obj, 0, 1.8f, 1);
}
