/* KEPT: built with -G8 (config/cflags.txt), because retail reads the scale and the aim limit as small data. */
#include "structs/particle.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
typedef int Quad __attribute__((mode(TI)));
typedef float Vector[4] __attribute__((aligned(16)));

/* ---- The line ---- */

/* Particle.data of PARTICLE_TETHERED. */
typedef struct {
    f32 tail[4]; /* the far end of the line */
    Moby *moby;
} PulledLine;

/* KEPT: the linker names of retail for these helpers. */
extern void func_2F3A80(void *out, void *a, void *b); /* FastVecAdd */
extern void func_2F3AB0(void *out, void *a, void *b); /* FastVecSub */
extern void func_2F3AF0(void *out, void *vector, f32 scale); /* FastVecScale */
extern s32 func_2F4BE0(f32 value); /* FloatToInt */
extern Particle *func_332F58(s32 type); /* part_alloc */

extern u16 g_homing_trail_value __attribute__((sda)); /* the life of the line, in frames */

/* Spawns a line that is pulled towards a moby. It starts at a point and reaches a quarter of the way from the moby to
   that point. */
void part_spawn_homing_trail(u32 color, Vector point, Moby *moby)
{
    Vector target;
    Vector step;
    Vector offset;
    Particle *particle;

    *(TI128 *)target = *(TI128 *)point;
    particle = func_332F58(PARTICLE_TETHERED);
    if (particle == 0) {
        return;
    }
    func_2F3AB0(offset, target, moby->position);
    *(TI128 *)step = *(TI128 *)offset;
    func_2F3AF0(step, step, 0.25f);
    func_2F3A80(offset, moby->position, step);
    *(TI128 *)particle->position = *(TI128 *)offset;
    *(TI128 *)((PulledLine *)particle->data)->tail = *(TI128 *)target;
    particle->color = color;
    *(u32 *)&particle->size = color & 0xFFFFFF; /* of a line: the colour of the far end, here a clear one */
    particle->draw_range = func_2F4BE0(4.0f) + (7 << 4); /* PARTICLE_DRAW_RANGE(1.0f, 7) */
    particle->blend = PARTICLE_BLENDS;
    particle->shape = 2; /* a line */
    particle->timer = g_homing_trail_value;
    ((PulledLine *)particle->data)->moby = moby;
}

/* ---- The homing shot ---- */

/* A moby whose vectors can be copied whole. */
typedef struct ProjectileData ProjectileData;
typedef struct ProjectileObject {
    u8 unk_00[0x10];
    /* 0x10 */ Quad position;
    u8 unk_20[0xC];
    /* 0x2C */ f32 scale;
    u8 unk_30;
    /* 0x31 */ u8 in_view;
    u16 unk_32;
    /* 0x34 */ u16 flags;
    u8 unk_36[0x32];
    /* 0x68 */ ProjectileData *data;
    u8 unk_6C[0x50];
    /* 0xBC */ u8 unk_BC; /* its use depends on the class */
    u8 unk_BD[3];
    /* 0xC0 */ Quad rot_rows[3];
} ProjectileObject;

/* The shot's own data. */
struct ProjectileData {
    u8 unk_00[0x10];
    /* 0x10 */ ProjectileObject *owner;
    /* 0x14 */ s32 timer; /* in frames */
    /* 0x18 */ ProjectileObject *target;
    /* 0x1C */ f32 turn;
    /* 0x20 */ s32 age;
    /* 0x24 */ s32 color;
    /* 0x28 */ s32 mode; /* not 0: it keeps its target without a check (assumed) */
    /* 0x2C */ s32 is_from_hero; /* (assumed) */
    /* 0x30 */ Quad direction;
};

/* The part of the hero's record that this file reads. */
typedef struct {
    u8 unk_0000[0x188C];
    /* 0x188C */ void *aim;
    u8 unk_1890[0xA00];
    /* 0x2290 */ ProjectileObject *moby;
    /* 0x2294 */ s32 state;
} HeroState;

#define NO_TARGET_AIM_STATE 0x5B /* HeroState.state in which a shot without a target flies straight (assumed) */
#define AIMS_STRAIGHT ((ProjectileObject *)1) /* ProjectileData.target */
#define SHOT_LIFE 150 /* frames */
#define BLUE_COLOR 0x890000

/* KEPT: the linker names of retail for these helpers. What each one is comes from its use here (assumed). */
extern ProjectileObject *ref_L22_0039CDC0_0(s32 oclass); /* CreateMoby */
extern void ref_L22_0039CDC0_1(void *moby, void *owner); /* takes something over from the owner */
extern void ref_L22_0039CDC0_2(void *out, void *vector, f32 scale); /* FastVecScale */
extern void ref_L22_0039CDC0_3(void *out, void *a, void *b); /* FastVecAdd */
extern void ref_L22_0039CDC0_4(void *out, void *a, void *b); /* FastVecSub */
extern void ref_L22_0039CDC0_5(void *vector, f32 height); /* moves a position to a height above the ground */
extern void ref_L22_0039CDC0_6(void *out, void *vector, f32 length); /* vec_scale_to_length */
extern f32 ref_L22_0039CDC0_7(void *position); /* the height of a position */
extern f32 ref_L22_0039CDC0_8(void *a, void *b); /* the distance between two positions */
extern f32 ref_L22_0039CDC0_9(f32 value); /* math_fabs */
extern f32 ref_L22_0039CDC0_10(void *a, void *b); /* FastVecDot */
/* PlayMobySound. KEPT: it returns an int, which keeps the last change of the flags out of $v0. */
extern s32 ref_L22_0039CDC0_11(s32 sound, s32 flags, void *moby);

extern f32 g_homing_projectile_scale __attribute__((sda));
extern f32 g_homing_dot_threshold __attribute__((sda));
/* KEPT: an array without a size, because retail reads it by its address and not through $gp. */
extern ProjectileObject *g_homing_fallback_target[] __attribute__((sda));
extern HeroState g_hero_state;
extern Quad g_homing_projectile_aim __attribute__((sda));

/* Creates a homing shot (moby class 256) that points the way its owner does. It follows the given target, else the
   fallback one, but not one that is too far away, too much higher or lower while near, or too far off to the side. A
   shot of the hero's also turns the hero's aim. Returns it, or 0. */
ProjectileObject *homing_projectile_spawn(ProjectileObject *owner, Quad *position, ProjectileObject *target, s32 mode,
                                          s32 is_from_hero)
{
    Quad offset, target_ground, start, direction, facing;
    s32 is_too_steep;
    ProjectileObject *shot;
    ProjectileData *data;
    f32 owner_height, target_height, distance, dot;

    shot = ref_L22_0039CDC0_0(0x100 /* moby class 256 */);
    if (shot) {
        data = shot->data;
        ref_L22_0039CDC0_1(shot, owner);
        shot->scale *= g_homing_projectile_scale;
        shot->flags |= 0x100;
        data->turn = 1.0f / 3.0f;
        shot->rot_rows[0] = owner->rot_rows[0];
        shot->rot_rows[1] = owner->rot_rows[1];
        shot->rot_rows[2] = owner->rot_rows[2];
        data->owner = owner;
        qcopy(&shot->position, position);
        {
            ProjectileObject *fallback = g_homing_fallback_target[0];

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
        if (owner == g_hero_state.moby) {
            data->is_from_hero = 1;
        }
        if (!data->mode && data->target) {
            /* It flies to a point 5 above the target. */
            ref_L22_0039CDC0_2(&offset, &data->target->rot_rows[2], 5.0f);
            ref_L22_0039CDC0_3(&offset, &data->target->position, &offset);
            qcopy(&target_ground, &data->target->position);
            ref_L22_0039CDC0_5(&target_ground, 0.0f);
            ref_L22_0039CDC0_4(&data->direction, &offset, &shot->position);
            qcopy(&start, &shot->position);
            ref_L22_0039CDC0_5(&start, 0.0f);
            is_too_steep = 0;
            ref_L22_0039CDC0_4(&direction, &target_ground, &start);
            ref_L22_0039CDC0_6(&direction, &direction, 1.0f);
            ref_L22_0039CDC0_6(&data->direction, &data->direction, 1.0f);
            owner_height = ref_L22_0039CDC0_7(&owner->position);
            target_height = ref_L22_0039CDC0_7(&data->target->position);
            distance = ref_L22_0039CDC0_8(&target_ground, &start);
            if ((distance < 5.0f) && (ref_L22_0039CDC0_9(owner_height - target_height) > 10.0f)) {
                is_too_steep = 1;
            }
            qcopy(&facing, &shot->rot_rows[0]);
            dot = ref_L22_0039CDC0_10(&direction, &facing);
            if (((owner == g_hero_state.moby) && !data->target->in_view) || (dot < g_homing_dot_threshold)
                || (distance > 50.0f) || is_too_steep) {
                data->target = 0;
            }
            if (owner == g_hero_state.moby) {
                if (data->target) {
                    g_hero_state.aim = &data->direction;
                } else if (g_hero_state.state == NO_TARGET_AIM_STATE) {
                    /* Straight down, seen from the owner. */
                    qcopy(&g_homing_projectile_aim, &owner->rot_rows[2]);
                    ref_L22_0039CDC0_2(&g_homing_projectile_aim, &g_homing_projectile_aim, -1.0f);
                    g_hero_state.aim = &g_homing_projectile_aim;
                    qcopy(&data->direction, &g_homing_projectile_aim);
                    data->mode = 0;
                    data->target = AIMS_STRAIGHT;
                    data->is_from_hero = 0;
                }
            }
        }
        data->age = 0;
        ref_L22_0039CDC0_11(1, 0, shot);
        shot->unk_BC = 0;
        shot->flags |= 0x41;
    }
    return shot;
}
