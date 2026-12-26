#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
/* Measured owner prefix; its complete allocation remains unspecified. */
typedef struct SetupOwnerView {
    unsigned char prefix[0x194];
    unsigned char *matrix;
    unsigned char gap198[0x290-0x198];
    short value290;
    unsigned char value292;
    unsigned char value293;
    unsigned char gap294[0x314-0x294];
    int value314;
} SetupOwnerView;
extern SetupOwnerView g_camera_l00_state;
typedef struct SetupBlendView {
    unsigned int word0;
    float value4;
    float value8;
    unsigned int wordC;
} SetupBlendView;

extern void vec_clear_128(void *);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern float fast_arc_tan(float,float);

/* Sets up the swingshot camera when it starts. It copies the starting view, sets the follow and turn settings, and picks what to track based on what the hero is doing. */
void cam_swingshot_init(Camera *object)
{
    TargetCameraState *vars=object->state_buf;
    TargetCameraFollow *part=&vars->follow;
    Hero *hero=&g_hero;
    TargetCameraState *updated;
    unsigned char *tracking;
    unsigned char *translation;
    unsigned char *matrix;
    part->look_height=1.5f;
    *(float *)(((char *)part)+0x48)=0.20943953096866608f;
    *(float *)(((char *)part)+0x58)=0.0017453294713050127f;
    *(float *)(((char *)part)+0x5C)=-0.00436332356184721f;
    part->use_hero_moby_yaw=0;
    part->hero_moby=(void *)hero->moby;
    {
        unsigned char *settings=object->state_buf+0xA0;
        *(float *)settings=4.639999866485596f;
        *(float *)(settings+4)=0.5f;
        *(float *)(settings+0x10)=2.0f;
        *(float *)(settings+0x14)=0.05f;
    }
    {
        unsigned char *settings=object->state_buf;
        *(float *)(settings+0x10)=0.01f;
        *(float *)(settings+0x14)=0.3f;
        *(short *)(settings+0x1E)=120;
        *(int *)(settings+0x18)=0;
        *(short *)(settings+0x1C)=0;
        vec_clear_128(settings);
    }
    {
        unsigned char *settings=object->state_buf;
        SetupBlendView *blend=(SetupBlendView *)(settings+0x30);
        blend->value4=0.02f;
        blend->value8=0.2f;
        blend->wordC=0;
        *(unsigned int *)(settings+0x30)=0;
    }
    updated=object->state_buf;
    tracking=&updated->yaw;
    *(int *)(tracking+4)=0;
    matrix=g_camera_l00_state.matrix;
    translation=object->pos;
    qcopy(translation,matrix+0x30);
    qcopy(object,matrix);
    qcopy(object->basis[1],matrix+0x10);
    qcopy(object->basis[2],matrix+0x20);
    qcopy(object->type_data,object);
    object->transition_state=0;
    if((unsigned int)(hero->state.current-0x2B)<2) {
        part->dir[0]=FastCos(hero->swing_yaw);
        part->dir[1]=FastSin(hero->swing_yaw);
        *(int *)(((char *)part)+0x38)=0;
        updated->yaw=hero->swing_yaw;
        *(void **)(tracking+8)=(void *)hero->swing_target_moby;
    } else {
        unsigned char *direction=vars->follow.dir;
        FastVecSub(direction,hero->grapple_target->position,translation);
        *(int *)(((char *)part)+0x38)=0;
        *(int *)(((char *)part)+0x3C)=0;
        vec_scale_to_length(direction,direction,1.0f);
        updated->yaw=fast_arc_tan(part->dir[0],part->dir[1]);
        *(void **)(tracking+8)=(void *)hero->grapple_target;
    }
    g_camera_l00_state.value293=2;
    g_camera_l00_state.value290=1;
    g_camera_l00_state.value314=60;
}
