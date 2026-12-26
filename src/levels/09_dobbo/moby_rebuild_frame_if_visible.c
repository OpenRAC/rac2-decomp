#include "common.h"
#include "pvars/patrol_drone.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern int math_random_int_below(int);
extern float IntToFloat(int);
extern int fast_bsphere_check(float *, float);
extern void moby_transform_joint_point(char *, int, char *);
extern void vec_scale_to_length(float *, float *, float);

/* If the object is on screen, rebuilds its camera-facing frame and asks for it to be drawn. */
void moby_rebuild_frame_if_visible(unsigned char *moby) {
    Moby *moby_bytes = moby;
    PatrolDroneVars *vars = moby_bytes->pvars;
    float sphere[4] __attribute__((aligned(16)));
    if (math_random_int_below(5) == 0)
        return;
    qcopy(sphere, moby_bytes->position);
    sphere[3] = 4.0f;
    if (fast_bsphere_check(sphere, IntToFloat(moby_bytes->draw_dist)) == -1)
        return;
    moby_transform_joint_point((char *)moby_bytes, 1, (char *)vars->unk_340);
    vec_scale_to_length((float *)vars->unk_340, (float *)vars->unk_340, 1.0f);
    vec_scale_to_length((float *)vars->unk_350, (float *)vars->unk_350, 1.0f);
    vec_scale_to_length((float *)vars->unk_360, (float *)vars->unk_360, 1.0f);
    vars->unk_42C = 2;
}
