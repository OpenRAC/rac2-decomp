/* homing_rocket_update_pal, the PAL copy of homing_rocket_update. */
#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/particle.h"
#include "pvars/homing_rocket.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/vehicles.h"
#include "globals/homing_update_template.h"
#include "globals/homing_rocket_colors_a.h"
#include "pal_frames.h"

typedef union { HomingRocketColorsA colors; Vec4 vectors[2]; } HomingUpdateColorScratch;

extern HomingUpdateTemplate g_homing_update_template;
extern unsigned char *g_part_tex_trail_l04;
extern float g_frame_time_scale_l04 MACRO_ADDR;
extern CameraSystem g_camera_l04;
extern unsigned char g_nearby_mobys_l04[];
extern HomingRocketColorsA g_homing_rocket_colors_a, g_homing_rocket_colors_b;
extern unsigned char *part_spawn_cloud_pal(void *, void *, int, int, int, int, float, float, float, float, float);
extern unsigned char *bike_find_aim_target(void *, void *, void *, void *, void *, void *, float, float);
extern void projectile_steer_around_walls_pal(void *, void *, void *);
extern void *SweepProjectileCollision_pal(void *, void *, void *, void *, void *, void *, void *);
extern int coll_process_hit(void *, int, void *, float, int);
extern void level_draw_helper(void *, void *, void *);
extern void * part_spawn_spark_pal(void *, void *, int, int, int, int, int, int, int, float);
extern void * part_spawn_spinning_debris_pal(void *, void *, int, int, int);
extern void * part_spawn_firework_spark(void *, void *, int, int, int, int, float, float, int, int);
extern void * part_spawn_shockwave_ring_pal(void *, void *, void *, float, int, unsigned char, unsigned char, unsigned char, unsigned char);
extern void * part_spawn_blast_effect_moby_pal(void *, void *, void *, float);

/* Updates a homing rocket: steers it to its target or ahead, leaves a smoke and spark trail, and on impact bursts into fireworks, shakes the camera and removes itself. */
void homing_rocket_update_pal(Moby *rocket) {
    HomingUpdateTemplate settings;
    Vec4 cameraMotion, oldPos, velocity, normal, trailMotion, direction, hitPos, acceleration, motion, steeringTemp, targetPos, temp, random;
    float cross[16], crossSquared[16], matC[16], matB[16], matA[16];
    HomingUpdateColorScratch colorsA;
    HomingRocketColorsA colorsB, colorsC;
    float outX, outY, outZ;
    Moby *collision;
    HomingRocketVars *state;
    Moby *target;
    Moby *owner;
    unsigned char *ownerState;
    Particle *particle;
    CameraSystem *camera;
    float yaw, pitch, jitter, threshold, camDist, angle, speed, fade;
    int i, j, count, lifeA, lifeB;
    settings=g_homing_update_template;
    collision=0;
    velocity.q = 0; velocity.f[2] = PAL_SPEED(PER_SEC(8));
    normal.q = 0; normal.f[2] = 1.0f;
    acceleration.q = 0;
    state = rocket->pvars;
    state->radius += (state->target_radius - state->radius) * PAL_ACCEL(0.1f);
    target = state->target;
    if (target && target->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
        if (target->command == 6) goto destroy;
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
        yaw = fast_arc_tan(targetPos.f[0]-rocket->position[0],targetPos.f[1]-rocket->position[1]);
        pitch = -fast_arc_tan(vec_distance_xy(rocket->position,&targetPos),targetPos.f[2]-rocket->position[2]);
    } else {
        if (!target) {
            vec_copy(&temp, rocket->position);
            vec_copy(&random, rocket->rot_rows);
            target = bike_find_aim_target(rocket,&temp,&random,&outX,&outY,&outZ,DEG(20),30.0f);
            if (target) { state->target=target; state->target_height=outZ; }
        }
        owner = state->owner;
        if (owner && owner->oclass==MOBY_CLASS_HOVERBIKE_RACE) {
            unsigned char *ownerData = owner->pvars;
            FastDecTimer(&state->timer_4C);
            jitter = IntToFloat(state->timer_4C);
            jitter /= IntToFloat(state->jitter_divider);
            FastVecScale(&acceleration,ownerData+0x290,jitter);
        }
        if (target) {
            FastVecSub(&motion,target->position,rocket->position);
            jitter = FastVecDot(&motion,&motion);
        } else jitter=200.0f;
        if (jitter>32.0f && (target || state->timer_24>PAL_FRAMES(60))) {
            projectile_steer_around_walls_pal(rocket,&state->yaw,&state->pitch);
            yaw=state->yaw;
            pitch=state->pitch;
        } else if (target && state->timer_24<PAL_FRAMES(300) && (signed char)target->state>=0) {
            qcopy(&targetPos,target->position);
            targetPos.f[2]+=state->target_height;
            FastVecSub(&motion,&targetPos,rocket->position);
            yaw=fast_arc_tan(motion.f[0],motion.f[1]);
            pitch=-fast_arc_tan(vec_length_xy(&motion),motion.f[2]);
        } else if (state->timer_24<PAL_FRAMES(300)) {
            yaw=state->yaw; pitch=state->pitch;
        } else { yaw=rocket->rot[2]; pitch=rocket->rot[1]; }
    }
    if (target) {
        if (target->oclass==MOBY_CLASS_HOVERBIKE_RACE) {
            math_approach_with_velocity(&rocket->rot[2],yaw,&state->yaw_velocity,PAL_ACCEL(0.1f),PAL_ACCEL(0.28f),PAL_SPEED(PER_SEC(DEG(720))),0);
            math_approach_with_velocity(&rocket->rot[1],pitch,&state->pitch_velocity,PAL_ACCEL(0.1f),PAL_ACCEL(0.28f),PAL_SPEED(PER_SEC(DEG(720))),0);
        } else {
            math_approach_with_velocity(&rocket->rot[2],yaw,&state->yaw_velocity,PAL_ACCEL(2.4f),0.2592f,PER_SEC(DEG(720)),0);
            math_approach_with_velocity(&rocket->rot[1],pitch,&state->pitch_velocity,PAL_ACCEL(2.4f),0.2592f,PER_SEC(DEG(720)),0);
        }
    } else {
        math_approach_with_velocity(&rocket->rot[2],yaw,&state->yaw_velocity,5760.0f,0.2592f,PAL_SPEED(PER_SEC(DEG(720))),0);
        math_approach_with_velocity(&rocket->rot[1],pitch,&state->pitch_velocity,PAL_ACCEL(10000.0f),0.2592f,PAL_SPEED(DEG(18)),0);
    }
    vec_build_spherical_offset(&direction,state->radius,rocket->rot[2],-rocket->rot[1]);
    random.q = 0;
    random.f[0]=math_random_float_range(-1.0f,1.0f);
    random.f[1]=math_random_float_range(-1.0f,1.0f);
    random.f[2]=math_random_float_range(-1.0f,1.0f);
    vec_copy(&temp, &random);
    vec_scale_to_length(&temp,&temp,math_random_float_range(0.1f,0.2f)*PAL_SPEED(PER_SEC(1)));
    vec_scale_to_length(&trailMotion,&direction,-math_random_float_range(0.002f,PAL_SPEED(PER_SEC(1))));
    FastVecAdd(&temp,&temp,&trailMotion);
    vec_scale_to_length(&trailMotion,&direction,math_random_float_range(0,1)*state->radius);
    FastVecAdd(&trailMotion,&trailMotion,rocket->position);
    particle=part_spawn_cloud_pal(&trailMotion,&temp,50,127,0x606060,3,40000,1000,1,-0.0002f,0);
    if(particle) { unsigned char b=*g_part_tex_trail_l04; particle->blend=0x44; particle->texture=b; }
    part_spawn_cloud_pal(rocket->position,&temp,5,127,0xB0B0B0,3,40000,1000,1,-0.0004f,0);
    random.q = 0; random.f[2]=0.02f;
    matrix_mul_vec3(&random,&random,rocket->rot_rows);
    math_apply_axis_rotation_to_quat(&random,&random,rocket->rot_rows,math_random_angle());
    part_spawn_trailing_spark(&trailMotion,&random,0x4F007FFF,0x1FFFFFFF,4,1,20000);
    qcopy(&oldPos,rocket->position);
    add_vectors(&temp,&direction,&acceleration);
    if(target && target->oclass==MOBY_CLASS_HOVERBIKE_RACE) {
        FastVecAdd(rocket->position,rocket->position,&direction);
        FastVecSub(&direction,rocket->position,&targetPos);
        threshold=0.5f;
        if(*(int *)((u8 *)((unsigned char *)target->pvars) + 0x744)) threshold=1;
        if(FastVecDot(&direction,&direction)<threshold) { racer_update_event_streak(); rocket->command=2; }
    } else {
        if(rocket->position[0]<0 || rocket->position[1]<0 || rocket->position[2]<0) goto destroy;
        collision=SweepProjectileCollision_pal(rocket,state,rocket->position,&direction,&velocity,&normal,&hitPos);
    }
    if(!rocket->command) goto finish;
    snd_play_from_class_bank(11,0,rocket,MOBY_CLASS_HOVERBIKE_RACE);
    if(target && target->oclass!=MOBY_CLASS_HOVERBIKE_RACE) {
        lifeA=coll_process_hit(rocket->position,16,rocket,2.0f,0);
        vec_copy(&temp, rocket->position);
        moby_queue_knockback_for_nodes(rocket,&temp,g_nearby_mobys_l04,lifeA,(int)collision,0x30000,3,1,2,1,1);
    }
    cross[0]=0; cross[4]=-normal.f[2]; cross[8]=normal.f[1]; cross[12]=0;
    cross[1]=normal.f[2]; cross[5]=0; cross[9]=-normal.f[0]; cross[13]=0;
    cross[2]=-normal.f[1]; cross[6]=normal.f[0]; cross[10]=0; cross[14]=0;
    cross[3]=0; cross[7]=0; cross[11]=0; cross[15]=0;
    multiply_matrix(crossSquared,cross,cross);
    for(i=0;i<10;i++) {
        angle=math_random_angle();
        scale_matrix_rows(matA,crossSquared,1-FastCos(angle));
        scale_matrix_rows(matB,cross,FastSin(angle));
        level_draw_helper(matB,matB,matA);
        set_identity_matrix(matA);
        level_draw_helper(matC,matB,matA);
        transform_vector(&temp,&hitPos,matC);
        vec_scale_to_length(&temp,&temp,math_random_float_range(8.5f,16.5f)*PAL_SPEED(PER_SEC(1)));
        temp.f[2]+=PAL_SPEED(PER_SEC(5));
        FastVecAdd(&temp,&temp,&velocity);
        part_spawn_spark_pal(rocket->position,&temp,0x4F007FFF,0x1F00007F,math_random_int_range(50,100),1,-1,-1,0,40000);
    }
    random.q = 0;
    random.f[0]=math_random_float_range(-1,1); random.f[1]=math_random_float_range(-1,1); random.f[2]=math_random_float_range(-1,1);
    vec_copy(&temp, &random);
    FastVecSub(&cameraMotion,g_camera_l04.pos,rocket->position);
    camDist=FastVecLength(&cameraMotion);
    cameraMotion.f[2]+=camDist*0.5f;
    vec_scale_to_length(&temp,&temp,camDist*0.004f);
    vec_scale_to_length(&cameraMotion,&cameraMotion,(camDist+camDist)*PAL_SPEED(PER_SEC(1)));
    FastVecAdd(&temp,&temp,&cameraMotion);
    clamp_vector_length(&temp,&temp,PAL_SPEED(PER_SEC(10)));
    part_spawn_spinning_debris_pal(rocket->position,&temp,math_random_int_range(50,75),0,0);
    if(camDist<6) count=FloatToInt(camDist)/2;
    else count=3;
    fade=0;
    if(camDist<7) fade=7-camDist;
    for(j=0;j<count;j++) {
        speed=math_random_float_range(8,10)*PAL_SPEED(PER_SEC(1));
        colorsA.colors=g_homing_rocket_colors_a; colorsB=g_homing_rocket_colors_b;
        speed-=fade*PAL_SPEED(PER_SEC(1));
        {
            unsigned int *ca=colorsA.colors.colors+math_random_int_below(6), *cb=colorsB.colors+math_random_int_below(6);
            int la=math_random_int_range(12,17), lb=math_random_int_range(21,25);
            part_spawn_firework_spark(rocket->position,&velocity,*ca,*cb,la,lb,400000,speed,0,0);
        }
        {
            int la=math_random_int_range(4,8), lb=math_random_int_range(12,17);
            part_spawn_firework_spark(rocket->position,&velocity,0x7FFFFFFF,0xFFFFFF,la,lb,400000,speed*0.5f,0,0);
        }
    }
    for(j=0;j<10;j++) {
        colorsA.colors=g_homing_rocket_colors_a; colorsC=g_homing_rocket_colors_b;
        random.q = 0;
        random.f[0]=math_random_float_range(-1,1); random.f[1]=math_random_float_range(-1,1); random.f[2]=math_random_float_range(-1,1);
        vec_copy(&colorsB, &random);
        vec_scale_to_length(&colorsB,&colorsB,math_random_float_range(0,3)*PAL_SPEED(PER_SEC(1)));
        {
            unsigned int *ca=colorsA.colors.colors+math_random_int_below(6), *cb=colorsC.colors+math_random_int_below(6);
            part_spawn_color_blend(rocket->position,&colorsB,*ca,*cb,math_random_int_range(17,29),200000);
        }
    }
    if(g_frame_time_scale_l04<0.95f && camDist>9) {
        part_spawn_shockwave_ring_pal(rocket,rocket->position,&velocity,4,12,127,127,127,32);
        part_spawn_shockwave_ring_pal(rocket,rocket->position,&velocity,4,20,127,127,127,32);
    }
    part_spawn_shockwave_ring_pal(rocket,rocket->position,&velocity,4,17,127,127,0,48);
    part_spawn_shockwave_ring_pal(rocket,rocket->position,&velocity,2,16,255,255,255,32);
    direction.f[0]=0;
    rocket->command=0;
    {
        CameraSystem *shake=(CameraSystem *)&g_camera_l04;
        if(camDist<20) shake->shake[0].amplitude=0.4f-camDist*0.0175f;
        else shake->shake[0].amplitude=0.050000012f;
    }
    camera=(CameraSystem *)&g_camera_l04;
    camera->shake[0].frames=PAL_FRAMES(25); camera->shake[0].frames_max=0;
    moby_spawn_template_effect(&settings,rocket->position,0,0);
    FastVecSub(&random,rocket->position,camera->pos);
    if(FastVecLength(&random)<64) {
        FastVecSub(&colorsA.vectors[1],camera->pos,&colorsA);
        vec_scale_to_length(&colorsA.vectors[1],&colorsA.vectors[1],1);
        part_spawn_blast_effect_moby_pal(rocket,rocket->position,&colorsA.vectors[1],5);
        camera->shake[2].amplitude=0.1f; camera->shake[2].frames=PAL_FRAMES(90);
        camera->shake[0].amplitude=0.2f; camera->shake[0].frames=PAL_FRAMES(60); camera->shake[0].frames_max=0;
    }
destroy:
    DeleteMoby(rocket);
    return;
finish:
    if(target && target->oclass==MOBY_CLASS_HOVERBIKE_RACE) return;
    if(fast_dec_word_timer(&state->timer_24) || !(void *)state->owner || vec_distance_xy(rocket->position,state->owner->position)>260) DeleteMoby(rocket);
}
