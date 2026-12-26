#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"

extern float coll_probe_ground_height_below(void *, float, int);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern void moby_transform_joint_point(void *, int, void *);
extern int CollLine(void *, void *, int, void *, void *);
extern s32 TransitionTaboraSlot(void *, void *, void *);
extern char *g_hero_moby_target;
extern volatile float g_ground_probe_height_offset[] __attribute__((sda));

/* Aims the Desert Dune Monster's sweeping attack at its target and hurts whatever it hits on the way. */
void dune_monster_sweep_attack(Moby *actor) {
    float target[4], origin[4], desired[4], matrix[16];
    char hit[48];
    float start[4], end[4];
    DesertDuneMonsterVars *vars = actor->pvars;
    float speed = vars->speed_21C * 20.0f;
    float distance;
    qcopy(origin, vars->unk_120);
    origin[2] = coll_probe_ground_height_below(origin, 6.0f, 0) + 0.6f;
    desired[0] = FastCos(FastAddRotations(vars->speed_208, vars->sweep)) * 8.0f;
    desired[1] = FastSin(FastAddRotations(vars->speed_208, vars->sweep)) * 8.0f;
    desired[2] = 0.0f;
    FastVecAdd(desired, desired, actor->position);
    desired[2] = coll_probe_ground_height_below(desired, 0.5f, 0) + 0.6f;
    if (vars->unk_1B8) vars->unk_1CC += 0.05f;
    else vars->unk_1CC -= 0.05f;
    if (vars->unk_1CC > 1.0f) vars->unk_1CC = 1.0f;
    else if (vars->unk_1CC < 0.0f) vars->unk_1CC = 0.0f;
    FastVecScale(desired, desired, 1.0f - vars->unk_1CC);
    FastVecScale(origin, origin, vars->unk_1CC);
    FastVecAdd(target, desired, origin);
    moby_transform_joint_point(actor, 4, matrix);
    vec_scale_to_length(origin, matrix, 0.7f);
    FastVecAdd(matrix + 12, matrix + 12, origin);
    target[2] = vars->unk_140[2];
    FastVecSub(origin, target, matrix + 12);
    origin[2] = 0.0f;
    vec_scale_to_length(origin, origin, speed);
    FastVecAdd(desired, origin, matrix + 12);
    desired[2] = vars->unk_140[2];
    FastVecSub(desired, desired, matrix + 12);
    vec_scale_to_length(desired, desired, speed);
    FastVecAdd(desired, desired, matrix + 12);
    distance = vec_distance_xy(vars->unk_120, matrix + 12);
    if (distance < speed) {
        *(char **)(hit + 16) = actor;
        *(int *)(hit + 20) = 1;
        *(float *)(hit + 28) = (float)vars->info.damage;
        *(int *)(hit + 32) = 1;
        *(float *)(hit + 0) = FastCos(actor->rot[2]);
        *(float *)(hit + 4) = FastSin(actor->rot[2]);
        *(u8 *)(hit + 25) = 1;
        *(u16 *)(hit + 26) = (u16)actor->oclass;
        *(float *)(hit + 12) = HIT_PUSH_MARK;
        *(float *)(hit + 8) = 1.0f;
        *(u8 *)(hit + 24) = 0;
        vec_scale_to_length(start, origin, distance - 1.0f);
        FastVecAdd(start, start, matrix + 12);
        vec_scale_to_length(end, origin, distance + 1.0f);
        FastVecAdd(end, end, matrix + 12);
        if (g_hero.state.current != HERO_STATE_RIDE)
            end[2] = start[2] = coll_probe_ground_height_below(vars->unk_140, 0.5f, 0) + g_ground_probe_height_offset[0];
        else
            end[2] = start[2] = coll_probe_ground_height_below(g_hero.ship_moby->position, 0.5f, 0) + g_ground_probe_height_offset[0];
        if (g_hero.ship_moby && g_hero_moby_target == g_hero.ship_moby)
            end[2] = start[2] = *(float *)(g_hero_moby_target + 0x18) + g_ground_probe_height_offset[0];
        if (!CollLine(start, end, 0, actor, hit)) {
            start[2] -= 0.5f;
            end[2] -= 0.5f;
            CollLine(start, end, 0, actor, hit);
        }
    }
    TransitionTaboraSlot(actor, matrix, desired);
}
