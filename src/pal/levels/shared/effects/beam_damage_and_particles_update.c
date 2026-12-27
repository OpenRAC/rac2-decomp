#include "common.h"
#include "structs/particle.h"
#include "structs/moby_blocks.h"
#include "structs/collision.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/audio.h"
#include "structs/moby.h"
/*
 * beam_damage_and_particles_update_pal, the PAL copy of UpdateBeamDamageAndParticles: the same C, where the effect timer and the
 * particle lifetimes take the 50 Hz scale, the literal 30 becomes 25, and the second burst loop keeps its
 * counter and random value in locals of its own.
 */
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

typedef union { unsigned char b[0x400]; short h[0x200]; int i[0x100]; float f[0x100]; char *p[0x100]; VecQuad q[0x40]; } Blk;
extern CollisionHit g_collision_hit_l00;
extern Blk g_particle_texture_table_l00;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern unsigned char *g_part_tex_drifting_l00[];
extern float g_clank_zapper_aim_drop __attribute__((sda));
extern float g_clank_zapper_cone_angle __attribute__((sda));
extern int g_clank_zapper_timer __attribute__((sda));
extern int g_clank_zapper_particle_param_a __attribute__((sda));
extern int g_clank_zapper_particle_param_b __attribute__((sda));
extern int g_clank_zapper_particle_kind __attribute__((sda));
extern int g_clank_zapper_particle_color __attribute__((sda));
extern int g_level_frame_count_l00 __attribute__((sda));

extern void part_spawn_smoke_and_sparks_pal(void *, int, int);
extern void lightning_strands_update_pal(void *);
extern void ref_L00_0040BA30_00(void (*)(void *), void *);
extern void DrawBeamSegmentsOrRibbons(void *);

typedef struct {
    float v[4];
    char *owner;
    int flags;
    signed char b18;
    signed char b19;
    unsigned short h1A;
    float f1C;
    int f20;
} Hit;

typedef struct BeamVars {
    char pad00[0xC];
    Moby *target;
    int timer;
    int pad14;
    int effect;
    int enabled;
    char pad20[0x10];
    float end[4];
    float aim[4];
    float dir[4];
    float left[4];
    float right[4];
} BeamVars;

/* Per-frame update for the Clank Zapper beam (moby class 3800). It fires the beam from the hero, hurts what it hits, shows sparks and a light, then removes itself when the timer ends. (PAL: 50 Hz timings) */
void beam_damage_and_particles_update_pal(Moby *self)
{
    float old_position[4];
    float mtx[4];
    float start_position[4];
    float dir[4];
    float scratch_a[4];
    float scratch_b[4];
    Hit hit;
    BeamVars *vars = self->pvars;
    float angle;
    float tilt;
    int i;
    int m;
    Moby *target_moby;
    float scale_1, scale_2, scale_3, scale_4, scale_5, scale_6, scale_7, scale_8, scale_9;
    int n;
    Moby *hero_node;
    WeaponRow *weapons;

    qcopy(old_position, self->position);
    gravity_get_up_direction(self->position, mtx, 1);
    hero_node = g_hero.items[3].moby2;
    moby_transform_joint_to_world((int)hero_node, 6, vars->left);
    moby_transform_joint_to_world((int)hero_node, 7, vars->right);
    qcopy(start_position, self->position);
    FastVecSub(dir, vars->end, g_hero.glow_pos[3]);
    vec_scale_to_length(dir, dir, 1.0f);
    angle = fast_arc_tan(*(float *)(((char *)g_hero.beam_target) + 0x10) - g_hero.motion.pos[0],
                        *(float *)(((char *)g_hero.beam_target) + 0x14) - g_hero.motion.pos[1]);
    if (angle < 1.5707965f)
        tilt = math_random_float_range(0.0f, -0.78539824f);
    else
        tilt = math_random_float_range(0.0f, 0.78539824f);
    qcopy(vars->aim, ((Blk *)g_hero.glow_pos[3]));
    vars->aim[2] -= g_clank_zapper_aim_drop;
    FastVecSub(vars->aim, vars->aim, ((Blk *)g_hero.glow_pos[3]));
    math_apply_axis_rotation_to_quat(vars->aim, vars->aim, dir, tilt);
    FastVecAdd(vars->aim, ((Blk *)g_hero.glow_pos[3]), vars->aim);
    target_moby = vars->target;
    if (target_moby != 0) {
        if (target_moby->state == MOBY_FREE) {
            vars->target = 0;
        } else if (target_moby->state == MOBY_DELETED) {
            vars->target = 0;
        } else {
            FastVecSub(scratch_a, target_moby->position, self->position);
            if (FastVecLength(scratch_a) != 0.0f) {
                TargetInfo *target = moby_get_target_info(vars->target);
                if (target != 0) {
                    FastVecScale(scratch_b, mtx, target->aim_height);
                    FastVecAdd(scratch_a, scratch_a, scratch_b);
                    FastVecLength(scratch_a);
                }
            } else {
                vars->target = 0;
            }
        }
    }
    angle = FastDiffRots(fast_arc_tan(*(float *)(((char *)g_hero.beam_target) + 0x10) - g_hero.motion.pos[0],
                                      *(float *)(((char *)g_hero.beam_target) + 0x14) - g_hero.motion.pos[1]),
                        g_hero.motion.rot[2]);
    switch (self->state) {
    case 0:
        /* Each arm repeats its whole setup; the compiler cross-jumps the shared tails away. */
        weapons = &g_weapon_table_l00[0].is_weapon;
        if (weapons[g_item_slot_to_record[ITEM_CLANK_ZAPPER]].level != 0) {
            hit.flags = 0x110000;
            hit.owner = (char *)self;
            hit.f20 = 1;
            hit.f1C = weapons[g_item_slot_to_record[73]].damage;
            qcopy(hit.v, vars->dir);
            vec_scale_to_length(&hit, &hit, 0.2f);
            hit.b18 = 1;
            hit.b19 = 1;
            hit.v[3] = 5627.925f;
            hit.h1A = self->oclass;
        } else {
            hit.flags = 0x10000;
            hit.owner = (char *)self;
            hit.f20 = 1;
            hit.f1C = weapons[g_item_slot_to_record[ITEM_CLANK_ZAPPER]].damage;
            qcopy(hit.v, vars->dir);
            vec_scale_to_length(&hit, &hit, 0.2f);
            hit.b18 = 1;
            hit.b19 = 1;
            hit.v[3] = 5627.925f;
            hit.h1A = self->oclass;
        }
        if (g_clank_zapper_cone_angle * 0.017453294f < angle) {
            if (vars->enabled == 0)
                { DeleteMoby(self); return; }
            if (CollLine(((Blk *)g_hero.glow_pos[3]), vars->end, 0, (int)g_hero.moby, &hit) == 0)
                { DeleteMoby(self); return; }
            if (g_collision_hit_l00.surface > 0)
                { DeleteMoby(self); return; }
            if ((char *)g_collision_hit_l00.moby == 0)
                part_spawn_smoke_and_sparks_pal(g_collision_hit_l00.point.i, 0xF, 1);
            else if (*(int *)((char *)g_collision_hit_l00.moby + 0x98) != 0)
                part_spawn_smoke_and_sparks_pal(g_collision_hit_l00.point.i, 0xA, 1);
            snd_play_from_class_bank(0x15, 0, self, 0);
            self->state = 1;
            self->flags |= 0x41;
            vars->timer = PAL_FRAMES(g_clank_zapper_timer);
        } else {
            if (CollLine(((Blk *)g_hero.glow_pos[3]), vars->end, 0, (int)g_hero.moby, &hit) == 0)
                { DeleteMoby(self); return; }
            if (g_collision_hit_l00.surface > 0)
                { DeleteMoby(self); return; }
            if ((char *)g_collision_hit_l00.moby == 0)
                part_spawn_smoke_and_sparks_pal(g_collision_hit_l00.point.i, 0xF, 0);
            else if (*(int *)((char *)g_collision_hit_l00.moby + 0x98) != 0)
                part_spawn_smoke_and_sparks_pal(g_collision_hit_l00.point.i, 0xA, 0);
            snd_play_from_class_bank(0x15, 0, self, 0);
            self->state = 1;
            self->flags |= 0x41;
            vars->timer = PAL_FRAMES(g_clank_zapper_timer);
        }
        FastVecSub(scratch_a, vars->end, ((Blk *)g_hero.glow_pos[3]));
        vec_scale_to_length(scratch_a, scratch_a, FastVecLength(scratch_a) * 0.5f);
        FastVecAdd(scratch_a, ((Blk *)g_hero.glow_pos[3]), scratch_a);
        if (g_clank_zapper_cone_angle * 0.017453294f < angle) {
            if (vars->enabled == 0)
                break;
            vars->effect = part_l00_alloc_effect_slot_2(scratch_a, 10.0f, 0.0f, 1.0f, 0.1f, 0.1f);
        } else {
            vars->effect = part_l00_alloc_effect_slot_2(scratch_a, 10.0f, 0.0f, 0.1f, 1.0f, 0.1f);
        }
        break;
    case 1:
        if (fast_dec_word_timer(&vars->timer) != 0) {
            vars->target = 0;
            if (vars->effect != -1)
                gfx_free_point_light(vars->effect);
            DeleteMoby(self);
            return;
        }
        if (g_clank_zapper_cone_angle * 0.017453294f < angle) {
            if (vars->enabled != 0) {
                for (i = 0; i < 10; i++) {
                    Particle *particle;
                    scale_1 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(scratch_a, vars->end, vars->left);
                    vec_scale_to_length(scratch_a, scratch_a, scale_1 * FastVecLength(scratch_a));
                    FastVecAdd(scratch_a, vars->left, scratch_a);
                    scale_2 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(scratch_b, vars->end, vars->right);
                    vec_scale_to_length(scratch_b, scratch_b, scale_2 * FastVecLength(scratch_b));
                    FastVecAdd(scratch_b, vars->right, scratch_b);
                    n = math_random_int_below(0xFF);
                    scale_3 = math_random_float_range(0.35f, 0.5f);
                    particle = part_spawn_gravity_fade(scratch_a, &g_zero_vector_l00, PAL_FRAMES(g_clank_zapper_particle_param_a), g_clank_zapper_particle_param_b, n, 0x30, 0,
                                      scale_3 * 210000.0f, scale_3 * 42000.0f, 0.0f, 0);
                    if (particle != 0)
                        particle->texture = (g_particle_texture_table_l00.p[0x184 / 4])[7];
                    particle = part_spawn_gravity_fade(scratch_b, &g_zero_vector_l00, PAL_FRAMES(g_clank_zapper_particle_param_a), g_clank_zapper_particle_param_b, n, 0x30, 0,
                                      scale_3 * 210000.0f, scale_3 * 42000.0f, 0.0f, 0);
                    if (particle != 0)
                        particle->texture = (g_particle_texture_table_l00.p[0x184 / 4])[7];
                }
                {
                    int j;
                    int n2;

                for (j = 0; j < 20; j++) {
                    Particle *particle;
                    scale_4 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(scratch_a, vars->end, vars->left);
                    vec_scale_to_length(scratch_a, scratch_a, scale_4 * FastVecLength(scratch_a));
                    FastVecAdd(scratch_a, vars->left, scratch_a);
                    scale_5 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(scratch_b, vars->end, vars->right);
                    vec_scale_to_length(scratch_b, scratch_b, scale_5 * FastVecLength(scratch_b));
                    FastVecAdd(scratch_b, vars->right, scratch_b);
                    n2 = math_random_int_below(0xFF);
                    scale_6 = math_random_float_range(0.2f, 0.35f);
                    scratch_a[0] += math_random_signed_float_range(0.0f, 0.02f);
                    scratch_a[1] += math_random_signed_float_range(0.0f, 0.02f);
                    scratch_a[2] += math_random_signed_float_range(0.0f, 0.02f);
                    particle = part_spawn_gravity_fade(scratch_a, &g_zero_vector_l00, PAL_FRAMES(g_clank_zapper_particle_kind), g_clank_zapper_particle_color, n2, 0x30, 0,
                                      scale_6 * 210000.0f, scale_6 * 42000.0f, 0.0f, 0);
                    if (particle != 0)
                        particle->texture = (g_particle_texture_table_l00.p[0x184 / 4])[6];
                    scale_6 *= 0.5f;
                    particle = part_spawn_gravity_fade(scratch_a, &g_zero_vector_l00, PAL_FRAMES(g_clank_zapper_particle_kind), 0x808080, n2, 0x30, 0,
                                      scale_6 * 210000.0f, scale_6 * 42000.0f, 0.0f, 0);
                    if (particle != 0)
                        particle->texture = (g_particle_texture_table_l00.p[0x184 / 4])[6];
                    scratch_b[0] += math_random_signed_float_range(0.0f, 0.02f);
                    scratch_b[1] += math_random_signed_float_range(0.0f, 0.02f);
                    scratch_b[2] += math_random_signed_float_range(0.0f, 0.02f);
                    particle = part_spawn_gravity_fade(scratch_b, &g_zero_vector_l00, PAL_FRAMES(g_clank_zapper_particle_kind), g_clank_zapper_particle_color, n2, 0x30, 0,
                                      scale_6 * 210000.0f, scale_6 * 42000.0f, 0.0f, 0);
                    if (particle != 0)
                        particle->texture = (g_particle_texture_table_l00.p[0x184 / 4])[6];
                    scale_6 *= 0.5f;
                    particle = part_spawn_gravity_fade(scratch_b, &g_zero_vector_l00, PAL_FRAMES(g_clank_zapper_particle_kind), 0x808080, n2, 0x30, 0,
                                      scale_6 * 210000.0f, scale_6 * 42000.0f, 0.0f, 0);
                    if (particle != 0)
                        particle->texture = (g_particle_texture_table_l00.p[0x184 / 4])[6];
                }
                }
                if (vars->target != 0 && g_level_frame_count_l00 % 5 == 0) {
                    Particle *particle;
                    scale_7 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(scratch_a, vars->end, vars->left);
                    vec_scale_to_length(scratch_a, scratch_a, scale_7 * FastVecLength(scratch_a));
                    FastVecAdd(scratch_a, vars->left, scratch_a);
                    scale_8 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(scratch_b, vars->end, vars->right);
                    vec_scale_to_length(scratch_b, scratch_b, scale_8 * FastVecLength(scratch_b));
                    FastVecAdd(scratch_b, vars->right, scratch_b);
                    particle = part_spawn_gravity_fade(scratch_a, &g_zero_vector_l00, 0x19, 0x202080, 0, 0x40, 0,
                                      2100.0f, 126000.01f, 0.0f, 0);
                    if (particle != 0)
                        particle->texture = *g_part_tex_drifting_l00[0];
                    particle = part_spawn_gravity_fade(scratch_b, &g_zero_vector_l00, 0x19, 0x202080, 0, 0x40, 0,
                                      2100.0f, 126000.01f, 0.0f, 0);
                    if (particle != 0)
                        particle->texture = *g_part_tex_drifting_l00[0];
                }
            }
        } else {
            for (m = 0; m < 10; m++) {
                Particle *particle;
                scale_9 = math_random_float_range(0.25f, 0.4f) * 210000.0f;
                particle = part_spawn_gravity_fade(g_hero.glow_pos[3], &g_zero_vector_l00, 2, 0x108010, 2, 0x7F, 0x10,
                                  scale_9, scale_9, 0.0f, 0);
                if (particle != 0)
                    particle->texture = *g_particle_texture_table_l00.p[0x64 / 4];
                particle = part_spawn_gravity_fade(g_hero.glow_pos[3], &g_zero_vector_l00, 2, 0x208020, -1, 0x7F, 0x10,
                                  scale_9, scale_9, 0.0f, 0);
                if (particle != 0)
                    particle->texture = *g_particle_texture_table_l00.p[0x64 / 4];
            }
        }
        lightning_strands_update_pal(self);
        ref_L00_0040BA30_00(DrawBeamSegmentsOrRibbons, self);
        break;
    }
    if (self->position[0] < 2.0f || self->position[0] > 1021.0f ||
        self->position[1] < 2.0f || self->position[1] > 1021.0f ||
        self->position[2] < 2.0f || self->position[2] > 1021.0f)
        DeleteMoby(self);
}
