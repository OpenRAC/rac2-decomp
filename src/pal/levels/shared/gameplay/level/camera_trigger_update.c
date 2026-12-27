/* camera_trigger_update_pal, the PAL copy of camera_trigger_update: the same C, where rename cam_alloc_override_slot becomes cam_alloc_override_slot_pal. */
#include "common.h"
#include "pvars/camera_trigger.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/camera.h"
#include "pvars/camera_trigger.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/vehicles.h"
#include "globals/ref_l01003d427000.h"

/* Own unit: retail's PRE leaves the `!active && d->state` arm's load in place,
 * which takes gcse on the unsplit flow graph (tools/compiler/README.md). */


extern char g_hero_position[];
extern RefL01003d427000 *g_cuboids_l01[] __attribute__((sda));
extern RefL01003d427000 *g_cuboids __attribute__((sda));
extern LevelPath *g_paths_l01[];
extern CameraSystem g_camera_l01;

extern CamOverride *cam_alloc_override_slot_pal(int);
extern void SetCamera5Mode(int, int);

/* Camera trigger area: while the hero is inside it and its conditions are clear, it overrides the camera (or points it at a target), and gives the camera back when the hero leaves. */
void camera_trigger_update_pal(Moby *moby)
{
    float pos[4] __attribute__((aligned(16)));
    float rot[4];
    int clear = 1;
    CameraTriggerVars *trigger = moby->pvars;
    int active = IsPointInCuboid(g_hero_position, trigger->cuboid);
    CamOverride *camera;

    if (trigger->groups[0] == -1 && trigger->groups[1] == -1 &&
        trigger->groups[2] == -1 && trigger->groups[3] == -1)
        clear = 0;
    if (trigger->groups[0] != -1 && moby_count_group_not_in_state(trigger->groups[0], -1))
        clear = 0;
    if (trigger->groups[1] != -1 && moby_count_group_not_in_state(trigger->groups[1], -1))
        clear = 0;
    if (trigger->groups[2] != -1 && moby_count_group_not_in_state(trigger->groups[2], -1))
        clear = 0;
    if (trigger->groups[3] != -1 && moby_count_group_not_in_state(trigger->groups[3], -1))
        clear = 0;

    if (moby->state) {
        if (trigger->camera && (!active || clear)) {
            cam_end_override(trigger->camera);
            trigger->camera = 0;
        } else if (!trigger->camera && active && !clear && trigger->path == -1) {
            CamOverride *created;

            created = cam_alloc_override_slot_pal(trigger->priority);
            trigger->camera = created;
            if (!created)
                return;
            created->dist = trigger->dist;
            created->elv = trigger->elv == -1.0f ? trigger->elv : trigger->elv * DEG(1);
            created->height = trigger->height;
            created->z_ofs = trigger->z_ofs;
            if (!trigger->seen_slide_fac)
                created->slide_fac = trigger->slide_fac;
            else
                created->slide_fac = -1.0f;
            created->fov = trigger->fov == -1.0f ? trigger->fov : trigger->fov * DEG(1);
            created->disable_user_cam = trigger->disable_user_cam;
            created->look_dir_lock = trigger->look_dir_lock;
            created->look_dir_release = trigger->look_dir_release;
            created->strafe = trigger->strafe;
            if (trigger->turn_speed != -1)
                created->turn_speed = trigger->turn_speed;
            if (trigger->look_at_cuboid != -1) {
                if (trigger->use_cuboid_axis)
                    created->dir.q = g_cuboids[trigger->look_at_cuboid].pos;
                else {
                    FastVecSub(pos, &g_cuboids_l01[0][trigger->look_at_cuboid].centre, g_hero_position);
                    created->dir.q = *(VecQuad *)pos;
                }
            }
        } else if (active && !trigger->scene_state && trigger->path != -1) {
            LevelPath *path = g_paths_l01[trigger->path];

            vec_copy((pos), (g_hero_position));
            pos[2] += 1.25f;
            rot[2] = fast_arc_tan(pos[0] - path->points[0].x, pos[1] - path->points[0].y);
            rot[1] = -fast_arc_tan(vec_distance_xy(path->points, pos), pos[2] - path->points[0].z);
            rot[0] = 0;
            SetCamera5Pose(g_camera_l01.pos, g_camera_l01.rot, 3, 100, 0);
            object_copy_vector_to_selected(path->points);
            cam_set_state_rotation(rot);
            trigger->scene_state = 1;
        } else if (active && trigger->scene_state) {
            LevelPath *path;

            if (trigger->scene_state == 1 && (ship_get_docking_state() & 1)) {
                trigger->scene_state = 2;
                SetCamera5Mode(1, 0);
            }
            path = g_paths_l01[trigger->path];
            vec_copy((pos), (g_hero_position));
            pos[2] += 1.25f;
            rot[2] = fast_arc_tan(pos[0] - path->points[0].x, pos[1] - path->points[0].y);
            rot[1] = -fast_arc_tan(vec_distance_xy(path->points, pos), pos[2] - path->points[0].z);
            rot[0] = 0;
            object_copy_vector_to_selected(path->points);
            cam_set_state_rotation(rot);
        } else if (!active && trigger->scene_state) {
            cam_set_mode_state(1);
            trigger->scene_state = 0;
        } else if (trigger->camera && trigger->look_at_cuboid != -1) {
            camera = trigger->camera;
            if (trigger->use_cuboid_axis)
                camera->dir.q = g_cuboids[trigger->look_at_cuboid].pos;
            else {
                FastVecSub(pos, &g_cuboids_l01[0][trigger->look_at_cuboid].centre, g_hero_position);
                camera->dir.q = *(VecQuad *)pos;
            }
        }

        if (trigger->camera) {
            camera = trigger->camera;
            if (!trigger->seen && trigger->look_at_cuboid != -1) {
                qcopy(pos, &g_cuboids[trigger->look_at_cuboid].centre);
                pos[3] = 1;
                if (fast_bsphere_check(pos, 255.0f) != -1) {
                    trigger->seen = 1;
                    if (trigger->seen_slide_fac)
                        trigger->camera->slide_fac = trigger->slide_fac;
                    if (trigger->seen_free_look) {
                        trigger->camera->look_dir_release = 0;
                        trigger->camera->look_dir_lock = 0;
                    }
                    if (trigger->seen_strafe)
                        trigger->camera->strafe = 1;
                }
            }
            camera->fov = trigger->fov * DEG(1);
        }
    } else {
        trigger->camera = 0;
        trigger->scene_state = 0;
        trigger->seen = 0;
        moby->state = 1;
        moby->update_dist = 255;
    }
}
