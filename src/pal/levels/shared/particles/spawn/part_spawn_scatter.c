#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "structs/camera.h"
/* part_spawn_scatter_pal, the PAL copy of part_spawn_scatter: the same C, where rename SpawnSpinningSparkParticle becomes part_spawn_spinning_spark_pal; scale (math_random_int_range(1, 10)); scale two arguments; rewrap math_random_int_range(PAL_FRAMES(g_scatter_particle_value_min),D; rewrap 0x44; rewrap (particle != 0). */
#include "structs/moby.h"

extern CameraSystem g_camera_l22;
extern int g_scatter_particle_value_min __attribute__((sda));
extern int g_scatter_particle_value_max __attribute__((sda));
extern unsigned char *part_spawn_spinning_spark_pal(float, float, float, float,
                                    void *, int, void *, int, int);

/* Spawns one randomly placed and aimed scatter particle around a moby or a joint of it. (PAL: 50 Hz timings) */
void part_spawn_scatter_pal(Moby *moby, int joint, int position_arg, float radius) {
    float center[4], place[4], velocity[4];
    float heading, speed, pitch, yaw;
    Particle *particle;
    unsigned char *data;

    if (joint != -1) {
        moby_transform_joint_to_world(moby, joint, center);
    } else {
        if (position_arg != 0)
            qcopy(center, &position_arg);
        else
            qcopy(center, moby->position);
    }
    heading = fast_arc_tan(g_camera_l22.pos[0] - moby->position[0],
                                g_camera_l22.pos[1] - moby->position[1]);
    place[0] = center[0] + math_random_signed_float_range(0, radius);
    place[1] = center[1] + math_random_signed_float_range(0, radius);
    place[2] = center[2] + math_random_signed_float_range(0, radius);
    speed = math_random_float_range(radius * 0.020000001f, radius * 2 * 0.020000001f);
    pitch = math_random_signed_float_range(0, DEG(80));
    yaw = FastAddRotations(heading, math_random_signed_float_range(0, DEG(90)));
    vec_build_spherical_offset(velocity, speed, yaw, pitch);
    particle = part_spawn_spinning_spark_pal(0, 1.0f, 1.01f, radius * 210000.0f,
                             place, -1, velocity, 0x101010, 0);
    if (PAL_FRAMES(particle != 0)) {
        particle->blend = PARTICLE_BLENDS;
        particle->timer = PAL_FRAMES(math_random_int_range(g_scatter_particle_value_min,g_scatter_particle_value_max));
        particle->draw_range = FloatToInt(4.0f) + 0x60;
        data = particle->data;
        *(float *)(data + 0x1C) = IntToFloat(((int)((math_random_int_range(1, 10))) * 5 + 2) / 6);
        *(int *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = (*(unsigned char *)((char *)particle + 0xA));
    }
}
