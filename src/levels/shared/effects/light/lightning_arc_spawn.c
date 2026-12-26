#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartEmitVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} PartEmitVars;

/* func_L00_00412FF8 reads its spawn counters through $gp, and func_L00_004173B0 its
 * spawn configurations, hence -G8. */

extern int g_lightning_arc_counter __attribute__((sda));
extern int g_lightning_arc_value __attribute__((sda));
extern unsigned short g_lightning_arc_flags __attribute__((sda));
extern char g_lightning_arc_point_buffers[];
extern char g_lightning_arc_state_buffers[];
extern void euler_rotation_basis(char *dst, char *src);
extern void FastVecScale(float *dst, char *src, float scale);
extern void FastVecAdd(char *dst, char *src, float *local);
extern void wave_line_reset_effect(char *object);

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
extern void *part_spawn_spinning_particle(float, void *, void *, int, int, int, int, float, int, int, int);
extern void *part_spawn_object_relative_particle(void *, void *, void *, void *, int);
extern char g_spark_burst_particle_def_c __attribute__((sda));
extern char g_spark_burst_particle_def_a __attribute__((sda));
extern char g_spark_burst_particle_def_b __attribute__((sda));
extern char g_spark_burst_particle_def_d __attribute__((sda));

/* Creates a lightning arc object for an owner and gives it one of four reusable sets of points. */
char *lightning_arc_spawn(char *owner)
{
    Moby *moby = CreateMoby(0x1195 /* moby class 4501 */);
    char *vars;
    int counter;
    float offset[4];

    if (moby != 0) {
        moby->state = 1;
        moby->update_dist = 0xFF;
        vars = moby->pvars;
        *(unsigned short *)(vars + 0x1E) = g_lightning_arc_flags;
        *(int *)(vars + 0x18) = -1;
        euler_rotation_basis(moby->rot_rows, g_hero.motion.rot);
        counter = g_lightning_arc_counter;
        *(char **)(vars + 0) = g_lightning_arc_point_buffers + counter * 0xA0;
        *(char **)(vars + 4) = g_lightning_arc_state_buffers + counter * 0x140;
        if ((unsigned int)counter >= 4)
            g_lightning_arc_counter = 0;
        g_lightning_arc_counter = (g_lightning_arc_counter + 1) % 4;
        *(int *)(vars + 0x24) = g_lightning_arc_value;
        *(char **)(vars + 0x20) = owner;
        FastVecScale(offset, g_hero.moby->rot_rows[2], 0.75f);
        FastVecAdd(moby->position, ((char *)&g_hero + 0x90) - 0x10, offset);
        wave_line_reset_effect(moby);
    }
    return moby;
}

/* Emits three effect particles at the object, then four spawns along its velocity at rising heights. */
void part_emit_spark_burst_at_moby(Moby *moby)
{
    Vec up, velocity, pos, pos2, pos3, pos4;
    PartEmitVars *vars = moby->pvars;
    int i;
    float angle, random, life, speed, spread, frame;

    gravity_get_up_direction(moby->position, &up, 1);
    if (vars->unk_04 != 0)
        return;
    frame = 0.016666668f;
    for (i = 0; i < 3; i++) {
        angle = math_random_float_range(-0.9599311948f, -1.3962635994f);
        random = math_random_angle();
        speed = math_random_float_range(0.0f, 0.5f);
        spread = 0.3f;
        frame = 0.016666668f;
        speed *= frame;
        vec_build_spherical_offset(&velocity, speed, random, angle);
        life = math_random_float_range(0.65f, 0.85f) * 210000.0f;
        pos.f[0] = moby->position[0] + math_random_signed_float_range(0.0f, spread);
        pos.f[1] = moby->position[1] + math_random_signed_float_range(0.0f, spread);
        pos.f[2] = moby->position[2] + math_random_signed_float_range(0.0f, spread);
        part_spawn_spinning_particle(life, &pos, &velocity, 0x4F808080, 0x08101010, math_random_int_range(35, 50), 1, 0.5f, 1, -1, 1);
    }
    gravity_get_up_direction(moby->position, &velocity, 1);
    vec_scale_to_length(&velocity, &velocity, 0.2f);
    qcopy_nc(&pos, moby->position);
    pos.f[2] += math_random_float_range(0.1f, 0.4f);
    part_spawn_object_relative_particle(moby, &pos, &velocity, &g_spark_burst_particle_def_c, math_random_int_below(2));
    qcopy_nc(&pos2, moby->position);
    pos2.f[2] += math_random_float_range(0.9f, 1.2f);
    part_spawn_object_relative_particle(moby, &pos2, &velocity, &g_spark_burst_particle_def_a, math_random_int_below(2));
    qcopy_nc(&pos3, moby->position);
    pos3.f[2] += math_random_float_range(0.8f, 1.5f);
    part_spawn_object_relative_particle(moby, &pos3, &velocity, &g_spark_burst_particle_def_b, math_random_int_below(2));
    qcopy_nc(&pos4, moby->position);
    part_spawn_object_relative_particle(moby, &pos4, &velocity, &g_spark_burst_particle_def_d, math_random_int_below(2));
}
