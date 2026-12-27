#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"
#include "enums/level.h"
#include "pvars/aranos_prison_guard.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(char *object, char *state, int special);
extern void group_marker_alert_guards(unsigned char *);
extern int weapon_select_aim_target(char *self, int index, void *point, int force, float range, float height);
extern int g_current_map_index[] __attribute__((sda));
extern int g_spherical_world_l14;
extern float g_guard_frame_scale __attribute__((sda));
extern char *g_areas_l14[] __attribute__((sda));
extern char g_spherical_world_center_l14[] __attribute__((sda));
extern CameraSystem g_camera_l14;

/* Shared guard logic: sets up its stats on the first frame, then checks for the player getting close, damage and the path to the player. (PAL) */
void guard_update_common_pal(Moby *moby)
{
    AranosPrisonGuardVars *vars = moby->pvars;
    int hit;

    if (moby->state == 0) {
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA && moby->position[2] > 400.0f) {
            if (g_spherical_world_l14 == 0)
                return;
            coll_get_ground_distance_below(moby->position, moby, moby->position);
            vars->walks_on_ship = 1;
            moby->ray_collision = 3;
            moby->flags |= 0x100;
            vars->reaction.min_height = fast_vec_dist(moby->position, g_spherical_world_center_l14) - 1.5f;
        } else {
            moby->ray_collision = 12;
            vars->reaction.min_height = moby->position[2] - 1.0f;
        }
        if (vars->entry == -1) {
            DeleteMoby(moby);
            return;
        }
        {
            char *entry = g_areas_l14[0] + vars->entry * 0x30;
            if (*(short *)((u8 *)entry + 0x30) != 0) {
                vars->move.area_path = vars->path = **(int **)(entry + 0x3C);
            } else {
                vars->path = -1;
            }
        }
        vars->scale = math_random_float_range(1.0f, 1.333f);
        moby->scale = moby->pclass->scale * vars->scale;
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
        vars->move.clearance = vars->scale * 0.2f;
        vars->move.radius = vars->scale * 0.3f;
        vars->move.max_step_down = 0.4f;
        vars->move.max_slope = DEG(90);
        vars->move.walk_angle = DEG(30);
        vars->move.flags |= 0x280;
        vars->move.weave_angle = math_random_signed_float_range(18.0f, 22.0f) * DEG(1);
        vars->move.walk_anim = 7;
        vars->move.run_anim = 6;
        vars->move.weave_min_frames = 100;
        vars->move.weave_max_frames = 150;
        vars->move.max_anim_speed = 3.0f;
        vars->move.anim_base_speed = g_guard_frame_scale * PAL_SPEED(PER_SEC(1));
        vars->angle = math_random_angle();
        if (vars->starts_inside != 0) {
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->collision = 0;
            moby_set_state(moby, 13, 4);
            if (moby->next_seq != 10)
                anim_start_blended_pal(moby, 10, 0, 0);
        } else {
            moby_set_state(moby, 1, 0);
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0);
        }
        vec_copy(vars->home, moby->position);
    }

    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l14.pos) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 22;
        }
    }
    hit = moby_apply_damage_to_object_pal(moby, &vars->reaction, 0);
    if (hit != 0) {
        group_marker_alert_guards((unsigned char *)moby);
        if (hit >= 4)
            moby_set_state(moby, 12, -1);
    }
    if (moby->state != 12 && vars->move.ground_material == 1)
        moby_set_state(moby, 12, -1);
    if ((u8)(moby->behavior - 3) >= 2)
        vars->sees_target = weapon_select_aim_target(moby, vars->entry, 0, 0, 16.0f, 0.0f);
    if (vars->walks_on_ship != 0)
        gravity_get_up_direction(moby->position, vars->up, 0);
}
