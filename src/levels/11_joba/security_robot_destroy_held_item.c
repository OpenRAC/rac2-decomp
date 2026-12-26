#include "common.h"
#include "structs/moby.h"
#include "pvars/security_robot.h"

typedef int TI128 __attribute__((mode(TI)));

extern void func_31EA58(char *, float, float);
extern void func_002F1F70(void *, void *, void *);
extern void func_0032B468(char *, int, char *, char *, int, int, float *, void *, void *, float);
extern void func_003144D8(char *);
extern char g_identity_l11_matrix[] __attribute__((sda));

/* Removes the item the robot is holding, with a small burst of effect if the robot is visible. */
void security_robot_destroy_held_item(Moby *self, TI128 *pos) {
    SecurityRobotVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(TI128 *)copy = *pos;
    if (self->in_view != 0) {
        func_31EA58((char *)vec, 0.10000000894069672f, 0.16666667163372040f);
        func_002F1F70(vec, vec, g_identity_l11_matrix);
        func_0032B468(self, 0x9D8, (char *)state->child + 0x10, (char *)state->child + 0xF0,
                    0, 0, vec, g_identity_l11_matrix, g_identity_l11_matrix, 0.0027777778450399637f);
    }
    func_003144D8((char *)state->child);
    *(char * *)&state->child = 0;
}
