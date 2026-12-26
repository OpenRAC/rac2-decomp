#include "include_asm.h"




#include "common.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
extern s32 math_random_int_below(s32);
extern float math_random_float_range(float, float);
extern char *part_spawn_spinning_fragment(void *, void *, void *, s32, float, float);

/* Drops a small falling shot from one of the boss's two attach points. */
void snivelak_drop_falling_shot_pal(Moby *owner)
{
    SnivelakVars *state = owner->pvars;
    float point[4] __attribute__((aligned(16)));
    float acceleration[4] __attribute__((aligned(16)));
    float drop_speed;
    moby_transform_joint_to_world(owner, math_random_int_below(2), point);
    qzero_nc(acceleration);
    drop_speed = math_random_float_range(5.0f, 10.0f);
    acceleration[2] = -(drop_speed * (0.020000001f));
    part_spawn_spinning_fragment(owner, point, acceleration, 1,
                      0.008f, (float)state->info.attack_damage[1]);
}

