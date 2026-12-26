/* The -G8 sibling of L05_0037B6D0.c for func_L05_003CD1A8: the moby it remembers is reached
   through $gp. The list walk stores that global directly: the field accesses are struct
   references, so loop.c may keep the global in a register for the loop (retail's movz, the
   hoisted 0xFBF and the single store after the loop). */
#include "common.h"
#include "structs/moby.h"

/* The parts of a moby this unit touches. */

/* The moby of class 0xFBF, found once. */
extern Moby *g_active_effect_moby __attribute__((sda));
/* The head of the moby list. */
extern Moby *g_moby_l05_list_head;

extern Moby *CreateMoby(int);
extern void vec_clear_128(float *);
extern float math_random_angle(void);
extern void moby_init_private_vars(Moby *);

/* Spawns a moby of class 0x946 at the caller's position with a random turn, remembers the
   last moby of class 0xFBF in the list the first time, and sets up the new moby's state. */
/* Spawns a pickup object at the caller's position with a random turn, ready to fly toward the
   player. */
Moby *space_pickup_spawn(Moby *object)
{
    Moby *moby;
    Moby *m;

    moby = CreateMoby(0x946);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        qcopy(moby->position, object->position);
        vec_clear_128(moby->rot);
        moby->rot[2] = math_random_angle();
        if (g_active_effect_moby == 0) {
            for (m = g_moby_l05_list_head; m != 0; m = m->next) {
                if (m->oclass == 0xFBF)
                    g_active_effect_moby = m;
            }
        }
        moby_init_private_vars(moby);
        moby->scale = *(float *)(((char *)moby->pclass) + 0x24);
        return moby;
    }
    return 0;
}
