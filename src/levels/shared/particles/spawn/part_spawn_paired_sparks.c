#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/glow_rings.h"
#include "structs/hit_descriptor.h"
#include "vector_math.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union {
    Quadword q;
    float f[4];
} Vec;

/* The part of a moby's class that this file reads. */
typedef struct {
    u8 unk_00[0x0F];
    /* 0x0F */ u8 unk_0F; /* not 0: its mobys get flag 0x400 */
    /* 0x10 */ s32 collision; /* the start of Moby.collision */
    u8 unk_14[0x10];
    /* 0x24 */ f32 scale;
    u8 unk_28[0x18];
    /* 0x40 */ s32 unk_40; /* not 0: its mobys get flag 0x10 */
    /* 0x44 */ u16 flags; /* the start of Moby.flags */
} MobyClass;

#define MOBY_CLASS_OF(moby) ((MobyClass *)(moby)->pclass)

/* The keys of a path, all the same distance apart. */
typedef struct {
    /* 0x00 */ s32 count;
    u8 unk_04[0xC];
    /* 0x10 */ f32 keys[2][4]; /* there are count of them. w of the first: the distance between two */
} Route;

#define ROUTE_STEP(route) ((route)->keys[0][3])

extern void *part_find_owned_effect_slot(Moby *moby, int flag_mask, int keep_hit);
extern void gfx_start_color_fade(Moby *moby, void *fade);
extern void gfx_update_color_fade(Moby *moby, void *fade);
extern int moby_count_group_not_in_state(int group, int state);
extern void func_002A0F48(void *moby); /* these two set up a new moby (assumed) */
extern void func_002A05A8(void *moby);

/* ---- The sparks ---- */

#define ANGLE_60 1.0471977f /* 60 degrees */
#define PER_FRAME 0.0166666675f /* 1 / 60: the speeds are in units a second */
#define SPARK_LIFE 60 /* frames */
#define SPARK_GRAVITY 0.002f

extern char g_tether_zero_vec[]; /* the camera's position, not a zero (assumed) */
extern Particle *part_spawn_ground_effect(void *position, int life, float end_size, float start_size,
                                          unsigned int color, int turn, int spin_speed, void *velocity, int carry,
                                          float gravity);

/* Throws count pairs of sparks up and towards the camera, a green one and a smaller white one that spins the other
   way. The caller's position moves a little with each pair. */
void part_l04_spawn_paired_sparks(float *position, int count)
{
    float velocity[4], point[4], to_camera[4], axis[4], offset[4];
    float size, angle;
    int i;
    int side;
    Particle *particle;

    FastVecSub(to_camera, g_tether_zero_vec, position);
    vec_scale_to_length(offset, to_camera, 0.3f);
    to_camera[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        side = math_random_int_below(2);
        if (!side) {
            side--;
        }
        angle = math_random_float_range(-ANGLE_60, ANGLE_60);
        math_apply_axis_rotation_to_quat(velocity, to_camera, axis, angle);
        vec_scale_to_length(velocity, velocity, math_random_float_range(0.05f, 3.0f) * PER_FRAME);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * PER_FRAME;
        FastVecAdd(point, position, offset);
        position[0] += math_random_signed_float_range(0, 0.15f);
        position[1] += math_random_signed_float_range(0, 0.15f);
        position[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(point, SPARK_LIFE, size * 0.1f, size, 0x80CA00CB, 0, side, velocity, 0,
                                            SPARK_GRAVITY);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        particle = part_spawn_ground_effect(point, SPARK_LIFE, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -side,
                                            velocity, 0, SPARK_GRAVITY);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}

/* ---- Mobys that make other mobys ---- */

/* Creates a moby of a class where its parent is, turned the same way. scale_factor is of the class's own scale.
   Returns it, or 0. */
void *moby_spawn_at_parent_pose(Moby *parent, int oclass, float scale_factor)
{
    Moby *child = CreateMoby(oclass);

    if (child != 0) {
        child->update_dist = 0xFF;
        child->in_view = 1;
        child->draw_dist = 0xFF;
        child->state = 0;
        child->scale = MOBY_CLASS_OF(child)->scale * scale_factor;
        *(Quadword *)child->position = *(Quadword *)parent->position;
        *(Quadword *)child->rot = *(Quadword *)parent->rot;
        child->lod_dist = 1;
        func_002A0F48(child);
    }
    return child;
}

#define SPAWNER_SLOTS 20

/* The own data of a moby that hands out children. */
typedef struct {
    u8 unk_00[0x81];
    /* 0x81 */ u8 child_count;
    u8 unk_82;
    /* 0x83 */ u8 has_small_children; /* they start at a tenth of their scale */
    /* 0x84 */ s32 group; /* the group the children come from */
    u8 unk_88[0x18];
    /* 0xA0 */ Moby *slots[SPAWNER_SLOTS];
} SpawnerVars;

/* What ref_L04_003EDD40_02 returns for a moby. */
typedef struct {
    u8 unk_00[0x68];
    /* 0x68 */ s16 unk_68;
    u8 unk_6A[2];
    /* 0x6C */ s32 unk_6C;
    u8 unk_70[0x24];
    /* 0x94 */ s32 unk_94;
} ChildState;

/* What ref_L04_003EDD40_05 returns for a moby. */
typedef struct {
    /* 0x00 */ f32 health; /* (assumed) */
    /* 0x04 */ s16 max_health; /* (assumed) */
    u8 unk_06[0x1A];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
} ChildInfo;

/* KEPT: retail's linker names. What each one is in level 4: */
extern int ref_L04_003EDD40_00(Moby **out, int group, int a2, int a3); /* GetFirstMobyInGroup */
extern void ref_L04_003EDD40_01(Moby *moby); /* update_moby_animation_state */
extern ChildState *ref_L04_003EDD40_02(Moby *moby); /* return_l00_zero */
extern void ref_L04_003EDD40_03(Moby *moby); /* hero_copy_field_to_moby */
extern void ref_L04_003EDD40_04(Moby *moby); /* func_002A0F48 */
extern ChildInfo *ref_L04_003EDD40_05(Moby *moby); /* moby_get_private_value_0 */
extern void ref_L04_003EDD40_06(char *format, int a1, int a2); /* STUB_printf */
extern char g_spawn_child_failed_format[];
extern int ref_L04_003EDD40_08[] __attribute__((sda)); /* a number for the message */

/* Takes the first free moby of the parent's group, sets it up from its class at a position and counts it as a child.
   Returns it, or 0 when there is no parent or no moby is left, which is reported. */
Moby *SpawnChildMoby(Moby *parent, Vec *position)
{
    Moby *child;
    Moby *result;
    SpawnerVars *vars;
    ChildInfo *info;
    Quadword start_copy;
    float *start = (float *)&start_copy;

    *(Quadword *)start = position->q;
    if (!parent) {
        return 0;
    }
    result = 0;
    vars = parent->pvars;
    child = 0;
    if (!ref_L04_003EDD40_00(&child, vars->group, 1, 1)) {
        vars->child_count++;
        {
            Moby *copy = child;

            qcopy(copy->position, start);
            copy->position[3] = 0;
        }
        child->state = 0;
        child->unk_BC = 0;
        child->flags = MOBY_CLASS_OF(child)->flags;
        child->scale = MOBY_CLASS_OF(child)->scale;
        child->update_dist = 0xFF;
        child->draw_dist = 0xFF;
        child->in_view = 1;
        child->frame = 0;
        child->next_frame = 0;
        child->seq = 0;
        child->next_seq = 0;
        ref_L04_003EDD40_01(child);
        if (MOBY_CLASS_OF(child)->unk_40) {
            child->flags |= 0x10;
        }
        if (MOBY_CLASS_OF(child)->unk_0F) {
            child->flags |= 0x400;
        }
        child->occlusion = 0x7F80;
        child->bounds_frame = 0xFF;
        child->lod_dist = 0xFF;
        child->hit_slot = MOBY_NO_HIT;
        if (vars->has_small_children) {
            child->scale = MOBY_CLASS_OF(child)->scale * 0.1f;
        }
        {
            ChildState *child_state = ref_L04_003EDD40_02(child);

            if (child_state) {
                child_state->unk_94 = 0;
                child_state->unk_68 = 0;
                child_state->unk_6C = 0;
            }
        }
        child->parent = parent;
        child->collision = MOBY_CLASS_OF(child)->collision;
        ref_L04_003EDD40_03(child);
        ref_L04_003EDD40_04(child);
        result = child;
        info = ref_L04_003EDD40_05(result);
        if (info) {
            info->unk_24 = 0;
            info->unk_20 = 0;
            info->health = (float)info->max_health;
        }
        child->unk_7E[1] = 0;
    } else {
        ref_L04_003EDD40_06(g_spawn_child_failed_format, parent->uid, ref_L04_003EDD40_08[0]);
    }
    return result;
}

/* The own data of the moby below, as far as this file reads it. */
typedef struct {
    u8 unk_00[0x50];
    /* 0x50 */ u8 fade[7]; /* what gfx_start_color_fade works on */
    /* 0x57 */ u8 fade_strength; /* a part of the fade (assumed) */
} HitFadeVars;

/* Puts a moby in state 2 with a flash when a hit waits for it, and takes the flash one step further. */
void moby_start_timed_effect(Moby *moby, HitFadeVars *vars)
{
    if (part_find_owned_effect_slot(moby, 0x10000, 0) != 0) {
        moby->state = 2;
        vars->fade_strength = 120;
        gfx_start_color_fade(moby, vars->fade);
    }
    moby->hit_slot = MOBY_NO_HIT;
    gfx_update_color_fade(moby, vars->fade);
}

/* Counts the children of a spawner: the mobys left in its group and those of class 2918 in its slots. Returns the last
   free slot, or -1. */
int moby_count_slot_objects_find_free(Moby *moby, SpawnerVars *vars_arg)
{
    SpawnerVars *vars = vars_arg;
    int i;
    int last_free = -1;

    vars->child_count = moby_count_group_not_in_state(vars->group, -1);
    for (i = 0; i < SPAWNER_SLOTS; i++) {
        Moby *child = vars->slots[i];

        if ((child != 0) && (child->oclass == 0xB66 /* moby class 2918 */) && (child->state != MOBY_FREE)
            && (child->state != MOBY_DELETED)) {
            vars->child_count = vars->child_count + 1;
        } else {
            last_free = i;
        }
    }
    return last_free;
}

/* ---- The glow rings ---- */

typedef struct {
    u8 unk_00[0x14];
    /* 0x14 */ GlowRings rings;
} GlowRingVars;

typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ GlowRings rings;
} GlowRingVariantVars;

/* Sets up the four rings of a moby, each turned at random. Their pulses start a quarter of a period apart. */
void glow_l04_ring_init(Moby *moby)
{
    GlowRingVars *vars = moby->pvars;
    f32 *spin;
    s32 *timer;
    s32 value;
    int i;
    int j;

    spin = vars->rings.spin;
    for (i = GLOW_RING_COUNT - 1; i >= 0; i--) {
        *spin++ = (float)math_random_int_below(255);
    }
    vars->rings.spin_speed[0] = -1.0f;
    vars->rings.spin_speed[1] = -2.25f;
    vars->rings.spin_speed[2] = 1.25f;
    vars->rings.spin_speed[3] = 2.5f;
    j = GLOW_RING_COUNT - 1;
    timer = &vars->rings.timer[GLOW_RING_COUNT - 1];
    value = GLOW_RING_PERIOD;
    for (; j >= 0; j--) {
        *timer = value;
        timer--;
        value -= 64;
    }
    vars->rings.size[0] = 2.0f;
    vars->rings.size[1] = 2.5f;
    vars->rings.size[2] = 2.5f;
    vars->rings.size[3] = 2.0f;
}

/* The same as glow_l04_ring_init, for a moby whose rings are 4 bytes further to the front. */
void glow_ring_init_variant(Moby *moby)
{
    GlowRingVariantVars *vars = moby->pvars;
    f32 *spin;
    s32 *timer;
    s32 value;
    int i;
    int j;

    spin = vars->rings.spin;
    for (i = GLOW_RING_COUNT - 1; i >= 0; i--) {
        *spin++ = (float)math_random_int_below(255);
    }
    vars->rings.spin_speed[0] = -1.0f;
    vars->rings.spin_speed[1] = -2.25f;
    vars->rings.spin_speed[2] = 1.25f;
    vars->rings.spin_speed[3] = 2.5f;
    j = GLOW_RING_COUNT - 1;
    timer = &vars->rings.timer[GLOW_RING_COUNT - 1];
    value = GLOW_RING_PERIOD;
    for (; j >= 0; j--) {
        *timer = value;
        timer--;
        value -= 64;
    }
    vars->rings.size[0] = 2.0f;
    vars->rings.size[1] = 2.5f;
    vars->rings.size[2] = 2.5f;
    vars->rings.size[3] = 2.0f;
}

/* ---- Projectiles ---- */

/* Where the last collision query hit something. */
typedef struct {
    /* 0x00 */ Vec point;
    u8 unk_10[0x10];
    /* 0x20 */ Vec normal;
    /* 0x30 */ Vec edge_end; /* these two are points on the surface (assumed) */
    /* 0x40 */ Vec edge_start;
} CollisionHit;

/* The result of the last collision query. */
typedef struct {
    u8 unk_00[0x18];
    /* 0x18 */ Moby *moby; /* what it hit, 0: no moby */
    /* 0x1C */ s32 count; /* above 0: it hit the level */
    /* 0x20 */ CollisionHit hit;
} Collision;

/* A projectile's own data, as far as SweepProjectileCollision reads it. */
typedef struct {
    u8 unk_00[0x20];
    /* 0x20 */ Moby *ignored; /* it flies through this one */
} ProjectileVars;

/* Moby.unk_BC of a projectile. */
enum ProjectileHit {
    PROJECTILE_HIT_LEVEL = 1,
    PROJECTILE_HIT_MOBY = 2
};

#define SWEEP_STEP 0.49f
#define SWEEP_RADIUS 0.5f
#define COS_45 0.707f
#define BOUNCE_SPEED 0.033333335f /* 2 units a second */

extern void vec_fast_normalize_helper(void *out, void *vector, float length);
extern int CollLine(void *from, void *to, int flags, void *ignored, void *hit);
/* Returns how many mobys it hit; they are in g_special_moby_list. */
extern int coll_process_hit(float radius, void *position, int flags, void *ignored, void *hit);
extern void vec_fast_normalize(void *out, void *direction, void *normal); /* the direction after a bounce (assumed) */
extern void func_001290E0(void *out, void *vector); /* makes the length 1 (assumed) */
/* Also writes the sum to a. */
extern void add_vectors(void *out, void *a, void *b);
extern void part_l04_spawn_burst(void *position, void *direction, int count, int kind);
extern Collision g_probe_hit;
extern CollisionHit g_spark_origin_quad; /* g_probe_hit.hit. KEPT: retail reads it by a name of its own. */

/* Moves a projectile one frame on and looks for what it hits: first with a line, then with a ball along the way. A
   moby stops it. The level stops it too, unless it only grazes a surface: then its direction bends and sparks fly.
   When it stops, bounce, hit_normal and hit_edge are set. Returns the projectile when it hit a moby, else 0. */
Moby *SweepProjectileCollision(Moby *projectile, ProjectileVars *vars, float *position, float *direction,
                               float *bounce, float *hit_normal, float *hit_edge)
{
    float current[4];
    float unit[4];
    float step[4];
    HitDescriptor hit;
    float forward[4];
    float hit_point[4];
    float target[4];
    Collision *collision;
    Moby *hit_moby;
    Moby *result = 0;
    float remaining;
    float stride = 0;
    float dot;
    int line_hit;
    int has_hit = 0;

    *(Quadword *)current = *(Quadword *)position;
    hit.flags = 0x30000;
    hit.damage = 2;
    hit.source = projectile;
    hit.has_push = 1;
    qcopy(hit.push, direction);
    vec_fast_normalize_helper(&hit, &hit, 1);
    hit.strength = 1;
    hit.push[3] = HIT_PUSH_W;
    hit.kind = 3;
    hit.source_class = projectile->oclass;
    hit.push[2] = 1;

    FastVecAdd(step, current, direction);
    line_hit = CollLine(current, step, 0, vars->ignored, &hit);
    if (line_hit) {
        has_hit = 1;
        remaining = 0;
    } else {
        stride = SWEEP_STEP;
        remaining = FastVecLength(direction);
        if (remaining > 0) {
            FastVecScale(unit, direction, 1.0f / remaining);
        } else {
            qzero(unit);
        }
    }
    while ((remaining > 0) && !has_hit) {
        if (stride < remaining) {
            FastVecScale(step, unit, stride);
            remaining -= stride;
        } else {
            FastVecScale(step, unit, remaining);
            remaining = 0;
        }
        FastVecAdd(current, current, step);
        if (coll_process_hit(SWEEP_RADIUS, current, 0, vars->ignored, &hit)) {
            has_hit = 1;
        }
    }

    if (has_hit) {
        collision = &g_probe_hit;
        if (collision->moby) {
            if (collision->moby == vars->ignored) {
                goto done;
            }
            projectile->unk_BC = PROJECTILE_HIT_MOBY;
            hit_moby = collision->moby;
            if (hit_moby->oclass == 0xA1F /* moby class 2591 */) {
                qcopy(current, projectile->position);
            } else {
                qcopy(current, hit_moby->position);
            }
            FastVecSub(hit_edge, &g_spark_origin_quad.edge_end, &g_spark_origin_quad.edge_start);
            vec_scale_to_length(hit_edge, hit_edge, 1);
            result = projectile;
            vec_fast_normalize(bounce, direction, &g_spark_origin_quad.normal);
            vec_scale_to_length(bounce, bounce, BOUNCE_SPEED);
            vec_scale_to_length(hit_normal, &g_spark_origin_quad.normal, 1);
        } else if (collision->count > 0) {
            *(Quadword *)forward = *(Quadword *)direction;
            func_001290E0(&collision->hit.normal, &collision->hit.normal);
            func_001290E0(forward, forward);
            dot = FastVecDot(forward, &collision->hit.normal);
            if ((dot > 0) && (dot < COS_45)) {
                FastVecScale(&collision->hit.normal, &collision->hit.normal, dot);
                FastVecAdd(direction, direction, &collision->hit.normal);
                add_vectors(target, current, direction);
                projectile->rot[2] = mat_fast_helper_a(direction[0], direction[1]);
                projectile->rot[1] = -mat_fast_helper_a(vec_length_xy(direction), direction[2]);
                *(Quadword *)hit_point = collision->hit.point.q;
                part_l04_spawn_burst(hit_point, direction, 4, 0);
            } else {
                projectile->unk_BC = PROJECTILE_HIT_LEVEL;
                qcopy(current, &g_spark_origin_quad.point);
                FastVecSub(hit_edge, &g_spark_origin_quad.edge_end, &g_spark_origin_quad.edge_start);
                vec_scale_to_length(hit_edge, hit_edge, 1);
                vec_fast_normalize(bounce, direction, &g_spark_origin_quad.normal);
                vec_scale_to_length(bounce, bounce, BOUNCE_SPEED);
                vec_scale_to_length(hit_normal, &g_spark_origin_quad.normal, 1);
            }
        }
    }
done:
    *(Quadword *)position = *(Quadword *)current;
    return result;
}

/* A homing rocket's own data. */
typedef struct {
    /* 0x00 */ f32 target_point[4];
    u8 unk_10[0x10];
    /* 0x20 */ Moby *owner;
    /* 0x24 */ s32 timer; /* in frames (assumed) */
    /* 0x28 */ Moby *target;
    /* 0x2C */ f32 aim_height; /* how far above the target's position it aims */
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 aim_yaw;
    /* 0x40 */ f32 aim_pitch;
    /* 0x44 */ f32 speed; /* units a frame (assumed) */
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 delay; /* in frames (assumed) */
    /* 0x4E */ s16 delay_start; /* (assumed) */
    /* 0x50 */ s32 unk_50; /* -1: none (assumed) */
    /* 0x54 */ s32 unk_54; /* -1: none (assumed) */
} RocketVars;

#define ROCKET_CLASS_3004 0xBBC /* moby class 3004: its rockets wait for a second, and others do not aim at it */
#define ANGLE_20 0.349065899848938f /* 20 degrees */

/* KEPT: retail's linker names. What each one is comes from its use here (assumed). */
extern void ref_L04_003FA5A8_00(void *out, float length, float yaw, float pitch); /* vec_build_spherical_offset */
/* Finds the best target ahead and sets where to aim. */
extern Moby *ref_L04_003FA5A8_01(void *rocket, void *position, void *direction, float *aim_yaw, float *aim_pitch,
                                 float *aim_height, float angle, float range);
extern void ref_L04_003FA5A8_02(void *out, void *a, void *b); /* FastVecSub */
extern void ref_L04_003FA5A8_03(void *rocket, void *target_point, void *from, void *offset, void *a4, void *a5,
                                void *a6); /* sets up the rocket's path */

/* Creates a homing rocket (moby class 2749) for an owner. It follows the given target, else the best one ahead.
   Returns it, or 0. */
Moby *homing_rocket_spawn(Moby *owner, float *position, Moby *target, float aim_yaw, float aim_pitch, float aim_height,
                          float facing_yaw, float facing_pitch)
{
    float origin[4], vectors[4][4], start[4];
    Moby *rocket = CreateMoby(0xABD /* moby class 2749 */);
    RocketVars *vars;

    if (rocket != 0) {
        rocket->update_dist = 0xFF;
        rocket->draw_dist = 0xFF;
        rocket->in_view = 1;
        rocket->state = 0;
        rocket->rot[2] = facing_yaw;
        rocket->rot[1] = facing_pitch;
        rocket->scale = MOBY_CLASS_OF(rocket)->scale * 3.0f;
        vars = rocket->pvars;
        if (target == 0) {
            ref_L04_003FA5A8_00(vectors, 0.33333334f, facing_yaw, facing_pitch);
            *(Quadword *)start = *(Quadword *)position;
            target = ref_L04_003FA5A8_01(rocket, start, vectors, &aim_yaw, &aim_pitch, &aim_height, ANGLE_20, 30.0f);
        }
        vars->owner = owner;
        qcopy(rocket->position, position);
        vars->unk_48 = 1;
        vars->speed = 0.8333333730697632f; /* 50 units a second */
        vars->unk_34 = 0;
        vars->unk_38 = 0;
        vars->unk_30 = 0;
        vars->unk_54 = -1;
        vars->unk_50 = -1;
        vars->target = target;
        vars->aim_yaw = aim_yaw;
        vars->aim_pitch = aim_pitch;
        vars->timer = 300;
        if (target != 0) {
            qcopy(vars->target_point, target->position);
            vars->target_point[2] += aim_height;
            vars->aim_height = aim_height;
        }
        if ((owner != 0) && (owner->oclass == ROCKET_CLASS_3004)) {
            vars->delay_start = 60;
            vars->delay = 60;
        } else {
            vars->delay_start = 1;
            vars->delay = 1;
        }
        *(Quadword *)origin = *(Quadword *)owner->position;
        origin[2] = position[2];
        ref_L04_003FA5A8_02(vectors, position, origin);
        if ((target != 0) && (target->oclass != ROCKET_CLASS_3004)) {
            ref_L04_003FA5A8_03(rocket, vars, origin, vectors, vectors[3], vectors[1], vectors[2]);
        }
        func_002A0F48(rocket);
        rocket->scale += rocket->scale;
    }
    return rocket;
}

/* ---- The blast ---- */

/* The own data of the blast. */
typedef struct {
    u8 unk_00[0x70];
    /* 0x70 */ f32 growth; /* of its radius, each frame */
    /* 0x74 */ Moby *owner;
    /* 0x78 */ s32 timer; /* 0 until it starts to end */
    /* 0x7C */ f32 age; /* in frames */
} BlastVars;

/* A HitDescriptor in whole 16-byte steps. KEPT: retail gives it this much of the stack. */
typedef struct {
    HitDescriptor hit;
    s32 pad[2];
} BlastHit;

#define ANGLE_42_5 0.741765022277832f /* 42.5 degrees */
#define ANGLE_30 0.523598849773407f /* 30 degrees */
#define ANGLE_8 0.1396263688802719f /* 8 degrees */
#define RAY_COUNT 5 /* on each side */
#define BLAST_HIT_FLAGS 0x230000

extern Moby *g_special_moby_list[]; /* what coll_process_hit found */
extern int PlayMobySound(int sound, int flags, void *moby);
extern float FastDiffRots(float a, float b);
extern float math_fast_float_g(float angle); /* brings an angle into -pi to pi (assumed) */
extern void QueueMobyImpact(void *moby, void *hit);

/* Hits the mobys near the outer edge of a blast, in a cone ahead of it, and throws sparks where the edge of the cone
   meets the level. */
void moby_damage_in_firing_cone(Moby *moby, void *vars_arg)
{
    BlastVars *vars = vars_arg;
    float radius = vars->growth * vars->age;
    /* KEPT: the start values of these and the variables for plain numbers. They leave no code, but without them the
       compiler gives the variables other places on the stack. */
    float angle = 0.0f, angle_from = 0.0f, angle_to = 0.0f, sign = 0.0f;
    int index, count, side, i = 0;
    int sound = 10, sound_flags = 0;
    int ray_flags = 18;
    void *ray_hit = 0;
    int spark_count = 8, spark_kind = 0;

    if (radius < 0.75f) {
        radius = 0.75f;
    }
    count = coll_process_hit(radius, moby->position, 16, vars->owner, 0);
    for (index = 0; index < count; index++) {
        if (g_special_moby_list[index] == vars->owner) {
            continue;
        }
        if (vars->age > 0) {
            angle = mat_fast_helper_a(g_special_moby_list[index]->position[0] - moby->position[0],
                                      g_special_moby_list[index]->position[1] - moby->position[1]);
            if (FastDiffRots(angle, moby->rot[2]) > ANGLE_42_5) {
                continue;
            }
            angle = mat_fast_helper_a(vec_distance_xy(moby->position, g_special_moby_list[index]->position),
                                      g_special_moby_list[index]->position[2] - moby->position[2]);
            if (FastDiffRots(angle, -moby->rot[1]) > ANGLE_30) {
                continue;
            }
        }
        if (fast_vec_dist(moby->position, g_special_moby_list[index]->position) > radius * 0.75f) {
            BlastHit blast;

            blast.hit.source = vars->owner;
            blast.hit.flags = BLAST_HIT_FLAGS;
            blast.hit.kind = 2;
            blast.hit.strength = 3;
            blast.hit.source_class = moby->oclass;
            blast.hit.damage = 1.0f;
            blast.hit.has_push = BLAST_HIT_FLAGS;
            angle = mat_fast_helper_a(g_special_moby_list[index]->position[0] - moby->position[0],
                                      g_special_moby_list[index]->position[1] - moby->position[1]);
            blast.hit.push[0] = math_fast_sin_or_cos_a(angle);
            blast.hit.push[1] = math_fast_sin_or_cos_b(angle);
            blast.hit.push[2] = 1.0f;
            blast.hit.push[3] = HIT_PUSH_W;
            QueueMobyImpact(g_special_moby_list[index], &blast);
            PlayMobySound(sound, sound_flags, vars->owner);
        }
    }
    {
        float ray[3][4]; /* from, to, and what is not used or the way of the sparks */
        float range = radius;

        for (side = 0; side < 2; side++) {
            sign = (side & 1) ? 1.0f : -1.0f;
            for (i = 0; i < RAY_COUNT; i++) {
                angle_from = math_fast_float_g(IntToFloat(i) * sign * ANGLE_8);
                angle_to = math_fast_float_g(IntToFloat(i + 1) * sign * ANGLE_8);
                vec_build_spherical_offset(ray[0], range, FastAddRotations(angle_from, moby->rot[2]), -moby->rot[1]);
                vec_build_spherical_offset(ray[1], range, FastAddRotations(angle_to, moby->rot[2]), -moby->rot[1]);
                add_vectors(ray[2], ray[0], moby->position);
                add_vectors(ray[2], ray[1], moby->position);
                if (CollLine(ray[0], ray[1], ray_flags, vars->owner, ray_hit)) {
                    vec_build_spherical_offset(ray[2], 0.33333333f, moby->rot[2], -moby->rot[1]);
                    part_l04_spawn_burst(&g_spark_origin_quad, ray[2], spark_count, spark_kind);
                }
            }
        }
    }
}

/* One playing sound, as far as this file reads it. */
typedef struct {
    u8 unk_00[0x74];
    /* 0x74 */ u8 is_active;
    u8 unk_75[0x13];
    /* 0x88 */ void *owner;
} SoundSlot;

#define SOUND_SLOT_SIZE 0x70 /* smaller than SoundSlot: what is read lies behind a head of the whole list (assumed) */

extern int math_fast_float_d(void *timer); /* counts a timer down; not 0 when it is over (assumed) */
extern void moby_mark_spawned(void *moby); /* deletes the moby */
extern float StepAngleTowardTarget(void *angle, int a1, float target, float step);
extern void snd_stop_voice(int slot);
extern void gfx_add_draw_callback_second(void *draw, void *moby);
extern void DrawDomeEffect(void);
extern u8 g_sound_state[];
extern int g_shield_dome_sound_handle __attribute__((sda)); /* -1: none */

/* Updates a blast that stays with its owner and grows. After 30 frames it stops hitting mobys, and 15 frames later its
   sound stops and it is deleted. */
void blast_effect_update(Moby *moby)
{
    BlastVars *vars = moby->pvars;
    int slot;
    SoundSlot *sound;

    *(Quadword *)moby->position = *(Quadword *)vars->owner->position;
    StepAngleTowardTarget(&moby->rot[2], 0, vars->owner->rot[2], 0.026179943f /* 1.5 degrees */);
    vars->age = vars->age + 1.0f;
    if ((vars->timer != 0) && (math_fast_float_d(&vars->timer) != 0)) {
        slot = g_shield_dome_sound_handle;
        if (slot != -1) {
            sound = (SoundSlot *)(g_sound_state + slot * SOUND_SLOT_SIZE);
            if ((sound->owner == vars->owner) && (sound->is_active != 0)) {
                snd_stop_voice(slot);
            }
        }
        g_shield_dome_sound_handle = -1;
        moby_mark_spawned(moby);
        return;
    }
    if ((30.0f < vars->age) && (vars->timer == 0)) {
        vars->timer = FloatToInt(15.0f);
    } else {
        moby_damage_in_firing_cone(moby, vars);
    }
    gfx_add_draw_callback_second(DrawDomeEffect, moby);
}

/* The same as moby_spawn_at_parent_pose, but lod_dist stays as it is. */
void *moby_create_at_parent_pose(Moby *parent, int oclass, float scale_factor)
{
    Moby *child = CreateMoby(oclass);

    if (child != 0) {
        child->update_dist = 0xFF;
        child->draw_dist = 0xFF;
        child->in_view = 1;
        child->state = 0;
        child->scale = MOBY_CLASS_OF(child)->scale * scale_factor;
        *(Quadword *)child->position = *(Quadword *)parent->position;
        *(Quadword *)child->rot = *(Quadword *)parent->rot;
        func_002A0F48(child);
    }
    return child;
}

/* ---- The racers ---- */

/* A racer's own data. Many of its words are only cleared here, so their use is not known. */
typedef struct {
    u8 unk_000[0x50];
    /* 0x050 */ s32 route; /* the route it starts on when routes[0] is not set */
    /* 0x054 */ s32 routes[6]; /* numbers of routes, -1: none */
    /* 0x06C */ s32 more_routes[4]; /* the same */
    /* 0x07C */ s32 last_route; /* the same */
    /* 0x080 */ s32 pad_group; /* the group of the boost pads, -1: none */
    u8 unk_084[8];
    /* 0x08C */ Moby *rider; /* a moby that goes with it (assumed) */
    u8 unk_090[0xC];
    /* 0x09C */ u8 start_place; /* from 1 */
    u8 unk_09D[3];
    /* 0x0A0 */ u8 unk_0A0;
    /* 0x0A1 */ u8 unk_0A1;
    /* 0x0A2 */ u8 place;
    u8 unk_0A3;
    /* 0x0A4 */ u8 unk_0A4;
    /* 0x0A5 */ u8 unk_0A5;
    /* 0x0A6 */ s16 unk_0A6;
    /* 0x0A8 */ f32 route_distance; /* how far along the route it is */
    /* 0x0AC */ s32 unk_0AC;
    /* 0x0B0 */ f32 start_position[4];
    /* 0x0C0 */ f32 start_rot[4];
    /* 0x0D0 */ f32 unk_0D0[4];
    /* 0x0E0 */ f32 unk_0E0[4];
    /* 0x0F0 */ f32 route_point[4]; /* the place at route_distance */
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ Route *current_route;
    /* 0x114 */ s32 route_key; /* the last key it passed */
    /* 0x118 */ f32 route_fraction; /* how far it is past that key */
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ f32 top_speed; /* units a frame (assumed) */
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ f32 boost; /* what the boost pads add to the speed (assumed) */
    /* 0x140 */ s16 boost_timer; /* in frames */
    /* 0x142 */ s16 is_boosted;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ Moby *race; /* the moby that runs the race (assumed) */
    u8 unk_168[4];
    /* 0x16C */ f32 side_offset; /* from the middle of the route (assumed) */
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s32 side_timer; /* 3 to 6 seconds, in frames (assumed) */
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ s16 unk_17C;
    /* 0x17E */ s16 unk_17E;
    /* 0x180 */ s32 unk_180;
    u8 unk_184[0x18];
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ s32 unk_1A0;
    u8 unk_1A4[4];
    /* 0x1A8 */ s32 skill; /* 10 is the best (assumed) */
    /* 0x1AC */ s32 unk_1AC;
    u8 unk_1B0[0x10];
    /* 0x1C0 */ s32 unk_1C0;
    u8 unk_1C4[0x30];
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ f32 unk_1F8;
    u8 unk_1FC[0x44];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 unk_24C;
} RacerVars;

/* The own data of a boost pad. */
typedef struct {
    /* 0x00 */ u16 boost_frames;
} BoostPadVars;

#define RACE_IS_OVER 3 /* Moby.state of RacerVars.race: the pads make no sound (assumed) */
#define RACER_RACES 2 /* Moby.state of a racer */
#define PAD_RANGE_SQUARED 20.0f

typedef struct {
    Vec row[4];
} Matrix;

extern int GetFirstMobyInGroup(Moby **out, int group, int a2, int a3);
extern int GetNextMobyInGroup(Moby **out, Moby *moby, int a2, int a3);
extern void set_identity_matrix(void *matrix);
extern void matrix_from_basis_rows(void *out, void *rows); /* turns the other way than the rows do */
extern float ApproachValue(float *value, float target, float step);

/* Starts a racer's boost when it is on a boost pad (moby classes 1140 and 3311) and counts the boost down. The speed of
   the boost comes and goes slowly. */
void racer_update_boost_pad_contact(Moby *racer, RacerVars *vars)
{
    Vec delta;
    Matrix inverse;
    Moby *pad;
    BoostPadVars *pad_vars;
    int oclass;
    float distance_squared;

    if (vars->pad_group == -1) {
        return;
    }
    GetFirstMobyInGroup(&pad, vars->pad_group, 0, 0);
    while (pad) {
        oclass = pad->oclass;
        if ((oclass == 0x474 /* moby class 1140 */) || (oclass == 0xCEF /* moby class 3311 */)) {
            FastVecSub(&delta, pad->position, racer->position);
            distance_squared = FastVecDot(&delta, &delta);
            if (!(PAD_RANGE_SQUARED < distance_squared)) {
                /* The racer's place as the pad sees it. */
                set_identity_matrix(&inverse);
                matrix_from_basis_rows(&inverse, pad->rot_rows);
                transform_vector(&delta, &delta, &inverse);
                if ((math_fabs(delta.f[0]) < 2.8f) && (math_fabs(delta.f[1]) < 1.25f)
                    && (math_fabs(delta.f[2]) < 1.5f)) {
                    pad_vars = pad->pvars;
                    if ((vars->boost_timer == 0) && (vars->race->state != RACE_IS_OVER)) {
                        PlayMobySound(0, 0, pad);
                    }
                    vars->boost_timer = pad_vars->boost_frames;
                }
            }
        }
        GetNextMobyInGroup(&pad, pad, 0, 0);
    }
    if (vars->boost_timer != 0) {
        vars->is_boosted = 1;
        ApproachValue(&vars->boost, 0.10000001f, 0.0055555557f);
        if (vars->boost_timer) {
            FastDecTimer(&vars->boost_timer);
        }
    } else {
        vars->is_boosted = 0;
        ApproachValue(&vars->boost, 0.0f, 0.0027777778f);
    }
}

extern Route *g_route_path_table[];
extern Route *g_race_route_table[];
/* Finds the place at a distance along a route whose keys are step apart. */
extern void anim_sample_key_track(void *route, void *key, void *fraction, void *out, float distance, float step);

/* Puts a racer back at its start, ready for a new race, and its rider with it; the rider is created when there is
   none. The further back it starts, the slower it is. */
void racer_reset_for_race(Moby *racer)
{
    RacerVars *vars = racer->pvars;
    float places_behind;
    Route *route;

    vars->place = vars->start_place;
    *(Quadword *)racer->position = *(Quadword *)vars->start_position;
    *(Quadword *)racer->rot = *(Quadword *)vars->start_rot;
    vars->unk_0A0 = 0;
    places_behind = IntToFloat(vars->place - 1);
    vars->top_speed = 0.36916667f - places_behind * 0.011666667f
                      - (1.0f - (float)vars->skill * 0.1f) * 0.033333335f;
    vars->unk_138 = 0;
    vars->unk_158 = 0;
    vars->boost = 0;
    vars->is_boosted = 0;
    vars->boost_timer = 0;
    vars->unk_160 = 0;
    vars->unk_24C = 0;
    if (vars->routes[0] == -1) {
        vars->current_route = g_route_path_table[vars->route];
    } else {
        vars->current_route = g_route_path_table[vars->routes[0]];
    }
    vars->route_distance = 5.0f;
    vars->unk_1F8 = 1.0f;
    vars->unk_0AC = 0;
    vars->route_key = 0;
    vars->route_fraction = 0;
    vars->unk_128 = 0;
    vars->unk_12C = 0;
    vars->unk_130 = 0;
    vars->unk_244 = 0;
    vars->unk_1F4 = 0;
    vars->unk_144 = 0;
    vars->unk_0A4 = 0;
    vars->unk_0A5 = 0;
    vars->unk_0A6 = 0;
    vars->unk_154 = 0;
    vars->unk_150 = 0;
    vars->unk_148 = 0;
    vars->unk_178 = 0;
    vars->unk_248 = 0;
    vars->unk_14C = 0;
    vars->unk_15C = 0;
    vars->unk_0A1 = 0;
    qzero(vars->unk_0D0);
    qzero(vars->unk_0E0);
    qzero(vars->unk_100);
    route = vars->current_route;
    anim_sample_key_track(route, &vars->route_key, &vars->route_fraction, vars->route_point, vars->route_distance,
                          ROUTE_STEP(route));
    vars->side_offset = math_random_float_range(-1.5f, 1.5f);
    vars->side_timer = FloatToInt(math_random_float_range(3.0f, 6.0f) * 60.0f);
    vars->unk_170 = 0;
    racer->collision = MOBY_CLASS_OF(racer)->collision;
    racer->flags = (racer->flags & 0xFFBE) | 0x1400; /* without 0x41: hidden (assumed) */
    if (!vars->rider) {
        vars->rider = moby_spawn_at_parent_pose(racer, MOBY_CLASS_ENEMY_HOVERBIKE_RACER, 0.25f);
        if (!vars->rider) {
            goto done;
        }
    }
    {
        Moby *rider = vars->rider;

        rider->flags &= 0xFFBE;
    }
    *(Quadword *)vars->rider->position = *(Quadword *)racer->position;
    *(Quadword *)vars->rider->rot = *(Quadword *)racer->rot;
    vars->rider->update_dist = 0;
    func_002A05A8(vars->rider);
    func_002A0F48(vars->rider);
done:
    vars->unk_17E = 0;
    vars->unk_17C = -1;
    vars->unk_180 = 0;
    racer->state = RACER_RACES;
    vars->unk_120 = -1;
    vars->unk_240 = vars->unk_1C0 = vars->unk_124 = vars->unk_11C = vars->unk_1AC = vars->unk_1A0 = vars->unk_19C = 0;
}

/* Stores in each of a racer's routes how far apart its keys are, which is the distance between the first two. */
void racer_compute_route_lengths(Moby *racer)
{
    RacerVars *vars = racer->pvars;
    Route *route;

    {
        s32 *slot;
        int i;

        slot = vars->routes;
        for (i = 5; i >= 0; i--, slot++) {
            if (*slot != -1) {
                route = g_race_route_table[*slot];
                ROUTE_STEP(route) = fast_vec_dist(route->keys[0], route->keys[1]);
            }
        }
    }
    {
        int none = -1;
        s32 *slot;
        int i;

        slot = vars->more_routes;
        for (i = 3; i >= 0; i--, slot++) {
            if (*slot != none) {
                route = g_race_route_table[*slot];
                ROUTE_STEP(route) = fast_vec_dist(route->keys[0], route->keys[1]);
            }
        }
    }
    if (vars->last_route != -1) {
        route = g_race_route_table[vars->last_route];
        ROUTE_STEP(route) = fast_vec_dist(route->keys[0], route->keys[1]);
    }
}
