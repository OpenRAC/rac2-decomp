#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vector;
extern float math_random_float_range(float, float);
extern void FastVecScale(void *, void *, float);
extern void part_spawn_spark_effect(Vector *, void *, float);
extern unsigned char *part_spawn_bubble(Vector *, Vector *, float, float);

/* Joint branches and velocity copy follow RAC1 emit_hero_randomized_motion_effects
 * in overlays/shared/hero_idle_and_animation.c (OpenRAC/rac1-decomp, GPL-3.0). */
/* Emit particles either around the player or alternately from selected joints. */
void EmitHeroRandomizedMotionEffects(int count, int sourceMode, int sparks) {
    Vector position;
    Vector velocity;
    Hero *player;
    Vector *inheritedVelocity;
    int index;
    float size;
    for (index = 0; index < count; ++index) {
        player = &g_hero;
        inheritedVelocity = (Vector *)player->motion.displacement;
        if (sourceMode == 0) {
            position.f[0] = player->motion.pos[0] + math_random_float_range(-0.1f, 0.1f);
            position.f[1] = player->motion.pos[1] + math_random_float_range(-0.1f, 0.1f);
            position.f[2] = player->motion.pos[2] + math_random_float_range(-0.5f, 0.1f);
        } else if (sourceMode == 1) {
            if (!(index & 1))
                moby_transform_joint_to_world(player->moby, 0, (char *)&position);
            else
                moby_transform_joint_to_world(player->moby, 14, (char *)&position);
        } else if (sourceMode == 2) {
            if (!(index & 1))
                moby_transform_joint_to_world(player->moby, 23, (char *)&position);
            else
                moby_transform_joint_to_world(player->moby, 22, (char *)&position);
        }
        qcopy(&velocity, inheritedVelocity);
        if (player->state.current == HERO_STATE_SWIM_IDLE) FastVecScale(&velocity, &velocity, 1.15f);
        else FastVecScale(&velocity, &velocity, 0.7f);
        velocity.f[0] += math_random_float_range(-0.0066666672937572f, 0.0066666672937572f);
        velocity.f[1] += math_random_float_range(-0.0066666672937572f, 0.0066666672937572f);
        velocity.f[2] += math_random_float_range(-0.01666666753590107f, 0.0f);
        if (sparks) {
            unsigned char *matrix = player->moby->rot_rows;
            size = math_random_float_range(0.7f, 1.1f);
            part_spawn_spark_effect(&position, matrix, player->motion.full_speed * size);
        } else {
            size = math_random_float_range(4200.0f, 7350.0f);
            part_spawn_bubble(&position, &velocity, size, -1.0f);
        }
    }
}
