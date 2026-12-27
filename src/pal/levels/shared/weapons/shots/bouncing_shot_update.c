#include "common.h"
#include "structs/particle.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/move_query.h"
#include "pvars/shot_spawn.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/weapons.h"

typedef struct EffectParticleExtension {
    int color, mode;
    short spin;
    unsigned char alpha, life;
} EffectParticleExtension;
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, unsigned, int);
extern Vec4 g_zero_vector_l00 MACRO_ADDR;

extern int coll_process_hit(void *, int, void *, void *, float);
extern unsigned char g_bouncer_weapon_index[];
extern Moby *g_nearby_mobys_l00[];
extern int g_spherical_world_l00[] MACRO_ADDR, g_hollow_world_l00[] MACRO_ADDR;
extern float g_bouncing_shot_query_scale __attribute__((sda));
extern float g_bouncing_shot_fade_radius __attribute__((sda));
extern float g_bouncing_shot_radius __attribute__((sda));
extern float g_bouncing_shot_speed_scale __attribute__((sda));
extern float g_bouncing_shot_alt_radius __attribute__((sda));
extern float g_bouncing_shot_scale __attribute__((sda));
extern int g_bouncing_shot_timer __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern unsigned char g_bouncing_shot_excluded_ids[8] NOT_SDA;

typedef struct EffectWorkspace {
    Vec4 normal, old;
    union { Vec4 point; int excluded[2]; } params;
    Vec4 tmp;
    MoveQuery query;
    HitInfo hit;
    Vec4 offset, step;
} EffectWorkspace;

/* bouncing_shot_update_l00_pal, the PAL copy of bouncing_shot_update_l00: the same C at 50 Hz, where the life 50
   becomes 42, the steps 0.004055556f, 0.05235989f and 0.10471977f become 0.00584f, 0.062831864f and
   0.12566373f, the timer takes the 5/6 scale and the two per-frame factors (x - 1.0f) take 1.2f.
   The three initial values on result, kind and swept give gcse its 193 buckets: self + 0x10 then
   numbers ahead of the workspace's tmp, as retail's spill slots have them. */
void bouncing_shot_update_l00_pal(Moby *self)
{
    ShotSpawnVars *shot = self->pvars;
    EffectWorkspace work;
    int i, result = 0, kind = 0, swept = 0;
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
        part_steer_effect_direction(shot->effect_slot, shot, 0);
        vec_add_object_direction_scaled(self->position, shot, 0.00584f);
        fast_dec_word_timer(&shot->trail);
        if (shot->trail) {
            for (i = 0; i < 3; i++) {
                int id;
                Particle *particle;
                float x;
                float unused_f;
                float third = 0.3333f;
                vec_copy(work.tmp.f, self->position);
                LerpVector4(work.params.point.f, work.old.f, work.tmp.f, IntToFloat(i) * third);
                id = math_random_int_below(6);
                if (math_random_int_below(2)) {
                    id = -id;
                }
                x = (float)shot->trail / IntToFloat(42) * 65000.0f + 10000.0f;
                particle = SpawnSpinningSparkParticle(work.params.point.f, 0.025f, 1.0f, 1.0f, id, &g_zero_vector_l00, x, 0x80808080, 1);
                if (particle) {
                    short life = 42;
                    EffectParticleExtension *extension = (EffectParticleExtension *)particle->data;
                    particle->timer = life;
                    extension->mode = 2;
                    extension->alpha = 127;
                    { int life_byte = particle->timer & 0xFF; extension->life = life_byte; }
                }
            }
        }
        __builtin_memcpy(work.params.excluded, g_bouncing_shot_excluded_ids, 8);
        extra = 1.5f;
        if ((float)shot->bounces == 3.0f) {
            extra = 0.0f;
        }
        radius = g_bouncing_shot_radius;
        if (shot->mode) {
            radius = g_bouncing_shot_alt_radius;
        }
        qcopy(work.query.start.f, work.old.f);
        qcopy(work.query.end.f, self->position);
        qcopy(work.query.velocity.f, shot);
        work.query.ignored = work.params.excluded;
        work.query.moby = self;
        work.query.ignored_count = 2;
        work.query.radius = radius;
        work.query.friction = (g_bouncing_shot_query_scale - 1.0f) * 1.2f + 1.0f;
        work.query.bounce = extra;
        work.query.flags = 0;
        work.query.mask = 0;
        work.query.gravity = 0;
        swept = CollideSweptSphere(&work.query);
        kind = weapon_get_group(work.query.surface);
        if (swept > 0 && (unsigned)(kind - 1) < 2) {
            shot_spawn_fragments(self);
            DeleteMoby(self);
            return;
        }
        qcopy(self->position, work.query.end.f);
        qcopy(shot, work.query.velocity.f);
        vec_rotate_by_quaternion(self->rot_rows, self->rot_rows, shot->axis.f);
        vec_rotate_by_quaternion(self->rot_rows[1], self->rot_rows[1], shot->axis.f);
        vec_rotate_by_quaternion(self->rot_rows[2], self->rot_rows[2], shot->axis.f);
        work.hit.source = self;
        work.hit.flags = 0x830000;
        { WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_bouncer_weapon_index[0]].is_weapon; work.hit.damage = entry->damage; }
        work.hit.has_push = 1;
        qcopy(work.hit.push.f, shot);
        vec_scale_to_length(work.hit.push.f, work.hit.push.f, 1.0f);
        work.hit.kind = 3;
        work.hit.push.f[3] = HIT_PUSH_MARK;
        work.hit.source_class = (u16)self->oclass;
        work.hit.strength = 1;
        result = coll_process_hit(self->position, 1, g_hero.moby, &work.hit, radius + 0.1f);
        if (result) {
            if (shot->mode) {
                if (result > 0) {
                    targets = g_nearby_mobys_l00;
                    remaining = result;
                    do {
                        StartAttachedEffect(*targets, 0x4C, self->parent);
                        targets++;
                    } while (--remaining);
                }
            } else {
                if (result > 0) {
                    targets = g_nearby_mobys_l00;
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
            math_build_axis_angle_quat(shot->axis.f, work.tmp.f, math_random_float_range(PAL_SPEED(PER_SEC(DEG(180))), PAL_SPEED(PER_SEC(DEG(360)))));
            PlayMobySound(1, 0, self);
            shot->bounces += 1;
            if (shot->bounces >= 4) {
                qcopy(self->position, g_collision_hit_l00.pushed.i);
                self->state = 1;
                shot->unk_20 = PAL_FRAMES(g_bouncing_shot_timer);
                speed = g_bouncing_shot_fade_radius * PAL_SPEED(PER_SEC(DEG(180)));
                if (shot->mode) {
                    speed *= g_bouncing_shot_speed_scale;
                }
                moby_forward_position_call(self, work.offset.f, 1);
                scale = FastVecDot(work.offset.f, shot);
                FastVecScale(work.step.f, work.offset.f, scale);
                FastVecSub(shot, shot, work.step.f);
                vec_scale_to_length(shot, shot, speed);
                qcopy(shot->axis.f, work.tmp.f);
                shot->axis.f[3] = PAL_SPEED(PER_SEC(DEG(180)));
            }
        }
        break;
    case 1:
        FastVecAdd(self->position, self->position, shot);
        math_build_axis_angle_quat(work.old.f, shot->axis.f, shot->axis.f[3]);
        vec_rotate_by_quaternion(self->rot_rows, self->rot_rows, work.old.f);
        vec_rotate_by_quaternion(self->rot_rows[1], self->rot_rows[1], work.old.f);
        vec_rotate_by_quaternion(self->rot_rows[2], self->rot_rows[2], work.old.f);
        scale = (g_bouncing_shot_scale - 1.0f) * 1.2f + 1.0f;
        shot->axis.f[3] *= scale;
        FastVecScale(shot, shot, scale);
        if (fast_dec_word_timer(&shot->unk_20)) {
            shot_spawn_fragments(self);
            DeleteMoby(self);
            return;
        }
        break;
    }
    fadeRadius = g_bouncing_shot_fade_radius;
    if (shot->mode) {
        fadeRadius *= g_bouncing_shot_speed_scale;
    }
    if (g_spherical_world_l00[0] == 0 && g_hollow_world_l00[0] == 0) {
        part_queue_ground_shadow(self, fadeRadius);
    }
}
