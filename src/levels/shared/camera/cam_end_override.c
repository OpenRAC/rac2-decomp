#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/camera.h"

/* clears object byte then calls the measured four-float helper when the field is nonnegative */
/* Ends a camera override: clears its active flag and eases the camera blend back to normal. */
void cam_end_override(Moby *object) {
 (*(u8 *)((char *)object + 0x1d))=0;
 if (object->position[0]>=0.0f)
  cam_set_value_target(0, 3, 1.1243411f, 0.005f, 0.2f, 0.0f);
}

extern CameraSystem g_camera_l00;
extern float g_fov_tangent_l00;

/* Initialize the shared blend fields and the quotient of the two helper results. */
/* Sets up the starting camera blend values when a level begins. */
void cam_init_blend_values_l00(void) {
    CameraSystem *camState = (char *)&g_camera_l00;
    float blendValue = 1.1243411f;
    float angle = 0.56217057f;
    float first, second;

    ((u8 *)camState)[0x3E9] = 0;
    camState->unk_3D4 = blendValue;
    camState->unk_3D8 = blendValue;
    first = FastSin(angle);
    second = FastCos(angle);
    g_fov_tangent_l00 = first / second;
    UpdateViewContext();
    camState->unk_3DC = 0.005f;
    camState->unk_3E0 = 0.2f;
    camState->unk_3D0 = 0;
    camState->unk_3E4 = 0;
}
