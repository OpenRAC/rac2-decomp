/* Spawn setup; the cached class-0xFBF moby is accessed through $gp. */
#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

/* The parts of a moby this unit touches. */

/* The moby of class 0xFBF, found once (g_glow_ring_follow_moby in the USA release; PAL places it elsewhere). */
extern Moby *g_feltzin_pickup_target_moby __attribute__((sda));
/* The head of the moby list. */
extern Moby *g_moby_list_head_l05;

/* Spawns a moby of class 0x117D at the caller's position with a random turn, and sets up its state. */
Moby *moby_spawn_class_b(Moby *object)
{
    Moby *moby;
    Moby *m;

    moby = CreateMoby(MOBY_CLASS_SPACE_PICKUP_C);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        qcopy(moby->position, object->position);
        vec_clear_128(moby->rot);
        moby->rot[2] = math_random_angle();
        moby->scale = moby->scale * 0.5f;
        if (g_feltzin_pickup_target_moby == 0) {
            for (m = g_moby_list_head_l05; m != 0; m = m->next) {
                if (m->oclass == MOBY_CLASS_EQUIPMENT_HOLDER)
                    g_feltzin_pickup_target_moby = m;
            }
        }
        glow_ring_init_l05(moby);
        moby->scale = moby->pclass->scale;
        return moby;
    }
    return 0;
}
