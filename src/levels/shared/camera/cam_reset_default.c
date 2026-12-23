#include "names.h"
/* func_L00_002D9D98: selects the default camera and copies its position and target. */
typedef int Quad __attribute__((mode(TI)));
typedef struct {
    char pad0[0x140];
    union { Quad q; float f[4]; } position;
    char pad150[0x40];
    char *active;
    char pad194[0xc];
    float target[3];
    char pad1ac[0xe4];
    short state;
    char pad292[0x172];
    int flags;
} CameraState;
extern CameraState g_scalar_transition_state;
extern char g_cam_default_params[];
extern float g_hero_position[3];
extern char *moby_find_record_by_handle_id(int);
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
    CameraState *camera = &g_scalar_transition_state;
    if (camera->active) {
        *(short *)(camera->active+0x8e)=0;
        camera->active[0x7d]=0;
        *(short *)(camera->active+0x7e)=0;
    }
    camera->active=moby_find_record_by_handle_id(0);
    *(short *)(camera->active+0x8e)=1;
    *(char **)(camera->active+0x70)=g_cam_default_params;
    camera->active[0x7d]=0;
    camera->state=0;
    cam_update_follow_hero();
    camera->flags=0;
    moby_call_class_update(camera->active);
    cam_copy_working_data();
    { char *camera_object=camera->active;
      float *position=camera->position.f;
      *(Quad *)position=*(Quad *)(camera_object+0x30);
      { float *saved_position=(float *)(camera_object+0x64);
        saved_position[0]=position[0]; saved_position[1]=position[1]; saved_position[2]=position[2];
      }
      { float *target=camera->target; float *hero_position=g_hero_position;
        target[0]=hero_position[0]; target[1]=hero_position[1]; target[2]=hero_position[2];
      }
    }
    cam_l00_init_blend_values();
}
