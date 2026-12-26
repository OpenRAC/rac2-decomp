#include "common.h"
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

extern char *g_route_path_table[];
extern void func_002A05A8(void *);



extern void func_002A0F48(void *a0);


extern void glow_ring_update_variant(unsigned char *a0);

#ifndef RAC2_T_Q16_B0E5D8F83
#define RAC2_T_Q16_B0E5D8F83
#endif

/* func_L04_003C8380 is in L04_003C8380-stream.c. */

extern char g_camera_l04_position[];
extern float func_002A7878_range(float, float) __asm__("func_002A7878");
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);


/* What ref_L04_003EDD40_02 returns for a moby. */
typedef struct {
    u8 pad00[0x68];
    s16 f68;                    /* 0x68 */
    u8 pad6A[0x6C - 0x6A];
    int f6C;                    /* 0x6C */
    u8 pad70[0x94 - 0x70];
    int f94;                    /* 0x94 */
} ChildState;

/* What ref_L04_003EDD40_05 returns for a moby. */
typedef struct {
    float f00;                  /* 0x00 */
    s16 f04;                    /* 0x04 */
    u8 pad06[0x20 - 0x06];
    int f20;                    /* 0x20 */
    int f24;                    /* 0x24 */
} ChildInfo;

/* In level 04 these resolve to func_002A8600 (GetFirstMobyInGroup), func_0029F390,
   func_L00_00345AF0, func_002AB650, func_002A0F48, func_002AB1F0 and func_0026FEB8. */
extern int ref_L04_003EDD40_00(Moby **, int, int, int);
extern void ref_L04_003EDD40_01(Moby *);
extern ChildState *ref_L04_003EDD40_02(Moby *);
extern void ref_L04_003EDD40_03(Moby *);
extern void ref_L04_003EDD40_04(Moby *);
extern ChildInfo *ref_L04_003EDD40_05(Moby *);
extern void ref_L04_003EDD40_06(char *, int, int);
extern char g_spawn_child_failed_format[];
extern int ref_L04_003EDD40_08[] __attribute__((sda));


/* func_L04_003F9320 is in L04_003C8380-shot.c. */

/* func_L04_003F9718 is in L04_003C8380-homing.c. */

/* func_L04_003F9C60 is in L04_003F9C60-zero.c. */

/* The probe func_002761F8 and func_00277F48 test with. */

/* The hit of the last collision probe: D_L04_001BFAC0's +0x20, which retail also
   addresses under its own symbol, D_L04_001BFAE0. */
typedef struct {
    Vec4 point;                  /* 0x00 */
    u8 pad10[0x20 - 0x10];
    Vec4 normal;                 /* 0x20 */
    Vec4 f30;                    /* 0x30 */
    Vec4 f40;                    /* 0x40 */
} CollisionHit;
/* func_L04_003FA350 is defined in L04_003FA350.c. */

/* The result of the last collision probe. */
typedef struct {
    u8 pad00[0x18];
    Moby *moby;                 /* 0x18: the moby hit, or 0 */
    int count;                  /* 0x1C: above 0 when a surface was hit */
    CollisionHit hit;           /* 0x20 */
} Collision;


extern int CollLine(void *, void *, int, void *, void *);
/* The radius comes first: the EE ABI keeps the order within each register bank. */
extern int coll_process_hit(float, void *, int, void *, void *);
extern void func_001290E0(void *, void *);
extern void part_l04_spawn_burst_pal(void *, void *, int, int);
extern Collision g_probe_hit;
extern CollisionHit g_spark_origin_quad;

extern void ref_L04_003FA5A8_00(void *, float, float, float);
extern unsigned char *ref_L04_003FA5A8_01(void *, void *, void *, float *, float *, float *, float, float);
extern void ref_L04_003FA5A8_02(void *, void *, void *);
extern void ref_L04_003FA5A8_03(void *, void *, void *, void *, void *, void *, void *);

/* func_L04_003FA7E0 is defined in L04_003FA7E0.c. */


extern unsigned char *g_special_moby_list[];

/* The impact record func_002A8E20 queues: the layout of Rac2Impact32 in engine.h,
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
} B990Impact;

/* Hits the mobys around m inside its firing cone, then traces the cone's edge rays and
   leaves an effect where one is blocked. gcse numbers the two spilled pointers in hash-bucket
   order, and retail's stack slots need at least 228 insns there: the argument locals, range
   and the initial values of angle, angle0, angle1, sign and i supply them, and leave no code. */
void moby_damage_in_firing_cone_pal(Moby *moby, void *vars)
{
    unsigned char *vars_bytes = vars;
    float radius = *(float *)(vars_bytes + 0x70) * *(float *)(vars_bytes + 0x7C);
    float angle = 0.0f, angle0 = 0.0f, angle1 = 0.0f, sign = 0.0f;
    int count, n, side, i = 0;
    int sound_id = 10, sound_arg = 0;
    int ray_mask = 18;
    void *ray_result = 0;
    int spark_kind = 8, spark_arg = 0;
    if (radius < 0.75f) radius = 0.75f;
    n = coll_process_hit(radius, moby->position, 16, *(void **)(vars_bytes + 0x74), 0);
    for (count = 0; count < n; count++) {
        if (g_special_moby_list[count] == *(unsigned char **)(vars_bytes + 0x74)) continue;
        if (*(float *)(vars_bytes + 0x7C) > 0) {
            angle = fast_arc_tan(*(float *)(g_special_moby_list[count] + 0x10) - moby->position[0],
                                  *(float *)(g_special_moby_list[count] + 0x14) - moby->position[1]);
            if (FastDiffRots(angle, moby->rot[2]) > 0.741765022277832f) continue;
            angle = fast_arc_tan(vec_distance_xy(moby->position, g_special_moby_list[count] + 0x10),
                                  *(float *)(g_special_moby_list[count] + 0x18) - moby->position[2]);
            if (FastDiffRots(angle, -moby->rot[1]) > 0.523598849773407f) continue;
        }
        if (fast_vec_dist(moby->position, (char *)g_special_moby_list[count] + 0x10) > radius * 0.75f) {
            B990Impact impact;
            impact.source = *(void **)(vars_bytes + 0x74);
            impact.flags = 0x230000;
            impact.unk18 = 2;
            impact.unk19 = 3;
            impact.objectClass = moby->oclass;
            impact.strength = 1.0f;
            impact.unk20 = 0x230000;
            angle = fast_arc_tan(*(float *)(g_special_moby_list[count] + 0x10) - moby->position[0],
                                  *(float *)(g_special_moby_list[count] + 0x14) - moby->position[1]);
            impact.vector[0] = FastCos(angle);
            impact.vector[1] = FastSin(angle);
            impact.vector[2] = 1.0f;
            impact.vector[3] = 5627.9248046875f;
            QueueMobyImpact(g_special_moby_list[count], &impact);
            PlayMobySound(sound_id, sound_arg, *(void **)(vars_bytes + 0x74));
        }
    }
    {
    float ray[3][4];
    float range = radius;
    for (side = 0; side < 2; side++) {
        sign = (side & 1) ? 1.0f : -1.0f;
        for (i = 0; i < 5; i++) {
            angle0 = FastNormalizeAngle(IntToFloat(i) * sign * 0.1396263688802719f);
            angle1 = FastNormalizeAngle(IntToFloat(i + 1) * sign * 0.1396263688802719f);
            vec_build_spherical_offset(ray[0], range, FastAddRotations(angle0, moby->rot[2]), -moby->rot[1]);
            vec_build_spherical_offset(ray[1], range, FastAddRotations(angle1, moby->rot[2]), -moby->rot[1]);
            add_vectors(ray[2], ray[0], moby->position);
            add_vectors(ray[2], ray[1], moby->position);
            if (CollLine(ray[0], ray[1], ray_mask, *(void **)(vars_bytes + 0x74), ray_result)) {
                vec_build_spherical_offset(ray[2], 0.40000004f, moby->rot[2], -moby->rot[1]);
                part_l04_spawn_burst_pal(&g_spark_origin_quad, ray[2], spark_kind, spark_arg);
            }
        }
    }
    }
}

/* func_L04_003FBD80 is in the sibling file L04_003C8380-g8.c (it stores through $gp). */


extern void StepAngleTowardTarget(void *, int, float, float);
extern void moby_damage_in_firing_cone_pal(Moby *, void *);
extern void DrawDomeEffect(void);
extern int g_shield_dome_sound_handle __attribute__((sda));

/* func_L04_00400AB0 and func_L04_00400D48 are in L04_003C8380-path-g8.c. */

extern int FastDecTimer(short *);


extern char *g_race_route_table[];