#include "include_asm.h"

#include "common.h"
extern char *part_alloc(int);
extern int math_random_int_range(int,int);
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern float math_random_float_range(float,float);
extern unsigned char *g_snow_particle_color_a, *g_snow_particle_color_b;
extern int g_snow_spawn_counter __attribute__((sda));

/* func_L07_002F2C70 is defined in L07_002BE770-g8.c (it reads small data through $gp). */

/* Creates one falling snow particle at source position with source random size, color and spin (PAL: 100 frame burst lifetime). */
char *part_spawn_snow_pal(void *source, void *velocity, int is_burst, int use_group)
{
 char *particle=part_alloc(0x68); char *params;
 if(particle) {
 params=particle+0x20;
 *(int *)(params+0x10)=math_random_int_range(32,80);
 *(int *)(particle+4)=0x808080;
 particle[9]=FloatToInt(2.0f)-16; particle[1]=0; particle[3]=0x48;
 if(math_random_int_below(2)) particle[2]=g_snow_particle_color_a[0]; else particle[2]=g_snow_particle_color_b[0];
 *(float *)(particle+0xC)=math_random_float_range(0.1f,0.24f)*210000.0f;
 particle[8]=math_random_int_below(255);
 qcopy(particle+16,source); qcopy(params,velocity);
 *(short *)(particle+0xA)=1<<math_random_int_range(6,10);
 if(is_burst) {*(short *)(particle+0xA)=100; *(int *)(params+0x14)=1;}
 if(use_group) *(int *)(particle+4)+=*(int *)(params+0x10)<<24;
 { float spin=math_random_int_range(0,100); int counter=g_snow_spawn_counter; *(float *)(params+0xC)=spin; g_snow_spawn_counter=counter+1; }
 }
 return particle;
}

