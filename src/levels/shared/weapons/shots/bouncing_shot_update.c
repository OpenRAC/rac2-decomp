#include "common.h"
#include "structs/moby.h"

extern void vec_transform_or_copy(void *, void *);
extern int fast_dec_word_timer(void *);
extern void DeleteMoby(void *);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern float IntToFloat(int);
extern void FastVecScale(void *, void *, float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
typedef struct EffectParticle {
    unsigned char prefix[10];
    short life;
    unsigned char gap[20];
} EffectParticle;
typedef struct EffectParticleExtension {
    int color, mode;
    short spin;
    unsigned char alpha, life;
} EffectParticleExtension;
extern EffectParticle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, unsigned, int);
extern float g_default_vector[4] MACRO_ADDR;


extern void gravity_get_up_direction(void *, void *, int);
extern void moby_forward_position_call(void *, void *, int);
extern void part_steer_effect_direction(int, void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern void LerpVector4(void *, void *, void *, float);
extern int CollideSweptSphere(void *);
extern int weapon_get_group(int);
extern int coll_process_hit(void *, int, void *, void *, float);
extern int StartAttachedEffect(void *, int, void *);
extern int PlayMobySound(int, int, void *);
extern void shot_spawn_fragments(void *);
extern void part_queue_ground_shadow(void *, float);
extern float FastVecDot(void *, void *);
extern unsigned char g_bouncer_weapon_index[];
typedef struct EffectPlayer {
    unsigned char prefix[0x70];
    float scale;
    unsigned char suffix[0x6C];
} EffectPlayer;
extern EffectPlayer g_weapon_l00_table[];
extern void *g_hero_moby[];
extern void *g_area_hit_targets[];
extern int g_hero_locked_flag[] MACRO_ADDR, g_hero_action_blocked_flag[] MACRO_ADDR;
extern float g_bouncing_shot_query_scale __attribute__((sda));
extern float g_bouncing_shot_fade_radius __attribute__((sda));
extern float g_bouncing_shot_radius __attribute__((sda));
extern float g_bouncing_shot_speed_scale __attribute__((sda));
extern float g_bouncing_shot_alt_radius __attribute__((sda));
extern float g_bouncing_shot_scale __attribute__((sda));
extern int g_bouncing_shot_timer __attribute__((sda));
extern char g_collision_position[];
extern unsigned char g_bouncing_shot_excluded_ids[8] NOT_SDA;

typedef int EffectQuad __attribute__((mode(TI)));
typedef union EffectVector { EffectQuad quad; float f[4]; } EffectVector;
typedef struct EffectState {
    EffectVector velocity, axis;
    int timer, bounces, trail, charged, rotation;
} EffectState;
typedef struct SweepQuery {
    EffectVector start, end, delta;
    void *owner;
    int *params;
    int mode;
    float radius, scale, extra;
    int field48, field4c, field50, hit, field58;
    float tolerance;
} SweepQuery;
typedef struct HitQuery {
    float pos[3], radius;
    void *owner;
    unsigned flags;
    unsigned char type, active;
    unsigned short classId;
    float scale;
    int enabled;
} HitQuery;

typedef struct EffectWorkspace {
    EffectVector normal, old;
    union { EffectVector point; int excluded[2]; } params;
    EffectVector tmp;
    SweepQuery query;
    HitQuery hit;
    EffectVector offset, step;
} EffectWorkspace;

/* Per-frame update of a bouncing weapon shot: it flies, bounces off walls, hurts what it hits and bursts into fragments. */
void bouncing_l00_shot_update(Moby *self)
{
    EffectState *shot = self->pvars;
    EffectWorkspace work;
    int i, result, kind, swept;
    float radius, extra, speed, scale;
    float fadeRadius;
    int remaining;
    void **targets;
    gravity_get_up_direction(self->position, work.normal.f, 1);
    vec_transform_or_copy(self->position, self->position);
    switch ((unsigned char)(s8)self->state) {
    case 0:
        qcopy(work.old.f, self->position);
        FastVecAdd(self->position, self->position, shot);
        part_steer_effect_direction(shot->rotation, shot, 0);
        vec_add_object_direction_scaled(self->position, shot, 0.004055555909872055f);
        fast_dec_word_timer(&shot->trail);
        if (shot->trail) {
            for (i = 0; i < 3; i++) {
                int id;
                EffectParticle *particle;
                float x;
                float f;
                float third = 0.33329999446868896f;
                float one = 1.0f;
                *(EffectQuad *)work.tmp.f = *(EffectQuad *)self->position;
                LerpVector4(work.params.point.f, work.old.f, work.tmp.f, IntToFloat(i) * third);
                id = math_random_int_below(6);
                if (math_random_int_below(2)) {
                    id = -id;
                }
                x = (float)shot->trail / IntToFloat(50) * 65000.0f + 10000.0f;
                particle = SpawnSpinningSparkParticle(work.params.point.f, 0.025f, one, one, id, g_default_vector, x, 0x80808080, 1);
                if (particle) {
                    short life = 50;
                    EffectParticleExtension *extension = (EffectParticleExtension *)(particle + 1);
                    particle->life = life;
                    extension->mode = 2;
                    extension->alpha = 127;
                    { int life_byte = particle->life & 0xFF; extension->life = life_byte; }
                }
            }
        }
        __builtin_memcpy(work.params.excluded, g_bouncing_shot_excluded_ids, 8);
        extra = 1.5f;
        if ((float)shot->bounces == 3.0f) {
            extra = 0.0f;
        }
        radius = g_bouncing_shot_radius;
        if (shot->charged) {
            radius = g_bouncing_shot_alt_radius;
        }
        qcopy(work.query.start.f, work.old.f);
        qcopy(work.query.end.f, self->position);
        qcopy(work.query.delta.f, shot);
        work.query.params = work.params.excluded;
        work.query.owner = self;
        work.query.mode = 2;
        work.query.radius = radius;
        work.query.scale = (g_bouncing_shot_query_scale - 1.0f) + 1.0f;
        work.query.extra = extra;
        work.query.field48 = 0;
        work.query.field4c = 0;
        work.query.field58 = 0;
        swept = CollideSweptSphere(&work.query);
        kind = weapon_get_group(work.query.hit);
        if (swept > 0 && (unsigned)(kind - 1) < 2) {
            shot_spawn_fragments(self);
            DeleteMoby(self);
            return;
        }
        qcopy(self->position, work.query.end.f);
        qcopy(shot, work.query.delta.f);
        vec_rotate_by_quaternion(self->rot_rows, self->rot_rows, shot->axis.f);
        vec_rotate_by_quaternion(self->rot_rows[1], self->rot_rows[1], shot->axis.f);
        vec_rotate_by_quaternion(self->rot_rows[2], self->rot_rows[2], shot->axis.f);
        work.hit.owner = self;
        work.hit.flags = 0x830000;
        { EffectPlayer *pl = &g_weapon_l00_table[g_bouncer_weapon_index[0]]; work.hit.scale = pl->scale; }
        work.hit.enabled = 1;
        qcopy(work.hit.pos, shot);
        vec_scale_to_length(work.hit.pos, work.hit.pos, 1.0f);
        work.hit.type = 3;
        work.hit.radius = 5627.9248046875f;
        work.hit.classId = (u16)self->oclass;
        work.hit.active = 1;
        result = coll_process_hit(self->position, 1, g_hero_moby[0], &work.hit, radius + 0.1f);
        if (result) {
            if (shot->charged) {
                if (result > 0) {
                    targets = g_area_hit_targets;
                    remaining = result;
                    do {
                        StartAttachedEffect(*targets, 0x4C, self->parent);
                        targets++;
                    } while (--remaining);
                }
            } else {
                if (result > 0) {
                    targets = g_area_hit_targets;
                    remaining = result;
                    do {
                        StartAttachedEffect(*targets, 0x25, self->parent);
                        targets++;
                    } while (--remaining);
                }
            }
            shot_spawn_fragments(self);
            DeleteMoby(self);
            return;
        }
        if (swept > 0) {
            qcopy(work.tmp.f, shot);
            work.tmp.f[2] = 0;
            FastVecCross(work.tmp.f, work.tmp.f, work.normal.f);
            vec_scale_to_length(work.tmp.f, work.tmp.f, 1.0f);
            math_build_axis_angle_quat(shot->axis.f, work.tmp.f, math_random_float_range(0.05235988646745682f, 0.10471977293491364f));
            PlayMobySound(1, 0, self);
            shot->bounces += 1;
            if (shot->bounces >= 4) {
                qcopy(self->position, g_collision_position);
                self->state = 1;
                shot->timer = g_bouncing_shot_timer;
                speed = g_bouncing_shot_fade_radius * 0.05235988646745682f;
                if (shot->charged) {
                    speed *= g_bouncing_shot_speed_scale;
                }
                moby_forward_position_call(self, work.offset.f, 1);
                scale = FastVecDot(work.offset.f, shot);
                FastVecScale(work.step.f, work.offset.f, scale);
                FastVecSub(shot, shot, work.step.f);
                vec_scale_to_length(shot, shot, speed);
                qcopy(shot->axis.f, work.tmp.f);
                shot->axis.f[3] = 0.05235988646745682f;
            }
        }
        break;
    case 1:
        FastVecAdd(self->position, self->position, shot);
        math_build_axis_angle_quat(work.old.f, shot->axis.f, shot->axis.f[3]);
        vec_rotate_by_quaternion(self->rot_rows, self->rot_rows, work.old.f);
        vec_rotate_by_quaternion(self->rot_rows[1], self->rot_rows[1], work.old.f);
        vec_rotate_by_quaternion(self->rot_rows[2], self->rot_rows[2], work.old.f);
        scale = (g_bouncing_shot_scale - 1.0f) + 1.0f;
        shot->axis.f[3] *= scale;
        FastVecScale(shot, shot, scale);
        if (fast_dec_word_timer(&shot->timer)) {
            shot_spawn_fragments(self);
            DeleteMoby(self);
            return;
        }
        break;
    }
    fadeRadius = g_bouncing_shot_fade_radius;
    if (shot->charged) {
        fadeRadius *= g_bouncing_shot_speed_scale;
    }
    if (g_hero_locked_flag[0] == 0 && g_hero_action_blocked_flag[0] == 0) {
        part_queue_ground_shadow(self, fadeRadius);
    }
}
