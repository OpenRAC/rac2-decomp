#include "common.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "structs/moby.h"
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
Moby *cloud_spawn_object_pal(int arg)
{
    Moby *actor;
    CloudWork *st;
    int index;
    int kind = math_random_int_below(5);

    if (kind == 0) actor = CreateMoby(MOBY_CLASS_CLOUD_OBJECT);
    else if (kind == 1) actor = CreateMoby(MOBY_CLASS_CLOUD_OBJECT_3);
    else actor = CreateMoby(MOBY_CLASS_CLOUD_OBJECT_2);
    if (actor) {
        actor->state = 0;
        actor->update_dist = 255;
        actor->draw_dist = 255;
        actor->in_view = 1;
        st = actor->pvars;
        set_moby_color(actor, 20, 20, 20);
        index = math_random_int_below(5);
        st->index = index;
        qcopy(&actor->position, g_cloud_start_points + index * 16);
        actor->position[0] += math_random_float_range(5.0f, -5.0f);
        actor->position[1] += math_random_float_range(5.0f, -5.0f);
        actor->position[2] += math_random_float_range(5.0f, -5.0f);
        actor->rot[0] = math_random_angle();
        actor->rot[1] = math_random_angle();
        actor->rot[2] = math_random_angle();
        st->timer = PAL_FRAMES(math_random_int_below(3600));
        st->arg = arg;
        if (!g_cloud_boss_actor) {
            Moby *cur = g_moby_list_head_l10;
            while (cur) {
                if (cur->oclass == MOBY_CLASS_EQUIPMENT_HOLDER) g_cloud_boss_actor = cur;
                cur = cur->next;
            }
        }
        if (actor->oclass == MOBY_CLASS_CLOUD_OBJECT)
            actor->scale = actor->pclass->scale * 1.5f;
        else if (actor->oclass == MOBY_CLASS_CLOUD_OBJECT_3)
            actor->scale = actor->pclass->scale;
        else if (actor->oclass == MOBY_CLASS_CLOUD_OBJECT_2)
            actor->scale = actor->pclass->scale * 1.5f;
        return actor;
    }
    return 0;
}
