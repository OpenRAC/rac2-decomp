#include "include_asm.h"
#include "names.h"
typedef int Quadword __attribute__((mode(TI)));
extern char *moby_get_private_value_0(void *);
extern float moby_measure_target_reach(char *,char *,float,float,float,float,int *);
extern unsigned int g_target_moby_list[];

/* Returns the moby in the target list with the lowest reach score from a point (distance,
   weighted up by the angle off facing_angle), or 0 if none qualifies. Targets out of range or
   whose target info starts with 0.0 are skipped; a negative angle limit disables it. */
void *FindBestTargetByReach(Quadword *from, float facing_angle, float max_distance, float max_angle, float max_elevation)
{
    Quadword origin = *from;
    char *origin_ptr = (char *)&origin;
    float best_score = 1.0e8f;
    float score;
    int best_moby = 0;
    int out_of_range;
    unsigned int moby = g_target_moby_list[0];
    int index = 0;
    void *target_info;

    while (moby) {
        target_info = (void *)moby_get_private_value_0((void *)moby);
        if (target_info == 0)
            goto next;
        if (*(float *)target_info == 0.0f)
            goto next;
        score = moby_measure_target_reach(origin_ptr, (char *)moby, facing_angle, max_distance, max_angle, max_elevation, &out_of_range);
        if (out_of_range)
            goto next;
        if (score < best_score) {
            best_score = score;
            best_moby = (int)moby;
        }
    next:
        moby = g_target_moby_list[++index];
    }
    return best_moby;
}
