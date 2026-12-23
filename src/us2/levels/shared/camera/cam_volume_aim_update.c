#include "names.h"
/* func_US2_L00_0042B428, the USA v2.00 copy of func_L00_00429F68: the same C, with D_L00_001B19C8 and
   Giant Clank mode (D_0018C0D4 == 2) added to the guard. */
#include "common.h"

/* Partial layouts measured from the descriptor and hero accesses below. */
typedef struct Row {
    float position[3];
    char pad[8];
    float pitch;
    float yaw;
    char *params;
} Row;

extern char *g_camera_def_table __attribute__((section(".sdata")));
extern char *g_follow_camera_object;
typedef struct Hero {
    char pad[0x80];
    float position[4];
    char pad90[0x230];
    float axis[4];
} Hero;
extern Hero g_hero_state_aim_view;
extern float func_00283248_1(float, float), FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float), math_fast_sin_or_cos_b(float), math_fast_sin_or_cos_a(float);
extern void FastVecSub(char *, char *, char *);
extern float FastVecDot(char *, char *), FastVecLength(char *);
extern void FastVecScale(char *, char *, float);
extern void func_00282CC0_4(char *, char *, char *);
extern int cam_claim_request_slot(char *);
extern int cam_release_request_slot(char *);
extern int cam_test_trigger_volumes(char *);
extern int g_pad_pressed_flags;
extern int g_frame_l00_counter __attribute__((section(".sdata")));
extern unsigned char g_screen_mode_flag;
extern float math_fabs(float);
extern void follow_camera_set_distance(int, float, float);
extern void cam_set_snap_flag(void);
extern void follow_camera_set_height(float, float);
extern void cam_set_aim_offset_target(int, float, float);
extern void cam_set_tuning_value(float);
extern void set_follow_camera_orbit_clamp_mode(int);
extern void cam_set_turn_limits(float, float, float);

/* Initializes and updates the aim camera volume (US2 copy of the volume aim camera update), including the follow_block camera offsets. */
void cam_volume_aim_update_us2(char *camera)
{
    float position[4] __attribute__((aligned(16)));
    char to_position[16] __attribute__((aligned(16)));
    char gravity_offset[16] __attribute__((aligned(16)));
    char horizontal[16] __attribute__((aligned(16)));
    char *params = *(char **)(g_camera_def_table + *(short *)(camera + 0x84)*32 + 0x1C);
    char *camera_position, *rig_state, *reset_block, *tail_block, *follow_block, *snap_block, *camera_rig;
    float yaw, height, tangent, pitch;
    if (g_frame_l00_counter>=4 && cam_test_trigger_volumes(camera)) {
        if (cam_claim_request_slot(camera)<=0) {
            if (*(int *)(params + 0x20)) *(short *)(params + 0x26) = 1;
            *(int *)(params + 0x20) = 0;
            return;
        }
        if (!(g_pad_pressed_flags&4) || g_screen_mode_flag==2) goto run;
    }
    if (*(int *)(params + 0x20)) *(short *)(params + 0x26) = 1;
    *(int *)(params + 0x20) = 0;
    cam_release_request_slot(camera);
    return;
run:
    if (*(int *)(params + 0x20)<2) {
        if (*(float *)(params + 0x2C)==0.0f && *(float *)(params + 0x30)==0.0f) {
            char *table = g_camera_def_table;
            *(float *)(params + 0x2C) = *(float *)(table + *(short *)(camera + 0x84)*32 + 0x14);
            *(float *)(params + 0x30) = *(float *)(table + *(short *)(camera + 0x84)*32 + 0x18);
        }
        yaw = func_00283248_1(
            g_hero_state_aim_view.position[0] - ((Row *)g_camera_def_table)[*(short *)(camera + 0x84)].position[0],
            g_hero_state_aim_view.position[1] - ((Row *)g_camera_def_table)[*(short *)(camera + 0x84)].position[1]);
        if (FastDiffRots(*(float *)(params + 0x30), yaw)>0.03490658849477768f)
            *(float *)(params + 0x44) = fast_subtract_rotations(*(float *)(params + 0x30), yaw);
        position[0] = ((Row *)g_camera_def_table)[*(short *)(camera + 0x84)].position[0];
        position[1] = ((Row *)g_camera_def_table)[*(short *)(camera + 0x84)].position[1];
        position[2] = ((Row *)g_camera_def_table)[*(short *)(camera + 0x84)].position[2];
        position[3] = 0.0f;
        FastVecSub(to_position, (char *)position, (char *)g_hero_state_aim_view.position);
        height = FastVecDot(to_position, (char *)g_hero_state_aim_view.axis);
        FastVecScale(gravity_offset, (char *)g_hero_state_aim_view.axis, height);
        FastVecSub(horizontal, to_position, gravity_offset);
        *(float *)(params + 0x38) = FastVecLength(horizontal);
        *(float *)(params + 0x3C) =  - height;
        pitch = *(float *)(params + 0x2C);
        if (math_fabs(pitch)==1.5707964897155762f) *(float *)(params + 0x40) = 0.0f;
        else {
            tangent = math_fast_sin_or_cos_b(pitch);
            tangent/=math_fast_sin_or_cos_a(pitch);
            *(float *)(params + 0x40) = *(float *)(params + 0x3C) - *(float *)(params + 0x38)*tangent;
        }
        camera_position = g_follow_camera_object;
        camera_rig = *(char **)(camera_position + 0x70);
        camera_position+=0x30;
        follow_block = camera_rig + 0x60;
        tail_block = camera_rig + 0x160;
        snap_block = camera_rig + 0x1F0;
        rig_state = camera_rig;
        reset_block = rig_state + 0x20;
        qcopy(camera_position, position);
        *(float *)(tail_block + 0x2C) = *(float *)(params + 0x38);
        *(float *)(tail_block + 0x30) = *(float *)(params + 0x3C);
        *(float *)(reset_block + 0x28) = *(float *)(params + 0x44);
        *(float *)(follow_block + 0xB0) = *(float *)(params + 0x40);
        FastVecScale(gravity_offset, (char *)g_hero_state_aim_view.axis,  - *(float *)(tail_block + 0x30));
        func_00282CC0_4(rig_state + 0xB0, (char *)g_hero_state_aim_view.position, gravity_offset);
        FastVecSub(tail_block, (char *)position, rig_state + 0xB0);
        qcopy(rig_state + 0x170, tail_block);
        FastVecScale(gravity_offset, (char *)g_hero_state_aim_view.axis,  - *(float *)(follow_block + 0xB0));
        func_00282CC0_4(rig_state + 0xA0, (char *)g_hero_state_aim_view.position, gravity_offset);
        qcopy(rig_state + 0xF0, rig_state + 0xA0);
        qcopy(follow_block, (char *)g_hero_state_aim_view.position);
        qcopy(rig_state + 0xC0, follow_block);
        qcopy(rig_state, camera_position);
        qcopy(rig_state + 0x210, camera_position);
        *(int *)(snap_block + 0x30) = 0;
        *(int *)(reset_block + 0x14) = 0;
        *(float *)(reset_block + 4) = *(float *)(follow_block + 0xB0);
        {
            float zero = *(float *)(reset_block + 0x14);
            float distance = *(float *)(tail_block + 0x30);
            *(float *)(reset_block + 8) = distance;
            *(short *)(reset_block + 2) = 0;
            *(float *)(reset_block + 0x18) = zero;
            *(float *)(reset_block + 0x10) = zero;
            *(float *)(reset_block + 0xC) = zero;
        }
    }
    ++*(int *)(params + 0x20);
    if (*(int *)(params + 0x20)>200) *(int *)(params + 0x20) = 200;
    if (*(float *)(params + 0x38)!=0.0f) {
        follow_camera_set_distance(0, *(float *)(params + 0x38), 0.003f);
        cam_set_snap_flag();
    }
    if (*(float *)(params + 0x3C)!=0.0f) follow_camera_set_height(*(float *)(params + 0x3C), 0.003f);
    if (*(float *)(params + 0x40)!=0.0f) cam_set_aim_offset_target(0, *(float *)(params + 0x40), 0.005f);
    if (*(float *)(params + 0x28)!=0.0f) cam_set_tuning_value(*(float *)(params + 0x28)*0.01745329424738884f);
    if (*(short *)(params + 0x24)==0) set_follow_camera_orbit_clamp_mode(0);
    if (*(float *)(params + 0x44)!=0.0f) cam_set_turn_limits(*(float *)(params + 0x44), 60.0f, 60.0f);
}
