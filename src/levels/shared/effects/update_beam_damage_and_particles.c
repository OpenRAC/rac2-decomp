#include "common.h"
#include "structs/particle.h"
#include "structs/moby_blocks.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/audio.h"
#include "structs/moby.h"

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

extern void part_spawn_smoke_and_sparks(void *, int, int);
extern void lightning_strands_update(void *);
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

/* Per-frame update for the Clank Zapper beam (moby class 3800, Clank Zapper). It fires the beam from the hero, hurts what it hits, shows sparks and a light, then removes itself when the timer ends. */
void UpdateBeamDamageAndParticles(Moby *self)
{
    float old_pos[4];
    float up_vec[4];
    float start_pos[4];
    float beam_dir[4];
    float point_a[4];
    float point_b[4];
    Hit hit;
    BeamVars *vars = self->pvars;
    float angle;
    float tilt;
    int i;
    int j;
    int m;
    Moby *locked_target;
    float left_frac1, right_frac1, size, left_frac2, right_frac2, spark_size, left_frac3, right_frac3, hand_size;
    int spin;
    Moby *heroNode;
    WeaponRow *weapon_table;

    qcopy(old_pos, self->position);
    gravity_get_up_direction(self->position, up_vec, 1);
    heroNode = g_hero.items[3].moby2;
    moby_transform_joint_to_world((int)heroNode, 6, vars->left);
    moby_transform_joint_to_world((int)heroNode, 7, vars->right);
    qcopy(start_pos, self->position);
    FastVecSub(beam_dir, vars->end, g_hero.glow_pos[3]);
    vec_scale_to_length(beam_dir, beam_dir, 1.0f);
    angle = fast_arc_tan(*(float *)(((char *)g_hero.beam_target) + 0x10) - g_hero.motion.pos[0],
                        *(float *)(((char *)g_hero.beam_target) + 0x14) - g_hero.motion.pos[1]);
    if (angle < DEG(90))
        tilt = math_random_float_range(0.0f, -DEG(45));
    else
        tilt = math_random_float_range(0.0f, DEG(45));
    qcopy(vars->aim, ((Blk *)g_hero.glow_pos[3]));
    vars->aim[2] -= g_clank_zapper_aim_drop;
    FastVecSub(vars->aim, vars->aim, ((Blk *)g_hero.glow_pos[3]));
    math_apply_axis_rotation_to_quat(vars->aim, vars->aim, beam_dir, tilt);
    FastVecAdd(vars->aim, ((Blk *)g_hero.glow_pos[3]), vars->aim);
    locked_target = vars->target;
    if (locked_target != 0) {
        if (locked_target->state == MOBY_FREE) {
            vars->target = 0;
        } else if (locked_target->state == MOBY_DELETED) {
            vars->target = 0;
        } else {
            FastVecSub(point_a, locked_target->position, self->position);
            if (FastVecLength(point_a) != 0.0f) {
                TargetInfo *target = moby_get_target_info(vars->target);
                if (target != 0) {
                    FastVecScale(point_b, up_vec, target->aim_height);
                    FastVecAdd(point_a, point_a, point_b);
                    FastVecLength(point_a);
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
        weapon_table = &g_weapon_table_l00[0].is_weapon;
        if (weapon_table[g_item_slot_to_record[ITEM_CLANK_ZAPPER]].level != 0) {
            hit.flags = 0x110000;
            hit.owner = (char *)self;
            hit.f20 = 1;
            hit.f1C = weapon_table[g_item_slot_to_record[73]].damage;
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
            hit.f1C = weapon_table[g_item_slot_to_record[ITEM_CLANK_ZAPPER]].damage;
            qcopy(hit.v, vars->dir);
            vec_scale_to_length(&hit, &hit, 0.2f);
            hit.b18 = 1;
            hit.b19 = 1;
            hit.v[3] = 5627.925f;
            hit.h1A = self->oclass;
        }
        if (g_clank_zapper_cone_angle * DEG(1) < angle) {
            if (vars->enabled == 0)
                { DeleteMoby(self); return; }
            if (CollLine(((Blk *)g_hero.glow_pos[3]), vars->end, 0, (int)g_hero.moby, &hit) == 0)
                { DeleteMoby(self); return; }
            if (g_collision_hit_l00.surface > 0)
                { DeleteMoby(self); return; }
            if ((char *)g_collision_hit_l00.moby == 0)
                part_spawn_smoke_and_sparks(g_collision_hit_l00.point.i, 0xF, 1);
            else if (*(int *)((char *)g_collision_hit_l00.moby + 0x98) != 0)
                part_spawn_smoke_and_sparks(g_collision_hit_l00.point.i, 0xA, 1);
            snd_play_from_class_bank(0x15, 0, self, 0);
            self->state = 1;
            self->flags |= 0x41;
            vars->timer = g_clank_zapper_timer;
        } else {
            if (CollLine(((Blk *)g_hero.glow_pos[3]), vars->end, 0, (int)g_hero.moby, &hit) == 0)
                { DeleteMoby(self); return; }
            if (g_collision_hit_l00.surface > 0)
                { DeleteMoby(self); return; }
            if ((char *)g_collision_hit_l00.moby == 0)
                part_spawn_smoke_and_sparks(g_collision_hit_l00.point.i, 0xF, 0);
            else if (*(int *)((char *)g_collision_hit_l00.moby + 0x98) != 0)
                part_spawn_smoke_and_sparks(g_collision_hit_l00.point.i, 0xA, 0);
            snd_play_from_class_bank(0x15, 0, self, 0);
            self->state = 1;
            self->flags |= 0x41;
            vars->timer = g_clank_zapper_timer;
        }
        FastVecSub(point_a, vars->end, ((Blk *)g_hero.glow_pos[3]));
        vec_scale_to_length(point_a, point_a, FastVecLength(point_a) * 0.5f);
        FastVecAdd(point_a, ((Blk *)g_hero.glow_pos[3]), point_a);
        if (g_clank_zapper_cone_angle * DEG(1) < angle) {
            if (vars->enabled == 0)
                break;
            vars->effect = part_l00_alloc_effect_slot_2(point_a, 10.0f, 0.0f, 1.0f, 0.1f, 0.1f);
        } else {
            vars->effect = part_l00_alloc_effect_slot_2(point_a, 10.0f, 0.0f, 0.1f, 1.0f, 0.1f);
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
        if (g_clank_zapper_cone_angle * DEG(1) < angle) {
            if (vars->enabled != 0) {
                for (i = 0; i < 10; i++) {
                    Particle *part;
                    left_frac1 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(point_a, vars->end, vars->left);
                    vec_scale_to_length(point_a, point_a, left_frac1 * FastVecLength(point_a));
                    FastVecAdd(point_a, vars->left, point_a);
                    right_frac1 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(point_b, vars->end, vars->right);
                    vec_scale_to_length(point_b, point_b, right_frac1 * FastVecLength(point_b));
                    FastVecAdd(point_b, vars->right, point_b);
                    spin = math_random_int_below(0xFF);
                    size = math_random_float_range(0.35f, 0.5f);
                    part = part_spawn_gravity_fade(point_a, &g_zero_vector_l00, g_clank_zapper_particle_param_a, g_clank_zapper_particle_param_b, spin, 0x30, 0,
                                      size * 210000.0f, size * 42000.0f, 0.0f, 0);
                    if (part != 0)
                        part->texture = (g_particle_texture_table_l00.p[0x184 / 4])[7];
                    part = part_spawn_gravity_fade(point_b, &g_zero_vector_l00, g_clank_zapper_particle_param_a, g_clank_zapper_particle_param_b, spin, 0x30, 0,
                                      size * 210000.0f, size * 42000.0f, 0.0f, 0);
                    if (part != 0)
                        part->texture = (g_particle_texture_table_l00.p[0x184 / 4])[7];
                }
                for (j = 0; j < 20; j++) {
                    Particle *part;
                    left_frac2 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(point_a, vars->end, vars->left);
                    vec_scale_to_length(point_a, point_a, left_frac2 * FastVecLength(point_a));
                    FastVecAdd(point_a, vars->left, point_a);
                    right_frac2 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(point_b, vars->end, vars->right);
                    vec_scale_to_length(point_b, point_b, right_frac2 * FastVecLength(point_b));
                    FastVecAdd(point_b, vars->right, point_b);
                    spin = math_random_int_below(0xFF);
                    spark_size = math_random_float_range(0.2f, 0.35f);
                    point_a[0] += math_random_signed_float_range(0.0f, 0.02f);
                    point_a[1] += math_random_signed_float_range(0.0f, 0.02f);
                    point_a[2] += math_random_signed_float_range(0.0f, 0.02f);
                    part = part_spawn_gravity_fade(point_a, &g_zero_vector_l00, g_clank_zapper_particle_kind, g_clank_zapper_particle_color, spin, 0x30, 0,
                                      spark_size * 210000.0f, spark_size * 42000.0f, 0.0f, 0);
                    if (part != 0)
                        part->texture = (g_particle_texture_table_l00.p[0x184 / 4])[6];
                    spark_size *= 0.5f;
                    part = part_spawn_gravity_fade(point_a, &g_zero_vector_l00, g_clank_zapper_particle_kind, 0x808080, spin, 0x30, 0,
                                      spark_size * 210000.0f, spark_size * 42000.0f, 0.0f, 0);
                    if (part != 0)
                        part->texture = (g_particle_texture_table_l00.p[0x184 / 4])[6];
                    point_b[0] += math_random_signed_float_range(0.0f, 0.02f);
                    point_b[1] += math_random_signed_float_range(0.0f, 0.02f);
                    point_b[2] += math_random_signed_float_range(0.0f, 0.02f);
                    part = part_spawn_gravity_fade(point_b, &g_zero_vector_l00, g_clank_zapper_particle_kind, g_clank_zapper_particle_color, spin, 0x30, 0,
                                      spark_size * 210000.0f, spark_size * 42000.0f, 0.0f, 0);
                    if (part != 0)
                        part->texture = (g_particle_texture_table_l00.p[0x184 / 4])[6];
                    spark_size *= 0.5f;
                    part = part_spawn_gravity_fade(point_b, &g_zero_vector_l00, g_clank_zapper_particle_kind, 0x808080, spin, 0x30, 0,
                                      spark_size * 210000.0f, spark_size * 42000.0f, 0.0f, 0);
                    if (part != 0)
                        part->texture = (g_particle_texture_table_l00.p[0x184 / 4])[6];
                }
                if (vars->target != 0 && g_level_frame_count_l00 % 5 == 0) {
                    Particle *part;
                    left_frac3 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(point_a, vars->end, vars->left);
                    vec_scale_to_length(point_a, point_a, left_frac3 * FastVecLength(point_a));
                    FastVecAdd(point_a, vars->left, point_a);
                    right_frac3 = math_random_float_range(0.0f, 1.0f);
                    FastVecSub(point_b, vars->end, vars->right);
                    vec_scale_to_length(point_b, point_b, right_frac3 * FastVecLength(point_b));
                    FastVecAdd(point_b, vars->right, point_b);
                    part = part_spawn_gravity_fade(point_a, &g_zero_vector_l00, 0x1E, 0x202080, 0, 0x40, 0,
                                      2100.0f, 126000.01f, 0.0f, 0);
                    if (part != 0)
                        part->texture = *g_part_tex_drifting_l00[0];
                    part = part_spawn_gravity_fade(point_b, &g_zero_vector_l00, 0x1E, 0x202080, 0, 0x40, 0,
                                      2100.0f, 126000.01f, 0.0f, 0);
                    if (part != 0)
                        part->texture = *g_part_tex_drifting_l00[0];
                }
            }
        } else {
            for (m = 0; m < 10; m++) {
                Particle *part;
                hand_size = math_random_float_range(0.25f, 0.4f) * 210000.0f;
                part = part_spawn_gravity_fade(g_hero.glow_pos[3], &g_zero_vector_l00, 2, 0x108010, 2, 0x7F, 0x10,
                                  hand_size, hand_size, 0.0f, 0);
                if (part != 0)
                    part->texture = *g_particle_texture_table_l00.p[0x64 / 4];
                part = part_spawn_gravity_fade(g_hero.glow_pos[3], &g_zero_vector_l00, 2, 0x208020, -1, 0x7F, 0x10,
                                  hand_size, hand_size, 0.0f, 0);
                if (part != 0)
                    part->texture = *g_particle_texture_table_l00.p[0x64 / 4];
            }
        }
        lightning_strands_update(self);
        ref_L00_0040BA30_00(DrawBeamSegmentsOrRibbons, self);
        break;
    }
    if (self->position[0] < 2.0f || self->position[0] > 1021.0f ||
        self->position[1] < 2.0f || self->position[1] > 1021.0f ||
        self->position[2] < 2.0f || self->position[2] > 1021.0f)
        DeleteMoby(self);
}
