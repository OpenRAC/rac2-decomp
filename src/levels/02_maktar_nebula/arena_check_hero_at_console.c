#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

/* A unit of its own (with the old unit's flags) so that the call to cutscene_setup_camera goes through its symbol: PAL has has
   that function as assembly at an address of its own, and a call within one object can only
   reach the object's own copy. */

extern char g_cutscene_camera_position[8] __attribute__((sda));
extern char g_cutscene_camera_rotation_l02[8] __attribute__((sda));
extern CameraSystem g_camera_l02;
extern int g_cinematic_phase_flag_l02;
extern void cutscene_setup_camera(char *);

/* Checks whether the hero has reached the arena's control spot and, if so, opens the challenge menu. */
void arena_check_hero_at_console(Moby *actor) {
    g_cinematic_phase_flag_l02 = 1;
    if (fast_vec_dist(g_camera_l02.pos, g_cutscene_camera_position) < 0.0001f) {
        if (actor->state == 4)
            moby_set_state(actor, 7, -1);
        else if (actor->state == 5)
            moby_set_state(actor, 6, -1);
        SetCamera5Mode(1, 0);
        cam_set_pose_position(g_cutscene_camera_position);
        cam_set_pose_rotation(g_cutscene_camera_rotation_l02);
    } else if (g_camera_l02.current->id != 5) {
        cutscene_setup_camera(actor);
    }
}
