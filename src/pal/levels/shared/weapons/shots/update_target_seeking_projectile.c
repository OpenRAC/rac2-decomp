#include "names.h"
/* UpdateTargetSeekingProjectile_pal, the PAL copy of UpdateTargetSeekingProjectile: the same C, where rename weapon_start_health_drain becomes weapon_start_health_drain_pal; rename part_spawn_explosion_with_sparks becomes part_spawn_explosion_with_sparks_pal; rename part_spawn_owner_forward becomes part_spawn_owner_forward_pal; wrap vars- becomes accel (({e}) * 1.44f). */
/* Homing projectile update, in all 27 levels. A unit of its own for -ffast-math (min.s) and
 * -frac2-hazard-labels (the fast/slow arms' cross-jump lands on the mtc1 hazard nop). */

#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/ui.h"
#include "structs/moby.h"

extern void DeleteMoby(void *object);
extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);
extern void moby_forward_position_call(struct Moby *object, void *output, int mode);
extern TargetInfo *moby_get_target_info(struct Moby *moby);


typedef union Quad {
    VecQuad q;
    Vec4A v;
} Quad;

typedef struct MobyView {
    u8 pad0[0x10];
    Vec4A pos;              /* 0x10 */
    u8 state;                       /* 0x20 */
    u8 pad21[3];
    MobyClass *cls;            /* 0x24 */
    u8 pad28[8];
    union {
        u64 all;
        struct {
            u32 lo;
            u16 mode;
            u16 hi;
        } h;
    } flags;                        /* 0x30 */
    u8 pad38[0x30];
    struct Vars *vars;     /* 0x68 */
    u8 pad6C[0x2C];
    s32 alive;                      /* 0x98 */
    u8 pad9C[0xE];
    s16 oclass;                     /* 0xAA */
    u8 padAC[0xC];
    s32 b8;                         /* 0xB8 */
    u8 padBC[4];
    Vec4A m[3];             /* 0xC0 */
} MobyView;

typedef struct Vars {
    Vec4A vel;              /* 0x00 */
    Vec4A trail[4];         /* 0x10 */
    MobyView *target;          /* 0x50 */
    f32 f54;                        /* 0x54 */
    f32 wobble_z;                   /* 0x58 */
    f32 wobble;                     /* 0x5C */
    f32 speed;                      /* 0x60 */
    f32 spin;                       /* 0x64 */
    f32 max_speed;                  /* 0x68 */
    s16 flip;                       /* 0x6C */
    s16 effect;                     /* 0x6E */
    f32 accel;                      /* 0x70 */
    f32 damage;                     /* 0x74 */
    u8 b78;                         /* 0x78 */
    u8 b79;                         /* 0x79 */
    u8 spark;                       /* 0x7A */
    u8 fast;                        /* 0x7B */
    u8 locked;                      /* 0x7C */
    u8 trail_timer;                 /* 0x7D */
    u16 life;                       /* 0x7E */
} Vars;

typedef union Info {
    struct {
        Vec4A a;
        Vec4A b;
        /* Reused as the collision request tail before the direction is needed. */
        Vec4A direction;
    } v;
    struct {
        Vec4A direction;
        void *source;
        u32 flags;
        u8 kind;
        u8 count;
        u16 oclass;
        float damage;
        int repeats;
        float extra;
    } hit;
    struct {
        u8 pad0[0x10];
        struct Pair {
            void *p[2];
        } pair;
    } t;
} Info;

typedef struct Collide {
    u8 pad0[0xAA];
    u16 oclass;
} Collide;

extern MobyView *g_nearby_mobys_l00[];
extern s32 g_spherical_world_l00 __attribute__((sda));
extern s32 g_hollow_world_l00;
extern s32 g_turret_target_moby_l00 MACRO_ADDR;
extern CollisionHit g_collision_hit_l00;
extern struct Pair g_seeker_info_pair;

extern int coll_process_hit(float, void *, int, void *, int);
extern void make_hit_descriptor(void *, void *, int, float, void *);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, float, float, int);
extern int weapon_start_health_drain_pal(void *, int, int);
extern void ref_L00_003C9978_00(void (*)(MobyView *), void *);
extern void effect_update_in_state_one(MobyView *);
extern void moby_call_handler_on_inner_data(void *, void *);
extern void * part_spawn_owner_forward_pal(void *, void *, void *, int, int, float);

void UpdateTargetSeekingProjectile_pal(MobyView *self)
{
    Vec4A saved;
    Quad up;
    Quad off;
    Vec4A step;
    Info info;
    int life;
    int spark;
    int trail_timer;
    int fast_trail;
    Vars *vars;
    int i;

    off.q = 0;
    vars = self->vars;
    up.q = 0;
    off.v.x = -0.3f;
    up.v.z = 1.0f;
    off.v.w = 1.0f;

    switch (self->state) {
    case 0:
        self->state = 1;
        vars->flip = rand() % 2;
        vars->spin = 0.0f;
        vec_scale_to_length(self->m, &vars->vel, 1.0f);
        FastVecCross(&self->m[1], self->m, &up);
        vec_scale_to_length(&self->m[1], &self->m[1], 1.0f);
        FastVecCross(&self->m[2], &self->m[1], self->m);
        matrix_mul_vec3(&off, &off, self->m);
        vec_transform_or_copy(&self->pos, &self->pos);
        shop_trigger_current_state_effect(vars, vars);
        FastVecAdd(&off, &off, &self->pos);
        vec_scale_to_length(&step, &off, 0.01f);
        qcopy(vars->trail, &off);
        for (i = 0; i < 3; i++)
            FastVecAdd(&vars->trail[i + 1], &vars->trail[i], &step);
        vars->trail_timer = 2;
    case 1: {
        float dist;
        float travelled;
        int hit;

        vars->spin = vars->spin - 0.1f;
        if (vars->spin <= -8.0f)
            vars->spin = vars->spin + 8.0f;

        if (vars->target != 0 && vars->locked == 0) {
            if ((s8)vars->target->state < 0 || vars->target->alive == 0)
                vars->target = 0;
            if (vars->target == 0) {
                int n = coll_process_hit(15.0f, &self->pos, 0, self, 0);
                int i;

                /* The end test leaves by goto, so the break is the first exit expand_end_loop sees
                 * and the whole body rotates. It is then too long for jump.c to duplicate, which
                 * keeps retail's entry branch to the test. */
                for (i = 0;; i++) {
                    MobyView *m;
                    MobyClass *cls;
                    u16 *mode;
                    s16 *kind;
                    MobyView **found;

                    if (i >= n)
                        goto searched;
                    m = g_nearby_mobys_l00[i];
                    mode = &m->flags.h.mode;
                    if ((*mode & 0x1000) && m->oclass != 0xA7E && m != g_hero.moby) {
                        cls = m->cls;
                        kind = &cls->type;
                        if (*kind == 5) {
                            found = &vars->target;
                            *found = m;
                            break;
                        }
                    }
                }
            searched:;
            }
        }

        qcopy(&saved, &self->pos);
        vec_scale_to_length(self->m, &vars->vel, 1.0f);
        FastVecCross(&self->m[1], self->m, &up);
        vec_scale_to_length(&self->m[1], &self->m[1], 1.0f);
        FastVecCross(&self->m[2], &self->m[1], self->m);
        FastVecAdd(&self->pos, &self->pos, &vars->vel);
        life = vars->life;
        if (fast_dec_word_timer(&life) != 0) {
            self->state = 2;
            self->flags.h.mode |= 0x41;
        }
        vars->life = life;

        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            qcopy(&self->pos, &saved);
            self->state = 2;
            self->flags.h.mode |= 0x41;
        }

        off.v.x = -0.3f;
        off.v.w = 1.0f;
        off.v.y = 0.0f;
        off.v.z = 0.0f;
        matrix_mul_vec3(&off, &off, self->m);
        FastVecAdd(&off, &off, &self->pos);
        vec_transform_or_copy(&off, &off);
        self->m[1].y = self->m[1].y * 0.5f;
        self->m[2].z = self->m[2].z * 0.5f;

        if (coll_test_point(&self->pos, 0x10, self, 0.25f) != 0)
            hit = 1;
        else
            hit = CollLine(&saved, &self->pos, 0x10, self, 0) != 0;
        if (hit) {
            if ((Collide *)g_collision_hit_l00.moby != 0 && (((Collide *)g_collision_hit_l00.moby)->oclass == MOBY_CLASS_MINITURRET || ((Collide *)g_collision_hit_l00.moby)->oclass == MOBY_CLASS_MEGATURRET))
                hit = 0;
            if (hit) {
                int n = coll_process_hit(1.0f, &self->pos, 0, self, 0);
                int i;

                for (i = 0; i < n; i++) {
                    if (g_nearby_mobys_l00[i]->flags.all & 0x500000000000ULL) {
                        make_hit_descriptor(&info, self, 0x210000, vars->damage, vars);
                        info.hit.oclass = self->oclass;
                        info.hit.kind = 5;
                        info.hit.count = 3;
                        QueueMobyImpact(g_nearby_mobys_l00[i], &info);
                        weapon_start_health_drain_pal(g_nearby_mobys_l00[i], 0x40, self->b8);
                    }
                }
                part_spawn_explosion_with_sparks_pal(self, g_collision_hit_l00.pushed.i, 1.0f, 13.0f, 0);
                self->state = 2;
                self->flags.h.mode |= 0x41;
            }
        }

        vec_scale_to_length(&vars->vel, &vars->vel,
                      (vars->max_speed < vars->speed ? vars->max_speed : vars->speed) * PAL_SPEED(PER_SEC(1)));
        vars->speed = vars->speed + (vars->accel * 1.44f);

        if (vars->target != 0) {
            TargetInfo *health = ((float *)moby_get_target_info(vars->target));
            int n;

            moby_forward_position_call(vars->target, &info, 1);
            if ((float *)health != 0 && g_spherical_world_l00 == 0) {
                FastVecScale(&info.v.b, &vars->target->m[2], health->aim_height);
                FastVecAdd(&info.v.b, &info.v.b, &vars->target->pos);
            } else if (g_spherical_world_l00 != 0) {
                moby_call_handler_on_inner_data(self, &info.v.direction);
                vec_scale_to_length(&info.v.direction, &info.v.direction, 1.0f);
                FastVecAdd(&info.v.b, &info.v.direction, &vars->target->pos);
            } else {
                qcopy(&info.v.b, &vars->target->pos);
            }
            dist = fast_vec_dist(&self->pos, &info.v.b);
            if (vars->fast != 0) {
                if (dist < 1.5f)
                    dist = 0.0f;
            } else {
                if (dist < 0.25f)
                    dist = 0.0f;
            }
            n = g_spherical_world_l00;
            if (n == 0)
                n = g_hollow_world_l00;
            if (n == 0 && g_hero.magnet_mode == 0) {
                info.v.b.y += FastSin(vars->wobble) * (dist * 0.749f < 0.749f ? dist * 0.749f : 0.749f);
                info.v.b.x -= FastCos(vars->wobble) * (dist * 0.751f < 0.751f ? dist * 0.751f : 0.751f);
                info.v.b.z += (FastSin(vars->wobble_z) + 1.0f) * (dist * 0.5f < 0.5f ? dist * 0.5f : 0.5f);
            }
            if (vars->fast != 0)
                vec_turn_toward_target(&self->pos, vars, &info.v.b, &vars->f54, &info, 0, PAL_SPEED(0.03f), PAL_SPEED(0.2f), 0.0f, 1.0f);
            else
                vec_turn_toward_target(&self->pos, vars, &info.v.b, &vars->f54, &info, 0, PAL_SPEED(0.03f), PAL_SPEED(0.2f), 0.0f, 0.25f);
        }

        travelled = fast_vec_dist(&self->pos, &saved);
        info.v.a.w = -1.0f;
        spark = vars->spark;
        if (fast_dec_word_timer(&spark) != 0 || vars->spark == 0) {
            info.t.pair = g_seeker_info_pair;
            part_spawn_owner_forward_pal(self, &info, info.t.pair.p[vars->flip % 2], vars->b78, vars->b79, travelled * 0.5f);
            vars->flip++;
        }
        vars->spark = spark;
        vars->wobble = FastAddRotations(vars->wobble, math_random_float_range(0.01f, 0.1f));
        vars->wobble_z = fast_subtract_rotations(vars->wobble_z, math_random_float_range(0.025f, 0.25f));
        fast_trail = g_turret_target_moby_l00;
        trail_timer = vars->trail_timer;
        if (fast_trail != 0) {
            for (i = 3; i > 0; i--) {
                qcopy(&vars->trail[i], &vars->trail[i - 1]);
                vec_transform_or_copy(&vars->trail[i], &vars->trail[i]);
            }
            qcopy(vars->trail, &off);
        } else if (fast_dec_word_timer(&trail_timer) != 0) {
            for (i = 3; i > 0; i--)
                qcopy(&vars->trail[i], &vars->trail[i - 1]);
            qcopy(vars->trail, &off);
            trail_timer = 2;
        }
        vars->trail_timer = trail_timer;
        for (i = 2; i >= 0; i--)
            ;
        break;
    }
    case 2:
        effect_slot_free(vars->effect);
        DeleteMoby(self);
        return;
    }

    if (self != 0) {
        if (self->state != MOBY_FREE) {
            if (self->state != MOBY_DELETED) {
                vec_transform_or_copy(&self->pos, &self->pos);
                shop_trigger_current_state_effect(vars, vars);
                part_steer_effect_direction(vars->effect, vars, 0);
            }
        }
    }
    ref_L00_003C9978_00(effect_update_in_state_one, self);
}
