#include "names.h"
/* Nonmatching: 332/328 bytes.
 * Profile: -O2 -G8 -ffunction-sections.
 * Placement checks: US: 0/1; US2: 0/1; PAL: 0/1.
 * 332/328 bytes. The complete prefix and count-up copy loop agree until an additional NOP at +0x10c shifts the back edge and epilogue. The reviewed qcopy emits two words but is counted as one instruction by post-DBR loop padding (MATCHING-BLOCKERS section30). The subtraction scratch now reserves the full16 bytes written by the callee.
 * Reopen with an independently qualified loop-padding/compiler profile or meaningful loop source change. Indexed helpers and the grouped TI/barrier profile retain this extra NOP; no dummy padding is added.
 */
#include "common.h"
#include "pvars/orbiting_shard.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void moby_init_child_from_parent(void *, void *);
extern void FastVecSub(float *, void *, void *);
extern float vec_length_xy(float *);
extern float fast_arc_tan(float, float);
extern float math_random_float_range(float, float);
extern float g_yeedil_shot_base_timer __attribute__((sda));


/* Spawns a projectile next to its owner and points it at the hero. It also sets the speed, the delay before it moves, its lifetime and its damage. */
char *yeedil_enemy_spawn_shot(Moby *owner, char *spawn_pos, int lifetime, int side, int counter_ptr, float damage) {
    Moby *obj = (char *)CreateMoby(0x119D /* moby class 4509 */);
    OrbitingShardVars *state;
    float v[4] __attribute__((aligned(16)));
    float random_value;
    float timer;
    int i;

    if (obj != 0) {
        moby_init_child_from_parent(obj, owner);
        qcopy(obj->position, spawn_pos);
        FastVecSub(v, (void *)obj->position, owner->position);
        state = obj->pvars;
        state->radius = vec_length_xy(v);
        state->start_angle = fast_arc_tan(v[0], v[1]);
        state->base_height = owner->position[2];
        random_value = math_random_float_range(1.0f, 4.0f);
        state->goal_height = state->base_height + random_value;
        random_value = math_random_float_range(0.0f, 1.0f);
        timer = g_yeedil_shot_base_timer + random_value;
        state->lifetime = lifetime;
        state->side = side;
        state->counter = counter_ptr;
        state->damage = damage;
        state->timer = timer;
        for (i = 0; i < 3; i++) {
            qcopy((char *)state + 0x10 + i * 0x10, spawn_pos);
        }
    }
    return obj;
}
