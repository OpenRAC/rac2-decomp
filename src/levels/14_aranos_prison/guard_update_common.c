#include "names.h"
/* -G8 for the $gp reads of g_spherical_world_l14 and g_guard_frame_scale; -frac2-qcopy for
 * the position copy into +0x2E0.
 * Absolute data uses incomplete sda arrays (tied lui/lw and a single la macro).
 * The state is a struct so its field stores do not alias g_guard_frame_scale.
 * Store order in the init block is the order sched1's register-weight tie-break
 * needs (shared constants' first uses first; 0.05 early so it gets $f0).
 */
#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/animation.h"
#include "pvars/aranos_prison_guard.h"
#include "structs/area.h"

extern void group_marker_alert_guards(unsigned char *);
extern int weapon_select_aim_target(char *self, int index, float range, float height, void *point, int force);

extern int g_current_map_index[] __attribute__((sda));
extern int g_spherical_world_l14;
extern float g_guard_frame_scale __attribute__((sda));
extern AreaList *g_areas_l14[] __attribute__((sda));
extern char g_spherical_world_center_l14[] __attribute__((sda));
extern CameraSystem g_camera_l14;

/* Shared guard logic: sets up its stats on the first frame, then checks for the player getting close, damage and the path to the player. */
void guard_update_common(Moby *self)
{
    AranosPrisonGuardVars *vars = self->pvars;
    int hit;

    if (self->state == 0) {
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA && self->position[2] > 400.0f) {
            if (g_spherical_world_l14 == 0)
                return;
            coll_get_ground_distance_below(self->position, self, self->position);
            vars->walks_on_ship = 1;
            self->ray_collision = 3;
            self->flags |= MOBY_OWN_MATRIX;
            vars->reaction.min_height = fast_vec_dist(self->position, g_spherical_world_center_l14) - 1.5f;
        } else {
            self->ray_collision = 12;
            vars->reaction.min_height = self->position[2] - 1.0f;
        }
        if (vars->entry == -1) {
            DeleteMoby(self);
            return;
        }
        {
            AreaList *entry = AREA_LIST_AT(g_areas_l14[0], vars->entry);
            if (entry->areas[0].path_count != 0) {
                vars->move.area_path = vars->path = entry->areas[0].paths[0];
            } else {
                vars->path = -1;
            }
        }
        vars->scale = math_random_float_range(1.0f, 1.333f);
        self->scale = self->pclass->scale * vars->scale;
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
        vars->move.weave_min_frames = 120;
        vars->move.weave_max_frames = 180;
        vars->move.max_anim_speed = 3.0f;
        vars->move.anim_base_speed = g_guard_frame_scale * PER_SEC(1);
        vars->angle = math_random_angle();
        if (vars->starts_inside != 0) {
            self->flags = (self->flags | 0x41) & ~0x1000;
            self->collision = 0;
            moby_set_state(self, 13, 4);
            if (self->next_seq != 10)
                anim_start_blended(self, 10, 0, 0);
        } else {
            moby_set_state(self, PRISON_GUARD_STANDS, PRISON_GUARD_IS_CALM);
            if (self->next_seq != 0)
                anim_start_blended(self, 0, 0, 0);
        }
        vec_copy(vars->home, self->position);
    }

    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, g_camera_l14.pos) < 24.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 22;
        }
    }
    hit = moby_apply_damage_to_object(self, &vars->reaction, 0);
    if (hit != 0) {
        group_marker_alert_guards((unsigned char *)self);
        if (hit >= 4)
            moby_set_state(self, 12, -1);
    }
    if (self->state != 12 && vars->move.ground_material == 1)
        moby_set_state(self, 12, -1);
    if ((u8)(self->behavior - 3) >= 2)
        vars->sees_target = weapon_select_aim_target(self, vars->entry, 16.0f, 0.0f, 0, 0);
    if (vars->walks_on_ship != 0)
        gravity_get_up_direction(self->position, vars->up, 0);
}
