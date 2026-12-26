#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct IsPathClearVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
} IsPathClearVars;

/* func_L23_003C0A60 is a unit of its own: it reads $gp data. */

typedef int TI128 __attribute__((mode(TI)));

extern float g_enemy_probe_max_distance __attribute__((sda));
extern float g_vec_scale_length_limit __attribute__((sda));

extern float fast_vec_dist(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, int, int);
extern void mothership_project_point_onto_surface(void *, float);

typedef struct { u8 pad[0x18]; char *hit; } VisibilityCollision;
extern VisibilityCollision g_last_ray_hit;

/* Checks that nothing solid blocks the straight route from the enemy to its target, stepping along it. */
int IsPathClear(Moby *moby, TI128 *start_pos, TI128 *target_pos) {
    IsPathClearVars *vars = moby->pvars;
    TI128 loc[6];
    int found;
    char *hit;

    if (g_enemy_probe_max_distance < fast_vec_dist(start_pos, target_pos))
        return 0;
    qcopy(&loc[0], target_pos);
    mothership_project_point_onto_surface(&loc[0], vars->unk_54 + vars->unk_50);
    FastVecSub(&loc[1], &loc[0], start_pos);
    vec_scale_to_length(&loc[1], &loc[1], g_vec_scale_length_limit);
    qcopy(&loc[4], start_pos);
    qcopy(&loc[2], start_pos);
    mothership_project_point_onto_surface(&loc[2], vars->unk_54 + vars->unk_50);
    found = 0;
    do {
        float distance = fast_vec_dist(&loc[4], &loc[0]);

        if (distance < g_vec_scale_length_limit) {
            if (distance < 0.0f)
                return 1;
            vec_scale_to_length(&loc[5], &loc[1], distance);
            found = 1;
            FastVecAdd(&loc[3], &loc[4], &loc[5]);
            mothership_project_point_onto_surface(&loc[3], vars->unk_54 + vars->unk_50);
        } else {
            FastVecAdd(&loc[3], &loc[4], &loc[1]);
            mothership_project_point_onto_surface(&loc[3], vars->unk_54 + vars->unk_50);
        }
        if (CollLine(&loc[2], &loc[3], 0x10, 0, 0)) {
            hit = g_last_ray_hit.hit;
            if (hit != moby && hit != g_hero.moby)
                return 0;
        }
        qcopy(&loc[2], &loc[3]);
        FastVecAdd(&loc[4], &loc[4], &loc[1]);
    } while (found == 0);
    return 1;
}
