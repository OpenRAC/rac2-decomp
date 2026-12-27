#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "structs/moby_blocks.h"
#include "game/collision.h"

extern Moby *g_target_list_l00[];
extern CameraSystem g_camera_l00;

extern float hero_score_target_by_heading(char *, float, float, float, float, int *);
extern float hero_score_target_by_aim_axis(char *, void *, float, float, float, int *, void *);

/* Select the best eligible hero target, optionally testing line of sight. */
char *SelectBestEligibleTarget(void *axis, int type, int occlusion, float range,
                      float heading, float hlimit, float vlimit)
{
    float matrix[16] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    int blocked;
    Moby *best = 0;
    Moby *object;
    int index;
    float score, bestScore = 100000000.0f;

    if ((char)g_hero.gravity_mode)
        matrix_from_basis_rows(matrix, g_camera_l00.matrix[0]);

    for (index = 0; (object = g_target_list_l00[index]) != 0; index++) {
        if (type != -1 && object->pclass->type != type)
            continue;
        if (type == 5) {
            TargetInfo *data = moby_get_target_info(object);
            if (!data || data->health == 0.0f)
                continue;
        }
        if (!(object->flags & MOBY_IS_TARGET))
            continue;

        if ((char)g_hero.gravity_mode)
            score = hero_score_target_by_aim_axis(object, axis, range, hlimit, vlimit, &blocked, matrix);
        else
            score = hero_score_target_by_heading(object, heading, range, hlimit, vlimit, &blocked);
        if (blocked || !(score < bestScore))
            continue;

        if (occlusion) {
            qcopy_nc(start, g_hero.motion.body_center);
            vec_scale_to_length(end, object->rot_rows[2], 1.0f);
            FastVecAdd(end, end, object->position);
            if (CollLine(start, end, 2, 0, 0))
                continue;
        }
        bestScore = score;
        best = object;
    }
    return (char *)best;
}
