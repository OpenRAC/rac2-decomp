/* Spawn setup; the cached class-0xFBF moby is accessed through $gp. */
#include "common.h"
#include "structs/moby.h"

/* The parts of a moby this unit touches. */

/* The moby of class 0xFBF, found once. */
extern Moby *g_glow_effect_target_moby __attribute__((sda));
/* The head of the moby list. */
extern Moby *g_moby_l05_list_head;

extern Moby *CreateMoby(int);
extern void vec_clear_128(float *);
extern float math_random_angle(void);
extern void glow_l05_ring_init_state_3(Moby *);

/* Spawns a moby of class 0x117C at the caller's position with a random turn, remembers the
   last moby of class 0xFBF in the list the first time, and sets up the new moby's state. */
Moby *moby_spawn_class_a(Moby *object)
{
    Moby *moby;
    Moby *m;

    moby = CreateMoby(0x117C);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        qcopy(moby->position, object->position);
        vec_clear_128(moby->rot);
        moby->rot[2] = math_random_angle();
        if (g_glow_effect_target_moby == 0) {
            for (m = g_moby_l05_list_head; m != 0; m = m->next) {
                if (m->oclass == 0xFBF)
                    g_glow_effect_target_moby = m;
            }
        }
        glow_l05_ring_init_state_3(moby);
        moby->scale = *(float *)(((char *)moby->pclass) + 0x24);
        return moby;
    }
    return 0;
}
