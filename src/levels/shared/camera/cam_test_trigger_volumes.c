#include "names.h"
/* Test the camera trigger volumes, marking the descriptor done when none apply. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
extern char *g_camera_def_table __attribute__((section(".sdata")));
extern char *g_follow_camera_object;
extern float math_fabs(float);
extern float vec_distance_xy(char *, char *);
extern int IsPointInCuboid(char *, int);
extern int coll_point_inside_record_volume(char *, int);
extern int coll_is_point_inside_unit_sphere(char *, int);
typedef struct { char pad[0x30]; char pos[16]; char rest[0x40]; } Entry_b0898;
extern Entry_b0898 *g_aranos_launch_poses __attribute__((section(".sdata")));
/* Tests whether the camera's trigger still applies: returns 1 when the hero's mode, movement and
   speed allow it and the hero is inside one of its cuboid, record or sphere volumes. When no
   volume matches, it sets the entry's done flag and returns 0; a failed hero condition returns 0
   without setting it. */
int cam_test_trigger_volumes(Camera *camera)
{
    char *follow_camera = g_follow_camera_object;
    FollowCameraState *follow_vars = *(char **)(follow_camera + 0x70);
    FollowCameraOrbit *move = &follow_vars->orbit;
    FollowCameraTurn *rot = &follow_vars->turn;
    char *settings = *(char **)(g_camera_def_table + camera->def_index * 32 + 28);
    unsigned int in_hero_mode_1_or_2;
    if (*(short *)(follow_camera + 0x86) != 0) return 0;
    in_hero_mode_1_or_2 = g_hero.vehicle_mode - 1U < 2U;
    if (*(short *)(settings + 0x4A) && !in_hero_mode_1_or_2) return 0;
    if (*(short *)(settings + 0x48) && in_hero_mode_1_or_2) return 0;
    if (*(int *)(settings + 0x34)) {
        if (math_fabs(move->yaw_step) > 0.01f) return 0;
        if (math_fabs(rot->pitch) > 0.01f) return 0;
    }
    /* Outside hero states 0x62 and 0x63 the hero must be almost still. */
    if ((unsigned int)(g_hero.state.current - 0x62) >= 2 && g_hero.motion.flat_speed > 0.016666668f) return 0;
    if (*(int *)(settings + 0xC) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy((&g_hero.motion), g_aranos_launch_poses[*(int *)(settings + 0xC)].pos) < 3.0f) return 1;
        if (IsPointInCuboid(&g_hero.motion, *(int *)(settings + 0xC))) return 1;
    }
    if (*(int *)(settings + 0x10) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy((&g_hero.motion), g_aranos_launch_poses[*(int *)(settings + 0x10)].pos) < 3.0f) return 1;
        if (coll_point_inside_record_volume(&g_hero.motion, *(int *)(settings + 0x10))) return 1;
    }
    if (*(int *)(settings + 8) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy((&g_hero.motion), g_aranos_launch_poses[*(int *)(settings + 8)].pos) < 3.0f) return 1;
        if (coll_is_point_inside_unit_sphere(&g_hero.motion, *(int *)(settings + 8))) return 1;
    }
    *(short *)(settings + 0x26) = 1;
    return 0;
}
