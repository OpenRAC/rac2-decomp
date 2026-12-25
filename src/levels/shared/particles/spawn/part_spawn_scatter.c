#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/camera_view.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

extern CameraPosition g_hero_l22_state_block; /* the camera, not the hero (assumed) */
/* How long the puff lives, in frames. */
extern int g_scatter_particle_value_min __attribute__((sda));
extern int g_scatter_particle_value_max __attribute__((sda));
/* KEPT: the floats come first; they go to registers of their own. */
extern Particle *SpawnSpinningSparkParticle(float jitter, float min_growth, float max_growth, float size,
                                            void *position, int spin_speed, void *velocity, int color,
                                            int position_w);

/* Spawns a dark puff near a moby, or near one of its joints when joint is not -1. It flies towards the side of the
   camera, up to 90 degrees off. */
void part_spawn_scatter(Moby *moby, int joint, int position, float radius)
{
    float center[4], place[4], velocity[4];
    float heading, speed, pitch, yaw;
    Particle *particle;
    FadingPuff *puff;

    if (joint != -1) {
        moby_transform_joint_to_world(moby, joint, center);
    } else {
        if (position != 0) {
            /* BUG: this copies from the parameter itself, not from the position it points to (assumed). */
            qcopy(center, &position);
        } else {
            qcopy(center, moby->position);
        }
    }
    heading = mat_fast_helper_a(g_hero_l22_state_block.position[0] - moby->position[0],
                                g_hero_l22_state_block.position[1] - moby->position[1]);
    place[0] = center[0] + math_random_signed_float_range(0, radius);
    place[1] = center[1] + math_random_signed_float_range(0, radius);
    place[2] = center[2] + math_random_signed_float_range(0, radius);
    speed = math_random_float_range(radius * (1.0f / 60.0f), radius * 2 * (1.0f / 60.0f));
    pitch = math_random_signed_float_range(0, 1.3962636f /* 80 degrees */);
    yaw = FastAddRotations(heading, math_random_signed_float_range(0, 1.5707965f /* 90 degrees */));
    vec_build_spherical_offset(velocity, speed, yaw, pitch);
    particle = SpawnSpinningSparkParticle(0, 1.0f, 1.01f, radius * PARTICLE_SIZE_ONE, place, -1, velocity, 0x101010, 0);
    if (particle != 0) {
        particle->blend = PARTICLE_BLENDS;
        particle->timer = math_random_int_range(g_scatter_particle_value_min, g_scatter_particle_value_max);
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 6);
        puff = (FadingPuff *)particle->data;
        puff->fade_in_time = IntToFloat(math_random_int_range(1, 10));
        puff->state = PUFF_FADES_IN_TO_MAX;
        puff->max_alpha = 127;
        puff->max_timer = particle->timer;
    }
}
