#include "include_asm.h"
#include "names.h"


typedef int s32;
typedef short s16;
typedef int TI128 __attribute__((mode(TI)));
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern float fast_vec_dist(char *, char *);
extern char g_hero_position[];
extern int *g_path_lists[];

/* Same body as func_L23_00418DC0, with this function's own callees. */
/* Finds the lane point nearest to just ahead of the ship and stores that lane and point as the ship's current spot. */
void lane_store_nearest_point_as_current(char *moby, s32 enabled_only) {
    extern void lane_remember_chosen();
    struct {
        TI128 a;
        float b[4];
    } probe;
    char *src = moby + 0x10;
    char *vars;
    char *lane_ids;
    float best_distance;
    s32 i;

    vars = *(char **)(moby + 0x68);
    probe.a = *(TI128 *)src;
    FastVecSub(probe.b, (float *)src, (float *)g_hero_position);
    lane_ids = vars + 0x2A0;
    best_distance = 30000.0f;
    vec_scale_to_length((char *)probe.b, (char *)probe.b, 4.0f);
    FastVecAdd((char *)&probe.a, (char *)&probe.a, (char *)probe.b);
    for (i = 0; i < 0x20; i++) {
        int *lane_path;
        s32 point;

        if (enabled_only != 0 && list_is_key_missing(i) == 0)
            continue;
        lane_path = g_path_lists[*(int *)(lane_ids + (i << 2))];
        for (point = 0; point < *lane_path; point++) {
            float distance = fast_vec_dist((char *)lane_path + 0x10 + point * 0x10, (char *)&probe.a);

            if (distance < best_distance) {
                best_distance = distance;
                lane_remember_chosen(moby, i);
                *(s16 *)(vars + 0x356) = point;
            }
        }
    }
}
