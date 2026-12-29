#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/gorn_ship.h"
extern void gorn_ship_init_pal(char *);
extern void gorn_ship_update_flight_pal(void *, int);
extern void ResetGroupToPathStart_pal(void);
extern void gorn_ship_spawn_damage_effects(void *);
extern char *moby_spawn_large_explosion_pal(void *, int, int, int, int, int, int, int, float, int, int, int);
extern s32 g_gorn_ship_damage_joints[] SDATA(g_gorn_ship_damage_joints);
extern s32 g_gorn_ship_part_joints[] SDATA(g_gorn_ship_part_joints);

/* Per-frame update of the Gorn enemy ship moby (class 4625): arms it, runs its route, fades it in and out, and drops it when it falls out of the level. (PAL: 50 Hz timings) */
void gorn_ship_update_pal(Moby *moby) {
    float point[4] __attribute__((aligned(16)));
    GornShipVars *vars = moby->pvars;
    float ratio;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (!state_get_stored_pointer_value()) return;
        gorn_ship_init_pal((char *)moby);
        if (vars->is_leaving)
            space_add_enemy_kind(moby, ResetGroupToPathStart_pal, 0, 0);
        qcopy(vars->last_position, moby->position);
        break;
    case 1:
        gorn_ship_update_flight_pal(moby, 0);
        break;
    case 2:
        gorn_ship_update_flight_pal(moby, 1);
        if (fast_dec_word_timer(&vars->timer_274)) {
            moby->state = 3;
            vars->timer_274 = 150;
        }
        break;
    case 3:
        gorn_ship_update_flight_pal(moby, 1);
        ratio = IntToFloat(vars->timer_274) / IntToFloat(150);
        moby->alpha = FloatToInt((1.0f - ratio) * 95.0f) + 32;
        if (fast_dec_word_timer(&vars->timer_274)) {
            moby->collision = moby->pclass->collision;
            moby->state = 4;
            vars->timer_274 = 500;
            moby->alpha = 128;
            moby->flags &= ~MOBY_SEE_THROUGH;
        }
        break;
    case 4:
        gorn_ship_update_flight_pal(moby, 0);
        if (fast_dec_word_timer(&vars->timer_274)) {
            moby->collision = 0;
            moby->state = 5;
            vars->timer_274 = 150;
            moby->flags |= MOBY_SEE_THROUGH;
        }
        break;
    case 5:
        gorn_ship_update_flight_pal(moby, 1);
        ratio = IntToFloat(vars->timer_274) / IntToFloat(150);
        moby->alpha = FloatToInt(ratio * 95.0f) + 32;
        if (fast_dec_word_timer(&vars->timer_274)) {
            moby->collision = moby->pclass->collision;
            moby->state = 2;
            vars->timer_274 = 400;
            moby->alpha = 32;
        }
        break;
    case 6:
        point[0] = moby->position[0] + math_random_float_range(-3.0f, 3.0f);
        point[1] = moby->position[1] + math_random_float_range(-3.0f, 3.0f);
        point[2] = moby->position[2] + math_random_float_range(-3.0f, 3.0f);
        if (vars->has_crashed == 0) {
            moby_spawn_large_explosion_pal(point, 1, 24, 24, 24, 24, 24, 0, 3.0f, 1, 1, 1);
            vars->has_crashed = 1;
        }
        if (math_random_int_below(12) == 0 && moby->position[2] > 350.0f)
            moby_spawn_large_explosion_pal(point, 0, 4, 4, 4, 4, 4, 0, 1.5f, 0, 0, 0);
        moby->position[2] -= vars->fall_speed;
        vars->fall_speed += PAL_ACCEL(PER_SEC_SQ(2));
        vars->angles[1] = FastAddRotations(vars->angles[1], 0.0017453296f);
        euler_rotation_basis(moby->rot_rows, vars->angles);
        gorn_ship_spawn_damage_effects(moby);
        if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
            moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
            moby->position[2] < 2.0f || moby->position[2] > 1021.0f)
            space_enemy_reset(moby);
        break;
    case 7:
        FastVecAdd(moby->position, vars->velocity, moby->position);
        vars->velocity[2] -= 0.0044f;
        vars->angles[1] = FastAddRotations(vars->angles[1], PAL_SPEED(PER_SEC(DEG(90))));
        euler_rotation_basis(moby->rot_rows, vars->angles);
        if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
            moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
            moby->position[2] < 2.0f || moby->position[2] > 1021.0f) {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    fast_dec_word_timer(&vars->fire_delay);
}
