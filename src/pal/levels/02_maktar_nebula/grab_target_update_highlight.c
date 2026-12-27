#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pvars/countdown_explosive.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"

extern CameraSystem g_camera_l02;
extern Cuboid *g_cuboids_l02;
extern float g_black_fade_l02 __attribute__((sda));

/* Flags the actor's target when its record is on screen, and refreshes it afterwards. */
void grab_target_update_highlight_pal(Moby *self) {
    CountdownExplosiveVars *state = self->pvars;
    float offset[4];

    if (state->is_lit == 0) {
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) != 0) {
            FastVecSub(offset, g_camera_l02.pos,
                          (float *)g_cuboids_l02[state->cuboid_index].position);
            matrix_mul_vec3(offset, offset, (float *)g_cuboids_l02[state->cuboid_index].inverse[0]);
            if (offset[0] > 0.0f) {
                state->is_lit = 1;
                timer_start_countdown(1, 10.0f);
            }
        }
    } else {
        if (g_black_fade_l02 >= 1.0f) {
            hero_reset_position_and_direction((int)g_hero.motion.pos,
                              (int)g_cuboids_l02[state->cuboid_index].rotation, 0, 1);
            g_hero.move_lock_timer = 8;
        }
    }
}
