#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobySpringAwayFromPlayerGameVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 side_distance;
    /* 0x4C */ f32 speed;
} MobySpringAwayFromPlayerGameVars;

extern char ref_0030E8A8_00[];

extern void moby_get_facing_direction(char *, float *);
extern void FastVecSub(float *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(float *, float *, float);
extern float FastVecDot(float *, float *);
extern float FastVecLength(float *);
extern void vec_scale_to_length(float *, float *, float);
extern int CollLine(float *, float *, int, int, int);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern int moby_move_and_collide(char *, float *, float, float, float, int);

/* Pushes a springy object down when the player stands on it and lets it bounce back up. Keeps it above the floor (PAL copy). */
void moby_spring_away_from_player_game_pal(Moby *obj)
{
    MobySpringAwayFromPlayerGameVars *vars = obj->pvars;
    Hero *hero = &g_hero;
    short flag = hero->still_frames;
    float facing[4] __attribute__((aligned(16)));
    float to_object[4] __attribute__((aligned(16)));
    float side_offset[4] __attribute__((aligned(16)));
    float along_up[4] __attribute__((aligned(16)));
    float probe_below[4] __attribute__((aligned(16)));
    float probe_above[4] __attribute__((aligned(16)));
    float ground_point[4] __attribute__((aligned(16)));
    float ground_along[4] __attribute__((aligned(16)));
    float push[4] __attribute__((aligned(16)));
    float ground_to_object[4] __attribute__((aligned(16)));
    float push_amount;
    float projection;
    int mode;
    float height_along, side_distance, step, ground_gap, new_speed;

    if (vars->unk_44 == 0 && flag == 0)
        return;
    moby_get_facing_direction(obj->position, facing);
    ground_gap = 0.0f;
    FastVecSub(to_object, obj->position, hero->motion.pos);
    projection = FastVecDot(to_object, facing);
    FastVecScale(along_up, facing, projection);
    FastVecSub(side_offset, to_object, along_up);
    height_along = FastVecLength(along_up);
    side_distance = FastVecLength(side_offset);
    FastVecScale(probe_below, facing, -2.5f);
    FastVecAdd(probe_below, obj->position, probe_below);
    FastVecScale(probe_above, facing, 0.5f);
    FastVecAdd(probe_above, obj->position, probe_above);
    if (CollLine(probe_above, probe_below, 2, 0, 0)) {
        qcopy(ground_point, ref_0030E8A8_00);
        mode = 0;
    } else {
        mode = 1;
    }
    if (mode == 0) {
        FastVecSub(push, ground_point, obj->position);
        projection = FastVecDot(push, facing);
        FastVecScale(ground_along, facing, projection);
        ground_gap = FastVecLength(ground_along);
    }
    if (vars->unk_44 == 0) {
        if (!(side_distance < 1.0f))
            return;
        if (!(height_along < 1.3f))
            return;
        vars->unk_44 = 1;
    }
    qcopy(push, side_offset);
    push_amount = side_distance - 1.4f;
    if (push_amount > 0.0f)
        push_amount = 0.0f;
    if (flag == 0)
        push_amount = 0.0f;
    math_spring_float_to_goal(&push_amount, 0.0f, &vars->side_distance, 0.0288000014f, 0.432000041f, 0.080000006f);
    if (push_amount == 0.0f && vars->side_distance == 0.0f && ground_gap < 0.02f)
        vars->unk_44 = 0;
    if (side_distance < vars->side_distance)
        vars->side_distance = side_distance;
    if (vars->side_distance < side_distance)
        vec_scale_to_length(push, push, vars->side_distance);
    moby_move_and_collide(obj, push, 0.5f, 0.4f, 0.0f, 0);
    if (mode == 0) {
        if (FastVecDot(ground_along, facing) > 0.0f) {
            qcopy(obj->position, ground_point);
            vars->speed = 0.0f;
        } else {
            new_speed = vars->speed - 0.0096000005f;
            vars->speed = new_speed;
            FastVecScale(push, facing, new_speed);
            FastVecAdd(obj->position, push, obj->position);
            FastVecSub(ground_to_object, ground_point, obj->position);
            if (FastVecDot(ground_to_object, facing) > 0.0f) {
                qcopy(obj->position, ground_point);
                vars->speed = 0.0f;
            }
        }
    } else {
        vars->speed -= 0.0096000005f;
        FastVecScale(push, facing, vars->speed);
        FastVecAdd(obj->position, push, obj->position);
    }
}
