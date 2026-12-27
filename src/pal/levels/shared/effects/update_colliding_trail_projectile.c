#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/save.h"
#include "vector_math.h"

#include "pvars/colliding_trail_projectile.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/particle.h"

extern unsigned char g_hit_scale_weapon_index __attribute__((nosda));
extern CollisionHit g_collision_hit_l00;
extern struct { Vec4 position; Vec4 unk; Vec4 normal; } g_coll_hit_position_l00;
extern Vec4 g_coll_hit_normal_l00;
extern float g_direction_step_scale __attribute__((sda));
extern float g_zero_vector_l00;
extern void part_spawn_white_flash_pal(void *, void *, int, float);
extern int StartAttachedEffect_pal(void *, int, Moby *);
extern void EmitRingAndDirectionalParticles_pal(char *, int, void *, void *, float);
extern unsigned char *part_spawn_accelerated_puff_pal(void *, void *, void *, float, int, int);
extern void gfx_draw_directional_sprite(char *, int, float, int, int, int, char *, float);
extern u8 *SpawnSpinningSparkParticle_pal(void *p, float f0, float f1, float f2, int z, void *local,
                         float f3, int v, int t);
extern void part_update_burst_effect_l00();

/* Flies a glowing projectile with a trail, hurts what it touches, then bursts into sparks (PAL: 50 Hz timings). */
void UpdateCollidingTrailProjectile_pal(Moby *self)
{
    Vec4 previous_position;
    Vec4 rotation;
    Vec4 reverse_velocity;
    char *lifetime;
    CollidingTrailProjectileVars *vars;
    int i;
    Particle *particle;

    vars = self->pvars;
    if (self->state != 0) {
        char *trail_point = (char *)vars->trail;
        vec_transform_or_copy(self->position, self->position);
        for (i = 3; i >= 0; i--) {
            vec_transform_or_copy(trail_point, trail_point);
            trail_point += 0x10;
        }
    }
    switch (self->state) {
    case 0:
        for (i = 0; i < 4; i++) {
            qcopy(((char *)vars->trail) + i * 0x10, self->position);
        }
        self->state = 1;
    case 1:
        {
        float scratch_a[4] __attribute__((aligned(16)));
        float scratch_b[4] __attribute__((aligned(16)));
        HitInfo hit;
        float spark_velocity[4] __attribute__((aligned(16)));
        previous_position.q = *(VecQuad *)self->position;
        lifetime = &vars->timer;
        part_steer_effect_direction(vars->effect_slot, vars, 0);
        FastVecAdd(self->position, self->position, vars);
        vec_add_object_direction_scaled(self->position, vars, g_direction_step_scale * PAL_ACCEL(PER_SEC_SQ(1)));
        for (i = 3; i > 0; i--) {
            lerp_vector(((char *)vars->trail) + i * 0x10, ((char *)vars->trail) + i * 0x10, (char *)vars + i * 0x10, 0.2f);
        }
        vec_copy(vars->trail, self->position);
        vars->spin = FastAddRotations(vars->spin, vars->spin_speed);
        vec_clear_128(&rotation);
        rotation.f[1] = vars->spin * 0.5f;
        rotation.f[0] = vars->spin * 0.25f;
        rotation.f[2] = vars->spin * 0.375f;
        euler_rotation_basis(self->rot_rows, &rotation);
        self->rot_rows[0][0] = self->rot_rows[0][0] * 0.4f * (FastSin(vars->spin) + 2.0f);
        self->rot_rows[1][1] = self->rot_rows[1][1] * 0.5f * (FastCos(vars->spin) + 2.0f);
        self->rot_rows[2][2] = self->rot_rows[2][2] * 0.75f * (FastSin(vars->spin) + 2.0f);
        {
            int brightness = math_random_int_range(0x7F, 0xFF);
            self->glow_color = ((brightness << 16) + (brightness << 8) + brightness) | 0x7F000000;
        }
        FastVecScale(&reverse_velocity, vars, -0.125f);
        if (rand() % 10 == 0) {
            vec_clear_128(scratch_b);
            scratch_a[0] = self->position[0] + math_random_float_range(-0.15f, 0.15f);
            scratch_a[1] = self->position[1] + math_random_float_range(-0.15f, 0.15f);
            scratch_a[2] = self->position[2] + math_random_float_range(-0.15f, 0.15f);
            scratch_b[0] = math_random_float_range(-0.025f, 0.025f);
            scratch_b[1] = math_random_float_range(-0.025f, 0.025f);
            scratch_b[2] = math_random_float_range(0.0f, 0.025f);
            vec_scale_to_length(scratch_b, scratch_b, 0.05f);
            part_spawn_white_flash_pal(scratch_a, scratch_b, 0, -1.0f);
        }
        if (fast_dec_word_timer(lifetime) != 0) goto kill;
        {
        int collision;
        if (CollLine(&previous_position, self->position, 0, self, 0) != 0)
            collision = 1;
        else
            collision = coll_test_point(self->position, 0, self, 0.05f) != 0;
        if (collision) {
            Moby *target = g_collision_hit_l00.moby;
            if (target != 0) {
                Moby *hero;
                if ((*(long long *)&target->update_dist & ((long long)0xA000 << 31)) && target != (hero = g_hero.moby)
                    && target->oclass != MOBY_CLASS_LAVA_GUN) {
                    FastVecSub(scratch_a, target->position, hero->position);
                    vec_scale_to_length(scratch_a, scratch_a, 1.0f);
                    vec_scale_to_length(&hit, &hit, PAL_SPEED(PER_SEC(7)));
                    make_hit_descriptor(&hit, self, 0x910000, scratch_a, (&g_weapon_table_l00[g_hit_scale_weapon_index])->damage);
                    {
                    VecQuad hitPosition = *(VecQuad *)scratch_a;
                    hit.kind = 5;
                    hit.push.q = hitPosition;
                    hit.push.f[3] = 5627.925f;
                    hit.has_push = 1;
                    hit.strength = 1;
                    hit.source_class = g_collision_hit_l00.moby->oclass;
                    QueueMobyImpact(g_collision_hit_l00.moby, &hit);
                    }
                    StartAttachedEffect_pal(g_collision_hit_l00.moby, 0x3F, self->parent);
                    vec_copy(scratch_b, g_collision_hit_l00.moby->position);
                    scratch_b[2] = scratch_b[2] + 5.0f;
                    vec_copy(scratch_a, scratch_b);
                    scratch_a[2] = scratch_a[2] - 10.0f;
                    *(VecQuad *)self->position = (VecQuad)g_collision_hit_l00.point.q;
                    self->state = 2;
                    self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    *(VecQuad *)vars->hit_normal = (VecQuad)g_collision_hit_l00.normal.q;
                    vars->has_hit = 1;
                    for (i = 0; i < 3; i++) {
                        vec_scale_to_length(spark_velocity, &g_coll_hit_normal_l00, math_random_float_range(PAL_SPEED(PER_SEC(10)), PAL_SPEED(PER_SEC(20))));
                        spark_velocity[0] += math_random_float_range(-0.15f, 0.15f);
                        spark_velocity[1] += math_random_float_range(-0.15f, 0.15f);
                        spark_velocity[2] += math_random_float_range(-0.15f, 0.15f);
                        vec_scale_to_length(spark_velocity, spark_velocity, math_random_float_range(PAL_SPEED(PER_SEC(2)), PAL_ACCEL(PER_SEC(5))));
                        part_spawn_white_flash_pal(self->position, spark_velocity, 0, -1.0f);
                    }
                } else {
                    *(VecQuad *)self->position = (VecQuad)g_coll_hit_position_l00.position.q;
                    self->state = 2;
                    self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    *(VecQuad *)vars->hit_normal = (VecQuad)g_coll_hit_position_l00.normal.q;
                    for (i = 0; i < 6; i++) {
                        vec_scale_to_length(scratch_a, &g_coll_hit_normal_l00, math_random_float_range(PAL_SPEED(PER_SEC(10)), PAL_SPEED(PER_SEC(20))));
                        scratch_a[0] += math_random_float_range(-0.15f, 0.15f);
                        scratch_a[1] += math_random_float_range(-0.15f, 0.15f);
                        scratch_a[2] += math_random_float_range(-0.15f, 0.15f);
                        vec_scale_to_length(scratch_a, scratch_a, math_random_float_range(PAL_SPEED(PER_SEC(2)), PAL_ACCEL(PER_SEC(5))));
                        part_spawn_white_flash_pal(self->position, scratch_a, 0, -1.0f);
                    }
                }
            } else {
                *(VecQuad *)self->position = (VecQuad)g_collision_hit_l00.point.q;
                self->state = 2;
                self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                *(VecQuad *)vars->hit_normal = (VecQuad)g_collision_hit_l00.normal.q;
                for (i = 0; i < 6; i++) {
                    vec_scale_to_length(scratch_a, &g_coll_hit_normal_l00, math_random_float_range(PAL_SPEED(PER_SEC(10)), PAL_SPEED(PER_SEC(20))));
                    scratch_a[0] += math_random_float_range(-0.15f, 0.15f);
                    scratch_a[1] += math_random_float_range(-0.15f, 0.15f);
                    scratch_a[2] += math_random_float_range(-0.15f, 0.15f);
                    vec_scale_to_length(scratch_a, scratch_a, math_random_float_range(PAL_SPEED(PER_SEC(2)), PAL_ACCEL(PER_SEC(5))));
                    part_spawn_white_flash_pal(self->position, scratch_a, 0, -1.0f);
                }
            }
            vars->timer = 12;
            EmitRingAndDirectionalParticles_pal(self, 12, self->position, &g_coll_hit_normal_l00, PER_SEC(6));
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
            FastVecAdd(scratch_b, scratch_b, self->position);
            FastVecCross(&hit, self->position, scratch_b);
            vec_scale_to_length(&hit, &hit, 1.0f);
            math_apply_axis_rotation_to_quat(&hit, &hit, vars, math_random_angle());
            part_spawn_accelerated_puff_pal(self->position, vars, &hit, math_random_float_range(PAL_SPEED(PER_SEC_SQ(30)), PAL_SPEED(0.05f)), puff_kinds[rand() % 2], math_random_int_range(0x19, 0x2A));
            gfx_draw_directional_sprite(self->position, 0x103080, math_random_float_range(0.75f, 1.2f), math_random_int_range(0x3F, 0x5F), 0xB, 2, vars, math_random_angle());
            gfx_draw_directional_sprite(self->position, 0x103080, math_random_float_range(0.75f, 1.2f) * 0.75f, math_random_int_range(0x4F, 0x6F), 0xB, 2, vars, math_random_angle());
            gfx_draw_directional_sprite(self->position, 0x103080, math_random_float_range(0.75f, 1.2f) * 0.5f, math_random_int_range(0x5F, 0x7F), 0xB, 2, vars, math_random_angle());
            if (fast_dec_word_timer(&vars->timer) != 0) goto kill;
            if (vars->has_hit == 0) {
                for (i = 3; i > 0; i--) {
                    lerp_vector(((char *)vars->trail) + i * 0x10, ((char *)vars->trail) + i * 0x10, (char *)vars + i * 0x10, 0.2f);
                }
            } else {
                for (i = 3; i > 0; i--) {
                    lerp_vector(((char *)vars->trail) + i * 0x10, ((char *)vars->trail) + i * 0x10, (char *)vars + i * 0x10, 0.5f);
                }
            }
            vec_copy(vars->trail, self->position);
            self->scale = self->scale + 0.0005f;
        }
        break;
    }
    if (self->state == 1) {
        for (i = 0; i < 4; i++) {
            int n = math_random_int_below(5);
            particle = SpawnSpinningSparkParticle_pal(self->position, 0.2f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_zero_vector_l00, 210000.0f, 0x7F204080, 1);
            if (particle) {
                u8 *particle_data = particle->data;
                particle->timer = 4;
                particle->draw_range = FloatToInt(4.0f) + 0x40;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x30;
                particle_data[0xB] = ((u8 *)particle)[0xA];
            }
        }
        for (i = 0; i < 3; i++) {
            int n = math_random_int_below(3);
            particle = SpawnSpinningSparkParticle_pal(self->position, 0.05f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_zero_vector_l00, 157500.0f, 0x7F4080FF, 1);
            if (particle) {
                u8 *particle_data = particle->data;
                particle->timer = 2;
                particle->draw_range = FloatToInt(4.0f) + 0x40;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x40;
                particle_data[0xB] = ((u8 *)particle)[0xA];
            }
        }
        for (i = 0; i < 2; i++) {
            int n = math_random_int_below(3);
            particle = SpawnSpinningSparkParticle_pal(self->position, 0.05f, 1.0f, 0.9f, math_random_int_below(2) ? -n : n, &g_zero_vector_l00, 105000.0f, 0x7FFFFFFF, 1);
            if (particle) {
                u8 *particle_data = particle->data;
                particle->timer = 2;
                particle->draw_range = FloatToInt(4.0f) + 0x40;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x60;
                particle_data[0xB] = ((u8 *)particle)[0xA];
            }
        }
    }
    effect_clear_finished_entry(self);
    if (save_is_record_value(vars->save_record, vars->save_index) == 0) {
kill:
        effect_slot_free(vars->effect_slot);
        DeleteMoby(self);
    } else {
        gfx_register_overlay_draw_callback(part_update_burst_effect_l00, self);
    }
}
