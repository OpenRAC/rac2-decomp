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
    int unk_48, unk_4C, unk_50, hit, unk_58;
    float tolerance;
} SweepQuery;
typedef struct HitQuery {
    float pos[3], radius;
    void *owner;
    unsigned flags;
    unsigned char type, active;
    unsigned short class_id;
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

/* func_PAL_L00_00403780, the PAL copy of func_L00_003FEEA0: the same C at 50 Hz, where the life 50
   becomes 42, the steps 0.0040555559f, 0.05235989f and 0.10471977f become 0.00584f, 0.062831864f and
   0.12566373f, the timer takes the 5/6 scale and the two per-frame factors (x - 1.0f) take 1.2f.
   The three initial values on result, kind and swept give gcse its 193 buckets: self + 0x10 then
   numbers ahead of the workspace's tmp, as retail's spill slots have them. */
void bouncing_l00_shot_update_pal(Moby *self)
{
    EffectState *state = self->pvars;
    EffectWorkspace work;
    int i, result = 0, kind = 0, swept = 0;
    float radius, extra, speed, scale;
    float fade_radius;
    int remaining;
    void **targets;
    gravity_get_up_direction(self->position, work.normal.f, 1);
    vec_transform_or_copy(self->position, self->position);
    switch ((unsigned char)(s8)self->state) {
    case 0:
        qcopy(work.old.f, self->position);
        FastVecAdd(self->position, self->position, state);
        part_steer_effect_direction(state->rotation, state, 0);
        vec_add_object_direction_scaled(self->position, state, 0.00584f);
        fast_dec_word_timer(&state->trail);
        if (state->trail) {
            for (i = 0; i < 3; i++) {
                int id;
                EffectParticle *spark;
                float spark_speed;
                float unused_f;
                float third = 0.33329999446868896f;
                float one = 1.0f;
                *(EffectQuad *)work.tmp.f = *(EffectQuad *)self->position;
                LerpVector4(work.params.point.f, work.old.f, work.tmp.f, IntToFloat(i) * third);
                id = math_random_int_below(6);
                if (math_random_int_below(2)) {
                    id = -id;
                }
                spark_speed = (float)state->trail / IntToFloat(42) * 65000.0f + 10000.0f;
                spark = SpawnSpinningSparkParticle(work.params.point.f, 0.025f, one, one, id, g_default_vector, spark_speed, 0x80808080, 1);
                if (spark) {
                    short life = 42;
                    EffectParticleExtension *extension = (EffectParticleExtension *)(spark + 1);
                    spark->life = life;
                    extension->mode = 2;
                    extension->alpha = 127;
                    { int life_byte = spark->life & 0xFF; extension->life = life_byte; }
                }
            }
        }
        __builtin_memcpy(work.params.excluded, g_bouncing_shot_excluded_ids, 8);
        extra = 1.5f;
        if ((float)state->bounces == 3.0f) {
            extra = 0.0f;
        }
        radius = g_bouncing_shot_radius;
        if (state->charged) {
            radius = g_bouncing_shot_alt_radius;
        }
        qcopy(work.query.start.f, work.old.f);
        qcopy(work.query.end.f, self->position);
        qcopy(work.query.delta.f, state);
        work.query.params = work.params.excluded;
        work.query.owner = self;
        work.query.mode = 2;
        work.query.radius = radius;
        work.query.scale = (g_bouncing_shot_query_scale - 1.0f) * 1.2f + 1.0f;
        work.query.extra = extra;
        work.query.unk_48 = 0;
        work.query.unk_4C = 0;
        work.query.unk_58 = 0;
        swept = CollideSweptSphere(&work.query);
        kind = weapon_get_group(work.query.hit);
        if (swept > 0 && (unsigned)(kind - 1) < 2) {
            shot_spawn_fragments(self);
            DeleteMoby(self);
            return;
        }
        qcopy(self->position, work.query.end.f);
        qcopy(state, work.query.delta.f);
        vec_rotate_by_quaternion(self->rot_rows, self->rot_rows, state->axis.f);
        vec_rotate_by_quaternion(self->rot_rows[1], self->rot_rows[1], state->axis.f);
        vec_rotate_by_quaternion(self->rot_rows[2], self->rot_rows[2], state->axis.f);
        work.hit.owner = self;
        work.hit.flags = 0x830000;
        { EffectPlayer *entry = &g_weapon_l00_table[g_bouncer_weapon_index[0]]; work.hit.scale = entry->scale; }
        work.hit.enabled = 1;
        qcopy(work.hit.pos, state);
        vec_scale_to_length(work.hit.pos, work.hit.pos, 1.0f);
        work.hit.type = 3;
        work.hit.radius = 5627.9248046875f;
        work.hit.class_id = (u16)self->oclass;
        work.hit.active = 1;
        result = coll_process_hit(self->position, 1, g_hero_moby[0], &work.hit, radius + 0.1f);
        if (result) {
            if (state->charged) {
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
            qcopy(work.tmp.f, state);
            work.tmp.f[2] = 0;
            FastVecCross(work.tmp.f, work.tmp.f, work.normal.f);
            vec_scale_to_length(work.tmp.f, work.tmp.f, 1.0f);
            math_build_axis_angle_quat(state->axis.f, work.tmp.f, math_random_float_range(0.062831864f, 0.12566373f));
            PlayMobySound(1, 0, self);
            state->bounces += 1;
            if (state->bounces >= 4) {
                qcopy(self->position, g_collision_position);
                self->state = 1;
                state->timer = ((s32)(g_bouncing_shot_timer) * 5 + 2) / 6;
                speed = g_bouncing_shot_fade_radius * 0.062831864f;
                if (state->charged) {
                    speed *= g_bouncing_shot_speed_scale;
                }
                moby_forward_position_call(self, work.offset.f, 1);
                scale = FastVecDot(work.offset.f, state);
                FastVecScale(work.step.f, work.offset.f, scale);
                FastVecSub(state, state, work.step.f);
                vec_scale_to_length(state, state, speed);
                qcopy(state->axis.f, work.tmp.f);
                state->axis.f[3] = 0.062831864f;
            }
        }
        break;
    case 1:
        FastVecAdd(self->position, self->position, state);
        math_build_axis_angle_quat(work.old.f, state->axis.f, state->axis.f[3]);
        vec_rotate_by_quaternion(self->rot_rows, self->rot_rows, work.old.f);
        vec_rotate_by_quaternion(self->rot_rows[1], self->rot_rows[1], work.old.f);
        vec_rotate_by_quaternion(self->rot_rows[2], self->rot_rows[2], work.old.f);
        scale = (g_bouncing_shot_scale - 1.0f) * 1.2f + 1.0f;
        state->axis.f[3] *= scale;
        FastVecScale(state, state, scale);
        if (fast_dec_word_timer(&state->timer)) {
            shot_spawn_fragments(self);
            DeleteMoby(self);
            return;
        }
        break;
    }
    fade_radius = g_bouncing_shot_fade_radius;
    if (state->charged) {
        fade_radius *= g_bouncing_shot_speed_scale;
    }
    if (g_hero_locked_flag[0] == 0 && g_hero_action_blocked_flag[0] == 0) {
        part_queue_ground_shadow(self, fade_radius);
    }
}
