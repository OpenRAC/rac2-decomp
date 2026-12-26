#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/hero.h"
#include "pvars/megarocket_cannon.h"

typedef struct {
    int count0;
    int pad4;
    float f8;
    char padC[0x28 - 0xC];
    int n;
} Node;

typedef struct {
    char pad0[0x20];
    float f20;
} Sub;


extern void *projectile_spawn_targeted(int a, void *b, int c, char *d, float e, float f, float g, float h);
extern float g_sequenced_child_offset_table[4][4] __attribute__((sda));
extern int g_sequenced_child_flag __attribute__((nosda));

/* Spawns the next piece of a timed sequence at a spot picked from a table, then counts the sequence down. Ends the sequence when nothing more can be spawned. */
void sequenced_child_spawn(Moby *self)
{
    MegarocketCannonVars *vars = self->pvars;
    float offset[4];
    float spawnPos[4];
    float spinSign;
    int step;
    Moby *child;

    if (get_ammo(-1) == 0) {
        vars->count_minus_one_28 = -1;
        return;
    }
    step = vars->count_minus_one_28;
    spinSign = (float)(step & 1);
    if (spinSign == 0.0f)
        spinSign = -1.0f;
    vars->count_minus_one_28 = step - 1;
    matrix_mul_vec3(offset, g_sequenced_child_offset_table[step], self->rot_rows[0]);
    FastVecAdd(spawnPos, self->position, offset);
    if (vars->count_minus_one_28 == -1) {
        if (vars->slot != 0) {
            offset[2] = 0.0f;
            offset[0] = 0.0f;
        }
    }
    child = (Moby *)projectile_spawn_targeted((int)self, spawnPos, vars->slot, (char *)offset, vars->turn_rate, 4.0f, 8.0f, 0.5f);
    if (child != 0) {
        Sub *childVars;
        weapon_spend_ammo(-1, 1);
        g_sequenced_child_flag = 1;
        child->parent = self;
        childVars = child->pvars;
        {
            float spin = childVars->f20, zero = 0.0f;

            if (zero < spin && spinSign < zero)
                childVars->f20 = -spin;
            else if (spin < zero && zero < spinSign)
                childVars->f20 = -childVars->f20;
        }
    }
}
