#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void *g_camera_control_ptr;
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);

/* Builds a normalized direction and its mode-dependent scale, then updates the
 * owner's basis and keeps a full aligned copy of its resulting first row. */
/* Points the camera along the hero direction and rebuilds its three axes. */
void cam_build_basis_from_hero(Camera *owner)
{
    VecQuad direction;
    VecQuad scaled;
    u8 mode;
    void *basis;
    vec_scale_to_length(&direction, g_hero.moby->rot_rows[2], 1.0f);
    mode = g_hero.vehicle_mode;
    if (mode == HERO_AS_GIANT_CLANK)
        FastVecScale(&scaled, &direction, 9.5f);
    else if (mode == HERO_AS_CLANK)
        FastVecScale(&scaled, &direction, 0.75f);
    else
        FastVecScale(&scaled, &direction, 1.6f);
    FastVecAdd(owner->pos, g_hero.motion.pos, &scaled);
    basis = g_camera_control_ptr;
    qcopy(owner->basis[2], &direction);
    FastVecCross(owner->basis[1], basis, &direction);
    vec_scale_to_length(owner->basis[1], owner->basis[1], 1.0f);
    FastVecCross(owner, &direction, owner->basis[1]);
    qcopy(owner->type_data, owner);
}
