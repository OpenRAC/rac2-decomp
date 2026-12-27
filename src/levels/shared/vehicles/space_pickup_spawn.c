#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
/* The -G8 sibling of moby_start_movement_state.c for space_pickup_spawn: the moby it remembers is reached
   through $gp. The list walk stores that global directly: the field accesses are struct
   references, so loop.c may keep the global in a register for the loop (retail's movz, the
   hoisted 0xFBF and the single store after the loop). */
#include "moby_classes.h"
#include "structs/moby.h"

/* The parts of a moby this unit touches. */

/* The moby of class 0xFBF, found once. */
extern Moby *g_active_effect_moby __attribute__((sda));
/* The head of the moby list. */
extern Moby *g_moby_list_head_l05;

extern void space_pickup_init_glow(Moby *);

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
            for (m = g_moby_list_head_l05; m != 0; m = m->next) {
                if (m->oclass == MOBY_CLASS_EQUIPMENT_HOLDER)
                    g_active_effect_moby = m;
            }
        }
        space_pickup_init_glow(moby);
        moby->scale = moby->pclass->scale;
        return moby;
    }
    return 0;
}
