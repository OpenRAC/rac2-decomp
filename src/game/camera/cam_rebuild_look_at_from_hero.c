#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
extern char g_camera_l00_state[];
extern void vec_scale_to_length(float *, float *, float);
extern void cam_compute_aim_angles(float *, float *, float *, float *, float *, float *);

/* Rebuilds the camera look-at data from the hero's current view. */
void cam_rebuild_look_at_from_hero(void)
{
    Vector first;
    Vector second;
    Vector third;
    Hero *resident = &g_hero;
    char *camera = g_camera_l00_state + 0x290;

    vec_scale_to_length(first.f, resident->moby->rot_rows, 1.0f);
    vec_scale_to_length(second.f, resident->moby->rot_rows[1], 1.0f);
    vec_scale_to_length(third.f, resident->moby->rot_rows[2], 1.0f);
    *(Quad *)(camera + 0x90) = first.q;
    *(Quad *)(camera + 0xA0) = third.q;
    cam_compute_aim_angles((float *)(camera + 0x70), (float *)(camera + 0xC0),
                 &resident->motion, first.f, second.f, third.f);
    *(Quad *)(camera + 0xB0) = *(Quad *)(camera + 0xD0);
}
