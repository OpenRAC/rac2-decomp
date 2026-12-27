#include "common.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
extern CameraSystem g_camera_l00;
typedef struct SetupBlendView {
    unsigned int word0;
    float value4;
    float value8;
    unsigned int wordC;
} SetupBlendView;

/* Starts the swing shot camera: sets the default offsets and spring settings, copies the start
   transform and aims it at the current swing node or the hero's facing. */
void cam_swingshot_init_pal(unsigned char *object)
{
    TargetCameraState *data=*(unsigned char **)(object+0x70);
    TargetCameraFollow *part=&data->follow;
    TargetCameraState *updated;
    unsigned char *tracking;
    unsigned char *translation;
    Camera *matrix;
    part->look_height=1.5f;
    part->unk_48=0.20943953f;
    part->unk_58=0.0017453295f;
    part->unk_5C=-0.0043633236f;
    part->use_hero_moby_yaw=0;
    part->hero_moby=(void *)g_hero.moby;
    {
        unsigned char *settings=*(unsigned char **)(object+0x70)+0xA0;
        *(float *)settings=4.64f;
        *(float *)(settings+4)=0.5f;
        *(float *)(settings+0x10)=2.0f;
        *(float *)(settings+0x14)=0.05f;
    }
    {
        unsigned char *settings=*(unsigned char **)(object+0x70);
        *(float *)(settings+0x10)=0.01f;
        *(float *)(settings+0x14)=0.3f;
        *(short *)(settings+0x1E)=100;
        *(int *)(settings+0x18)=0;
        *(short *)(settings+0x1C)=0;
        vec_clear_128(settings);
    }
    {
        unsigned char *settings=*(unsigned char **)(object+0x70);
        SetupBlendView *blend=(SetupBlendView *)(settings+0x30);
        blend->value4=0.02f;
        blend->value8=0.2f;
        blend->wordC=0;
        *(unsigned int *)(settings+0x30)=0;
    }
    updated=*(unsigned char **)(object+0x70);
    tracking=&updated->yaw;
    *(int *)(tracking+4)=0;
    matrix=g_camera_l00.previous;
    translation=object+0x30;
    qcopy(translation,matrix->pos);
    qcopy(object,matrix);
    qcopy(object+0x10,matrix->basis[1]);
    qcopy(object+0x20,matrix->basis[2]);
    qcopy(object+0x40,object);
    *(short *)(object+0x7E)=0;
    if((unsigned int)(g_hero.state.current-0x2B)<2) {
        part->dir[0]=FastCos(g_hero.swing_yaw);
        part->dir[1]=FastSin(g_hero.swing_yaw);
        *(int *)&part->dir[2]=0;
        updated->yaw=g_hero.swing_yaw;
        *(void **)(tracking+8)=(void *)g_hero.swing_target_moby;
    } else {
        unsigned char *direction=data->follow.dir;
        FastVecSub(direction,g_hero.grapple_target->position,translation);
        *(int *)&part->dir[2]=0;
        *(int *)&part->dir[3]=0;
        vec_scale_to_length(direction,direction,1.0f);
        updated->yaw=fast_arc_tan(part->dir[0],part->dir[1]);
        *(void **)(tracking+8)=(void *)g_hero.grapple_target;
    }
    g_camera_l00.blend.next_kind=2;
    g_camera_l00.blend.phase=1;
    g_camera_l00.blend.orbit.frames=50;
}
