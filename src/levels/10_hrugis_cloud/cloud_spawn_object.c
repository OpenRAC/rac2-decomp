#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"

/* Work record of the cloud objects: velocity at +0x00, the spawner's argument, a timer
   and the index of the start point in g_cloud_start_points. */
typedef struct {
    float vel[4];
    char pad10[4];
    int arg;
    char pad18[4];
    int timer;
    char pad20[8];
    int index;
} CloudWork;


extern char g_cloud_start_points[];
extern Moby *g_cloud_boss_actor __attribute__((sda));
extern Moby *g_moby_list_head_l10;

/* Spawns one of three cloud classes (0x1315, 0x1328, 0x1327) at a random start point
   from g_cloud_start_points, jittered by +-5 on each axis, with a random orientation and
   timer. The first call also caches the last class-0xFBF object of the list in
   g_cloud_boss_actor. Classes 0x1315 and 0x1327 get 1.5 times their class scale. */
Moby *cloud_spawn_object(int arg)
{
    Moby *cloud;
    CloudWork *work;
    int index;
    int kind = math_random_int_below(5);

    if (kind == 0) cloud = CreateMoby(MOBY_CLASS_CLOUD_OBJECT);
    else if (kind == 1) cloud = CreateMoby(MOBY_CLASS_CLOUD_OBJECT_3);
    else cloud = CreateMoby(MOBY_CLASS_CLOUD_OBJECT_2);
    if (cloud) {
        cloud->state = 0;
        cloud->update_dist = 255;
        cloud->draw_dist = 255;
        cloud->in_view = 1;
        work = cloud->pvars;
        set_moby_color(cloud, 20, 20, 20);
        index = math_random_int_below(5);
        work->index = index;
        qcopy(&cloud->position, g_cloud_start_points + index * 16);
        cloud->position[0] += math_random_float_range(5.0f, -5.0f);
        cloud->position[1] += math_random_float_range(5.0f, -5.0f);
        cloud->position[2] += math_random_float_range(5.0f, -5.0f);
        cloud->rot[0] = math_random_angle();
        cloud->rot[1] = math_random_angle();
        cloud->rot[2] = math_random_angle();
        work->timer = math_random_int_below(3600);
        work->arg = arg;
        if (!g_cloud_boss_actor) {
            Moby *node = g_moby_list_head_l10;
            while (node) {
                if (node->oclass == MOBY_CLASS_EQUIPMENT_HOLDER) g_cloud_boss_actor = node;
                node = node->next;
            }
        }
        if (cloud->oclass == MOBY_CLASS_CLOUD_OBJECT)
            cloud->scale = cloud->pclass->scale * 1.5f;
        else if (cloud->oclass == MOBY_CLASS_CLOUD_OBJECT_3)
            cloud->scale = cloud->pclass->scale;
        else if (cloud->oclass == MOBY_CLASS_CLOUD_OBJECT_2)
            cloud->scale = cloud->pclass->scale * 1.5f;
        return cloud;
    }
    return 0;
}
