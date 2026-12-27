#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/render.h"
/* cam_reset_default: selects the default camera and copies its position and target. */
extern CameraSystem g_camera_l00;
extern char g_cam_default_params[];

/* Switches back to the default camera: clears the state of the current camera object, takes the
   one with handle 0, gives it the default parameters and runs its first update. Its position and
   the hero's position, stored as the target, are then copied into the camera state before the
   blend values are set up. */
void cam_reset_default(void)
{
    if (g_camera_l00.current) {
        g_camera_l00.current->hard_cut=0;
        ((char *)g_camera_l00.current)[0x7d]=0;
        g_camera_l00.current->transition_state=0;
    }
    g_camera_l00.current=cam_find_record(0);
    g_camera_l00.current->hard_cut=1;
    g_camera_l00.current->state_buf=g_cam_default_params;
    ((char *)g_camera_l00.current)[0x7d]=0;
    g_camera_l00.blend.phase=0;
    cam_update_follow_hero();
    g_camera_l00.water_frames=0;
    cam_call_type_activate_l00(g_camera_l00.current);
    cam_copy_working_data();
    { char *camera_object=g_camera_l00.current;
      float *position=g_camera_l00.pos;
      vec_copy(position, camera_object+0x30);
      { float *saved_position=(float *)(camera_object+0x64);
        saved_position[0]=position[0]; saved_position[1]=position[1]; saved_position[2]=position[2];
      }
      { float *target=g_camera_l00.follow.pos; float *hero_position=g_hero.motion.pos;
        target[0]=hero_position[0]; target[1]=hero_position[1]; target[2]=hero_position[2];
      }
    }
    cam_init_blend_values_l00();
}
