#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/collision.h"
#include "structs/collision.h"

/* What return_zero_l00 returns for a moby. */

/* What moby_get_target_info returns for a moby. */

/* In level 04 these resolve to GetFirstMobyInGroup (GetFirstMobyInGroup), update_moby_animation_state,
   return_zero_l00, moby_copy_hero_light, refresh_moby_spatial_bounds, moby_get_target_info and STUB_printf. */

/* The probe CollLine and coll_process_hit test with. */

/* The radius comes first: the EE ABI keeps the order within each register bank. */
extern int coll_process_hit(float, void *, int, void *, void *);
extern void part_spawn_burst_l04_pal(void *, void *, int, int);
extern CollisionHit g_collision_hit_l04;

extern unsigned char *g_nearby_mobys_l04[];

/* The impact record QueueMobyImpact queues: the layout of Rac2Impact32 in engine.h,
   rounded up to whole quadwords as its stack slot is. */
typedef struct {
    float vector[4];
    void *source;
    int flags;
    unsigned char unk18, unk19;
    unsigned short objectClass;
    float strength;
    int unk20;
    int unk24;
    int pad[2];
} ImpactData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ void *source;
    /* 0x78 */ u8 pad_78[0x4];
    /* 0x7C */ f32 unk_7C;
} MobyDamageInFiringConeVarsBytes;

/* Hits the mobys around m inside its firing cone, then traces the cone's edge rays and
   leaves an effect where one is blocked. gcse numbers the two spilled pointers in hash-bucket
   order, and retail's stack slots need at least 228 insns there: the argument locals, range
   and the initial values of angle, angle0, angle1, sign and i supply them, and leave no code. */
void moby_damage_in_firing_cone_pal(Moby *moby, void *vars_arg)
{
    MobyDamageInFiringConeVarsBytes *vars_bytes = vars_arg;
    float radius = vars_bytes->unk_70 * vars_bytes->unk_7C;
    float angle = 0.0f, angle_from = 0.0f, angle_to = 0.0f, sign = 0.0f;
    int index, count, side, i = 0;
    int sound_id = 10, sound_arg = 0;
    int ray_mask = 18;
    void *ray_result = 0;
    int spark_kind = 8, spark_arg = 0;
    if (radius < 0.75f) radius = 0.75f;
    count = coll_process_hit(radius, moby->position, 16, vars_bytes->source, 0);
    for (index = 0; index < count; index++) {
        if (g_nearby_mobys_l04[index] == vars_bytes->source) continue;
        if (vars_bytes->unk_7C > 0) {
            angle = fast_arc_tan(*(float *)(g_nearby_mobys_l04[index] + 0x10) - moby->position[0],
                                  *(float *)(g_nearby_mobys_l04[index] + 0x14) - moby->position[1]);
            if (FastDiffRots(angle, moby->rot[2]) > 0.741765f) continue;
            angle = fast_arc_tan(vec_distance_xy(moby->position, g_nearby_mobys_l04[index] + 0x10),
                                  *(float *)(g_nearby_mobys_l04[index] + 0x18) - moby->position[2]);
            if (FastDiffRots(angle, -moby->rot[1]) > 0.52359885f) continue;
        }
        if (fast_vec_dist(moby->position, (char *)g_nearby_mobys_l04[index] + 0x10) > radius * 0.75f) {
            ImpactData impact;
            impact.source = vars_bytes->source;
            impact.flags = 0x230000;
            impact.unk18 = 2;
            impact.unk19 = 3;
            impact.objectClass = moby->oclass;
            impact.strength = 1.0f;
            impact.unk20 = 0x230000;
            angle = fast_arc_tan(*(float *)(g_nearby_mobys_l04[index] + 0x10) - moby->position[0],
                                  *(float *)(g_nearby_mobys_l04[index] + 0x14) - moby->position[1]);
            impact.vector[0] = FastCos(angle);
            impact.vector[1] = FastSin(angle);
            impact.vector[2] = 1.0f;
            impact.vector[3] = 5627.925f;
            QueueMobyImpact(g_nearby_mobys_l04[index], &impact);
            PlayMobySound(sound_id, sound_arg, vars_bytes->source);
        }
    }
    {
    float ray[3][4];
    float range = radius;
    for (side = 0; side < 2; side++) {
        sign = (side & 1) ? 1.0f : -1.0f;
        for (i = 0; i < 5; i++) {
            angle_from = FastNormalizeAngle(IntToFloat(i) * sign * 0.13962637f);
            angle_to = FastNormalizeAngle(IntToFloat(i + 1) * sign * 0.13962637f);
            vec_build_spherical_offset(ray[0], range, FastAddRotations(angle_from, moby->rot[2]), -moby->rot[1]);
            vec_build_spherical_offset(ray[1], range, FastAddRotations(angle_to, moby->rot[2]), -moby->rot[1]);
            add_vectors(ray[2], ray[0], moby->position);
            add_vectors(ray[2], ray[1], moby->position);
            if (CollLine(ray[0], ray[1], ray_mask, vars_bytes->source, ray_result)) {
                vec_build_spherical_offset(ray[2], PAL_SPEED(PER_SEC(20)), moby->rot[2], -moby->rot[1]);
                part_spawn_burst_l04_pal((Vec4 *)g_collision_hit_l04.point.i, ray[2], spark_kind, spark_arg);
            }
        }
    }
    }
}

extern void moby_damage_in_firing_cone_pal(Moby *, void *);

