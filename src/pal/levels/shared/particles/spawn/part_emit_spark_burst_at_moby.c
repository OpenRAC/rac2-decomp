#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartEmitVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} PartEmitVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern void gravity_get_up_direction(void *, void *, int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_random_angle(void);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern void vec_build_spherical_offset(void *, float, float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void *part_spawn_spinning_particle_pal(float, void *, void *, int, int, int, int, float, int, int, int);
extern void *part_spawn_object_relative_particle(void *, void *, void *, void *, int);
extern char g_spark_burst_particle_def_c __attribute__((sda));
extern char g_spark_burst_particle_def_a __attribute__((sda));
extern char g_spark_burst_particle_def_b __attribute__((sda));
extern char g_spark_burst_particle_def_d __attribute__((sda));

/* Emits three effect particles at the object, then four spawns along its velocity at rising heights. */
void part_emit_spark_burst_at_moby_pal(Moby *object)
{
    Vec up, velocity, pos, pos2, pos3, pos4;
    PartEmitVars *state = object->pvars;
    int i;
    float angle, random, life, speed, spread, frame;

    gravity_get_up_direction(object->position, &up, 1);
    if (state->unk_04 != 0)
        return;
    frame = 0.020000001f;
    for (i = 0; i < 3; i++) {
        angle = math_random_float_range(-0.9599311948f, -1.3962635994f);
        random = math_random_angle();
        speed = math_random_float_range(0.0f, 0.5f);
        spread = 0.3f;
        frame = 0.020000001f;
        speed *= frame;
        vec_build_spherical_offset(&velocity, speed, random, angle);
        life = math_random_float_range(0.65f, 0.85f) * 210000.0f;
        pos.f[0] = object->position[0] + math_random_signed_float_range(0.0f, spread);
        pos.f[1] = object->position[1] + math_random_signed_float_range(0.0f, spread);
        pos.f[2] = object->position[2] + math_random_signed_float_range(0.0f, spread);
        part_spawn_spinning_particle_pal(life, &pos, &velocity, 0x4F808080, 0x08101010, math_random_int_range(29, 42), 1, 0.5f, 1, -1, 1);
    }
    gravity_get_up_direction(object->position, &velocity, 1);
    vec_scale_to_length(&velocity, &velocity, 0.2f);
    qcopy_nc(&pos, object->position);
    pos.f[2] += math_random_float_range(0.1f, 0.4f);
    part_spawn_object_relative_particle(object, &pos, &velocity, &g_spark_burst_particle_def_c, math_random_int_below(2));
    qcopy_nc(&pos2, object->position);
    pos2.f[2] += math_random_float_range(0.9f, 1.2f);
    part_spawn_object_relative_particle(object, &pos2, &velocity, &g_spark_burst_particle_def_a, math_random_int_below(2));
    qcopy_nc(&pos3, object->position);
    pos3.f[2] += math_random_float_range(0.8f, 1.5f);
    part_spawn_object_relative_particle(object, &pos3, &velocity, &g_spark_burst_particle_def_b, math_random_int_below(2));
    qcopy_nc(&pos4, object->position);
    part_spawn_object_relative_particle(object, &pos4, &velocity, &g_spark_burst_particle_def_d, math_random_int_below(2));
}
