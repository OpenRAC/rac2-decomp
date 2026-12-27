#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pal_frames.h"

extern f32 g_driver_spark_offset_b[4] __attribute__((sda));
extern f32 g_driver_spark_offset_a[4] __attribute__((sda));
extern u8 *SpawnSpinningSparkParticle_pal(void *, f32, f32, f32, f32, s32, void *, u32, s32);

/* Spawns three sparks (two coloured, one white) from each of the driver's two spark points,
   thrown out behind it. */
void part_spawn_driver_spark_bursts_pal(Moby *self)
{
    f32 pos[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 i;
    Particle *particle;
    u8 *origin=self->position;
    for(i=0;i<2;i++) {
        if(i==0) matrix_mul_vec3(offset,g_driver_spark_offset_a,self->rot_rows);
        else matrix_mul_vec3(offset,g_driver_spark_offset_b,self->rot_rows);
        qcopy(pos,origin);
        FastVecAdd(pos,pos,offset);
        velocity[0]=FastCos(FastAddRotations(self->rot[2],DEG(180)))*0.060000002f;
        velocity[1]=FastSin(FastAddRotations(self->rot[2],DEG(180)))*0.060000002f;
        velocity[2]=PAL_SPEED(PER_SEC(2));
        particle=SpawnSpinningSparkParticle_pal(pos,0.1f,1.0f,0.9f,210000.0f,math_random_int_below(16),velocity,0xDF202020,0);
        if(particle) {
            u8 *particle_data=particle->data;
            particle->timer=PAL_FRAMES(10);
            particle->draw_range=FloatToInt(4.0f)+0x70;
            *(s32 *)(particle_data+4)=2;
            particle_data[10]=0xDF;
            particle_data[11]=(*(u8 *)(&particle->timer));
            particle->blend=0x44;
        }
        velocity[0]=FastCos(FastAddRotations(self->rot[2],DEG(180)))*0.060000002f;
        velocity[1]=FastSin(FastAddRotations(self->rot[2],DEG(180)))*0.060000002f;
        velocity[2]=PAL_SPEED(PER_SEC(2));
        particle=SpawnSpinningSparkParticle_pal(pos,0.1f,1.0f,0.9f,210000.0f,math_random_int_below(16),velocity,0xDF208080,0);
        if(particle) {
            u8 *particle_data=particle->data;
            particle->timer=PAL_FRAMES(10);
            particle->draw_range=FloatToInt(4.0f)+0x70;
            *(s32 *)(particle_data+4)=2;
            particle_data[10]=0xDF;
            particle_data[11]=(*(u8 *)(&particle->timer));
            particle->blend=0x48;
        }
        velocity[0]=FastCos(FastAddRotations(self->rot[2],DEG(180)))*PAL_SPEED(PER_SEC(1));
        velocity[1]=FastSin(FastAddRotations(self->rot[2],DEG(180)))*PAL_SPEED(PER_SEC(1));
        velocity[2]=PAL_SPEED(PER_SEC(2));
        particle=SpawnSpinningSparkParticle_pal(pos,0.1f,1.0f,0.9f,210000.0f,math_random_int_below(16),velocity,0xDF808080,0);
        if(particle) {
            u8 *particle_data=particle->data;
            particle->timer=PAL_FRAMES(10);
            particle->draw_range=FloatToInt(4.0f)+0x70;
            *(s32 *)(particle_data+4)=2;
            particle_data[10]=0xDF;
            particle_data[11]=(*(u8 *)(&particle->timer));
            particle->blend=0x44;
        }
    }
}
