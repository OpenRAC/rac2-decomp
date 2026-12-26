/* func_PAL_L04_003FE9E8, the PAL copy of func_L04_003FA7E0. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/camera.h"
/* Projectile steering, collision response and impact effects shared by Barlow and Joba.
 * The aligned 0x50-byte template uses the compiler's normal quadword block move.
 * Keep the real helper returns even when ignored: they affect call scheduling. */
typedef struct { Vec4 v[5]; } __attribute__((aligned(16))) HomingUpdateTemplate;
typedef struct { unsigned int v[6]; } HomingUpdateColors;
typedef union { HomingUpdateColors colors; Vec4 vectors[2]; } HomingUpdateColorScratch;
extern HomingUpdateTemplate g_homing_update_template;
extern unsigned char *g_homing_rocket_particle_color;
extern float g_camera_alignment_value MACRO_ADDR;
extern unsigned char g_camera_l04_state[];
extern unsigned char g_special_moby_list[];
extern char g_camera_l04_position[];
extern HomingUpdateColors g_homing_rocket_colors_a, g_homing_rocket_colors_b;
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void add_vectors(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(void *, void *);
extern float vec_length_xy(void *);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int fast_dec_word_timer(void *);
extern int FastDecTimer(void *);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_approach_with_velocity(void *, float, void *, float, float, float, int);
extern void vec_build_spherical_offset(void *, float, float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void clamp_vector_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void * part_spawn_trailing_spark(void *, void *, int, int, int, int, float);
extern unsigned char *part_spawn_cloud_pal(void *, void *, int, int, int, int, float, float, float, float, float);
extern unsigned char *bike_find_aim_target(void *, void *, void *, void *, void *, void *, float, float);
extern void projectile_steer_around_walls_pal(void *, void *, void *);
extern void racer_update_event_streak(void);
extern void *SweepProjectileCollision_pal(void *, void *, void *, void *, void *, void *, void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern int coll_process_hit(void *, int, void *, float, int);
extern void moby_queue_knockback_for_nodes(void *, void *, void *, int, int, int, int, int, float, float, float);
extern void multiply_matrix(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern void func_L03_002EFB60(void *, void *, float);
extern void level_draw_helper(void *, void *, void *);
extern void set_identity_matrix(void *);
extern void transform_vector(void *, void *, void *);
extern void * part_spawn_spark_pal(void *, void *, int, int, int, int, int, int, int, float);
extern void * part_spawn_spinning_debris_pal(void *, void *, int, int, int);
extern void * part_spawn_firework_spark(void *, void *, int, int, int, int, float, float, int, int);
extern void part_spawn_color_blend(void *, void *, int, int, int, float);
extern void * part_spawn_shockwave_ring_pal(void *, void *, void *, float, int, unsigned char, unsigned char, unsigned char, unsigned char);
extern void *moby_spawn_template_effect(void *, void *, int, void *);
extern void * part_spawn_blast_effect_moby_pal(void *, void *, void *, float);
extern void DeleteMoby(void *);
/* Updates a homing rocket: steers it to its target or ahead, leaves a smoke and spark trail, and on impact bursts into fireworks, shakes the camera and removes itself. */
void homing_rocket_update_pal(Moby *moby) {
    HomingUpdateTemplate settings;
    Vec4 camera_motion, old_pos, velocity, normal, trail_motion, direction, hit_pos, acceleration, motion, steering_temp, target_pos, temp, random;
    float cross[16], cross_squared[16], matC[16], matB[16], matA[16];
    HomingUpdateColorScratch colors_a;
    HomingUpdateColors colors_b, colors_c;
    float outX, outY, outZ;
    int collision;
    unsigned char *state;
    Moby *target;
    Moby *owner;
    unsigned char *owner_state, *particle;
    CameraSystem *camera;
    float yaw, pitch, jitter, threshold, cam_dist, angle, speed, fade;
    int i, j, count, life_a, life_b;
    settings=g_homing_update_template;
    collision=0;
    velocity.q = 0; velocity.f[2] = 0.16000001f;
    normal.q = 0; normal.f[2] = 1.0f;
    acceleration.q = 0;
    state = *(unsigned char **)((u8 *)moby + 0x68);
    *(float *)((u8 *)state + 0x30) += (*(float *)((u8 *)state + 0x44) - *(float *)((u8 *)state + 0x30)) * 0.14400001f;
    target = *(unsigned char **)((u8 *)state + 0x28);
    if (target && target->oclass == 0xBBC) {
        if (target->unk_BC == 6) goto destroy;
        owner_state = *(unsigned char **)((u8 *)target + 0x68);
        qcopy(&target_pos,target->position);
        FastVecScale(&steering_temp,target->rot_rows,1.75f);
        FastVecAdd(&target_pos,&target_pos,&steering_temp);
        if (*(int *)((u8 *)owner_state + 0x744)) {
            jitter = math_random_float_range(-0.25f,0.25f);
            if (!(*(int *)((u8 *)owner_state + 0x744)&1)) jitter += 1.5f;
            else jitter -= 1.5f;
            FastVecScale(&steering_temp,target->rot_rows[1],jitter);
            FastVecAdd(&target_pos,&target_pos,&steering_temp);
            FastVecScale(&steering_temp,target->rot_rows,1.0f);
            FastVecAdd(&target_pos,&target_pos,&steering_temp);
        }
        yaw = fast_arc_tan(target_pos.f[0]-*(float *)((u8 *)moby + 0x10),target_pos.f[1]-*(float *)((u8 *)moby + 0x14));
        pitch = -fast_arc_tan(vec_distance_xy(moby->position,&target_pos),target_pos.f[2]-*(float *)((u8 *)moby + 0x18));
    } else {
        if (!target) {
            *(VecQuad *)&temp = *(VecQuad *)moby->position;
            *(VecQuad *)&random = *(VecQuad *)moby->rot_rows;
            target = bike_find_aim_target(moby,&temp,&random,&outX,&outY,&outZ,0.3490659f,30.0f);
            if (target) { *(unsigned char **)((u8 *)state + 0x28)=target; *(float *)((u8 *)state + 0x2C)=outZ; }
        }
        owner = *(unsigned char **)((u8 *)state + 0x20);
        if (owner && owner->oclass==0xBBC) {
            unsigned char *owner_data = *(unsigned char **)((u8 *)owner + 0x68);
            FastDecTimer(state+0x4C);
            jitter = IntToFloat(*(short *)(state+0x4C));
            jitter /= IntToFloat(*(short *)(state+0x4E));
            FastVecScale(&acceleration,owner_data+0x290,jitter);
        }
        if (target) {
            FastVecSub(&motion,target->position,moby->position);
            jitter = FastVecDot(&motion,&motion);
        } else jitter=200.0f;
        if (jitter>32.0f && (target || *(int *)((u8 *)state + 0x24)>50)) {
            projectile_steer_around_walls_pal(moby,state+0x3C,state+0x40);
            yaw=*(float *)((u8 *)state + 0x3C);
            pitch=*(float *)((u8 *)state + 0x40);
        } else if (target && *(int *)((u8 *)state + 0x24)<250 && (signed char)target->state>=0) {
            qcopy(&target_pos,target->position);
            target_pos.f[2]+=*(float *)((u8 *)state + 0x2C);
            FastVecSub(&motion,&target_pos,moby->position);
            yaw=fast_arc_tan(motion.f[0],motion.f[1]);
            pitch=-fast_arc_tan(vec_length_xy(&motion),motion.f[2]);
        } else if (*(int *)((u8 *)state + 0x24)<250) {
            yaw=*(float *)((u8 *)state + 0x3C); pitch=*(float *)((u8 *)state + 0x40);
        } else { yaw=*(float *)((u8 *)moby + 0xF8); pitch=*(float *)((u8 *)moby + 0xF4); }
    }
    if (target) {
        if (target->oclass==0xBBC) {
            math_approach_with_velocity(&moby->rot[2],yaw,state+0x34,0.14400001f,0.40320003f,0.25132746f,0);
            math_approach_with_velocity(&moby->rot[1],pitch,state+0x38,0.14400001f,0.40320003f,0.25132746f,0);
        } else {
            math_approach_with_velocity(&moby->rot[2],yaw,state+0x34,3.4560003f,0.2592f,0.20943955f,0);
            math_approach_with_velocity(&moby->rot[1],pitch,state+0x38,3.4560003f,0.2592f,0.20943955f,0);
        }
    } else {
        math_approach_with_velocity(&moby->rot[2],yaw,state+0x34,5760.0f,0.2592f,0.25132746f,0);
        math_approach_with_velocity(&moby->rot[1],pitch,state+0x38,14400.001f,0.2592f,0.37699118f,0);
    }
    vec_build_spherical_offset(&direction,*(float *)((u8 *)state + 0x30),*(float *)((u8 *)moby + 0xF8),-*(float *)((u8 *)moby + 0xF4));
    random.q = 0;
    random.f[0]=math_random_float_range(-1.0f,1.0f);
    random.f[1]=math_random_float_range(-1.0f,1.0f);
    random.f[2]=math_random_float_range(-1.0f,1.0f);
    *(VecQuad *)&temp = *(VecQuad *)(&random);
    vec_scale_to_length(&temp,&temp,math_random_float_range(0.1f,0.2f)*0.020000001f);
    vec_scale_to_length(&trail_motion,&direction,-math_random_float_range(0.002f,0.020000001f));
    FastVecAdd(&temp,&temp,&trail_motion);
    vec_scale_to_length(&trail_motion,&direction,math_random_float_range(0,1)**(float *)((u8 *)state + 0x30));
    FastVecAdd(&trail_motion,&trail_motion,moby->position);
    particle=part_spawn_cloud_pal(&trail_motion,&temp,50,127,0x606060,3,40000,1000,1,-0.0002f,0);
    if(particle) { unsigned char b=*g_homing_rocket_particle_color; particle[3]=0x44; particle[2]=b; }
    part_spawn_cloud_pal(moby->position,&temp,5,127,0xB0B0B0,3,40000,1000,1,-0.0004f,0);
    random.q = 0; random.f[2]=0.02f;
    matrix_mul_vec3(&random,&random,moby->rot_rows);
    math_apply_axis_rotation_to_quat(&random,&random,moby->rot_rows,math_random_angle());
    part_spawn_trailing_spark(&trail_motion,&random,0x4F007FFF,0x1FFFFFFF,4,1,20000);
    qcopy(&old_pos,moby->position);
    add_vectors(&temp,&direction,&acceleration);
    if(target && target->oclass==0xBBC) {
        FastVecAdd(moby->position,moby->position,&direction);
        FastVecSub(&direction,moby->position,&target_pos);
        threshold=0.5f;
        if(*(int *)((u8 *)*(unsigned char **)((u8 *)target + 0x68) + 0x744)) threshold=1;
        if(FastVecDot(&direction,&direction)<threshold) { racer_update_event_streak(); moby->unk_BC=2; }
    } else {
        if(*(float *)((u8 *)moby + 0x10)<0 || *(float *)((u8 *)moby + 0x14)<0 || *(float *)((u8 *)moby + 0x18)<0) goto destroy;
        collision=SweepProjectileCollision_pal(moby,state,moby->position,&direction,&velocity,&normal,&hit_pos);
    }
    if(!moby->unk_BC) goto finish;
    snd_play_from_class_bank(11,0,moby,0xBBC);
    if(target && target->oclass!=0xBBC) {
        life_a=coll_process_hit(moby->position,16,moby,2.0f,0);
        *(VecQuad *)&temp = *(VecQuad *)moby->position;
        moby_queue_knockback_for_nodes(moby,&temp,g_special_moby_list,life_a,collision,0x30000,3,1,2,1,1);
    }
    cross[0]=0; cross[4]=-normal.f[2]; cross[8]=normal.f[1]; cross[12]=0;
    cross[1]=normal.f[2]; cross[5]=0; cross[9]=-normal.f[0]; cross[13]=0;
    cross[2]=-normal.f[1]; cross[6]=normal.f[0]; cross[10]=0; cross[14]=0;
    cross[3]=0; cross[7]=0; cross[11]=0; cross[15]=0;
    multiply_matrix(cross_squared,cross,cross);
    for(i=0;i<10;i++) {
        angle=math_random_angle();
        func_L03_002EFB60(matA,cross_squared,1-FastCos(angle));
        func_L03_002EFB60(matB,cross,FastSin(angle));
        level_draw_helper(matB,matB,matA);
        set_identity_matrix(matA);
        level_draw_helper(matC,matB,matA);
        transform_vector(&temp,&hit_pos,matC);
        vec_scale_to_length(&temp,&temp,math_random_float_range(8.5f,16.5f)*0.020000001f);
        temp.f[2]+=0.10000001f;
        FastVecAdd(&temp,&temp,&velocity);
        part_spawn_spark_pal(moby->position,&temp,0x4F007FFF,0x1F00007F,math_random_int_range(50,100),1,-1,-1,0,40000);
    }
    random.q = 0;
    random.f[0]=math_random_float_range(-1,1); random.f[1]=math_random_float_range(-1,1); random.f[2]=math_random_float_range(-1,1);
    *(VecQuad *)&temp = *(VecQuad *)(&random);
    FastVecSub(&camera_motion,g_camera_l04_position,moby->position);
    cam_dist=FastVecLength(&camera_motion);
    camera_motion.f[2]+=cam_dist*0.5f;
    vec_scale_to_length(&temp,&temp,cam_dist*0.004f);
    vec_scale_to_length(&camera_motion,&camera_motion,(cam_dist+cam_dist)*0.020000001f);
    FastVecAdd(&temp,&temp,&camera_motion);
    clamp_vector_length(&temp,&temp,0.20000002f);
    part_spawn_spinning_debris_pal(moby->position,&temp,math_random_int_range(50,75),0,0);
    if(cam_dist<6) count=FloatToInt(cam_dist)/2;
    else count=3;
    fade=0;
    if(cam_dist<7) fade=7-cam_dist;
    for(j=0;j<count;j++) {
        speed=math_random_float_range(8,10)*0.020000001f;
        colors_a.colors=g_homing_rocket_colors_a; colors_b=g_homing_rocket_colors_b;
        speed-=fade*0.020000001f;
        {
            unsigned int *ca=colors_a.colors.v+math_random_int_below(6), *cb=colors_b.v+math_random_int_below(6);
            int la=math_random_int_range(12,17), lb=math_random_int_range(21,25);
            part_spawn_firework_spark(moby->position,&velocity,*ca,*cb,la,lb,400000,speed,0,0);
        }
        {
            int la=math_random_int_range(4,8), lb=math_random_int_range(12,17);
            part_spawn_firework_spark(moby->position,&velocity,0x7FFFFFFF,0xFFFFFF,la,lb,400000,speed*0.5f,0,0);
        }
    }
    for(j=0;j<10;j++) {
        colors_a.colors=g_homing_rocket_colors_a; colors_c=g_homing_rocket_colors_b;
        random.q = 0;
        random.f[0]=math_random_float_range(-1,1); random.f[1]=math_random_float_range(-1,1); random.f[2]=math_random_float_range(-1,1);
        *(VecQuad *)&colors_b = *(VecQuad *)(&random);
        vec_scale_to_length(&colors_b,&colors_b,math_random_float_range(0,3)*0.020000001f);
        {
            unsigned int *ca=colors_a.colors.v+math_random_int_below(6), *cb=colors_c.v+math_random_int_below(6);
            part_spawn_color_blend(moby->position,&colors_b,*ca,*cb,math_random_int_range(17,29),200000);
        }
    }
    if(g_camera_alignment_value<0.95f && cam_dist>9) {
        part_spawn_shockwave_ring_pal(moby,moby->position,&velocity,4,12,127,127,127,32);
        part_spawn_shockwave_ring_pal(moby,moby->position,&velocity,4,20,127,127,127,32);
    }
    part_spawn_shockwave_ring_pal(moby,moby->position,&velocity,4,17,127,127,0,48);
    part_spawn_shockwave_ring_pal(moby,moby->position,&velocity,2,16,255,255,255,32);
    direction.f[0]=0;
    moby->unk_BC=0;
    {
        CameraSystem *shake=(CameraSystem *)g_camera_l04_state;
        if(cam_dist<20) shake->shake[0].amplitude=0.4f-cam_dist*0.0175f;
        else shake->shake[0].amplitude=0.050000012f;
    }
    camera=(CameraSystem *)g_camera_l04_state;
    camera->shake[0].frames=21; camera->shake[0].frames_max=0;
    moby_spawn_template_effect(&settings,moby->position,0,0);
    FastVecSub(&random,moby->position,camera->pos);
    if(FastVecLength(&random)<64) {
        FastVecSub(&colors_a.vectors[1],camera->pos,&colors_a);
        vec_scale_to_length(&colors_a.vectors[1],&colors_a.vectors[1],1);
        part_spawn_blast_effect_moby_pal(moby,moby->position,&colors_a.vectors[1],5);
        camera->shake[2].amplitude=0.1f; camera->shake[2].frames=75;
        camera->shake[0].amplitude=0.2f; camera->shake[0].frames=50; camera->shake[0].frames_max=0;
    }
destroy:
    DeleteMoby(moby);
    return;
finish:
    if(target && target->oclass==0xBBC) return;
    if(fast_dec_word_timer(state+0x24) || !*(unsigned char **)((u8 *)state + 0x20) || vec_distance_xy(moby->position,*(unsigned char **)((u8 *)state + 0x20)+0x10)>260) DeleteMoby(moby);
}
