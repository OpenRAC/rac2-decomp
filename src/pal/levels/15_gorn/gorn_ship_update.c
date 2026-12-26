#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/gorn_ship.h"
extern void FastVecAdd(void *, void *, void *);
extern int fast_dec_word_timer(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern void *state_get_stored_pointer_value(void);
extern void level_append_object(void *, void *, int, int);
extern void moby_reset_action_state(void *);
extern void gorn_ship_init_pal(char *);
extern void gorn_ship_update_flight_pal(void *, int);
extern void gorn_ships_reset_pal(void);
extern void gorn_ship_spawn_damage_effects(void *);
extern char *moby_spawn_large_explosion_pal(void *, int, int, int, int, int, int, int, float, int, int, int);
extern int math_random_int_below(int);
extern void DeleteMoby(void *);
extern void euler_rotation_basis(void *, void *);
extern s32 g_ship_damage_effect_count[] __attribute__((sda));
extern s32 g_gorn_ship_damage_joints[] SDATA(D_L15_001B1780);
extern s32 g_gorn_ship_part_joints[] SDATA(D_L15_001B17B0);
extern s32 PlayMobySound(s32 a, s32 b, void *c);
extern s32 math_random_int_below(s32 a);
extern f32 math_random_float_range(f32 a, f32 b);
extern s32 FloatToInt(f32 a);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern int PlayMobySound(int, int, void *);
extern int math_random_int_below(int);
extern void DeleteMoby(void *);
extern void euler_rotation_basis(void *, void *);

/* Per-frame update of the Gorn enemy ship moby (class 4625): arms it, runs its route, fades it in and out, and drops it when it falls out of the level. (PAL: 50 Hz timings) */
void gorn_ship_update_pal(Moby *object) {
    float point[4] __attribute__((aligned(16)));
    GornShipVars *state = object->pvars;
    float ratio;
    switch (object->state) {
    case 0:
        object->update_dist = 0xFF;
        if (!state_get_stored_pointer_value()) return;
        gorn_ship_init_pal((char *)object);
        if (state->is_leaving)
            level_append_object(object, gorn_ships_reset_pal, 0, 0);
        qcopy(state->last_position, object->position);
        break;
    case 1:
        gorn_ship_update_flight_pal(object, 0);
        break;
    case 2:
        gorn_ship_update_flight_pal(object, 1);
        if (fast_dec_word_timer(&state->timer_274)) {
            object->state = 3;
            state->timer_274 = 150;
        }
        break;
    case 3:
        gorn_ship_update_flight_pal(object, 1);
        ratio = IntToFloat(state->timer_274) / IntToFloat(150);
        object->alpha = FloatToInt((1.0f - ratio) * 95.0f) + 32;
        if (fast_dec_word_timer(&state->timer_274)) {
            object->collision = object->pclass->collision;
            object->state = 4;
            state->timer_274 = 500;
            object->alpha = 128;
            object->flags &= 0xFFF7;
        }
        break;
    case 4:
        gorn_ship_update_flight_pal(object, 0);
        if (fast_dec_word_timer(&state->timer_274)) {
            object->collision = 0;
            object->state = 5;
            state->timer_274 = 150;
            object->flags |= 8;
        }
        break;
    case 5:
        gorn_ship_update_flight_pal(object, 1);
        ratio = IntToFloat(state->timer_274) / IntToFloat(150);
        object->alpha = FloatToInt(ratio * 95.0f) + 32;
        if (fast_dec_word_timer(&state->timer_274)) {
            object->collision = object->pclass->collision;
            object->state = 2;
            state->timer_274 = 400;
            object->alpha = 32;
        }
        break;
    case 6:
        point[0] = object->position[0] + math_random_float_range(-3.0f, 3.0f);
        point[1] = object->position[1] + math_random_float_range(-3.0f, 3.0f);
        point[2] = object->position[2] + math_random_float_range(-3.0f, 3.0f);
        if (state->has_crashed == 0) {
            moby_spawn_large_explosion_pal(point, 1, 24, 24, 24, 24, 24, 0, 3.0f, 1, 1, 1);
            state->has_crashed = 1;
        }
        if (math_random_int_below(12) == 0 && object->position[2] > 350.0f)
            moby_spawn_large_explosion_pal(point, 0, 4, 4, 4, 4, 4, 0, 1.5f, 0, 0, 0);
        object->position[2] -= state->fall_speed;
        state->fall_speed += 0.00080000004f;
        state->angles[1] = FastAddRotations(state->angles[1], 0.0017453296f);
        euler_rotation_basis(object->rot_rows, state->angles);
        gorn_ship_spawn_damage_effects(object);
        if (object->position[0] < 2.0f || object->position[0] > 1021.0f ||
            object->position[1] < 2.0f || object->position[1] > 1021.0f ||
            object->position[2] < 2.0f || object->position[2] > 1021.0f)
            moby_reset_action_state(object);
        break;
    case 7:
        FastVecAdd(object->position, state->velocity, object->position);
        state->velocity[2] -= 0.0044f;
        state->angles[1] = FastAddRotations(state->angles[1], 0.031415932f);
        euler_rotation_basis(object->rot_rows, state->angles);
        if (object->position[0] < 2.0f || object->position[0] > 1021.0f ||
            object->position[1] < 2.0f || object->position[1] > 1021.0f ||
            object->position[2] < 2.0f || object->position[2] > 1021.0f) {
            DeleteMoby(object);
            return;
        }
        break;
    }
    fast_dec_word_timer(&state->fire_delay);
}
