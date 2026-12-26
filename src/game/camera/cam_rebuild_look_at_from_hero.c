#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
extern char g_camera_l00_state[];
extern void vec_scale_to_length(float *, float *, float);
extern void cam_compute_aim_angles(float *, float *, float *, float *, float *, float *);

/* Rebuilds the camera look-at data from the hero's current view. */
void cam_rebuild_look_at_from_hero(void)
{
    Vec4 first;
    Vec4 second;
    Vec4 third;
    Hero *resident = &g_hero;
    CamBlend *camera = g_camera_l00_state + 0x290;

    vec_scale_to_length(first.f, resident->moby->rot_rows, 1.0f);
    vec_scale_to_length(second.f, resident->moby->rot_rows[1], 1.0f);
    vec_scale_to_length(third.f, resident->moby->rot_rows[2], 1.0f);
    *(VecQuad *)camera->orbit.fwd = (VecQuad)first.q;
    *(VecQuad *)camera->orbit.up = (VecQuad)third.q;
    cam_compute_aim_angles(&camera->orbit, camera->orbit.pos,
                 &resident->motion, first.f, second.f, third.f);
    *(VecQuad *)camera->orbit.rot = *(VecQuad *)camera->orbit.saved_rot;
}
