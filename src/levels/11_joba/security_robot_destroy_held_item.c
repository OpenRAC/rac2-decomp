#include "common.h"
#include "structs/moby.h"
#include "pvars/security_robot.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/moby.h"


extern char g_identity_l11_matrix[] __attribute__((sda));

/* Removes the item the robot is holding, with a small burst of effect if the robot is visible. */
void security_robot_destroy_held_item(Moby *self, VecQuad *pos) {
    SecurityRobotVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(VecQuad *)copy = *pos;
    if (self->in_view != 0) {
        vec_random_direction((char *)vec, 0.10000000894069672f, 0.16666667163372040f);
        FastVecAdd(vec, vec, g_identity_l11_matrix);
        part_spawn_flying_fragment(self, 0x9D8, (char *)state->child + 0x10, (char *)state->child + 0xF0,
                    0, 0, vec, g_identity_l11_matrix, g_identity_l11_matrix, 0.0027777778450399637f);
    }
    DeleteMoby((char *)state->child);
    *(char **)&state->child = 0;
}
