#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/particles.h"
#include "game/audio.h"


/* The spawn bounds: minimum vector at +0x00, maximum vector at +0x10. An incomplete `sda` array
   gives retail's mix: element 0 is a one-instruction load (GP in a call's delay slot, absolute
   elsewhere), while every other element is a `sym+offset` address, which cc1 counts as two
   instructions, keeps out of delay slots and the assembler expands absolute. */
extern float g_debris_velocity_range[] __attribute__((sda));
/* The offset vector, addressed through $gp. */
extern float g_debris_velocity_matrix[] SDATA(D_L07_001B0C20);
/* Two {minimum, maximum} pairs for the child's two random parameters; retail reads +0x08 $gp
   relative and the others absolute. */
extern float g_debris_child_param_range[] __attribute__((sda));
extern float g_debris_child_param_range_gp[] SDATA(D_L07_001B0C30);

/* A four-state burst: state 1 passes the rotated, offset position to part_spawn_blast_effect_moby, state 2
   spawns nine children that run this function in state 3, where each counts down a random
   lifetime. */
/* Per-frame update for moby class 3387: a burst effect that spawns nine short-lived pieces and
   then goes away. */
void burst_debris_update(Moby *moby)
{
    float velocity[4] __attribute__((aligned(16)));
    int i;
    float child_param_a, child_param_b;
    Moby *child;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (flag_is_third_pending_set(moby)) {
            matrix_mul_vec3(velocity, g_debris_velocity_matrix, moby->rot_rows);
            FastVecAdd(velocity, velocity, moby->position);
            part_spawn_blast_effect_moby(moby, velocity, moby->rot_rows[1], 0.0f);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby))
            PlayMobySound(0, 0, moby);
        for (i = 0; i < 9; i++) {
            velocity[0] = math_random_float_range(g_debris_velocity_range[0], g_debris_velocity_range[4]) * PER_SEC(1);
            velocity[1] = math_random_float_range(g_debris_velocity_range[1], g_debris_velocity_range[5]) * PER_SEC(1);
            velocity[2] = math_random_float_range(g_debris_velocity_range[2], g_debris_velocity_range[6]) * PER_SEC(1);
            matrix_mul_vec3(velocity, velocity, moby->rot_rows);
            child_param_a = math_random_signed_float_range(g_debris_child_param_range[0], g_debris_child_param_range[1]);
            child_param_b = math_random_float_range(g_debris_child_param_range_gp[2], g_debris_child_param_range[3]);
            child = cam_moby_create(moby, 2, moby->oclass, i, moby->position, moby->rot, velocity, 255, child_param_a, child_param_b);
            if (child) {
                *(void (**)(char *))&child->update = burst_debris_update;
                child->flags |= 0x2000;
                moby_set_state(child, 3, -1);
            }
        }
        DeleteMoby(moby);
        break;
    case 3:
        if (flag_set_first_pending(moby))
            moby->state_time = math_random_int_range(0, 60);
        cam_moby_update(moby);
        if (moby->state_time == 0 || --moby->state_time == 0) {
            if (moby->alpha >= 4)
                moby->alpha -= 4;
            else
                DeleteMoby(moby);
        }
        break;
    }
}
