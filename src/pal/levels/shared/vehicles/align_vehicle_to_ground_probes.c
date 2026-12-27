/* align_vehicle_to_ground_probes_pal, the PAL copy of AlignVehicleToGroundProbes: the same C. */
#include "common.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/collision.h"
#include "globals/ref_l000040166800.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AlignVehicleToGroundProbes2Vars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 unk_60;
} AlignVehicleToGroundProbes2Vars;

/* align_vehicle_to_ground_probes_pal needs -g (the division keeps its line label, retail's nop
   pair) on top of the -G8 small data, so it has a unit of its own. */

extern RefL000040166800 g_ground_probe_order_2;

extern float g_spider_ground_probe_offsets[8][4];
extern float g_spider_ground_probe_points[8][4];
extern float g_vehicle_gravity_direction_l00[4] __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern int g_global_object_flag;
extern float g_ridden_vehicle_probe_lift_l00 __attribute__((sda));
extern float g_spider_bot_angle_scale __attribute__((sda));
extern float g_spider_bot_ground_lerp_rate __attribute__((sda));

/* Casts the eight ground probes in a fixed order. A hit on a surface that
   weapon_get_group accepts sets states 9/10 instead; otherwise the hit point
   (g_coll_hit_position_l00) is kept when its normal (g_coll_hit_normal_l00) passes the slope test
   or g_global_object_flag is set. Then turns the orientation matrix (+0xC0) so its
   third row (+0xE0) follows the mean normal of the kept points and eases
   the position (+0x10) toward their centre along g_vehicle_gravity_direction_l00. Without any
   hit it sets state 4 and a velocity along the first row. */
void align_vehicle_to_ground_probes_pal(Moby *object)
{
    float (*probes)[4] = g_spider_ground_probe_offsets;
    float edges[8][4];
    float offset[4], center[4], normal[4];
    AlignVehicleToGroundProbes2Vars *state = object->pvars;
    RefL000040166800 order = g_ground_probe_order_2;
    float scratch_a[4], scratch_b[4], scratch_c[4], axis[4], matrix[12];
    float target[4];
    int count, hit, i;
    float (*points)[4];
    float (*out)[4];
    float inv, angle;
    Moby *vehicle = object;

    vec_clear_128(center);
    hit = 0;
    vec_clear_128(normal);
    vec_scale_to_length(offset, g_vehicle_gravity_direction_l00, g_ridden_vehicle_probe_lift_l00 + g_ridden_vehicle_probe_lift_l00);
    points = g_spider_ground_probe_points;
    out = points;
    count = 0;
    for (i = 0; i < 8; i++) {
        float *probe = probes[order.index[i]];
        FastVecAdd(scratch_a, probe, offset);
        if (CollLine(probe, scratch_a, 18, object, 0)) {
            hit = 1;
            if (weapon_get_group(GetCollHitMaterial())) {
                object->state = 9;
                state->unk_60 = 8;
                continue;
            }
            FastVecScale(scratch_b, g_collision_hit_l00.normal.f, 0.0009765625f);
            vec_scale_to_length(scratch_b, scratch_b, 1.0f);
            vec_scale_to_length(scratch_c, g_vehicle_gravity_direction_l00, -1.0f);
            if (subtract_integer_with_clamp(FastVecDot(scratch_b, scratch_c) > 0.5f) || g_global_object_flag) {
                qcopy(out, g_collision_hit_l00.point.f);
                ++out;
                FastVecAdd(center, center, g_collision_hit_l00.point.f);
                ++count;
            }
        }
    }

    /* The settling step reads its inputs through local copies. GCSE copy
       propagation goes one copy deep per pass, so PRE still sees moby's
       offsets based on vehicle, and the copies set the size of PRE's hash
       table; together they give the order of the registers PRE creates, which
       is the order of the six spill slots at 0x158..0x16C. */
    {
        Moby *moby = vehicle;
        char *vars = state;
        float (*hits)[4] = points;
        int grounded = hit;

        if (count) {
            inv = 1.0f / IntToFloat(count);
            for (i = 0; i < count; ++i) {
                FastVecSub(scratch_a, hits[i], moby->position);
                FastVecSub(scratch_b, hits[i + 1 == count ? 0 : i + 1], moby->position);
                vec_scale_to_length(scratch_a, scratch_a, 1.0f);
                vec_scale_to_length(scratch_b, scratch_b, 1.0f);
                FastVecCross(edges[i], scratch_b, scratch_a);
                vec_scale_to_length(edges[i], edges[i], 1.0f);
                FastVecAdd(normal, normal, edges[i]);
            }
            FastVecScale(normal, normal, inv);
            vec_scale_to_length(scratch_a, normal, 1.0f);
            vec_scale_to_length(scratch_c, moby->rot_rows[2], 1.0f);
            vec_scale_to_length(scratch_b, scratch_a, 1.0f);
            FastVecCross(axis, scratch_c, scratch_b);
            angle = FastVecDot(scratch_c, scratch_b) * (g_spider_bot_angle_scale * 0.5f);
            FastVecScale(scratch_b, axis, FastSin(angle));
            scratch_b[3] = FastCos(angle);
            quaternion_to_rotation_basis(scratch_b, matrix);
            multiply_matrix3x3(moby->rot_rows, matrix, moby->rot_rows);
            FastVecScale(center, center, inv);
            FastVecSub(target, center, moby->position);
            FastVecScale(target, g_vehicle_gravity_direction_l00, FastVecDot(target, g_vehicle_gravity_direction_l00));
            FastVecAdd(target, target, moby->position);
            lerp_vector(moby->position, moby->position, target, g_spider_bot_ground_lerp_rate);
        }
        vec_scale_to_length(scratch_a, moby->rot_rows[2], 0.15f);
        FastVecAdd(scratch_a, moby->position, scratch_a);
        if (!grounded) {
            moby->state = 4;
            vec_scale_to_length(vars, moby->rot_rows, *(float *)(vars + 0x58));
        }
    }
}
