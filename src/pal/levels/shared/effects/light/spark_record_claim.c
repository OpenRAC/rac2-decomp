#include "common.h"
#include "structs/lightning_bolt.h"
#include "vector_math.h"

#include "pvars/spark_records.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern char g_spark_l00_records[];

/* Claims the first free record of the twenty-four 0xB0-byte records at g_spark_l00_records for the
   owner, starts it at the owner (or at an offset from the owner's parent) and fills it with
   eighteen drawn values. */
void spark_record_claim_pal(Moby *owner, char *vel, int life)
{
    char *base = g_spark_l00_records;
    SparkRecordsVars *info = owner->pvars;
    char *origin = owner->position;
    LightningBolt *slot;
    Vec4 pos, offset;
    int i;

    for (i = 0; i < 24; i++) {
        slot = base + i * 0xB0;
        if (((int)slot->owner) != 0)
            continue;
        slot->owner = owner;
        if (info->is_started == 0) {
            *(VecQuad *)slot->start = *(VecQuad *)origin;
        } else {
            offset.q = 0;
            offset.f[0] = -0.15f;
            offset.f[1] = -0.8f;
            offset.f[3] = 1.0f;
            matrix_mul_vec3(&pos, &offset, ((char *)info->parent_moby) + 0xC0);
            FastVecAdd(&pos, &pos, ((char *)info->parent_moby) + 0x10);
            *(VecQuad *)slot->start = (VecQuad)pos.q;
        }
        *(VecQuad *)slot->target = *(VecQuad *)vel;
        slot->start[0] += math_random_float_range(-0.1f, 0.1f);
        slot->start[1] += math_random_float_range(-0.1f, 0.1f);
        slot->start[2] += math_random_float_range(-0.1f, 0.1f);
        slot->start_angles[0] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->start_angles[1] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->start_angles[2] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->tip_angles[0] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->tip_angles[1] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->tip_angles[2] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->start_turns[0] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_turns[1] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_turns[2] = math_random_signed_float_range(0.001f, 0.005f);
        slot->tip_turns[0] = math_random_signed_float_range(0.001f, 0.005f);
        slot->tip_turns[1] = math_random_signed_float_range(0.001f, 0.005f);
        slot->tip_turns[2] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_radii[0] = math_random_float_range(3.25f, 4.75f);
        slot->start_radii[1] = math_random_float_range(3.25f, 4.75f);
        slot->start_radii[2] = math_random_float_range(3.25f, 4.75f);
        slot->tip_radii[0] = math_random_float_range(3.25f, 4.75f);
        slot->tip_radii[1] = math_random_float_range(3.25f, 4.75f);
        slot->tip_radii[2] = math_random_float_range(3.25f, 4.75f);
        vec_clear_128(slot);
        vec_clear_128(slot->tip_bend);
        slot->hold_timer = 17;
        slot->has_arrived = 0;
        slot->travel_timer = life;
        slot->travel_time = life;
        break;
    }
}
