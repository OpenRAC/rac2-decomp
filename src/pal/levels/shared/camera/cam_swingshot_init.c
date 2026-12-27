#include "common.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/camera/cam_swingshot_init.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ u32 unk_30;
} CamSwingshotInitSettings;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
} CamSwingshotInitTracking;

extern CameraSystem g_camera_l00;

/* Starts the swing shot camera: sets the default offsets and spring settings, copies the start
   transform and aims it at the current swing node or the hero's facing. */
void cam_swingshot_init_pal(Camera *object)
{
    TargetCameraState *vars=object->state_buf;
    TargetCameraFollow *part=&vars->follow;
    TargetCameraState *updated;
    CamSwingshotInitTracking *tracking;
    unsigned char *translation;
    Camera *matrix;
    part->look_height=1.5f;
    part->unk_48=0.20943953f;
    part->unk_58=0.0017453295f;
    part->unk_5C=-0.0043633236f;
    part->use_hero_moby_yaw=0;
    part->hero_moby=(void *)g_hero.moby;
    {
        unsigned char *settings=object->state_buf+0xA0;
        *(float *)settings=4.64f;
        ((CamSwingshotInitSettings *)settings)->unk_04=0.5f;
        ((CamSwingshotInitSettings *)settings)->unk_10=2.0f;
        ((CamSwingshotInitSettings *)settings)->unk_14=0.05f;
    }
    {
        unsigned char *settings=object->state_buf;
        ((CamSwingshotInitSettings *)settings)->unk_10=0.01f;
        ((CamSwingshotInitSettings *)settings)->unk_14=0.3f;
        ((CamSwingshotInitSettings *)settings)->unk_1E=100;
        ((CamSwingshotInitSettings *)settings)->unk_18=0;
        ((CamSwingshotInitSettings *)settings)->unk_1C=0;
        vec_clear_128(settings);
    }
    {
        unsigned char *settings=object->state_buf;
        SetupBlendView *blend=(SetupBlendView *)(settings+0x30);
        blend->value4=0.02f;
        blend->value8=0.2f;
        blend->wordC=0;
        ((CamSwingshotInitSettings *)settings)->unk_30=0;
    }
    updated=object->state_buf;
    tracking=&updated->yaw;
    tracking->unk_04=0;
    matrix=g_camera_l00.previous;
    translation=object->pos;
    qcopy(translation,matrix->pos);
    qcopy(object,matrix);
    qcopy(object->basis[1],matrix->basis[1]);
    qcopy(object->basis[2],matrix->basis[2]);
    qcopy(object->type_data,object);
    object->transition_state=0;
    if((unsigned int)(g_hero.state.current-0x2B)<2) {
        part->dir[0]=FastCos(g_hero.swing_yaw);
        part->dir[1]=FastSin(g_hero.swing_yaw);
        part->dir[2]=0;
        updated->yaw=g_hero.swing_yaw;
        tracking->unk_08=(void *)g_hero.swing_target_moby;
    } else {
        unsigned char *direction=vars->follow.dir;
        FastVecSub(direction,g_hero.grapple_target->position,translation);
        part->dir[2]=0;
        part->dir[3]=0;
        vec_scale_to_length(direction,direction,1.0f);
        updated->yaw=fast_arc_tan(part->dir[0],part->dir[1]);
        tracking->unk_08=(void *)g_hero.grapple_target;
    }
    g_camera_l00.blend.next_kind=2;
    g_camera_l00.blend.phase=1;
    g_camera_l00.blend.orbit.frames=50;
}
