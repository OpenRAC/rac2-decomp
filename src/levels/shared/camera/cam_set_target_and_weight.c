#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"

extern void clear_vector_xyz(char *p);
extern void cam_update_angles_to_target(char *p);

#define ORBIT_VALUES 5
/* An orbit camera slot: a Camera whose type_data holds the view angles and the five orbit values. */
typedef struct OrbitCamObj {
    u8 pad_00[48];
    f32 pos[4]; /* 0x30 */
    f32 rot[4]; /* 0x40: Euler angles of the view */
    f32 values[ORBIT_VALUES]; /* 0x50: indexed by ORBIT_YAW and so on */
    u8 pad_64[12];
    OrbitCameraState *state; /* 0x70 */
} OrbitCamObj;

/* Copies the full aligned target vector into both state slots, records the
 * weight and refreshes the two five-float blend records and owner transform. */
/* Sets the camera's target position and blend weight, then refreshes the camera state. */
/* rac1-decomp src/overlays/shared/camera_modes_and_scripts.c: initialize_orbit_camera_from_parameters() */
void cam_set_target_and_weight(OrbitCamObj *camera, void *values, void *place, float yaw) {
    OrbitCameraState *state = camera->state;
    OrbitCameraOrigin *origin = &state->origin;
    qcopy(&origin->pos, place);
    qcopy(state->origin_goal, place);
    origin->rot[2] = yaw;
    vec_copy5_blend_first(state->goal, values, yaw);
    vec_copy5_blend_first(camera->values, values, 0.0f);
    moby_zero_five_words(state->vel);
    clear_vector_xyz(state->origin_vel);
    cam_update_angles_to_target(camera);
}
