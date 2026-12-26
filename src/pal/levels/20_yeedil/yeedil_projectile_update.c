#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilProjectileVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 timer;
} YeedilProjectileVars;

typedef int ProjectileQuadword __attribute__((mode(TI)));
typedef struct {
    u8 reserved00[0x18];
    u8 *object;
    int polygon;
    float correction[4], point[4], normal[4];
} CollisionView;
extern int g_hero_vehicle_mode;
extern CollisionView g_collision_contact;
extern float g_yeedil_projectile_radius __attribute__((sda));
extern float g_yeedil_projectile_spin_rate __attribute__((sda));
extern float g_yeedil_projectile_bounce_min __attribute__((sda));
extern float D_L20_001B2400_4[] MACRO_ADDR;
extern float g_yeedil_projectile_shadow_size __attribute__((sda));
extern void DeleteMoby(void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *), vec_length_xy(void *);
extern int CollLine(void *, void *, int, void *, int);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_set_length_xy(float, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern void projectile_explode_pal(char *, char *);
extern float math_random_float_range(float, float);
extern float ApproachValue(float *, float, float);
extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void part_queue_ground_shadow(char *, float);
extern void set_vector_unit_z(void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_set_direction_with_complement(float *, float *, float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern int fast_dec_word_timer(int *);

/* Update handler for moby class 4846, a flying projectile: it moves, bounces off walls, falls and spins, and is removed when it hits something or its time runs out. */
void yeedil_projectile_update_pal(Moby *moby)
{
    float rate;
    float previous[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    float basis[12] __attribute__((aligned(16)));
    float quaternion[4] __attribute__((aligned(16)));
    float spin[12] __attribute__((aligned(16)));
    YeedilProjectileVars *state = moby->pvars;
    int collided;
    if (g_hero_vehicle_mode == 2) { DeleteMoby(moby); return; }
    if (moby->state != 1) return;
    qcopy(previous, moby->position);
    collided = 0;
    FastVecAdd(moby->position, moby->position, state);
    if (FastVecLength(state) > g_yeedil_projectile_radius * 0.1f && CollLine(previous, moby->position, 2, moby, 0)) {
        collided = 1;
        vec_scale_to_length(moby->position, g_collision_contact.normal, 0.01f);
        FastVecAdd(moby->position, moby->position, g_collision_contact.correction);
    }
    if (coll_test_point(moby->position, 0, moby, g_yeedil_projectile_radius * 0.1f)) {
        collided = 1;
        if (g_collision_contact.polygon < 0 &&
            (g_collision_contact.object != moby->parent || !state->timer) &&
            *(short *)(g_collision_contact.object + 0xaa) != moby->oclass) {
            projectile_explode_pal((char *)moby, (char *)(g_collision_contact.object == g_hero.moby ? 0x10001 : 0x10000));
            return;
        }
        qcopy(moby->position, g_collision_contact.point);
    }
    if (collided) state->unk_08 = math_random_float_range(g_yeedil_projectile_bounce_min, D_L20_001B2400_4[1]) * 0.020000001f;
    else state->unk_08 -= state->unk_10;
    rate = vec_length_xy(state);
    ApproachValue(&rate, g_yeedil_projectile_spin_rate * 0.020000001f, 0.002f);
    vec_set_length_xy(rate, state, state);
    *(ProjectileQuadword *)rotation = 0;
    rotation[2] = state->unk_14;
    *(ProjectileQuadword *)angles = *(ProjectileQuadword *)rotation;
    euler_rotation_basis(basis, angles);
    matrix_mul_vec3(state, state, basis);
    if (moby->in_view) {
        part_queue_ground_shadow((char *)moby, g_yeedil_projectile_shadow_size);
        set_vector_unit_z(rotation);
        FastVecCross(quaternion, rotation, state);
        vec_set_direction_with_complement(quaternion, quaternion, 0.031415932f);
        quaternion_to_rotation_basis(quaternion, spin);
        multiply_matrix3x3(moby->rot_rows, spin, moby->rot_rows);
    }
    fast_dec_word_timer((int *)&state->timer);
    if (fast_dec_word_timer((int *)((u8 *)state + 0x18))) projectile_explode_pal((char *)moby, 0);
}
