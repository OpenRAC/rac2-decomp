/* Spawn setup; the cached class-0xFBF moby is accessed through $gp. */
#include "common.h"
#include "structs/moby.h"

/* The parts of a moby this unit touches. */

/* The moby of class 0xFBF, found once. */
extern Moby *g_glow_ring_target_moby __attribute__((sda));
/* The head of the moby list. */
extern Moby *g_moby_l05_list_head;

extern Moby *CreateMoby(int);
extern void vec_clear_128(float *);
extern float math_random_angle(void);
extern void glow_l05_ring_init_state_2(Moby *);

/* Spawns a moby of class 0x10F9 at the caller's position with a random turn, remembers the
   last moby of class 0xFBF in the list the first time, and sets up the new moby's state. */
Moby *pickup_spawn_homing_variant(Moby *caller)
{
    Moby *moby;
    Moby *other;

    moby = CreateMoby(0x10F9 /* moby class 4345 */);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        qcopy(moby->position, caller->position);
        vec_clear_128(moby->rot);
        moby->rot[2] = math_random_angle();
        if (g_glow_ring_target_moby == 0) {
            for (other = g_moby_l05_list_head; other != 0; other = other->next) {
                if (other->oclass == 0xFBF /* moby class 4031 */)
                    g_glow_ring_target_moby = other;
            }
        }
        glow_l05_ring_init_state_2(moby);
        moby->scale = *(float *)(((char *)moby->pclass) + 0x24);
        return moby;
    }
    return 0;
}
