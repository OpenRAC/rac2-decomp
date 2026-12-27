#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "game/moby.h"

extern float moby_measure_target_reach(char *,char *,float,float,float,float,int *);
extern unsigned int g_target_moby_list[];

/* Returns the moby in the target list with the lowest reach score from a point (distance,
   weighted up by the angle off facing_angle), or 0 if none qualifies. Targets out of range or
   whose target info starts with 0.0 are skipped; a negative angle limit disables it. */
void *FindBestTargetByReach(VecQuad *from, float facing_angle, float max_distance, float max_angle, float max_elevation)
{
    VecQuad origin = *from;
    char *origin_ptr = (char *)&origin;
    float best_score = 1.0e8f;
    float score;
    int best_moby = 0;
    int out_of_range;
    unsigned int moby = g_target_moby_list[0];
    int index = 0;
    TargetInfo *target_info;

    while (moby) {
        target_info = (void *)moby_get_target_info((void *)moby);
        if ((void *)target_info != 0 && target_info->health != 0.0f) {
            score = moby_measure_target_reach(origin_ptr, (char *)moby, facing_angle, max_distance, max_angle, max_elevation, &out_of_range);
            if (!out_of_range) {
                if (score < best_score) {
                    best_score = score;
                    best_moby = moby;
                }
            }
        }
        moby = g_target_moby_list[++index];
    }
    return best_moby;
}
