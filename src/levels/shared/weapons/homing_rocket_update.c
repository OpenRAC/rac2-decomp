#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HomingRocketVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ void *owner;
    /* 0x24 */ s32 timer_24;
    /* 0x28 */ void *target;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 radius;
    /* 0x34 */ u8 pad_34[0x8];
    /* 0x3C */ f32 yaw;
    /* 0x40 */ f32 pitch;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 pad_48[0x4];
    /* 0x4C */ s16 timer_4C;
    /* 0x4E */ s16 unk_4E;
} HomingRocketVars;

/* Projectile steering, collision response and impact effects shared by Barlow and Joba.
 * The aligned 0x50-byte template uses the compiler's normal quadword block move.
 * Keep the real helper returns even when ignored: they affect call scheduling. */
typedef int HomingUpdateQuad __attribute__((mode(TI), aligned(16)));
typedef union { float v[4]; HomingUpdateQuad q; } HomingUpdateVector;
typedef struct { HomingUpdateVector v[5]; } __attribute__((aligned(16))) HomingUpdateTemplate;
typedef struct { unsigned int v[6]; } HomingUpdateColors;
typedef union { HomingUpdateColors colors; HomingUpdateVector vectors[2]; } HomingUpdateColorScratch;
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
extern unsigned char *part_spawn_cloud(void *, void *, int, int, int, int, float, float, float, float, float);
extern unsigned char *bike_find_aim_target(void *, void *, void *, void *, void *, void *, float, float);
extern void projectile_steer_around_walls(void *, void *, void *);
extern void racer_update_event_streak(void);
extern void *SweepProjectileCollision(void *, void *, void *, void *, void *, void *, void *);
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
extern void * part_spawn_spark(void *, void *, int, int, int, int, int, int, int, float);
extern void * part_spawn_spinning_debris(void *, void *, int, int, int);
extern void * part_spawn_firework_spark(void *, void *, int, int, int, int, float, float, int, int);
extern void part_spawn_color_blend(void *, void *, int, int, int, float);
extern void * part_spawn_shockwave_ring(void *, void *, void *, float, int, unsigned char, unsigned char, unsigned char, unsigned char);
extern void *moby_spawn_template_effect(void *, void *, int, void *);
extern void * part_spawn_blast_effect_moby(void *, void *, void *, float);
extern void DeleteMoby(void *);
typedef struct {
    unsigned char pad0[0x140];
    float focus[4];
    unsigned char pad150[0x10];
    float shakeA;
    int pad164;
    int shakeTimeA;
    int shakeClockA;
    unsigned char pad170[0x10];
    float shakeB;
    int pad184;
    int shakeTimeB;
} HomingCamera;
/* Updates the homing rocket: it steers at its target, leaves a smoke trail, and blows up with sparks and a camera shake when it hits. */
void homing_rocket_update(Moby *rocket) {
    HomingUpdateTemplate settings;
    HomingUpdateVector cameraMotion, oldPos, velocity, normal, trailMotion, direction, hitPos, acceleration, motion, steeringTemp, targetPos, temp, random;
    float cross[16], crossSquared[16], matC[16], matB[16], matA[16];
    HomingUpdateColorScratch colorsA;
    HomingUpdateColors colorsB, colorsC;
    float outX, outY, outZ;
    int collision;
    HomingRocketVars *state;
    Moby *target;
    Moby *owner;
    unsigned char *ownerState, *particle;
    HomingCamera *camera;
    float yaw, pitch, jitter, threshold, camDist, angle, speed, fade;
    int i, j, count, lifeA, lifeB;
    settings=g_homing_update_template;
    collision=0;
    velocity.q = 0; velocity.v[2] = 0.13333334f;
    normal.q = 0; normal.v[2] = 1.0f;
    acceleration.q = 0;
    state = rocket->pvars;
    state->radius += (state->unk_44 - state->radius) * 0.1f;
    target = state->target;
    if (target && target->oclass == 0xBBC /* moby class 3004 */) {
        if (target->unk_BC == 6) goto destroy;
        ownerState = target->pvars;
        qcopy(&targetPos,target->position);
        FastVecScale(&steeringTemp,target->rot_rows,1.75f);
        FastVecAdd(&targetPos,&targetPos,&steeringTemp);
        if (*(int *)((u8 *)ownerState + 0x744)) {
            jitter = math_random_float_range(-0.25f,0.25f);
            if (!(*(int *)((u8 *)ownerState + 0x744)&1)) jitter += 1.5f;
            else jitter -= 1.5f;
            FastVecScale(&steeringTemp,target->rot_rows[1],jitter);
            FastVecAdd(&targetPos,&targetPos,&steeringTemp);
            FastVecScale(&steeringTemp,target->rot_rows,1.0f);
            FastVecAdd(&targetPos,&targetPos,&steeringTemp);
        }
        yaw = fast_arc_tan(targetPos.v[0]-rocket->position[0],targetPos.v[1]-rocket->position[1]);
        pitch = -fast_arc_tan(vec_distance_xy(rocket->position,&targetPos),targetPos.v[2]-rocket->position[2]);
    } else {
        if (!target) {
            *(HomingUpdateQuad *)&temp = *(HomingUpdateQuad *)rocket->position;
            *(HomingUpdateQuad *)&random = *(HomingUpdateQuad *)rocket->rot_rows;
            target = bike_find_aim_target(rocket,&temp,&random,&outX,&outY,&outZ,0.3490659f,30.0f);
            if (target) { state->target=target; state->unk_2C=outZ; }
        }
        owner = state->owner;
        if (owner && owner->oclass==0xBBC /* moby class 3004 */) {
            unsigned char *ownerData = owner->pvars;
            FastDecTimer(&state->timer_4C);
            jitter = IntToFloat(state->timer_4C);
            jitter /= IntToFloat(state->unk_4E);
            FastVecScale(&acceleration,ownerData+0x290,jitter);
        }
        if (target) {
            FastVecSub(&motion,target->position,rocket->position);
            jitter = FastVecDot(&motion,&motion);
        } else jitter=200.0f;
        if (jitter>32.0f && (target || state->timer_24>60)) {
            projectile_steer_around_walls(rocket,&state->yaw,&state->pitch);
            yaw=state->yaw;
            pitch=state->pitch;
        } else if (target && state->timer_24<300 && (signed char)target->state>=0) {
            qcopy(&targetPos,target->position);
            targetPos.v[2]+=state->unk_2C;
            FastVecSub(&motion,&targetPos,rocket->position);
            yaw=fast_arc_tan(motion.v[0],motion.v[1]);
            pitch=-fast_arc_tan(vec_length_xy(&motion),motion.v[2]);
        } else if (state->timer_24<300) {
            yaw=state->yaw; pitch=state->pitch;
        } else { yaw=rocket->rot[2]; pitch=rocket->rot[1]; }
    }
    if (target) {
        if (target->oclass==0xBBC /* moby class 3004 */) {
            math_approach_with_velocity(&rocket->rot[2],yaw,(unsigned char *)state+0x34,0.1f,0.28f,0.20943955f,0);
            math_approach_with_velocity(&rocket->rot[1],pitch,(unsigned char *)state+0x38,0.1f,0.28f,0.20943955f,0);
        } else {
            math_approach_with_velocity(&rocket->rot[2],yaw,(unsigned char *)state+0x34,2.4f,0.18f,0.17453294992446899414f,0);
            math_approach_with_velocity(&rocket->rot[1],pitch,(unsigned char *)state+0x38,2.4f,0.18f,0.17453294992446899414f,0);
        }
    } else {
        math_approach_with_velocity(&rocket->rot[2],yaw,(unsigned char *)state+0x34,4000.0f,0.18f,0.20943955f,0);
        math_approach_with_velocity(&rocket->rot[1],pitch,(unsigned char *)state+0x38,10000.0f,0.18f,0.3141593f,0);
    }
    vec_build_spherical_offset(&direction,state->radius,rocket->rot[2],-rocket->rot[1]);
    random.q = 0;
    random.v[0]=math_random_float_range(-1.0f,1.0f);
    random.v[1]=math_random_float_range(-1.0f,1.0f);
    random.v[2]=math_random_float_range(-1.0f,1.0f);
    *(HomingUpdateQuad *)&temp = *(HomingUpdateQuad *)(&random);
    vec_scale_to_length(&temp,&temp,math_random_float_range(0.1f,0.2f)*0.016666668f);
    vec_scale_to_length(&trailMotion,&direction,-math_random_float_range(0.00166666682343930006f,0.016666668f));
    FastVecAdd(&temp,&temp,&trailMotion);
    vec_scale_to_length(&trailMotion,&direction,math_random_float_range(0,1)*state->radius);
    FastVecAdd(&trailMotion,&trailMotion,rocket->position);
    particle=part_spawn_cloud(&trailMotion,&temp,60,127,0x606060,3,40000,1000,1,-0.0002f,0);
    if(particle) { unsigned char b=*g_homing_rocket_particle_color; particle[3]=0x44; particle[2]=b; }
    part_spawn_cloud(rocket->position,&temp,6,127,0xB0B0B0,3,40000,1000,1,-0.0004f,0);
    random.q = 0; random.v[2]=0.02f;
    matrix_mul_vec3(&random,&random,rocket->rot_rows);
    math_apply_axis_rotation_to_quat(&random,&random,rocket->rot_rows,math_random_angle());
    part_spawn_trailing_spark(&trailMotion,&random,0x4F007FFF,0x1FFFFFFF,5,1,20000);
    qcopy(&oldPos,rocket->position);
    add_vectors(&temp,&direction,&acceleration);
    if(target && target->oclass==0xBBC /* moby class 3004 */) {
        FastVecAdd(rocket->position,rocket->position,&direction);
        FastVecSub(&direction,rocket->position,&targetPos);
        threshold=0.5f;
        if(*(int *)((u8 *)((unsigned char *)target->pvars) + 0x744)) threshold=1;
        if(FastVecDot(&direction,&direction)<threshold) { racer_update_event_streak(); rocket->unk_BC=2; }
    } else {
        if(rocket->position[0]<0 || rocket->position[1]<0 || rocket->position[2]<0) goto destroy;
        collision=SweepProjectileCollision(rocket,state,rocket->position,&direction,&velocity,&normal,&hitPos);
    }
    if(!rocket->unk_BC) goto finish;
    snd_play_from_class_bank(11,0,rocket,0xBBC /* moby class 3004 */);
    if(target && target->oclass!=0xBBC /* moby class 3004 */) {
        lifeA=coll_process_hit(rocket->position,16,rocket,2.0f,0);
        *(HomingUpdateQuad *)&temp = *(HomingUpdateQuad *)rocket->position;
        moby_queue_knockback_for_nodes(rocket,&temp,g_special_moby_list,lifeA,collision,0x30000,3,1,2,1,1);
    }
    cross[0]=0; cross[4]=-normal.v[2]; cross[8]=normal.v[1]; cross[12]=0;
    cross[1]=normal.v[2]; cross[5]=0; cross[9]=-normal.v[0]; cross[13]=0;
    cross[2]=-normal.v[1]; cross[6]=normal.v[0]; cross[10]=0; cross[14]=0;
    cross[3]=0; cross[7]=0; cross[11]=0; cross[15]=0;
    multiply_matrix(crossSquared,cross,cross);
    for(i=0;i<10;i++) {
        angle=math_random_angle();
        func_L03_002EFB60(matA,crossSquared,1-FastCos(angle));
        func_L03_002EFB60(matB,cross,FastSin(angle));
        level_draw_helper(matB,matB,matA);
        set_identity_matrix(matA);
        level_draw_helper(matC,matB,matA);
        transform_vector(&temp,&hitPos,matC);
        vec_scale_to_length(&temp,&temp,math_random_float_range(8.5f,16.5f)*0.016666668f);
        temp.v[2]+=0.083333336f;
        FastVecAdd(&temp,&temp,&velocity);
        part_spawn_spark(rocket->position,&temp,0x4F007FFF,0x1F00007F,math_random_int_range(60,120),1,-1,-1,0,40000);
    }
    random.q = 0;
    random.v[0]=math_random_float_range(-1,1); random.v[1]=math_random_float_range(-1,1); random.v[2]=math_random_float_range(-1,1);
    *(HomingUpdateQuad *)&temp = *(HomingUpdateQuad *)(&random);
    FastVecSub(&cameraMotion,g_camera_l04_position,rocket->position);
    camDist=FastVecLength(&cameraMotion);
    cameraMotion.v[2]+=camDist*0.5f;
    vec_scale_to_length(&temp,&temp,camDist*0.00333333364687860012f);
    vec_scale_to_length(&cameraMotion,&cameraMotion,(camDist+camDist)*0.016666668f);
    FastVecAdd(&temp,&temp,&cameraMotion);
    clamp_vector_length(&temp,&temp,0.16666667f);
    part_spawn_spinning_debris(rocket->position,&temp,math_random_int_range(60,90),0,0);
    if(camDist<6) count=FloatToInt(camDist)/2;
    else count=3;
    fade=0;
    if(camDist<7) fade=7-camDist;
    for(j=0;j<count;j++) {
        speed=math_random_float_range(8,10)*0.016666668f;
        colorsA.colors=g_homing_rocket_colors_a; colorsB=g_homing_rocket_colors_b;
        speed-=fade*0.016666668f;
        {
            unsigned int *ca=colorsA.colors.v+math_random_int_below(6), *cb=colorsB.v+math_random_int_below(6);
            int la=math_random_int_range(15,20), lb=math_random_int_range(25,30);
            part_spawn_firework_spark(rocket->position,&velocity,*ca,*cb,la,lb,400000,speed,0,0);
        }
        {
            int la=math_random_int_range(5,10), lb=math_random_int_range(15,20);
            part_spawn_firework_spark(rocket->position,&velocity,0x7FFFFFFF,0xFFFFFF,la,lb,400000,speed*0.5f,0,0);
        }
    }
    for(j=0;j<10;j++) {
        colorsA.colors=g_homing_rocket_colors_a; colorsC=g_homing_rocket_colors_b;
        random.q = 0;
        random.v[0]=math_random_float_range(-1,1); random.v[1]=math_random_float_range(-1,1); random.v[2]=math_random_float_range(-1,1);
        *(HomingUpdateQuad *)&colorsB = *(HomingUpdateQuad *)(&random);
        vec_scale_to_length(&colorsB,&colorsB,math_random_float_range(0,3)*0.016666668f);
        {
            unsigned int *ca=colorsA.colors.v+math_random_int_below(6), *cb=colorsC.v+math_random_int_below(6);
            part_spawn_color_blend(rocket->position,&colorsB,*ca,*cb,math_random_int_range(20,35),200000);
        }
    }
    if(g_camera_alignment_value<0.95f && camDist>9) {
        part_spawn_shockwave_ring(rocket,rocket->position,&velocity,4,15,127,127,127,32);
        part_spawn_shockwave_ring(rocket,rocket->position,&velocity,4,24,127,127,127,32);
    }
    part_spawn_shockwave_ring(rocket,rocket->position,&velocity,4,20,127,127,0,48);
    part_spawn_shockwave_ring(rocket,rocket->position,&velocity,2,19,255,255,255,32);
    direction.v[0]=0;
    rocket->unk_BC=0;
    {
        HomingCamera *shake=(HomingCamera *)g_camera_l04_state;
        if(camDist<20) shake->shakeA=0.4f-camDist*0.0175f;
        else shake->shakeA=0.050000012f;
    }
    camera=(HomingCamera *)g_camera_l04_state;
    camera->shakeTimeA=25; camera->shakeClockA=0;
    moby_spawn_template_effect(&settings,rocket->position,0,0);
    FastVecSub(&random,rocket->position,camera->focus);
    if(FastVecLength(&random)<64) {
        FastVecSub(&colorsA.vectors[1],camera->focus,&colorsA);
        vec_scale_to_length(&colorsA.vectors[1],&colorsA.vectors[1],1);
        part_spawn_blast_effect_moby(rocket,rocket->position,&colorsA.vectors[1],5);
        camera->shakeB=0.1f; camera->shakeTimeB=90;
        camera->shakeA=0.2f; camera->shakeTimeA=60; camera->shakeClockA=0;
    }
destroy:
    DeleteMoby(rocket);
    return;
finish:
    if(target && target->oclass==0xBBC /* moby class 3004 */) return;
    if(fast_dec_word_timer((unsigned char *)state+0x24) || !state->owner || vec_distance_xy(rocket->position,((unsigned char *)state->owner)+0x10)>260) DeleteMoby(rocket);
}
