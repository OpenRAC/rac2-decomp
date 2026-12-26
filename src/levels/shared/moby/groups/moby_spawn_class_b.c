/* Spawn setup; the cached class-0xFBF moby is accessed through $gp. */
#include "common.h"
#include "structs/moby.h"

/* The parts of a moby this unit touches. */

/* The moby of class 0xFBF, found once (D_L05_001B1500 in the USA release; PAL places it elsewhere). */
extern Moby *g_feltzin_pickup_target_moby __attribute__((sda));
/* The head of the moby list. */
extern Moby *g_moby_l05_list_head;

extern Moby *CreateMoby(int);
extern void vec_clear_128(float *);
extern float math_random_angle(void);
extern void glow_l05_ring_init(Moby *);

/* Spawns a moby of class 0x117D at the caller's position with a random turn, and sets up its state. */
Moby *moby_spawn_class_b(Moby *object)
{
    Moby *moby;
    Moby *m;

    moby = CreateMoby(0x117D);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        qcopy(moby->position, object->position);
        vec_clear_128(moby->rot);
        moby->rot[2] = math_random_angle();
        moby->scale = moby->scale * 0.5f;
        if (g_feltzin_pickup_target_moby == 0) {
            for (m = g_moby_l05_list_head; m != 0; m = m->next) {
                if (m->oclass == 0xFBF)
                    g_feltzin_pickup_target_moby = m;
            }
        }
        glow_l05_ring_init(moby);
        moby->scale = *(float *)(((char *)moby->pclass) + 0x24);
        return moby;
    }
    return 0;
}
