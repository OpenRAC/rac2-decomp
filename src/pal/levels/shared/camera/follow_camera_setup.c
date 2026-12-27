#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "globals/camera_control_ptr.h"
/* follow_camera_setup_pal, the PAL copy of follow_camera_setup (follow_camera_setup): the same C, with
 * g_camera_default_angle_short and g_camera_default_frame_count scaled to 50 Hz, 2000 becoming 1667 and the turn rates 0.00041887909.
 * The camera and orientation stores are reordered from the template to reach PAL's schedule.
 */
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/camera.h"
#include "structs/camera/follow_camera_setup.h"
extern int g_camera_setup_state_a SDATA(D_L00_001B1580), g_camera_setup_state_b SDATA(D_L00_001B1584);
extern int g_camera_default_angle_short SDATA(D_L00_001B1514), g_camera_default_frame_count SDATA(D_L00_001B1518);
extern float g_camera_default_view_x SDATA(D_L00_001B14A0), g_camera_default_view_y SDATA(D_L00_001B14A4);
extern float g_camera_default_plane_param SDATA(D_L00_001B1510), g_camera_default_aim_a SDATA(D_L00_001B14D4), g_camera_default_aim_b SDATA(D_L00_001B14D8), g_camera_default_aim_c SDATA(D_L00_001B14DC);
extern float g_follow_cam_lerp_factor_l00, g_cam_rotation_param;
extern int g_cam_collision_mask_saved_l00;
extern CameraSystem g_camera_l00;

extern void cam_follow_init_from_hero(unsigned char *);


/* Sets up the follow camera: clears its state blocks to the default view, aim and turn settings,
   then starts it from the hero or the previous camera (PAL: 50 Hz timings). */
void follow_camera_setup_pal(CameraOwner *owner)
{
    VecQuad projected, difference;
    CameraSettings *camera = &owner->state->camera;
    MovementState *movement;
    FollowState *root;
    OrientationState *orientation;
    RotationState *rotation;
    PlaneState *plane;
    TrackerState *tracker;
    float distance;
    unsigned char *initialPosition = &g_hero.motion;
    Hero *hero;
    g_camera_setup_state_a = 0;
    g_camera_setup_state_b = 0;
    qcopy(camera, initialPosition);
    hero = initialPosition - 0x80;
    camera->fB0 = 1.5f;
    camera->iC0 = ((int)hero->moby);
    camera->bC4 = 0;
    camera->bD6 = 0;
    camera->hC6 = 0;
    camera->hD8 = 0;
    camera->hEC = PAL_FRAMES(g_camera_default_angle_short);
    camera->fDC = g_camera_default_view_x;
    camera->fE4 = g_camera_default_view_y;
    camera->fE0 = 0.2f;
    camera->fE8 = 0.2f;
    camera->fB8 = 0.005f;
    camera->hEE = 0;
    camera->iB4 = 0;
    camera->hDA = 0;
    camera->iBC = 0;
    camera->iF0 = 0;
    camera->iF4 = 0;
    camera->iF8 = 0;
    camera->iFC = 0;
    movement = &owner->state->movement;
    movement->f30 = 2.0f;
    movement->f2C = 4.64f;
    movement->i34 = 0;
    movement->i38 = 0;
    movement->i28 = 0;
    movement->i20 = 0;
    movement->i24 = 0;
    movement->h3C = 0;
    movement->h3E = 0;
    movement->f48 = 0.003f;
    movement->f54 = 0.003f;
    movement->f58 = 4.64f;
    movement->i44 = 0;
    movement->i50 = 0;
    root = owner->state;
    root->h10 = 1;
    root->h12 = 0;
    root->h14 = 0;
    root->h16 = 0;
    g_follow_cam_lerp_factor_l00 = 0.85f;
    orientation = &owner->state->orientation;
    orientation->h0 = 0;
    orientation->f1C = 0.005f;
    orientation->f20 = 0.2f;
    orientation->f34 = PAL_ACCEL(DEG_PER_SEC(1));
    orientation->f38 = PAL_ACCEL(DEG_PER_SEC(1));
    orientation->i10 = 0;
    orientation->iC = 0;
    orientation->h2 = 0;
    orientation->i14 = 0;
    orientation->i18 = 0;
    orientation->i28 = 0;
    orientation->i2C = 0;
    orientation->i30 = 0;
    rotation = (RotationState *)(&owner->state->rotation);
    rotation->i0 = 0;
    rotation->f14 = g_cam_rotation_param;
    rotation->i8 = 0;
    rotation->i4 = 0;
    rotation->iC = 0;
    rotation->i10 = 0;
    rotation->f18 = DEG(30);
    rotation->i1C = 0;
    rotation->i20 = 0;
    rotation->i24 = 0;
    plane = (PlaneState *)(&owner->state->plane);
    plane->i0 = 0;
    plane->i10 = 0;
    plane->h4 = 0;
    plane->h6 = 0;
    plane->f8 = movement->f2C;
    plane->fC = g_camera_default_plane_param;
    tracker = (TrackerState *)(&owner->state->tracker);
    tracker->f30 = 0.0f;
    tracker->h3A = 0;
    tracker->h36 = 0;
    tracker->h38 = 0;
    tracker->h4C = 0;
    tracker->h4E = 0;
    tracker->h34 = 1667;
    tracker->f44 = g_camera_default_aim_a;
    tracker->f3C = g_camera_default_aim_c;
    tracker->f40 = g_camera_default_aim_b;
    tracker->i48 = g_cam_collision_mask_saved_l00;
    vec_clear_128(tracker->direction);
    if (owner->handoff == 2) {
        cam_follow_init_from_hero((unsigned char *)owner);
        vec_copy(owner->previous, owner);
        if (((CameraControlPtr *)g_camera_l00.previous)->mode == 7 && hero->frames_off_ground == 0)
            orientation->h0 = 0;
        else {
            int t = PAL_FRAMES(g_camera_default_frame_count);
            orientation->h0 = t;
            orientation->f24 = 1.0f / IntToFloat((short)t);
        }
    } else {
        cam_init_state_vectors((char *)owner);
        cam_follow_update_orientation(1);
    }
    FastVecSub(movement, owner->pos, camera->direction);
    vec_copy(movement->previous, movement);
    vec_copy(root, owner->pos);
    vec_copy(tracker->previous, owner->pos);
    distance = FastVecDot(movement, ((VecQuad *)g_hero.gravity_dir));
    FastVecScale(&projected, ((VecQuad *)g_hero.gravity_dir), distance);
    FastVecSub(&difference, movement, &projected);
    distance = movement->f2C - FastVecLength(&difference);
    tracker->f30 = distance;
    if (distance < -0.1f) tracker->h3A = 1;
    orientation->f8 = movement->f30;
    orientation->f4 = camera->fB0;
    owner->transition = 0;
}
