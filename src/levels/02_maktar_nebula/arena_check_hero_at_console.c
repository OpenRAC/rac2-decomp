#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

/* A unit of its own (with the old unit's flags) so that the call to cutscene_setup_camera goes through its symbol: PAL has has
   that function as assembly at an address of its own, and a call within one object can only
   reach the object's own copy. */

extern char g_cutscene_camera_position[8] __attribute__((sda));
extern char g_cutscene_l02_camera_rotation[8] __attribute__((sda));
extern char g_camera_l02_position[];
extern int g_hero_at_console_flag;
extern void cutscene_setup_camera(char *);

/* Raises the flag at 0x1B32E8. When the point at g_camera_l02_position is within 0.0001 of the one at
   g_cutscene_camera_position the actor changes state by its kind (4 to 7, 5 to 6) and the two widgets are
   updated; otherwise cutscene_setup_camera runs unless the object's state half-word is 5. */
/* Checks whether the hero has reached the arena's control spot and, if so, opens the challenge menu. */
void arena_check_hero_at_console(Moby *actor) {
    g_hero_at_console_flag = 1;
    if (fast_vec_dist(g_camera_l02_position, g_cutscene_camera_position) < 0.0001f) {
        if (actor->state == 4)
            moby_set_state(actor, 7, -1);
        else if (actor->state == 5)
            moby_set_state(actor, 6, -1);
        SetCamera5Mode(1, 0);
        object_copy_vector_to_selected(g_cutscene_camera_position);
        cam_set_state_rotation(g_cutscene_l02_camera_rotation);
    } else if (*(short *)(*(char **)(g_camera_l02_position + 0x50) + 0x86) != 5) {
        cutscene_setup_camera(actor);
    }
}
