#include "include_asm.h"
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateCollidingTrailProjectileVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 timer;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} UpdateCollidingTrailProjectileVars;

typedef struct {
    char state[24];
    char *object;
    unsigned int detail;
    Vec4 position;
    Vec4 unk30;
    Vec4 normal;
} CollisionResult;
typedef struct {
    Vec4 pos;
    char pad10[8];
    unsigned char kind;
    unsigned char flag;
    unsigned short type;
    char pad1c[4];
    int count;
    char pad24[12];
} HitInfo;

extern unsigned char g_hit_scale_weapon_index __attribute__((nosda));
extern WeaponRow g_weapon_l00_table[];
extern CollisionResult g_collision_result;
extern struct { Vec4 position; Vec4 unk; Vec4 normal; } g_hero_l00_position;
extern Vec4 g_hero_l00_velocity;
extern float g_direction_step_scale __attribute__((sda));
extern float g_default_vector;

extern void vec_transform_or_copy(void *, void *);
extern void part_steer_effect_direction(int, void *, int);
extern void table_clear_entry_flag(int);
extern void vec_add_object_direction_scaled(void *a, void *b, float c);
extern void FastVecAdd(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern float FastAddRotations(float, float);
extern void vec_clear_128(void *);
extern void euler_rotation_basis(void *, void *);
extern float FastSin(float);
extern float FastCos(float);
extern int math_random_int_range(int, int);
extern void FastVecScale(void *, void *, float);
extern int func_001163B0(void);
extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void part_spawn_white_flash(void *, void *, int, float);
extern int fast_dec_word_timer(void *);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(char *, void *);
extern int StartAttachedEffect(void *, int, int);
extern void EmitRingAndDirectionalParticles(char *, int, void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float math_random_angle(void);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern unsigned char *part_spawn_accelerated_puff(void *, void *, void *, float, int, int);
extern void gfx_draw_directional_sprite(char *, int, float, int, int, int, char *, float);
extern int math_random_int_below(int);
extern u8 *SpawnSpinningSparkParticle(void *p, float f0, float f1, float f2, int z, void *local,
                         float f3, int v, int t);
extern int FloatToInt(float);
extern void effect_clear_finished_entry(char *);
extern int save_is_record_value(int, int);
extern void ref_L00_003DB118_00(void *, void *);
extern void part_l00_update_burst_effect();
extern void DeleteMoby(void *);

/* Flies a glowing projectile with a trail, hurts what it touches, then bursts into sparks. */
void UpdateCollidingTrailProjectile(Moby *moby)
{
    Vec4 previous_position;
    Vec4 rotation;
    Vec4 reverse_velocity;
    char *lifetime;
    UpdateCollidingTrailProjectileVars *vars;
    int i;
    u8 *particle;

    vars = moby->pvars;
    if (moby->state != 0) {
        char *trail_point = (char *)vars + 0x10;
        vec_transform_or_copy(moby->position, moby->position);
        for (i = 3; i >= 0; i--) {
            vec_transform_or_copy(trail_point, trail_point);
            trail_point += 0x10;
        }
    }
    switch (moby->state) {
    case 0:
        for (i = 0; i < 4; i++) {
            qcopy((char *)vars + 0x10 + i * 0x10, moby->position);
        }
        moby->state = 1;
    case 1:
        {
        float scratch_a[4] __attribute__((aligned(16)));
        float scratch_b[4] __attribute__((aligned(16)));
        HitInfo hit;
        float spark_velocity[4] __attribute__((aligned(16)));
        previous_position.q = *(VecQuad *)moby->position;
        lifetime = &vars->timer;
        part_steer_effect_direction(vars->unk_78, vars, 0);
        FastVecAdd(moby->position, moby->position, vars);
        vec_add_object_direction_scaled(moby->position, vars, g_direction_step_scale * 0.00027777778f);
        for (i = 3; i > 0; i--) {
            lerp_vector((char *)vars + 0x10 + i * 0x10, (char *)vars + 0x10 + i * 0x10, (char *)vars + i * 0x10, 0.2f);
        }
        *(VecQuad *)((char *)vars + 0x10) = *(VecQuad *)moby->position;
        vars->unk_64 = FastAddRotations(vars->unk_64, vars->unk_68);
        vec_clear_128(&rotation);
        rotation.f[1] = vars->unk_64 * 0.5f;
        rotation.f[0] = vars->unk_64 * 0.25f;
        rotation.f[2] = vars->unk_64 * 0.375f;
        euler_rotation_basis(moby->rot_rows, &rotation);
        moby->rot_rows[0][0] = moby->rot_rows[0][0] * 0.4f * (FastSin(vars->unk_64) + 2.0f);
        moby->rot_rows[1][1] = moby->rot_rows[1][1] * 0.5f * (FastCos(vars->unk_64) + 2.0f);
        moby->rot_rows[2][2] = moby->rot_rows[2][2] * 0.75f * (FastSin(vars->unk_64) + 2.0f);
        {
            int brightness = math_random_int_range(0x7F, 0xFF);
            moby->glow_color = ((brightness << 16) + (brightness << 8) + brightness) | 0x7F000000;
        }
        FastVecScale(&reverse_velocity, vars, -0.125f);
        if (func_001163B0() % 10 == 0) {
            vec_clear_128(scratch_b);
            scratch_a[0] = moby->position[0] + math_random_float_range(-0.15f, 0.15f);
            scratch_a[1] = moby->position[1] + math_random_float_range(-0.15f, 0.15f);
            scratch_a[2] = moby->position[2] + math_random_float_range(-0.15f, 0.15f);
            scratch_b[0] = math_random_float_range(-0.025f, 0.025f);
            scratch_b[1] = math_random_float_range(-0.025f, 0.025f);
            scratch_b[2] = math_random_float_range(0.0f, 0.025f);
            vec_scale_to_length(scratch_b, scratch_b, 0.05f);
            part_spawn_white_flash(scratch_a, scratch_b, 0, -1.0f);
        }
        if (fast_dec_word_timer(lifetime) != 0) goto kill;
        {
        int collision;
        if (CollLine(&previous_position, moby->position, 0, moby, 0) != 0)
            collision = 1;
        else
            collision = coll_test_point(moby->position, 0, moby, 0.05f) != 0;
        if (collision) {
            CollisionResult *contact = &g_collision_result;
            Moby *target = contact->object;
            if (target != 0) {
                char *hero;
                if ((*(long long *)&target->update_dist & ((long long)0xA000 << 31)) && target != (hero = g_hero.moby)
                    && target->oclass != MOBY_CLASS_LAVA_GUN) {
                    FastVecSub(scratch_a, target->position, hero + 0x10);
                    vec_scale_to_length(scratch_a, scratch_a, 1.0f);
                    vec_scale_to_length(&hit, &hit, 0.116666675f);
                    make_hit_descriptor(&hit, moby, 0x910000, scratch_a, (&g_weapon_l00_table[g_hit_scale_weapon_index])->damage);
                    {
                    VecQuad hitPosition = *(VecQuad *)scratch_a;
                    hit.kind = 5;
                    hit.pos.q = hitPosition;
                    hit.pos.f[3] = 5627.925f;
                    hit.count = 1;
                    hit.flag = 1;
                    hit.type = *(unsigned short *)(contact->object + 0xAA);
                    QueueMobyImpact(contact->object, &hit);
                    }
                    StartAttachedEffect(contact->object, 0x3F, (int)moby->parent);
                    *(VecQuad *)scratch_b = *(VecQuad *)(contact->object + 0x10);
                    scratch_b[2] = scratch_b[2] + 5.0f;
                    *(VecQuad *)scratch_a = *(VecQuad *)scratch_b;
                    scratch_a[2] = scratch_a[2] - 10.0f;
                    *(VecQuad *)moby->position = (VecQuad)contact->position.q;
                    moby->state = 2;
                    moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    *(VecQuad *)((char *)vars + 0x50) = (VecQuad)contact->normal.q;
                    vars->unk_7C = 1;
                    for (i = 0; i < 3; i++) {
                        vec_scale_to_length(spark_velocity, &g_hero_l00_velocity, math_random_float_range(0.16666667f, 0.33333334f));
                        spark_velocity[0] += math_random_float_range(-0.15f, 0.15f);
                        spark_velocity[1] += math_random_float_range(-0.15f, 0.15f);
                        spark_velocity[2] += math_random_float_range(-0.15f, 0.15f);
                        vec_scale_to_length(spark_velocity, spark_velocity, math_random_float_range(0.033333335f, 0.10000001f));
                        part_spawn_white_flash(moby->position, spark_velocity, 0, -1.0f);
                    }
                } else {
                    *(VecQuad *)moby->position = (VecQuad)g_hero_l00_position.position.q;
                    moby->state = 2;
                    moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    *(VecQuad *)((char *)vars + 0x50) = (VecQuad)g_hero_l00_position.normal.q;
                    for (i = 0; i < 6; i++) {
                        vec_scale_to_length(scratch_a, &g_hero_l00_velocity, math_random_float_range(0.16666667f, 0.33333334f));
                        scratch_a[0] += math_random_float_range(-0.15f, 0.15f);
                        scratch_a[1] += math_random_float_range(-0.15f, 0.15f);
                        scratch_a[2] += math_random_float_range(-0.15f, 0.15f);
                        vec_scale_to_length(scratch_a, scratch_a, math_random_float_range(0.033333335f, 0.10000001f));
                        part_spawn_white_flash(moby->position, scratch_a, 0, -1.0f);
                    }
                }
            } else {
                *(VecQuad *)moby->position = (VecQuad)contact->position.q;
                moby->state = 2;
                moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                *(VecQuad *)((char *)vars + 0x50) = (VecQuad)contact->normal.q;
                for (i = 0; i < 6; i++) {
                    vec_scale_to_length(scratch_a, &g_hero_l00_velocity, math_random_float_range(0.16666667f, 0.33333334f));
                    scratch_a[0] += math_random_float_range(-0.15f, 0.15f);
                    scratch_a[1] += math_random_float_range(-0.15f, 0.15f);
                    scratch_a[2] += math_random_float_range(-0.15f, 0.15f);
                    vec_scale_to_length(scratch_a, scratch_a, math_random_float_range(0.033333335f, 0.10000001f));
                    part_spawn_white_flash(moby->position, scratch_a, 0, -1.0f);
                }
            }
            vars->timer = 15;
            EmitRingAndDirectionalParticles(moby, 15, moby->position, &g_hero_l00_velocity, 0.083333336f);
        }
        }
        }
        break;
    case 2:
        {
            int puff_kinds[2];
            float scratch_b[4] __attribute__((aligned(16)));
            HitInfo hit;
            puff_kinds[0] = 0x44;
            puff_kinds[1] = 0x48;
            vec_scale_to_length(scratch_b, vars, 2.0f);
            FastVecAdd(scratch_b, scratch_b, moby->position);
            FastVecCross(&hit, moby->position, scratch_b);
            vec_scale_to_length(&hit, &hit, 1.0f);
            math_apply_axis_rotation_to_quat(&hit, &hit, vars, math_random_angle());
            part_spawn_accelerated_puff(moby->position, vars, &hit, math_random_float_range(0.008333334f, 0.050000004f), puff_kinds[func_001163B0() % 2], math_random_int_range(0x1E, 0x32));
            gfx_draw_directional_sprite(moby->position, 0x103080, math_random_float_range(0.75f, 1.2f), math_random_int_range(0x3F, 0x5F), 0xB, 2, vars, math_random_angle());
            gfx_draw_directional_sprite(moby->position, 0x103080, math_random_float_range(0.75f, 1.2f) * 0.75f, math_random_int_range(0x4F, 0x6F), 0xB, 2, vars, math_random_angle());
            gfx_draw_directional_sprite(moby->position, 0x103080, math_random_float_range(0.75f, 1.2f) * 0.5f, math_random_int_range(0x5F, 0x7F), 0xB, 2, vars, math_random_angle());
            if (fast_dec_word_timer((char *)vars + 0x60) != 0) goto kill;
            if (vars->unk_7C == 0) {
                for (i = 3; i > 0; i--) {
                    lerp_vector((char *)vars + 0x10 + i * 0x10, (char *)vars + 0x10 + i * 0x10, (char *)vars + i * 0x10, 0.2f);
                }
            } else {
                for (i = 3; i > 0; i--) {
                    lerp_vector((char *)vars + 0x10 + i * 0x10, (char *)vars + 0x10 + i * 0x10, (char *)vars + i * 0x10, 0.5f);
                }
            }
            *(VecQuad *)((char *)vars + 0x10) = *(VecQuad *)moby->position;
            moby->scale = moby->scale + 0.0005f;
        }
        break;
    }
    if (moby->state == 1) {
        for (i = 0; i < 4; i++) {
            int n = math_random_int_below(5);
            particle = SpawnSpinningSparkParticle(moby->position, 0.2f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_default_vector, 210000.0f, 0x7F204080, 1);
            if (particle) {
                u8 *particle_data = particle + 0x20;
                *(unsigned short *)(particle + 0xA) = 5;
                particle[9] = FloatToInt(4.0f) + 0x40;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x30;
                particle_data[0xB] = particle[0xA];
            }
        }
        for (i = 0; i < 3; i++) {
            int n = math_random_int_below(3);
            particle = SpawnSpinningSparkParticle(moby->position, 0.05f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_default_vector, 157500.0f, 0x7F4080FF, 1);
            if (particle) {
                u8 *particle_data = particle + 0x20;
                *(unsigned short *)(particle + 0xA) = 2;
                particle[9] = FloatToInt(4.0f) + 0x40;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x40;
                particle_data[0xB] = particle[0xA];
            }
        }
        for (i = 0; i < 2; i++) {
            int n = math_random_int_below(3);
            particle = SpawnSpinningSparkParticle(moby->position, 0.05f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_default_vector, 105000.0f, 0x7FFFFFFF, 1);
            if (particle) {
                u8 *particle_data = particle + 0x20;
                *(unsigned short *)(particle + 0xA) = 2;
                particle[9] = FloatToInt(4.0f) + 0x40;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x60;
                particle_data[0xB] = particle[0xA];
            }
        }
    }
    effect_clear_finished_entry(moby);
    if (save_is_record_value(vars->unk_74, vars->unk_70) == 0) {
kill:
        table_clear_entry_flag(vars->unk_78);
        DeleteMoby(moby);
    } else {
        ref_L00_003DB118_00(part_l00_update_burst_effect, moby);
    }
}
