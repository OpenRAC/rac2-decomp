#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "structs/camera.h"

/* hit_reaction_burst_update_pal, the PAL copy of hit_reaction_burst_update: the same C, where rename part_spawn_blast_effect_moby becomes part_spawn_blast_effect_moby_pal; rename part_spawn_masked_debris becomes part_spawn_masked_debris_pal; rename part_spawn_cloud becomes part_spawn_cloud_pal; scale math_random_int_range(20,10); scale math_random_int_range(0,10). */
/*
 * hit_reaction_burst_update_pal: four-state update of an effect object. State 3 leaves the switch and emits its
 * two particles after it; every other path returns. Built with -frac2-keep-block-order, which keeps
 * the default block between the two: the store there is dead and costs no word, but the block lives
 * until jump2, so the end of case 3 stays a block boundary through local-alloc and both sched passes.
 * It has a unit of its own for that flag and for its prototypes, which differ from falling_object_update.c's.
 */
#include "structs/vector.h"
#include "structs/impact.h"
extern int fast_dec_word_timer(void *);
extern char *part_spawn_blast_effect_moby_pal(char *, void *, void *, float);
extern int coll_sweep_from_object(char *, float, void *, int, float, float, int, int, int);
extern void part_spawn_masked_debris_pal(char *, int, float, void *, float, float, float, unsigned char);
extern float math_step_value_toward_target(void *, float, void *, float, float, float);
extern char *part_spawn_cloud_pal(void *, void *, int, int, int, int, float, float, float, float, float);
extern CameraSystem g_camera_l06;

extern unsigned char *g_part_tex_trail_l06;
typedef struct { int timer; float speed, height; int handle; Vec4 velocity; } UpdateState;
void hit_reaction_burst_update_pal(char *moby) {
    struct { Vec4 pos, direction, random; } frame;
    UpdateState *vars = ((Moby *)moby)->pvars;
    Impact *hit;
    Particle *particle;
    float speed;
    char *position;
    Vec4 *velocity;

    switch ((unsigned char)moby[0x20]) {
    case 0:
        qcopy(&frame.pos,moby+0x10);
        frame.pos.f[2] += 10.0f;
        FastVecAdd(&vars->velocity,moby+0x10,&frame.pos);
        vars->handle=-1;
        moby[0x20]=1;
        return;
    case 1:
        hit=moby_get_hit(moby,0x10000,0);
        if (hit) {
          if (hit->source->oclass!=MOBY_CLASS_HIT_REACTION_BURST) {
            if (math_random_int_below(3)==1) {
                vars->timer=PAL_FRAMES(math_random_int_range(20,10));
                vars->height=*(float *)(moby+0x18)+20.0f;
                moby[0x20]=3;
            } else {
                vars->timer=PAL_FRAMES(math_random_int_range(0,10));
                moby[0x20]=2;
            }

          }
        }
        ((Moby *)moby)->hit_slot=255;
        return;
    case 2:
        if (fast_dec_word_timer(vars)) {
            float unit = 1.0f;
            PlayMobySound(0,0,moby);
            frame.random.q=0;
            frame.random.f[2]=0.060000002f;
            FastVecSub(&frame.direction,g_camera_l06.pos,&frame.pos);
            vec_scale_to_length(&frame.direction,&frame.direction,unit);
            part_spawn_blast_effect_moby_pal(moby,moby+0x10,&frame.direction,5.0f);
            g_camera_l06.shake[2].amplitude=0.1f;
            g_camera_l06.shake[2].frames=PAL_FRAMES(90);
            g_camera_l06.shake[0].amplitude=0.2f;
            g_camera_l06.shake[0].frames=PAL_FRAMES(60);
            g_camera_l06.shake[0].frames_max=0;
            coll_sweep_from_object(moby,3.0f,moby+0x10,0x10000,3.0f,1.0f,0,1,0);
            part_spawn_masked_debris_pal(moby,0xEF,3.0f,&frame.random,6.0f,3.0f,6.0f,255);
            DeleteMoby(moby);
        }
        return;
    case 3:
        if (fast_dec_word_timer(vars)) {moby[0x20]=2; return;}
        math_step_value_toward_target(moby+0x18,vars->height,&vars->speed,PAL_ACCEL(PER_SEC_SQ(100)),PAL_ACCEL(PER_SEC_SQ(100)),PAL_SPEED(PER_SEC(20)));
        *(float *)(moby+0xF0)=FastAddRotations(*(float *)(moby+0xF0),math_random_int_range(-10,10)*0.017453294f);
        *(float *)(moby+0xF4)=FastAddRotations(*(float *)(moby+0xF4),math_random_int_range(-10,10)*0.017453294f);
        *(float *)(moby+0xF8)=FastAddRotations(*(float *)(moby+0xF8),math_random_int_range(-5,25)*0.017453294f);
        velocity=&vars->velocity;
        vec_scale_to_length(velocity,velocity,vars->speed);
        break;
    default:
        speed = 0.0f;
        return;
    }
    speed=vars->speed;
    frame.random.q=0;
    position=moby+0x10;
    frame.random.f[0]=math_random_float_range(-1.0f,1.0f);
    frame.random.f[1]=math_random_float_range(-1.0f,1.0f);
    frame.random.f[2]=math_random_float_range(-1.0f,1.0f);
    frame.direction.q=frame.random.q;
    vec_scale_to_length(&frame.direction,&frame.direction,math_random_float_range(0.1f,0.2f)*PAL_SPEED(PER_SEC(1)));
    vec_scale_to_length(&frame.pos,velocity,-math_random_float_range(0.002f,PAL_SPEED(PER_SEC(1))));
    FastVecAdd(&frame.direction,&frame.direction,&frame.pos);
    vec_scale_to_length(&frame.pos,velocity,math_random_float_range(0.0f,1.0f)*speed);
    FastVecAdd(&frame.pos,&frame.pos,position);
    particle=part_spawn_cloud_pal(&frame.pos,&frame.direction,17,60,0x606060,3,80000.0f,40000.0f,1.0f,-0.0002f,0.0f);
    if (particle) {
        particle->texture=*g_part_tex_trail_l06;
        particle->blend=0x44;
        if (math_random_int_range(0,1)) {
            particle->blend=0x48;
            particle->color=0x70707F;
            {char *payload=particle->data;
            payload[0x11]=0x70;
            payload[0x12]=0x70;
            payload[0x13]=0x70;
            *(short *)(payload+0x1E)=0x7F;}
        }
    }
    moby+=0x10;
    part_spawn_cloud_pal(moby,&frame.direction,6,127,0xB0B0B0,3,80000.0f,40000.0f,1.0f,-0.0004f,0.0f);
}
