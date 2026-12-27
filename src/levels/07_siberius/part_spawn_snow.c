#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
extern unsigned char *g_snow_particle_color_a, *g_part_tex_drifting_table_l07;
extern int g_particle_spin_counter_l07 __attribute__((sda));


/* moby_build_followed_points is defined in L07_002BE770-g8.isBurst (it reads small data through $gp). */

/* Creates one falling snow particle at source position with source random size, color and spin. */
char *part_spawn_snow(void *source, void *velocity, int is_burst, int use_group)
{
 Particle *particle=part_alloc(0x68); char *params;
 if(particle) {
 params=particle->data;
 *(int *)(params+0x10)=math_random_int_range(32,80);
 particle->color=0x808080;
 particle->draw_range=FloatToInt(2.0f)-16; particle->shape=0; particle->blend=0x48;
 if(math_random_int_below(2)) particle->texture=g_snow_particle_color_a[0]; else particle->texture=g_part_tex_drifting_table_l07[0];
 particle->size=math_random_float_range(0.1f,0.24f)*210000.0f;
 particle->spin=math_random_int_below(255);
 qcopy(particle->position,source); qcopy(params,velocity);
 particle->timer=1<<math_random_int_range(6,10);
 if(is_burst) {particle->timer=120; *(int *)(params+0x14)=1;}
 if(use_group) particle->color+=*(int *)(params+0x10)<<24;
 { float f=math_random_int_range(0,100); int n=g_particle_spin_counter_l07; *(float *)(params+0xC)=f; g_particle_spin_counter_l07=n+1; }
 }
 return particle;
}

/* UpdateRotatingTransformGroups is defined in L07_002BE770-rotation-g8.isBurst ($gp speed table). */

/* snowfall_update is defined in L07_002BE770-particle-g8.isBurst. */


/* snow_emitter_update_effect is defined in L07_002BE770-g8.isBurst (this unit has no $gp access for it). */
