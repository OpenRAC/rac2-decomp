#include "common.h"
#include "pvars/arachnoid.h"
#include "pvars/joba_tribesman.h"
#include "pvars/swinging_linked.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void moby_update_ground_check(u8 *arg0);

extern f32 fast_vec_dist(u8 *arg0, u8 *arg1);

extern void joba_enemy_init();

extern void joba_enemy_apply_damage(u8 *arg0);

extern void joba_enemy_update_state_machine(u8 *arg0);

extern void joba_enemy_update_orbit(u8 *arg0);

extern void joba_enemy_update_effects(u8 *arg0);

extern s32 joba_enemy_is_active(Moby *arg0);


extern u8 g_camera_l11_position[];


/* Defined in L11_003D6270-path.c. */


/* func_L11_003DCEB0 lives in L11_003DCEB0-g8.c. */

/* Defined in L11_003DD068-g8.c. */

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
/* func_L11_003F1DB0 is defined in L11_003D6270-g8.c (this unit has no $gp access for it). */

/* func_L11_003F1F48 is defined in L11_003D6270-state-g8.c. */

/* Defined in L11_003F2A30-g8.c. */

/* func_L11_003F2C28 is defined in L11_003D6270-g8.c (this unit has no $gp access for it). */


/* func_L11_003F3258 is defined in L11_003F3258-g8.c. */

/* func_L11_003F33E0 is defined in L11_003F33E0-g8.c. */

/* func_L11_003F3CB8 is in L11_003F3CB8-g8.c. */

/* Defined in L11_003F4060-g8.c. */

/* Defined in L11_003F4490-g8.c. */


/* Defined in L11_003F4F30-g8.c. */

/* func_L11_003F7B70 is in L11_003F7B70-g8.c. */

/* Defined in L11_003F7F58.c. */

/* Defined in L11_003F8150.c. */

/* Defined in L11_003F8510-g8.c. */

/* Defined in L11_00411D40-g8.c. */

/* Defined in L11_00412B20-g8.c. */

/* Defined in L11_00415E70.c. */


/* Steps a seven-state swing, easing the angle at 0xF0 between -90 and -75/-85 degrees, then
   places the linked table entity at this one's position, offset along two of its axes. */
/* func_L11_00417340 is defined in L11_003D6270-g8.c (this unit has no $gp access for it). */

/* Reports whether the helper found the measured resource and updates its timer. */
