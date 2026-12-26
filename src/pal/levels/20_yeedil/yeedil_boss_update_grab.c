#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_boss.h"
typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} Vec;
extern char g_effect_color_table[] __attribute__((sda));
extern float g_yeedil_grab_turn_scale SDATA(D_L20_001B2124);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern float vec_distance_xy(void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern int moby_start_effect_from_entry(void *, float);
extern int moby_move_to_target_temp_limits_pal(void *, void *, int, float, float, float);
extern void vec_transform_by_object_or_given(void *, void *, void *, int);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int coll_sweep_from_object(void *, void *, int, float, float, float, int, int,
                          int);
extern void moby_l00_raise_state_to_8(void *);
extern void moby_raise_state_to_eight_copy(void *);
extern int path_push_point_away(void *, void *, void *, float);

/* Runs one step of the enemy grab move. It turns toward the hero, keeps the hero held close, throws effects around, and wakes up a nearby turret. (PAL) */
int yeedil_boss_update_grab_pal(Moby *obj) {
    YeedilBossVars *state = obj->pvars;
    char *basis;
    char *hero;
    char *turret;
    Vec pos;
    float angle;
    float rate;

    angle = fast_arc_tan(g_hero.motion.pos[0] - obj->position[0],
                          g_hero.motion.pos[1] - obj->position[1]);
    if (FastDiffRots(obj->rot[2], angle) < 1.57079637f) {
        angle = fast_arc_tan(g_hero.motion.pos[0] - obj->position[0],
                              g_hero.motion.pos[1] - obj->position[1]);
        moby_start_effect_from_entry(obj, angle);
    }
    g_hero.moby->collision = 0;
    basis = (char *)state + 0xF0;
    moby_move_to_target_temp_limits_pal(obj, g_effect_color_table, 0x10, obj->rot[2], -1.0f, -1.0f);
    hero = g_hero.moby;
    *(int *)(hero + 0x98) = *(int *)(*(char **)(hero + 0x24) + 0x10);
    vec_transform_by_object_or_given(obj, basis, basis, 0);
    state->unk_F4 = 0;
    matrix_mul_vec3(basis, basis, obj->rot_rows);
    rate = (state->rate + state->rate) / state->unk_78;
    if (rate < 0.5f) {
        rate = 0.5f;
    }
    state->unk_1804 =
        FastAddRotations(state->unk_1804, g_yeedil_grab_turn_scale * (rate * 0.0003490659f));
    FastVecAdd(&pos, obj->rot_rows, obj->position);
    coll_sweep_from_object(obj, &pos, 0x10008, 3.0f, (float)state->unk_34, 2.0f, 0, 1, 0);
    qcopy(&pos, obj->position);
    pos.f[2] += 5.0f;
    coll_sweep_from_object(obj, &pos, 0x10000, 5.5f, 50.0f, 2.0f, 0, 1, 0);
    turret = state->unk_D4;
    if (turret) {
        if (*(short *)(turret + 0xAA) == MOBY_CLASS_MINITURRET) {
            moby_l00_raise_state_to_8(turret);
        } else if (*(short *)(turret + 0xAA) == MOBY_CLASS_MEGATURRET) {
            moby_raise_state_to_eight_copy(turret);
        }
    }
    if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
        if (vec_distance_xy((&g_hero.motion), obj->position) <= 4.0f) {
            g_hero.motion.pos[2] += 5.0f;
            g_hero.motion.pos[2] = coll_probe_ground_height_below((&g_hero.motion), 0, 0.5f);
            g_hero.move_lock_timer = 5;
            g_hero.collision_off_frames = 5;
        }
    }
    return path_push_point_away(state->unk_210, obj->position, obj->position, state->radius);
}
