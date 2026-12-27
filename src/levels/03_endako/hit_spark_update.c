#include "common.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/particles.h"
extern int g_hit_spark_init_flag __attribute__((sda));
extern char g_hit_spark_piece_params_c[8] __attribute__((sda)), g_hit_spark_piece_params_b[8] __attribute__((sda)), g_hit_spark_piece_params_a[8] __attribute__((sda));
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern float g_black_fade_l03;
extern CameraSystem g_camera_l03;
extern int g_notice_owner_l03, g_notice_style_l03;
/* Updates a hit-reactive object. It waits to be struck, bursts into sparks, and when the Dynamo hits it, it drops a pickup item and shows a message. */
void hit_spark_update(Moby *moby)
{
    float pos[4], vel[4];
    int i;
    Moby *spawned;
    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_IS_TARGET;
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        char *hit;
        hit = moby_get_hit(moby, 0x4010000, 0);
        if (hit) {
            hit = *(char **)(hit + 0x20);
            if (hit && *(short *)(hit + 0xAA) == MOBY_CLASS_DYNAMO)
                moby_set_state(moby, 3, -1);
            else moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    }
    case 2: {
        char *position = moby->position;
        if (!g_hit_spark_init_flag) {
            g_hit_spark_init_flag = 1;
            qcopy(pos, position);
            pos[2] += 0.5f;
            i = 9;
            do {
                float angle, speed;
                i--;
                angle = math_random_angle();
                speed = math_random_float_range(0, 1) * (1.0f/60.0f);
                vel[0] = FastCos(angle) * speed;
                vel[1] = FastSin(angle) * speed;
                vel[2] = 0;
                vel[2] = math_random_float_range(5, 10) * (1.0f/60.0f);
                moby_spawn_bolt_pickup(moby, pos, vel, 0, 100, 0);
            } while (i >= 0);
        }
        part_explode_object_into_pieces(moby, g_hit_spark_piece_params_c, g_hit_spark_piece_params_b, g_hit_spark_piece_params_a, 65535, 0, -1, 6, 65535, 255, 0);
        SpawnExplosion(position, 0.5f, 0, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20);
        DeleteMoby(moby);
        break;
    }
    case 3:
        if (flag_set_first_pending(moby)) timer_start_countdown(1, 15);
        if (g_black_fade_l03 >= 1) {
            spawned = CreateMoby(MOBY_CLASS_GOAL_CONTROLLER);
            if (spawned) {
                qcopy(spawned->position, g_camera_l03.pos);
                spawned->update_dist = 255;
            }
            g_notice_owner_l03 = 2;
            g_notice_style_l03 = 15;
            moby_set_state(moby, 1, -1);
        } else {
            unsigned int count = moby->state_time;
            unsigned int old_count = count++;
            moby->state_time = count;
            if (old_count >= 61) moby_set_state(moby, 1, -1);
        }
        break;
    }
}
