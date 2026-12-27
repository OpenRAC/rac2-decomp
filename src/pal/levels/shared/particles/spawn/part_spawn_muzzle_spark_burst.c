#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/moby.h"
#include "structs/throw_target.h"
#include "structs/particle.h"
#include "pal_frames.h"

extern char *SpawnSpinningSparkParticle_pal(float, float, float, float, char *, int, char *,
                     unsigned int, int);
extern char g_muzzle_spark_burst_template[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
} PartSpawnMuzzleSparkBurstExtra;

/* Twenty rounds that spawn a particle at the second argument: each round draws a radius
   (70000..150000) and a byte (10..127), builds a three-float direction on the stack and
   fills the new record's short and byte fields; the level's own data address is then
   handed to the vector routine with the third argument and a scale of 1.5, and to the
   level-object starter with the second argument. */
void part_spawn_muzzle_spark_burst_pal(void *shooter, void *position, void *direction)
{
    char velocity[16];
    float radius;
    int i;
    unsigned int shade;
    unsigned int shadeMid;
    unsigned int shadeHigh;
    Particle *particle;

    for (i = 19; i >= 0; i--) {
        math_random_int_below(2);
        math_random_int_below(2);
        radius = math_random_float_range(70000.0f, 150000.0f);
        shade = math_random_int_range(10, 127);
        shadeMid = (shade << 8) | 0x7f000000;
        shadeHigh = (shade << 16) | shadeMid;
        shade = shadeHigh | shade;
        vec_random_direction(velocity, PAL_SPEED(0.000016666669f),
                0.008f);
        particle = SpawnSpinningSparkParticle_pal(0.3f, 1.0f, 1.01f, radius, position, 0, velocity, shade, 1);
        if (particle != 0) {
            PartSpawnMuzzleSparkBurstExtra *extra = particle->data;

            particle->timer = PAL_FRAMES(120);
            extra->unk_04 = 2;
            extra->unk_0A = 127;
            extra->unk_0B = *(unsigned char *)(&particle->timer);
        }
    }
    vec_scale_to_length(g_muzzle_spark_burst_template, direction, 1.5f);
    moby_spawn_template_effect(g_muzzle_spark_burst_template, position, 0, 0);
}

extern void part_draw_spinning_billboard_pair_pal(float scale, ThrowTarget *target,
                                    float *vector, int mode);

void moby_draw_attached_effect_pal(Moby *owner)
{
    ThrowTarget *target = owner->pvars;
    if (target->will_hit) {
        part_draw_spinning_billboard_pair_pal(1.0f, target, target->normal, 0);
    }
}
