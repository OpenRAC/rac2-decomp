#include "common.h"
#include "pal_units.h"
#include "pvars/decoy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "structs/impact.h"
#include "game/collision.h"
#include "game/audio.h"

extern int fast_dec_word_timer(void *);

/* moby_apply_hit_damage_l00_pal, level 00's copy of moby_apply_hit_damage_pal: the same C. */
extern Impact *moby_get_hit(char *, int, int);
extern void gfx_start_color_fade_pal(char *, char *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void gfx_update_color_fade_pal(char *, char *);

/* Checks whether something hit the object. It takes damage from each hit and bursts when its health runs out (PAL). */
void moby_apply_hit_damage_l00_pal(Moby *object)
{
    DecoyVars *vars = object->pvars;
    Impact *hit = moby_get_hit(object, 0x30001, 0);
    float direction[4];

    fast_dec_word_timer((int *)&vars->timer_28);
    fast_dec_word_timer((int *)&vars->timer_2C);
    if (hit != 0 && (hit->source != vars->last_attacker ||
                     vars->timer_28 == 0)) {
        vars->last_attacker = hit->source;
        vars->timer_28 = 25;
        if (vars->timer_2C == 0) {
            if (*(unsigned short *)(&hit->kind) == 0x101 && vars->is_shocked == 0) {
                vars->timer_2C = 83;
                vars->is_shocked = 1;
            } else {
                vars->is_shocked = 0;
            }
        }
        PlayMobySound(0, 0, object);
        vars->hits_left -= hit->damage;
        gfx_start_color_fade_pal(object, vars);
        if (vars->hits_left < 0.0f) {
            vec_add_random_offset(direction, 0.6f);
            SpawnExplosionEffects_pal(object, direction, 0, 0.0f, 0.0f, 0, 0, 0,
                         4.0f, 3.0f, 9.0f, 1.0f, 2, 12.0f, 1, 1, -1, 0, 0x810001);
            object->state = 6;
        }
    }
    ((unsigned char *)object)[0xA8] = 0xFF;
    gfx_update_color_fade_pal(object, vars);
}

/* moby_spring_away_from_player_pal, level 00's copy of moby_spring_away_from_player_game_pal. */

extern char g_coll_hit_position[];

extern void moby_get_facing_direction(char *, float *);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern int moby_move_and_collide(char *, float *, float, float, float, int);

/* Pushes a springy object down when the player stands on it and lets it bounce back up. Keeps it above the floor (PAL). */
void moby_spring_away_from_player_pal(Moby *obj)
{
    DecoyVars *vars = obj->pvars;
    short flag = g_hero.still_frames;
    float up[4] __attribute__((aligned(16)));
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
    float height_along, side_len, step, ground_gap, new_speed;

    if (vars->is_dying == 0 && flag == 0)
        return;
    moby_get_facing_direction(obj->position, up);
    ground_gap = 0.0f;
    FastVecSub(to_object, obj->position, g_hero.motion.pos);
    projection = FastVecDot(to_object, up);
    FastVecScale(along_up, up, projection);
    FastVecSub(side_offset, to_object, along_up);
    height_along = FastVecLength(along_up);
    side_len = FastVecLength(side_offset);
    FastVecScale(probe_below, up, -2.5f);
    FastVecAdd(probe_below, obj->position, probe_below);
    FastVecScale(probe_above, up, 0.5f);
    FastVecAdd(probe_above, obj->position, probe_above);
    if (CollLine(probe_above, probe_below, 2, 0, 0)) {
        qcopy(ground_point, g_coll_hit_position);
        mode = 0;
    } else {
        mode = 1;
    }
    if (mode == 0) {
        FastVecSub(push, ground_point, obj->position);
        projection = FastVecDot(push, up);
        FastVecScale(ground_along, up, projection);
        ground_gap = FastVecLength(ground_along);
    }
    if (vars->is_dying == 0) {
        if (!(side_len < 1.0f))
            return;
        if (!(height_along < 1.3f))
            return;
        vars->is_dying = 1;
    }
    qcopy(push, side_offset);
    push_amount = side_len - 1.4f;
    if (push_amount > 0.0f)
        push_amount = 0.0f;
    if (flag == 0)
        push_amount = 0.0f;
    math_spring_float_to_goal(&push_amount, 0.0f, &vars->side_distance, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(4)));
    if (push_amount == 0.0f && vars->side_distance == 0.0f && ground_gap < 0.02f)
        vars->is_dying = 0;
    if (side_len < vars->side_distance)
        vars->side_distance = side_len;
    if (vars->side_distance < side_len)
        vec_scale_to_length(push, push, vars->side_distance);
    moby_move_and_collide(obj, push, 0.5f, 0.4f, 0.0f, 0);
    if (mode == 0) {
        if (FastVecDot(ground_along, up) > 0.0f) {
            qcopy(obj->position, ground_point);
            vars->speed = 0.0f;
        } else {
            new_speed = vars->speed - 0.0096f;
            vars->speed = new_speed;
            FastVecScale(push, up, new_speed);
            FastVecAdd(obj->position, push, obj->position);
            FastVecSub(ground_to_object, ground_point, obj->position);
            if (FastVecDot(ground_to_object, up) > 0.0f) {
                qcopy(obj->position, ground_point);
                vars->speed = 0.0f;
            }
        }
    } else {
        vars->speed -= PAL_ACCEL(0.006666667f);
        FastVecScale(push, up, vars->speed);
        FastVecAdd(obj->position, push, obj->position);
    }
}
