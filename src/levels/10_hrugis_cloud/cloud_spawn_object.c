#include "common.h"
#include "structs/moby.h"

/* Work record of the cloud objects: velocity at +0x00, the spawner's argument, a timer
   and the index of the start point in D_L10_002BABF0. */
typedef struct {
    float vel[4];
    char pad10[4];
    int arg;
    char pad18[4];
    int timer;
    char pad20[8];
    int index;
} CloudWork;


extern int math_random_int_below(int);
extern Moby *CreateMoby(int);
extern void set_moby_color(Moby *, int, int, int);
extern char g_cloud_start_points[];
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern Moby *g_cloud_boss_actor __attribute__((sda));
extern Moby *g_cloud_object_list;

/* Spawns one of three cloud classes (0x1315, 0x1328, 0x1327) at a random start point
   from D_L10_002BABF0, jittered by +-5 on each axis, with a random orientation and
   timer. The first call also caches the last class-0xFBF object of the list in
   D_L10_001B1780. Classes 0x1315 and 0x1327 get 1.5 times their class scale. */
Moby *cloud_spawn_object(int arg)
{
    Moby *cloud;
    CloudWork *work;
    int index;
    int kind = math_random_int_below(5);

    if (kind == 0) cloud = CreateMoby(0x1315 /* moby class 4885 */);
    else if (kind == 1) cloud = CreateMoby(0x1328 /* moby class 4904 */);
    else cloud = CreateMoby(0x1327 /* moby class 4903 */);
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
            Moby *node = g_cloud_object_list;
            while (node) {
                if (node->oclass == 0xFBF /* moby class 4031 */) g_cloud_boss_actor = node;
                node = node->next;
            }
        }
        if (cloud->oclass == 0x1315 /* moby class 4885 */)
            cloud->scale = *(float *)(((char *)cloud->pclass) + 0x24) * 1.5f;
        else if (cloud->oclass == 0x1328 /* moby class 4904 */)
            cloud->scale = *(float *)(((char *)cloud->pclass) + 0x24);
        else if (cloud->oclass == 0x1327 /* moby class 4903 */)
            cloud->scale = *(float *)(((char *)cloud->pclass) + 0x24) * 1.5f;
        return cloud;
    }
    return 0;
}
