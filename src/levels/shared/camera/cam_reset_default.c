#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "game/moby.h"
/* cam_reset_default: selects the default camera and copies its position and target. */
extern CameraSystem g_camera_l00;
extern char g_cam_default_params[];
extern void cam_update_follow_hero(void);
extern void moby_call_class_update(char *);
extern void cam_copy_working_data(void);
extern void cam_l00_init_blend_values(void);

/* Switches back to the default camera: clears the state of the current camera object, takes the
   one with handle 0, gives it the default parameters and runs its first update. Its position and
   the hero's position, stored as the target, are then copied into the camera state before the
   blend values are set up. */
void cam_reset_default(void)
{
    if (g_camera_l00.current) {
        *(short *)(((char *)g_camera_l00.current)+0x8e)=0;
        ((char *)g_camera_l00.current)[0x7d]=0;
        *(short *)(((char *)g_camera_l00.current)+0x7e)=0;
    }
    g_camera_l00.current=cam_find_record(0);
    *(short *)(((char *)g_camera_l00.current)+0x8e)=1;
    *(char **)(((char *)g_camera_l00.current)+0x70)=g_cam_default_params;
    ((char *)g_camera_l00.current)[0x7d]=0;
    g_camera_l00.blend.phase=0;
    cam_update_follow_hero();
    g_camera_l00.water_frames=0;
    moby_call_class_update(g_camera_l00.current);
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
    cam_l00_init_blend_values();
}
