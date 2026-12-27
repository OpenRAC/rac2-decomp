#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/collision.h"

#include "pvars/flying_boss.h"
#include "structs/moby.h"

extern u8 *part_spawn_spinning_spark_pal(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* Retail tests the first allocation again after its second and third calls;
 * preserve that behavior instead of changing the test to the newer pointer. */
/* Sprays three small spark particles upward from the object (PAL: 50 Hz timings). */
void part_spawn_three_sparks_pal(Moby *self)
{
    FlyingBossVars *state = self->pvars;
    f32 pos[4];
    f32 velocity[4];
    u8 *spark1;
    u8 *spark2;

    qcopy(pos, self->position);
    pos[2] = state->floor_height;
    math_random_planar_offset(velocity, PAL_SPEED(0.5f));
    velocity[2] = PAL_SPEED(PER_SEC(5));
    spark1 = part_spawn_spinning_spark_pal(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF202020, 0);
    if (spark1) {
        u8 *payload = spark1 + 0x20;
        *(u16 *)(spark1 + 0xA) = 8;
        spark1[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark1[10];
        spark1[3] = 0x44;
    }
    math_random_planar_offset(velocity, PAL_SPEED(0.5f));
    velocity[2] = PAL_SPEED(PER_SEC(5));
    spark2 = part_spawn_spinning_spark_pal(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF208080, 0);
    if (spark1) {
        u8 *payload = spark2 + 0x20;
        *(u16 *)(spark2 + 0xA) = 8;
        spark2[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark2[10];
        spark2[3] = 0x48;
    }
    math_random_planar_offset(velocity, PAL_SPEED(PER_SEC(20)));
    velocity[2] = PAL_SPEED(PER_SEC(5));
    spark2 = part_spawn_spinning_spark_pal(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF808080, 0);
    if (spark1) {
        u8 *payload = spark2 + 0x20;
        *(u16 *)(spark2 + 0xA) = 8;
        spark2[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark2[10];
        spark2[3] = 0x44;
    }
}
