#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "globals/yeedil_state_prefix.h"

extern ScenePlaybackState g_scene_playback_state_l20;
extern int g_current_game_mode_l20[] __attribute__((sda));
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int,
                         int, int, int, int, float, float);
extern void part_spawn_white_flash_pal(void *, void *, int, float);

/* Updates a spark-spraying effect (moby class 3882) during a Yeedil scene. At a set moment it fires a burst, then it keeps shooting sparks from a scene object while the scene runs. (PAL version) */
void spark_l20_burst_update_pal(unsigned char *object)
{
    float position[4], velocity[4];
    float speed, heading, tilt;

    switch (object[0x20]) {
    case 0:
        object[0x30] = 0xFF;
        object[0x20] = 1;
        break;
    case 1:
        if (g_current_game_mode_l20[0] != 2)
            break;
        if (g_scene_playback_state_l20.selected != 7)
            break;
        if (g_scene_playback_state_l20.frame == 131)
            SpawnExplosion_pal(g_scene_playback_state_l20.objects[2] + 0x10, 1, 40, 20, 30, 40, 50, 1,
                          1, 1, 0, 0, 1.5f, 20.0f);
        if ((unsigned int)(g_scene_playback_state_l20.frame - 143) < 124) {
            moby_transform_joint_to_world(g_scene_playback_state_l20.objects[0], 0, position);
            position[2] += 0.03f;
            speed = math_random_float_range(0.034f, 0.060000002f);
            heading = math_random_angle();
            tilt = math_random_float_range(DEG(30), DEG(150));
            vec_build_spherical_offset(velocity, speed, heading, tilt);
            if (math_random_int_below(2))
                part_spawn_white_flash_pal(position, velocity, 0, math_random_float_range(1470.0f, 7350.0f));
        }
        break;
    }
}
