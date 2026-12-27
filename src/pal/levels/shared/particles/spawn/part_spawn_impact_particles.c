#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/camera.h"
/* part_spawn_impact_particles_pal, the PAL copy of part_spawn_impact_particles: the same C, at 50 Hz: lifetimes 60 and 40
   become 50 and 33, the per-frame scale becomes 0.020000001f, and g_ground_effect_gravity gains a factor of 1.44f. */
#include "structs/vector.h"

extern CameraSystem g_camera_l02 __attribute__((nosda));
extern float g_impact_particle_speed_min __attribute__((sda)),g_impact_particle_speed_max __attribute__((sda));
extern float g_impact_particle_rise_min __attribute__((sda)),g_impact_particle_rise_max __attribute__((sda));
extern float g_ground_effect_gravity __attribute__((sda));
extern float g_impact_size_min __attribute__((sda)),g_impact_size_max __attribute__((sda));
extern u32 g_ground_effect_color_a __attribute__((sda)),g_ground_effect_color_b __attribute__((sda));
extern u8 *part_spawn_ground_effect(void *,int,u32,float,float,int,int,void *,int,float);

/* Emit paired particles, choosing an outward or target-directed trajectory. */
void part_spawn_impact_particles_pal(void *origin,int count,int is_small)
{
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float base[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float to_camera[4] __attribute__((aligned(16)));
    int i,spin_side;
    float size,angle,speed;
    Particle *particle;
    FastVecSub(base,g_camera_l02.pos,origin);
    base[2]=0;
    axis[0]=0;axis[1]=0;axis[2]=1;axis[3]=1;
    for(i=0;i<count;i++) {
        size=math_random_float_range(g_impact_size_min,g_impact_size_max);
        spin_side=math_random_int_below(2);
        if (!spin_side) spin_side--;
        angle=math_random_float_range(-DEG(60),DEG(60));
        math_apply_axis_rotation_to_quat(velocity,base,axis,angle);
        speed=math_random_float_range(g_impact_particle_speed_min,g_impact_particle_speed_max)*PAL_SPEED(PER_SEC(1));
        vec_scale_to_length(velocity,velocity,speed);
        velocity[2]=math_random_float_range(g_impact_particle_rise_min,g_impact_particle_rise_max)*PAL_SPEED(PER_SEC(1));
        qcopy(position,origin);
        position[0]+=math_random_signed_float_range(0,0.15f);
        position[1]+=math_random_signed_float_range(0,0.15f);
        position[2]+=math_random_signed_float_range(0,0.15f);
        if(!is_small) {
            if(!(rand()&1)) {
                FastVecScale(velocity,velocity,1.5f);
                particle=part_spawn_ground_effect(position,50,g_ground_effect_color_a,size*0.35f,size,0,spin_side,velocity,0,g_ground_effect_gravity*1.44f);
                if(particle) particle->draw_range=(u8)(FloatToInt(4.0f)+0x70);
                particle=part_spawn_ground_effect(position,50,g_ground_effect_color_b,size*0.245f,size*0.7f,1,-spin_side,velocity,0,g_ground_effect_gravity*1.44f);
            } else {
                FastVecSub(to_camera,g_camera_l02.pos,position);
                vec_scale_to_length(to_camera,to_camera,speed);
                FastVecAdd(velocity,velocity,to_camera);
                particle=part_spawn_ground_effect(position,33,g_ground_effect_color_a,size*2.05f,size,0,spin_side,velocity,0,g_ground_effect_gravity*1.44f);
                if(particle) particle->draw_range=(u8)(FloatToInt(4.0f)+0x70);
                particle=part_spawn_ground_effect(position,33,g_ground_effect_color_b,size*1.4350001f,size*0.7f,1,-spin_side,velocity,0,g_ground_effect_gravity*1.44f);
            }
        } else {
            if(!(rand()&1)) {
                FastVecScale(velocity,velocity,1.5f);
                particle=part_spawn_ground_effect(position,50,g_ground_effect_color_a,size*0.3f,size,0,spin_side,velocity,0,g_ground_effect_gravity*1.44f);
                if(particle) particle->draw_range=(u8)(FloatToInt(4.0f)+0x70);
                particle=part_spawn_ground_effect(position,50,g_ground_effect_color_b,size*PAL_SPEED(0.175f),size*0.7f,1,-spin_side,velocity,0,g_ground_effect_gravity*1.44f);
            } else {
                FastVecSub(to_camera,g_camera_l02.pos,position);
                vec_scale_to_length(to_camera,to_camera,speed);
                FastVecAdd(velocity,velocity,to_camera);
                particle=part_spawn_ground_effect(position,33,g_ground_effect_color_a,size*0.25f,size,0,spin_side,velocity,0,g_ground_effect_gravity*1.44f);
                if(particle) particle->draw_range=(u8)(FloatToInt(4.0f)+0x70);
                particle=part_spawn_ground_effect(position,33,g_ground_effect_color_b,size*0.175f,size*0.7f,1,-spin_side,velocity,0,g_ground_effect_gravity*1.44f);
            }
        }
        if(particle) particle->draw_range=(u8)(FloatToInt(4.0f)+0x70);
    }
}
