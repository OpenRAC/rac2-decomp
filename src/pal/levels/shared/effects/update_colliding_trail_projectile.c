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
extern void part_spawn_white_flash_pal(void *, void *, int, float);
extern int fast_dec_word_timer(void *);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(char *, void *);
extern int StartAttachedEffect_pal(void *, int, int);
extern void EmitRingAndDirectionalParticles_pal(char *, int, void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float math_random_angle(void);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern unsigned char *part_spawn_accelerated_puff_pal(void *, void *, void *, float, int, int);
extern void gfx_draw_directional_sprite(char *, int, float, int, int, int, char *, float);
extern int math_random_int_below(int);
extern u8 *part_spawn_spinning_spark_pal(void *p, float f0, float f1, float f2, int z, void *local,
                         float f3, int v, int t);
extern int FloatToInt(float);
extern void effect_clear_finished_entry(char *);
extern int save_is_record_value(int, int);
extern void ref_L00_003DB118_00(void *, void *);
extern void part_l00_update_burst_effect();
extern void DeleteMoby(void *);

/* Flies a glowing projectile with a trail, hurts what it touches, then bursts into sparks (PAL: 50 Hz timings). */
void UpdateCollidingTrailProjectile_pal(Moby *self)
{
    Vec4 ray;
    Vec4 scale3;
    Vec4 push;
    char *timer;
    UpdateCollidingTrailProjectileVars *vars;
    int i;
    u8 *p;

    vars = self->pvars;
    if (self->state != 0) {
        char *trail = (char *)vars + 0x10;
        vec_transform_or_copy(self->position, self->position);
        for (i = 3; i >= 0; i--) {
            vec_transform_or_copy(trail, trail);
            trail += 0x10;
        }
    }
    switch (self->state) {
    case 0:
        for (i = 0; i < 4; i++) {
            qcopy((char *)vars + 0x10 + i * 0x10, self->position);
        }
        self->state = 1;
    case 1:
        {
        float a30[4] __attribute__((aligned(16)));
        float a40[4] __attribute__((aligned(16)));
        HitInfo hit;
        float spark[4] __attribute__((aligned(16)));
        ray.q = *(VecQuad *)self->position;
        timer = &vars->timer;
        part_steer_effect_direction(vars->unk_78, vars, 0);
        FastVecAdd(self->position, self->position, vars);
        vec_add_object_direction_scaled(self->position, vars, g_direction_step_scale * 0.00040000002f);
        for (i = 3; i > 0; i--) {
            lerp_vector((char *)vars + 0x10 + i * 0x10, (char *)vars + 0x10 + i * 0x10, (char *)vars + i * 0x10, 0.2f);
        }
        *(VecQuad *)((char *)vars + 0x10) = *(VecQuad *)self->position;
        vars->unk_64 = FastAddRotations(vars->unk_64, vars->unk_68);
        vec_clear_128(&scale3);
        scale3.f[1] = vars->unk_64 * 0.5f;
        scale3.f[0] = vars->unk_64 * 0.25f;
        scale3.f[2] = vars->unk_64 * 0.375f;
        euler_rotation_basis(self->rot_rows, &scale3);
        self->rot_rows[0][0] = self->rot_rows[0][0] * 0.4f * (FastSin(vars->unk_64) + 2.0f);
        self->rot_rows[1][1] = self->rot_rows[1][1] * 0.5f * (FastCos(vars->unk_64) + 2.0f);
        self->rot_rows[2][2] = self->rot_rows[2][2] * 0.75f * (FastSin(vars->unk_64) + 2.0f);
        {
            int c = math_random_int_range(0x7F, 0xFF);
            self->glow_color = ((c << 16) + (c << 8) + c) | 0x7F000000;
        }
        FastVecScale(&push, vars, -0.125f);
        if (func_001163B0() % 10 == 0) {
            vec_clear_128(a40);
            a30[0] = self->position[0] + math_random_float_range(-0.15f, 0.15f);
            a30[1] = self->position[1] + math_random_float_range(-0.15f, 0.15f);
            a30[2] = self->position[2] + math_random_float_range(-0.15f, 0.15f);
            a40[0] = math_random_float_range(-0.025f, 0.025f);
            a40[1] = math_random_float_range(-0.025f, 0.025f);
            a40[2] = math_random_float_range(0.0f, 0.025f);
            vec_scale_to_length(a40, a40, 0.05f);
            part_spawn_white_flash_pal(a30, a40, 0, -1.0f);
        }
        if (fast_dec_word_timer(timer) != 0) goto kill;
        {
        int collision;
        if (CollLine(&ray, self->position, 0, self, 0) != 0)
            collision = 1;
        else
            collision = coll_test_point(self->position, 0, self, 0.05f) != 0;
        if (collision) {
            CollisionResult *col = &g_collision_result;
            Moby *obj = col->object;
            if (obj != 0) {
                char *hero;
                if ((*(long long *)&obj->update_dist & ((long long)0xA000 << 31)) && obj != (hero = g_hero.moby)
                    && obj->oclass != 0x5C9) {
                    FastVecSub(a30, obj->position, hero + 0x10);
                    vec_scale_to_length(a30, a30, 1.0f);
                    vec_scale_to_length(&hit, &hit, 0.14000002f);
                    make_hit_descriptor(&hit, self, 0x910000, a30, (&g_weapon_l00_table[g_hit_scale_weapon_index])->damage);
                    {
                    VecQuad hitPosition = *(VecQuad *)a30;
                    hit.kind = 5;
                    hit.pos.q = hitPosition;
                    hit.pos.f[3] = 5627.925f;
                    hit.count = 1;
                    hit.flag = 1;
                    hit.type = *(unsigned short *)(col->object + 0xAA);
                    QueueMobyImpact(col->object, &hit);
                    }
                    StartAttachedEffect_pal(col->object, 0x3F, (int)self->parent);
                    *(VecQuad *)a40 = *(VecQuad *)(col->object + 0x10);
                    a40[2] = a40[2] + 5.0f;
                    *(VecQuad *)a30 = *(VecQuad *)a40;
                    a30[2] = a30[2] - 10.0f;
                    *(VecQuad *)self->position = (VecQuad)col->position.q;
                    self->state = 2;
                    self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    *(VecQuad *)((char *)vars + 0x50) = (VecQuad)col->normal.q;
                    vars->unk_7C = 1;
                    for (i = 0; i < 3; i++) {
                        vec_scale_to_length(spark, &g_hero_l00_velocity, math_random_float_range(0.20000002f, 0.40000004f));
                        spark[0] += math_random_float_range(-0.15f, 0.15f);
                        spark[1] += math_random_float_range(-0.15f, 0.15f);
                        spark[2] += math_random_float_range(-0.15f, 0.15f);
                        vec_scale_to_length(spark, spark, math_random_float_range(0.040000003f, 0.120000005f));
                        part_spawn_white_flash_pal(self->position, spark, 0, -1.0f);
                    }
                } else {
                    *(VecQuad *)self->position = (VecQuad)g_hero_l00_position.position.q;
                    self->state = 2;
                    self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    *(VecQuad *)((char *)vars + 0x50) = (VecQuad)g_hero_l00_position.normal.q;
                    for (i = 0; i < 6; i++) {
                        vec_scale_to_length(a30, &g_hero_l00_velocity, math_random_float_range(0.20000002f, 0.40000004f));
                        a30[0] += math_random_float_range(-0.15f, 0.15f);
                        a30[1] += math_random_float_range(-0.15f, 0.15f);
                        a30[2] += math_random_float_range(-0.15f, 0.15f);
                        vec_scale_to_length(a30, a30, math_random_float_range(0.040000003f, 0.120000005f));
                        part_spawn_white_flash_pal(self->position, a30, 0, -1.0f);
                    }
                }
            } else {
                *(VecQuad *)self->position = (VecQuad)col->position.q;
                self->state = 2;
                self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                *(VecQuad *)((char *)vars + 0x50) = (VecQuad)col->normal.q;
                for (i = 0; i < 6; i++) {
                    vec_scale_to_length(a30, &g_hero_l00_velocity, math_random_float_range(0.20000002f, 0.40000004f));
                    a30[0] += math_random_float_range(-0.15f, 0.15f);
                    a30[1] += math_random_float_range(-0.15f, 0.15f);
                    a30[2] += math_random_float_range(-0.15f, 0.15f);
                    vec_scale_to_length(a30, a30, math_random_float_range(0.040000003f, 0.120000005f));
                    part_spawn_white_flash_pal(self->position, a30, 0, -1.0f);
                }
            }
            vars->timer = 12;
            EmitRingAndDirectionalParticles_pal(self, 12, self->position, &g_hero_l00_velocity, 0.10000001f);
        }
        }
        }
        break;
    case 2:
        {
            int pick[2];
            float a40[4] __attribute__((aligned(16)));
            HitInfo hit;
            pick[0] = 0x44;
            pick[1] = 0x48;
            vec_scale_to_length(a40, vars, 2.0f);
            FastVecAdd(a40, a40, self->position);
            FastVecCross(&hit, self->position, a40);
            vec_scale_to_length(&hit, &hit, 1.0f);
            math_apply_axis_rotation_to_quat(&hit, &hit, vars, math_random_angle());
            part_spawn_accelerated_puff_pal(self->position, vars, &hit, math_random_float_range(0.010000001f, 0.060000002f), pick[func_001163B0() % 2], math_random_int_range(0x19, 0x2A));
            gfx_draw_directional_sprite(self->position, 0x103080, math_random_float_range(0.75f, 1.2f), math_random_int_range(0x3F, 0x5F), 0xB, 2, vars, math_random_angle());
            gfx_draw_directional_sprite(self->position, 0x103080, math_random_float_range(0.75f, 1.2f) * 0.75f, math_random_int_range(0x4F, 0x6F), 0xB, 2, vars, math_random_angle());
            gfx_draw_directional_sprite(self->position, 0x103080, math_random_float_range(0.75f, 1.2f) * 0.5f, math_random_int_range(0x5F, 0x7F), 0xB, 2, vars, math_random_angle());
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
            *(VecQuad *)((char *)vars + 0x10) = *(VecQuad *)self->position;
            self->scale = self->scale + 0.0005f;
        }
        break;
    }
    if (self->state == 1) {
        for (i = 0; i < 4; i++) {
            int n = math_random_int_below(5);
            p = part_spawn_spinning_spark_pal(self->position, 0.2f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_default_vector, 210000.0f, 0x7F204080, 1);
            if (p) {
                u8 *t = p + 0x20;
                *(unsigned short *)(p + 0xA) = 4;
                p[9] = FloatToInt(4.0f) + 0x40;
                *(int *)(t + 4) = 2;
                t[0xA] = 0x30;
                t[0xB] = p[0xA];
            }
        }
        for (i = 0; i < 3; i++) {
            int n = math_random_int_below(3);
            p = part_spawn_spinning_spark_pal(self->position, 0.05f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_default_vector, 157500.0f, 0x7F4080FF, 1);
            if (p) {
                u8 *t = p + 0x20;
                *(unsigned short *)(p + 0xA) = 2;
                p[9] = FloatToInt(4.0f) + 0x40;
                *(int *)(t + 4) = 2;
                t[0xA] = 0x40;
                t[0xB] = p[0xA];
            }
        }
        for (i = 0; i < 2; i++) {
            int n = math_random_int_below(3);
            p = part_spawn_spinning_spark_pal(self->position, 0.05f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_default_vector, 105000.0f, 0x7FFFFFFF, 1);
            if (p) {
                u8 *t = p + 0x20;
                *(unsigned short *)(p + 0xA) = 2;
                p[9] = FloatToInt(4.0f) + 0x40;
                *(int *)(t + 4) = 2;
                t[0xA] = 0x60;
                t[0xB] = p[0xA];
            }
        }
    }
    effect_clear_finished_entry(self);
    if (save_is_record_value(vars->unk_74, vars->unk_70) == 0) {
kill:
        table_clear_entry_flag(vars->unk_78);
        DeleteMoby(self);
    } else {
        ref_L00_003DB118_00(part_l00_update_burst_effect, self);
    }
}
