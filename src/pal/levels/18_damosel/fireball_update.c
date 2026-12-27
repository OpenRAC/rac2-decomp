#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/collision.h"
/* fireball_update_pal, the PAL copy of fireball_update: the same C at 50 Hz. The particle lifetime
   120 becomes 100, written in its arm; the tuning counts go through PAL_FRAMES(radius); the speed step
   g_fireball_speed_scale is scaled by 1.2f; 0.016666668f becomes 0.020000001f and the spin clamp follows.
   SpawnSpinningSparkParticle becomes part_spawn_spinning_spark_pal, part_l18_spawn_ring_of_sparks becomes part_l18_spawn_ring_of_sparks_pal and
   SpawnExplosionEffects becomes SpawnExplosionEffects_pal. */
#include "pvars/fireball.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct { int pad0; int flags; u8 pad8[2]; u8 alpha; u8 lifetime; } ParticleRender;
typedef struct { u8 pad0[0xa]; s16 lifetime; u8 padc[0x14]; ParticleRender render; } Particle;
extern Particle *part_spawn_spinning_spark_pal(void *,float,float,float,float,int,void *,int,int);
extern void part_l18_spawn_ring_of_sparks_pal(void *,int);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern int coll_process_hit(void *,int,void *,int,float);
extern Vec4 g_zero_vector_alt MACRO_ADDR;
extern CollisionHit g_collision_hit_l18;
typedef union { u8 b[0x100]; s16 h[0x80]; u16 u[0x80]; s32 i[0x40]; float f[0x40]; u8 *p[0x40]; VecQuad q[0x10]; } ObjectView;
#define OBJ ((ObjectView *)obj)
#define STATE ((ObjectView *)st)
extern u8 *g_nearby_mobys_l18[];
extern float g_fireball_delta_vector[3];
extern float g_fireball_collision_radius __attribute__((sda));
extern int g_fireball_lifetime_frames __attribute__((sda));
extern int g_fireball_spark_count __attribute__((sda));
extern int g_fireball_spark_lifetime __attribute__((sda));
extern float g_fireball_spark_speed_min __attribute__((sda));
extern float g_fireball_spark_speed_max __attribute__((sda));
extern float g_fireball_spark_size __attribute__((sda));
extern float g_fireball_min_speed __attribute__((sda));
extern float g_fireball_speed_scale __attribute__((sda));
extern float g_fireball_damping __attribute__((sda));
extern float g_fireball_normalize_speed __attribute__((sda));
extern int g_fireball_grow_frames __attribute__((sda));
extern int g_fireball_fade_frames __attribute__((sda));
extern float g_fireball_radius __attribute__((sda));
extern int g_fireball_ring_spark_count __attribute__((sda));
static inline int same_group(FireballVars *st) {
    int valid=0;
    if(((CollisionHit *)&g_collision_hit_l18)->moby && st->owner) valid=*(short *)((u8 *)(((CollisionHit *)&g_collision_hit_l18)->moby) + 0xaa)==st->owner->oclass;
    return valid;
}
static inline float clamp_speed(float speed, float low, float high) {
    if(speed<low) speed=low;
    if(speed>high) speed=high;
    return speed;
}
/* Updates the bouncing fireball: it flies and bounces off walls leaving sparks, then slides, explodes and hurts what is nearby (PAL: 50 Hz timings). */
void fireball_update_pal(u8 *obj) {
    float delta[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    FireballVars *st=OBJ->p[0x1a], *p;
    Moby *other;
    u8 **targets;
    int i, hit_count, mode=obj[0x20], amount, r,g,b;
    float color_scale, radius, minimum;
    switch(mode) {
    case 0: case 1:
        if(flag_set_first_pending(obj)) PlayMobySound(1,0,obj);
        FastVecAdd(delta,(char *)obj+0x10,st->velocity);
        st->velocity[2]-=st->velocity[3];
        if(obj[0x20]==1 && st->velocity[2]<0) moby_set_state(obj,0,-1);
        FastDecTimer(&st->life);
        {s16 life=st->life;
        if(life) {
            for(i=0;i<g_fireball_spark_count;i++) {
                float ratio, denominator, random, fraction;
                Particle *spark;
                vec_copy(temp, obj+0x10);
                fraction=(float)i; fraction*=0.3333f;
                LerpVector4(pos,temp,delta,fraction);
                amount=math_random_int_below(6);
                if(math_random_int_below(2)) amount=-amount;
                denominator=IntToFloat(PAL_FRAMES(g_fireball_lifetime_frames));
                ratio=(float)st->life; ratio/=denominator;
                random=math_random_float_range(0.9f,1.0f);
                spark=part_spawn_spinning_spark_pal(pos,g_fireball_spark_size,1,1,random*(g_fireball_spark_speed_min+(g_fireball_spark_speed_max-g_fireball_spark_speed_min)*ratio),amount,(VecQuad *)&g_zero_vector_alt,g_fireball_spark_lifetime,0);
                if(spark) { ParticleRender *particle; spark->lifetime=100; particle=&spark->render; particle->flags=2; particle->alpha=127; particle->lifetime=spark->lifetime; }
            }
        }
        }
        if(CollLine(obj+0x10,delta,0,obj,0) && !same_group(st)) qcopy(obj+0x10,&((CollisionHit *)&g_collision_hit_l18)->point.q);
        else qcopy(obj+0x10,delta);
        if(coll_test_point(obj+0x10,0,obj,g_fireball_collision_radius) && (obj[0x20]==0 || OBJ->f[0x6]-((CollisionHit *)&g_collision_hit_l18)->point.f[2]<0)) {
            if(!same_group(st)) {
                vec_scale_to_length(pos,(char *)(u8 *)&((CollisionHit *)&g_collision_hit_l18)->normal.q,g_fireball_collision_radius);
                FastVecAdd((char *)obj+0x10,(char *)(u8 *)&((CollisionHit *)&g_collision_hit_l18)->point.q,pos);
                reflect_vector(st->velocity,st->velocity,(u8 *)&((CollisionHit *)&g_collision_hit_l18)->normal.q);
                PlayMobySound(1,0,obj);
                if (obj[0x20] == 0) {
                    moby_set_state(obj,1,-1);
                    if(++st->bounces==1) {
                        vec_set_length_xy(st->velocity,st->velocity,g_fireball_normalize_speed*PAL_SPEED(PER_SEC(1)));
                        st->velocity[2]*=g_fireball_damping;
                    } else {
                        FastVecScale(temp,st->velocity,g_fireball_damping);
                        if(vec_length_xy(temp)<g_fireball_min_speed*PAL_SPEED(PER_SEC(1))) {
                            vec_set_length_xy(st->velocity,st->velocity,g_fireball_min_speed*PAL_SPEED(PER_SEC(1)));
                            st->velocity[2]*=g_fireball_damping;
                        } else qcopy(st->velocity,temp);
                    }
                }
                if(st->bounces>=4) {
                    moby_set_state(obj,2,-1); st->velocity[2]=0;
                    st->velocity[3]=vec_length_xy(st->velocity);
                    st->velocity[3]*=g_fireball_damping;
                    minimum=g_fireball_min_speed*PAL_SPEED(PER_SEC(1));
                    if(st->velocity[3]<minimum) st->velocity[3]=minimum;
                    vec_scale_to_length(st->velocity,st->velocity,st->velocity[3]);
                    st->life_step=1.0f/IntToFloat(st->frames_left);
                }
            }
        }
        break;
    case 2:
        { typedef struct { float a,b,c; } Triple; *(Triple *)delta=*(Triple *)g_fireball_delta_vector; }
        color_scale=(float)st->frames_left*st->life_step;
        r=FloatToInt((delta[0]-255.0f)*color_scale+255.0f);
        g=FloatToInt(delta[1]*color_scale); b=FloatToInt(delta[2]*color_scale);
        {u32 color=(u32)b<<16; color|=0xff000000; color|=g<<8; color|=r; OBJ->i[0x1e]=color;}
        {float speed=st->velocity[3]*((g_fireball_speed_scale-1.0f)*1.2f+1.0f);
        minimum=g_fireball_min_speed*PAL_SPEED(PER_SEC(1));
        st->velocity[3]=speed;
        if(speed<minimum) st->velocity[3]=minimum;}
        vec_scale_to_length(st->velocity,st->velocity,st->velocity[3]);
        FastVecAdd((char *)obj+0x10,(char *)obj+0x10,st->velocity);
        if(fast_dec_word_timer(&st->frames_left)) moby_set_state(obj,3,-1);
        break;
    case 3:
        if(flag_set_first_pending(obj)) {
            part_l18_spawn_ring_of_sparks_pal(obj+0x10,g_fireball_ring_spark_count);
            SpawnExplosionEffects_pal(obj,st->velocity,obj+0x10,0,0,3,3,5,1,0.2f,9,1,-1,0,1,1,-1,0,0x810001);
            PlayMobySound(0,0,obj);
        }
        else {
        if(PAL_FRAMES(g_fireball_grow_frames+g_fireball_fade_frames)<OBJ->u[0x4b]) {DeleteMoby(obj);return;}
        radius=g_fireball_radius;
        if(OBJ->u[0x4b]<PAL_FRAMES(g_fireball_grow_frames)) radius=radius*(float)OBJ->u[0x4b]/(float)(PAL_FRAMES(g_fireball_grow_frames));
        hit_count=coll_process_hit(obj+0x10,0,obj,0,radius);
        if(!hit_count) break;
        if(hit_count>0) {
        int remaining;
        targets=g_nearby_mobys_l18;
        remaining=hit_count;
        do {
            Moby *other=*targets;
            int valid=0;
            if(other==g_hero.moby) {qcopy(delta,g_hero.motion.pos); if(g_hero.grounded_frames) valid=1;}
            else {qcopy(delta,other->position); if(other->flags&0x20) {u8 *owner=*(u8 **)((u8 *)(other->pvars) + 0x18);if(owner) {if(*(short *)((u8 *)owner + 0xc0)) valid=1;}}}
            if(valid) moby_queue_hit(other,obj,0x10001,other->position,(VecQuad *)&g_zero_vector_alt,st->damage);
            targets++;
        } while(--remaining);
        }
        }
        break;
    }
    if(OBJ->u[0x4b]<65535) OBJ->u[0x4b]++;
    {
        float speed, angle;
        if(obj[0x20]<2) speed=vec_length_xy(st->velocity);
        else if(obj[0x20]==2) speed=st->velocity[3];
        else return;
        speed=clamp_speed(speed,0.004f,0.120000005f);
        speed-=0.004f;
        angle=0.116000004f;
        angle=speed/angle;
        angle*=7.0f;
        angle+=1.0f;
        angle*=DEG(1);
        OBJ->f[0x3d]=FastAddRotations(angle,OBJ->f[0x3d]);
    }
    if(OBJ->f[0x4]<2 || OBJ->f[0x4]>1021 || OBJ->f[0x5]<2 || OBJ->f[0x5]>1021 || OBJ->f[0x6]<2 || OBJ->f[0x6]>1021)DeleteMoby(obj);
}
