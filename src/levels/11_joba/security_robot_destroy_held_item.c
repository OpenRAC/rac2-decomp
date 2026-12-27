#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/security_robot.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/moby.h"


extern Vec4 g_zero_vector_l11 __attribute__((sda));

/* Removes the item the robot is holding, with a small burst of effect if the robot is visible. */
void security_robot_destroy_held_item(Moby *self, VecQuad *pos) {
    SecurityRobotVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(VecQuad *)copy = *pos;
    if (self->in_view != 0) {
        vec_random_direction(vec, PER_SEC(6), PER_SEC(10));
        FastVecAdd(vec, vec, &g_zero_vector_l11);
        part_spawn_flying_fragment(self, 0x9D8, state->child->position, state->child->rot,
                    0, 0, vec, &g_zero_vector_l11, &g_zero_vector_l11, PER_SEC_SQ(10));
    }
    DeleteMoby(state->child);
    state->child = 0;
}
