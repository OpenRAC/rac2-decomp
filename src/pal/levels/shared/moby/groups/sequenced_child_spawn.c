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
extern void *projectile_spawn_targeted_pal(int a, void *b, int c, char *d, float e, float f, float g, float h);
extern float g_sequenced_child_offset_table[4][4] __attribute__((sda));
extern int g_sequenced_child_flag __attribute__((nosda));

/* Spawns the next piece of a timed sequence at a spot picked from a table, then counts the sequence down. Ends the sequence when nothing more can be spawned. (PAL: 50 Hz timings) */
void sequenced_child_spawn_pal(Moby *self)
{
    MegarocketCannonVars *vars = self->pvars;
    float offset[4];
    float position[4];
    float sign;
    int index;
    Moby *child;

    if (get_ammo(-1) == 0) {
        vars->count_minus_one_28 = -1;
        return;
    }
    index = vars->count_minus_one_28;
    sign = (float)(index & 1);
    if (sign == 0.0f)
        sign = -1.0f;
    vars->count_minus_one_28 = index - 1;
    matrix_mul_vec3(offset, g_sequenced_child_offset_table[index], self->rot_rows[0]);
    FastVecAdd(position, self->position, offset);
    if (vars->count_minus_one_28 == -1) {
        if (vars->slot != 0) {
            offset[2] = 0.0f;
            offset[0] = 0.0f;
        }
    }
    child = (Moby *)projectile_spawn_targeted_pal((int)self, position, vars->slot, (char *)offset, vars->turn_rate, 4.0f, 8.0f, 0.5f);
    if (child != 0) {
        Sub *child_vars;
        weapon_spend_ammo(-1, 1);
        g_sequenced_child_flag = 1;
        child->parent = self;
        child_vars = child->pvars;
        {
            float spin_speed = child_vars->f20, z = 0.0f;

            if (z < spin_speed && sign < z)
                child_vars->f20 = -spin_speed;
            else if (spin_speed < z && z < sign)
                child_vars->f20 = -child_vars->f20;
        }
    }
}
