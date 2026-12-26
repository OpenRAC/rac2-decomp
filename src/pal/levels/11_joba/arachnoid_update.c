#include "common.h"
#include "pvars/arachnoid.h"
#include "pvars/joba_tribesman.h"
#include "pvars/swinging_linked.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"


extern void joba_enemy_init();

extern void joba_enemy_apply_damage(u8 *arg0);

extern void joba_enemy_update_state_machine(u8 *arg0);

extern void joba_enemy_update_orbit(u8 *arg0);

extern void joba_enemy_update_effects(u8 *arg0);

extern s32 joba_enemy_is_active(Moby *arg0);


extern u8 g_camera_l11_position[];


/* Per-frame update for the Joba enemy. On the first frame it sets itself up; after that it
   runs damage, its state machine, its movement and its effects. */
void arachnoid_update_pal(u8 *moby_arg) {
    Moby *moby = moby_arg;
    if (moby->state == 0) {
        joba_enemy_init();
    } else {
        if (joba_enemy_is_active(moby) != 0)
            return;
        if (moby->in_view != 0
            && fast_vec_dist(moby->position, g_camera_l11_position) < 48.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x2D;
        }
        joba_enemy_apply_damage(moby);
        joba_enemy_update_state_machine(moby);
        joba_enemy_update_orbit(moby);
        joba_enemy_update_effects(moby);
    }
}


/* Steps a seven-state swing, easing the angle at 0xF0 between -90 and -75/-85 degrees, then
   places the linked table entity at this one's position, offset along two of its axes. */
/* Reports whether the helper found the measured resource and updates its timer. */
