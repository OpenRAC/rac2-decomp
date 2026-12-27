#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
/* Test the camera trigger volumes, marking the descriptor done when none apply. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
extern char *g_camera_defs_l00 __attribute__((section(".sdata")));
extern CameraSystem g_camera_l00;
typedef struct { char pad[0x30]; char pos[16]; char rest[0x40]; } Entry_b0898;
extern Entry_b0898 *g_cuboids_l00 __attribute__((section(".sdata")));
/* Tests whether the camera's trigger still applies: returns 1 when the hero's mode, movement and
   speed allow it and the hero is inside one of its cuboid, record or sphere volumes. When no
   volume matches, it sets the entry's done flag and returns 0; a failed hero condition returns 0
   without setting it. */
int cam_test_trigger_volumes(Camera *camera)
{
    Camera *follow_camera = g_camera_l00.current;
    FollowCameraState *follow_vars = follow_camera->state_buf;
    FollowCameraOrbit *move = &follow_vars->orbit;
    FollowCameraTurn *rot = &follow_vars->turn;
    char *settings = *(char **)(g_camera_defs_l00 + camera->def_index * 32 + 28);
    unsigned int in_hero_mode_1_or_2;
    if (follow_camera->id != 0) return 0;
    in_hero_mode_1_or_2 = g_hero.vehicle_mode - 1 < 2U;
    if (*(short *)(settings + 0x4A) && !in_hero_mode_1_or_2) return 0;
    if (*(short *)(settings + 0x48) && in_hero_mode_1_or_2) return 0;
    if (*(int *)(settings + 0x34)) {
        if (math_fabs(move->yaw_step) > 0.01f) return 0;
        if (math_fabs(rot->pitch) > 0.01f) return 0;
    }
    /* Outside hero states 0x62 and 0x63 the hero must be almost still. */
    if ((unsigned int)(g_hero.state.current - 0x62) >= 2 && g_hero.motion.flat_speed > PER_SEC(1)) return 0;
    if (*(int *)(settings + 0xC) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[*(int *)(settings + 0xC)].pos) < 3.0f) return 1;
        if (IsPointInCuboid(g_hero.motion.pos, *(int *)(settings + 0xC))) return 1;
    }
    if (*(int *)(settings + 0x10) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[*(int *)(settings + 0x10)].pos) < 3.0f) return 1;
        if (coll_point_inside_record_volume(g_hero.motion.pos, *(int *)(settings + 0x10))) return 1;
    }
    if (*(int *)(settings + 8) >= 0) {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE && vec_distance_xy(g_hero.motion.pos, g_cuboids_l00[*(int *)(settings + 8)].pos) < 3.0f) return 1;
        if (coll_is_point_inside_unit_sphere(g_hero.motion.pos, *(int *)(settings + 8))) return 1;
    }
    *(short *)(settings + 0x26) = 1;
    return 0;
}
