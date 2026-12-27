/* KEPT: built with -G8 (config/cflags.txt), because retail reads the scale and the aim limit as small data. */
#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/audio.h"
#include "globals/homing_fallback_target.h"

typedef float Vector[4] __attribute__((aligned(16)));

/* ---- The line ---- */

/* Particle.data of PARTICLE_TETHERED. */
typedef struct {
    f32 tail[4]; /* the far end of the line */
    Moby *moby;
} PulledLine;

/* KEPT: the linker names of retail for these helpers. */

extern u16 g_homing_trail_value __attribute__((sda)); /* the life of the line, in frames */

/* Spawns a line that is pulled towards a moby. It starts at a point and reaches a quarter of the way from the moby to
   that point. */
void part_spawn_homing_trail(u32 color, Vector point, Moby *moby)
{
    Vector target;
    Vector step;
    Vector offset;
    Particle *particle;

    vec_copy(target, point);
    particle = part_alloc(PARTICLE_TETHERED);
    if (particle == 0) {
        return;
    }
    FastVecSub(offset, target, moby->position);
    vec_copy(step, offset);
    FastVecScale(step, step, 0.25f);
    FastVecAdd(offset, moby->position, step);
    vec_copy(particle->position, offset);
    vec_copy(((PulledLine *)particle->data)->tail, target);
    particle->color = color;
    *(u32 *)&particle->size = color & 0xFFFFFF; /* of a line: the colour of the far end, here a clear one */
    particle->draw_range = FloatToInt(4.0f) + (7 << 4); /* PARTICLE_DRAW_RANGE(1.0f, 7) */
    particle->blend = PARTICLE_BLENDS;
    particle->shape = 2; /* a line */
    particle->timer = g_homing_trail_value;
    ((PulledLine *)particle->data)->moby = moby;
}

/* ---- The homing shot ---- */

/* A moby whose vectors can be copied whole. */
typedef struct ProjectileData ProjectileData;

/* The shot's own data. */
struct ProjectileData {
    u8 unk_00[0x10];
    /* 0x10 */ HomingFallbackTarget *owner;
    /* 0x14 */ s32 timer; /* in frames */
    /* 0x18 */ HomingFallbackTarget *target;
    /* 0x1C */ f32 turn;
    /* 0x20 */ s32 age;
    /* 0x24 */ s32 color;
    /* 0x28 */ s32 mode; /* not 0: it keeps its target without a check (assumed) */
    /* 0x2C */ s32 is_from_hero; /* (assumed) */
    /* 0x30 */ VecQuad direction;
};

#define NO_TARGET_AIM_STATE 0x5B /* HeroState.state in which a shot without a target flies straight (assumed) */
#define AIMS_STRAIGHT ((HomingFallbackTarget *)1) /* ProjectileData.target */
#define SHOT_LIFE 150 /* frames */
#define BLUE_COLOR 0x890000

/* KEPT: the linker names of retail for these helpers. What each one is comes from its use here (assumed). */
/* PlayMobySound. KEPT: it returns an int, which keeps the last change of the flags out of $v0. */

extern f32 g_homing_projectile_scale __attribute__((sda));
extern f32 g_homing_dot_threshold __attribute__((sda));
/* KEPT: an array without a size, because retail reads it by its address and not through $gp. */
extern HomingFallbackTarget *g_homing_fallback_target[] __attribute__((sda));
extern VecQuad g_homing_projectile_aim __attribute__((sda));

/* Creates a homing shot (moby class 256) that points the way its owner does. It follows the given target, else the
   fallback one, but not one that is too far away, too much higher or lower while near, or too far off to the side. A
   shot of the hero's also turns the hero's aim. Returns it, or 0. */
HomingFallbackTarget *homing_projectile_spawn(HomingFallbackTarget *owner, VecQuad *position, HomingFallbackTarget *target, s32 mode,
                                          s32 is_from_hero)
{
    VecQuad offset, target_ground, start, direction, facing;
    s32 is_too_steep;
    HomingFallbackTarget *shot;
    ProjectileData *data;
    f32 owner_height, target_height, distance, dot;

    shot = CreateMoby(0x100 /* moby class 256 */);
    if (shot) {
        data = shot->unk_068;
        moby_init_child_from_parent(shot, owner);
        shot->scale *= g_homing_projectile_scale;
        shot->flags |= 0x100;
        data->turn = 1.0f / 3.0f;
        shot->rot_rows[0] = owner->rot_rows[0];
        shot->rot_rows[1] = owner->rot_rows[1];
        shot->rot_rows[2] = owner->rot_rows[2];
        data->owner = owner;
        qcopy(&shot->position, position);
        {
            HomingFallbackTarget *fallback = g_homing_fallback_target[0];

            data->timer = SHOT_LIFE;
            shot->scale += shot->scale;
            data->mode = mode;
            data->is_from_hero = is_from_hero;
            if (target) {
                data->target = target;
                data->color = BLUE_COLOR;
            } else if (fallback) {
                data->target = fallback;
                data->color = BLUE_COLOR;
            } else {
                data->target = 0;
                data->color = BLUE_COLOR;
                data->is_from_hero = 0;
                data->mode = 0;
            }
        }
        if (owner == g_hero.moby) {
            data->is_from_hero = 1;
        }
        if (!data->mode && data->target) {
            /* It flies to a point 5 above the target. */
            FastVecScale(&offset, &data->target->rot_rows[2], 5.0f);
            FastVecAdd(&offset, &data->target->position, &offset);
            qcopy(&target_ground, &data->target->position);
            arena_push_point_out(&target_ground, 0.0f);
            FastVecSub(&data->direction, &offset, &shot->position);
            qcopy(&start, &shot->position);
            arena_push_point_out(&start, 0.0f);
            is_too_steep = 0;
            FastVecSub(&direction, &target_ground, &start);
            vec_scale_to_length(&direction, &direction, 1.0f);
            vec_scale_to_length(&data->direction, &data->direction, 1.0f);
            owner_height = gravity_get_center_distance(&owner->position);
            target_height = gravity_get_center_distance(&data->target->position);
            distance = fast_vec_dist(&target_ground, &start);
            if ((distance < 5.0f) && (math_fabs(owner_height - target_height) > 10.0f)) {
                is_too_steep = 1;
            }
            qcopy(&facing, shot->rot_rows);
            dot = FastVecDot(&direction, &facing);
            if (((owner == g_hero.moby) && !data->target->in_view) || (dot < g_homing_dot_threshold)
                || (distance > 50.0f) || is_too_steep) {
                data->target = 0;
            }
            if (owner == g_hero.moby) {
                if (data->target) {
                    g_hero.giant_clank_aim = &data->direction;
                } else if (g_hero.state.current == NO_TARGET_AIM_STATE) {
                    /* Straight down, seen from the owner. */
                    qcopy(&g_homing_projectile_aim, &owner->rot_rows[2]);
                    FastVecScale(&g_homing_projectile_aim, &g_homing_projectile_aim, -1.0f);
                    g_hero.giant_clank_aim = &g_homing_projectile_aim;
                    qcopy(&data->direction, &g_homing_projectile_aim);
                    data->mode = 0;
                    data->target = AIMS_STRAIGHT;
                    data->is_from_hero = 0;
                }
            }
        }
        data->age = 0;
        PlayMobySound(1, 0, shot);
        shot->unk_BC = 0;
        shot->flags |= 0x41;
    }
    return shot;
}
