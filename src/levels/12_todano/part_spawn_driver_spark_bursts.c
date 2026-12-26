#include "common.h"
#include "structs/moby.h"
extern f32 g_driver_spark_offset_b[4] __attribute__((sda));
extern f32 g_driver_spark_offset_a[4] __attribute__((sda));

extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern f32 FastAddRotations(f32, f32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern s32 FloatToInt(f32);
extern s32 math_random_int_below(s32);
extern u8 *SpawnSpinningSparkParticle(void *, f32, f32, f32, f32, s32, void *, u32, s32);
/* Spawns small puffs of sparks from two points on the object, three per point. */
void part_spawn_driver_spark_bursts(Moby *self)
{
    f32 pos[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 i;
    u8 *particle;
    u8 *origin=self->position;
    for(i=0;i<2;i++) {
        if(i==0) matrix_mul_vec3(offset,g_driver_spark_offset_a,self->rot_rows);
        else matrix_mul_vec3(offset,g_driver_spark_offset_b,self->rot_rows);
        qcopy(pos,origin);
        FastVecAdd(pos,pos,offset);
        velocity[0]=FastCos(FastAddRotations(self->rot[2],3.141593f))*0.050000004f;
        velocity[1]=FastSin(FastAddRotations(self->rot[2],3.141593f))*0.050000004f;
        velocity[2]=0.033333335f;
        particle=SpawnSpinningSparkParticle(pos,0.1f,1.0f,0.9f,210000.0f,math_random_int_below(16),velocity,0xDF202020,0);
        if(particle) {
            u8 *particle_data=particle+0x20;
            *(u16 *)(particle+0xA)=10;
            particle[9]=FloatToInt(4.0f)+0x70;
            *(s32 *)(particle_data+4)=2;
            particle_data[10]=0xDF;
            particle_data[11]=particle[10];
            particle[3]=0x44;
        }
        velocity[0]=FastCos(FastAddRotations(self->rot[2],3.141593f))*0.050000004f;
        velocity[1]=FastSin(FastAddRotations(self->rot[2],3.141593f))*0.050000004f;
        velocity[2]=0.033333335f;
        particle=SpawnSpinningSparkParticle(pos,0.1f,1.0f,0.9f,210000.0f,math_random_int_below(16),velocity,0xDF208080,0);
        if(particle) {
            u8 *particle_data=particle+0x20;
            *(u16 *)(particle+0xA)=10;
            particle[9]=FloatToInt(4.0f)+0x70;
            *(s32 *)(particle_data+4)=2;
            particle_data[10]=0xDF;
            particle_data[11]=particle[10];
            particle[3]=0x48;
        }
        velocity[0]=FastCos(FastAddRotations(self->rot[2],3.141593f))*0.016666668f;
        velocity[1]=FastSin(FastAddRotations(self->rot[2],3.141593f))*0.016666668f;
        velocity[2]=0.033333335f;
        particle=SpawnSpinningSparkParticle(pos,0.1f,1.0f,0.9f,210000.0f,math_random_int_below(16),velocity,0xDF808080,0);
        if(particle) {
            u8 *particle_data=particle+0x20;
            *(u16 *)(particle+0xA)=10;
            particle[9]=FloatToInt(4.0f)+0x70;
            *(s32 *)(particle_data+4)=2;
            particle_data[10]=0xDF;
            particle_data[11]=particle[10];
            particle[3]=0x44;
        }
    }
}
