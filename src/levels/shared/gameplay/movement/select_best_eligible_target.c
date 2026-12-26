#include "common.h"
#include "structs/moby.h"

extern unsigned char g_hero_state_target_view[];
extern char *g_target_l00_list[];
extern unsigned char g_cam_follow_matrix[];

extern float hero_score_target_by_heading(char *, float, float, float, float, int *);
extern float hero_score_target_by_aim_axis(char *, void *, float, float, float, int *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void *moby_get_private_value_0(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, int, int);

/* Select the best eligible hero target, optionally testing line of sight. */
char *SelectBestEligibleTarget(void *axis, int type, int occlusion, float range,
                      float heading, float hlimit, float vlimit)
{
    float matrix[16] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    int blocked;
    char *best = 0;
    Moby *object;
    int index;
    float score, bestScore = 100000000.0f;

    if (g_hero_state_target_view[0x22c3])
        matrix_from_basis_rows(matrix, g_cam_follow_matrix);

    for (index = 0; (object = g_target_l00_list[index]) != 0; index++) {
        if (type != -1 && *(short *)(object->pclass + 0x46) != type)
            continue;
        if (type == 5) {
            float *data = moby_get_private_value_0(object);
            if (!data || data[0] == 0.0f)
                continue;
        }
        if (!(object->flags & 0x1000))
            continue;

        if (g_hero_state_target_view[0x22c3])
            score = hero_score_target_by_aim_axis(object, axis, range, hlimit, vlimit, &blocked, matrix);
        else
            score = hero_score_target_by_heading(object, heading, range, hlimit, vlimit, &blocked);
        if (blocked || !(score < bestScore))
            continue;

        if (occlusion) {
            qcopy_nc(start, g_hero_state_target_view + 0xe0);
            vec_scale_to_length(end, object->rot_rows[2], 1.0f);
            FastVecAdd(end, end, object->position);
            if (CollLine(start, end, 2, 0, 0))
                continue;
        }
        bestScore = score;
        best = object;
    }
    return best;
}
