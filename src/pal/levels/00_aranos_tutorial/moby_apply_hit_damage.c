#include "include_asm.h"
#include "common.h"
#include "pvars/decoy.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* func_PAL_L00_0039BE70, level 00's copy of func_PAL_0030FB38: the same C. */
extern char *moby_get_hit(char *, int, int);
extern int fast_dec_word_timer(int *);
extern int PlayMobySound(int, int, char *);
extern void gfx_start_color_fade_pal(char *, char *);
extern void vec_add_random_offset(float *, float);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void gfx_update_color_fade_pal(char *, char *);

/* Checks whether something hit the object. It takes damage from each hit and bursts when its health runs out (PAL). */
void moby_apply_hit_damage_pal(Moby *moby)
{
    DecoyVars *vars = moby->pvars;
    char *hit_effect = moby_get_hit(moby, 0x30001, 0);
    float blast_dir[4];

    fast_dec_word_timer((int *)&vars->timer_28);
    fast_dec_word_timer((int *)&vars->timer_2C);
    if (hit_effect != 0 && (*(int *)(hit_effect + 0x20) != vars->last_attacker ||
                     vars->timer_28 == 0)) {
        vars->last_attacker = *(int *)(hit_effect + 0x20);
        vars->timer_28 = 25;
        if (vars->timer_2C == 0) {
            if (*(unsigned short *)(hit_effect + 0x28) == 0x101 && vars->is_shocked == 0) {
                vars->timer_2C = 83;
                vars->is_shocked = 1;
            } else {
                vars->is_shocked = 0;
            }
        }
        PlayMobySound(0, 0, moby);
        vars->hits_left -= *(float *)(hit_effect + 0x2C);
        gfx_start_color_fade_pal(moby, vars);
        if (vars->hits_left < 0.0f) {
            vec_add_random_offset(blast_dir, 0.6f);
            SpawnExplosionEffects_pal(moby, blast_dir, 0, 0.0f, 0.0f, 0, 0, 0,
                         4.0f, 3.0f, 9.0f, 1.0f, 2, 12.0f, 1, 1, -1, 0, 0x810001);
            moby->state = 6;
        }
    }
    ((unsigned char *)moby)[0xA8] = 0xFF;
    gfx_update_color_fade_pal(moby, vars);
}

/* func_PAL_L00_0039C018, level 00's copy of func_PAL_0030FCE8. */

extern char ref_PAL_L00_0039C018_00[];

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

/* Pushes a springy object down when the player stands on it and lets it bounce back up. Keeps it above the floor (PAL). */
void moby_spring_away_from_player_pal(Moby *moby)
{
    DecoyVars *vars = moby->pvars;
    Hero *hero = &g_hero;
    short hero_flag = hero->still_frames;
    float facing[4] __attribute__((aligned(16)));
    float to_hero[4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float along[4] __attribute__((aligned(16)));
    float ray_end[4] __attribute__((aligned(16)));
    float ray_start[4] __attribute__((aligned(16)));
    float ground_point[4] __attribute__((aligned(16)));
    float ground_along[4] __attribute__((aligned(16)));
    float push[4] __attribute__((aligned(16)));
    float to_ground[4] __attribute__((aligned(16)));
    float goal;
    float projection;
    int ground_mode;
    float along_len, side_len, step, ground_dist, fall_speed;

    if (vars->is_dying == 0 && hero_flag == 0)
        return;
    moby_get_facing_direction(moby->position, facing);
    ground_dist = 0.0f;
    FastVecSub(to_hero, moby->position, hero->motion.pos);
    projection = FastVecDot(to_hero, facing);
    FastVecScale(along, facing, projection);
    FastVecSub(side, to_hero, along);
    along_len = FastVecLength(along);
    side_len = FastVecLength(side);
    FastVecScale(ray_end, facing, -2.5f);
    FastVecAdd(ray_end, moby->position, ray_end);
    FastVecScale(ray_start, facing, 0.5f);
    FastVecAdd(ray_start, moby->position, ray_start);
    if (CollLine(ray_start, ray_end, 2, 0, 0)) {
        qcopy(ground_point, ref_PAL_L00_0039C018_00);
        ground_mode = 0;
    } else {
        ground_mode = 1;
    }
    if (ground_mode == 0) {
        FastVecSub(push, ground_point, moby->position);
        projection = FastVecDot(push, facing);
        FastVecScale(ground_along, facing, projection);
        ground_dist = FastVecLength(ground_along);
    }
    if (vars->is_dying == 0) {
        if (!(side_len < 1.0f))
            return;
        if (!(along_len < 1.3f))
            return;
        vars->is_dying = 1;
    }
    qcopy(push, side);
    goal = side_len - 1.4f;
    if (goal > 0.0f)
        goal = 0.0f;
    if (hero_flag == 0)
        goal = 0.0f;
    math_spring_float_to_goal(&goal, 0.0f, &vars->side_distance, 0.0288000014f, 0.432000041f, 0.080000006f);
    if (goal == 0.0f && vars->side_distance == 0.0f && ground_dist < 0.02f)
        vars->is_dying = 0;
    if (side_len < vars->side_distance)
        vars->side_distance = side_len;
    if (vars->side_distance < side_len)
        vec_scale_to_length(push, push, vars->side_distance);
    moby_move_and_collide(moby, push, 0.5f, 0.4f, 0.0f, 0);
    if (ground_mode == 0) {
        if (FastVecDot(ground_along, facing) > 0.0f) {
            qcopy(moby->position, ground_point);
            vars->speed = 0.0f;
        } else {
            fall_speed = vars->speed - 0.0096000005f;
            vars->speed = fall_speed;
            FastVecScale(push, facing, fall_speed);
            FastVecAdd(moby->position, push, moby->position);
            FastVecSub(to_ground, ground_point, moby->position);
            if (FastVecDot(to_ground, facing) > 0.0f) {
                qcopy(moby->position, ground_point);
                vars->speed = 0.0f;
            }
        }
    } else {
        vars->speed -= 0.0096000005f;
        FastVecScale(push, facing, vars->speed);
        FastVecAdd(moby->position, push, moby->position);
    }
}

