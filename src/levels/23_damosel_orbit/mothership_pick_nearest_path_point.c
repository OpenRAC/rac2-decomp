#include "include_asm.h"
#include "names.h"

/* func_L23_00418DC0 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

typedef int s32;
typedef short s16;
typedef int TI128 __attribute__((mode(TI)));

extern void FastVecSub(float *, const float *, const float *);

extern void vec_scale_to_length(char *, char *, float);

extern void FastVecAdd(char *, char *, char *);

extern float fast_vec_dist(char *, char *);

extern char g_hero_position[];

extern int *g_path_lists[];

extern s32 mothership_is_value_not_in_slots(s32 arg0);

/* Finds the point, over the 47 listed path pieces, nearest to a probe point 4 units from the
   moby on its far side from the hero. Each closer point found pushes its piece into the history
   and stores the point number at pvars+0x396; onlyAllowed skips pieces held in other slots. */
void mothership_pick_nearest_path_point(char *moby, s32 onlyAllowed) {
    extern void mothership_push_path_history();
    struct {
        TI128 a;
        float b[4];
    } probe;
    char *position = moby + 0x10;
    char *pvars;
    char *piece_ids;
    float best_distance;
    s32 i;

    pvars = *(char **)(moby + 0x68);
    probe.a = *(TI128 *)position;
    FastVecSub(probe.b, (float *)position, (float *)g_hero_position);
    piece_ids = pvars + 0x230;
    best_distance = 30000.0f;
    vec_scale_to_length((char *)probe.b, (char *)probe.b, 4.0f);
    FastVecAdd((char *)&probe.a, (char *)&probe.a, (char *)probe.b);
    for (i = 0; i < 0x2F; i++) {
        int *path;
        s32 k;

        if (onlyAllowed != 0 && mothership_is_value_not_in_slots(i) == 0)
            continue;
        path = g_path_lists[*(int *)(piece_ids + (i << 2))];
        for (k = 0; k < *path; k++) {
            float distance = fast_vec_dist((char *)path + 0x10 + k * 0x10, (char *)&probe.a);

            if (distance < best_distance) {
                best_distance = distance;
                mothership_push_path_history(moby, i);
                *(s16 *)(pvars + 0x396) = k;
            }
        }
    }
}
