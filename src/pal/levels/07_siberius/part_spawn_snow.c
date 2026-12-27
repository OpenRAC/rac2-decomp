#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"

extern unsigned char *g_snow_particle_color_a, *g_part_tex_drifting_table_l07;
extern int g_particle_spin_counter_l07 __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
} PartSpawnSnowParams;

/* Creates one falling snow particle at source position with source random size, color and spin (PAL: 100 frame burst lifetime). */
char *part_spawn_snow_pal(void *source, void *velocity, int is_burst, int use_group)
{
 Particle *particle=part_alloc(PARTICLE_FADING_SPIN); PartSpawnSnowParams *params;
 if(particle) {
 params=particle->data;
 params->unk_10=math_random_int_range(32,80);
 particle->color=0x808080;
 particle->draw_range=FloatToInt(2.0f)-16; particle->shape=0; particle->blend=0x48;
 if(math_random_int_below(2)) particle->texture=g_snow_particle_color_a[0]; else particle->texture=g_part_tex_drifting_table_l07[0];
 particle->size=math_random_float_range(0.1f,0.24f)*210000.0f;
 particle->spin=math_random_int_below(255);
 qcopy(particle->position,source); qcopy(params,velocity);
 particle->timer=1<<math_random_int_range(6,10);
 if(is_burst) {particle->timer=100; params->unk_14=1;}
 if(use_group) particle->color+=params->unk_10<<24;
 { float spin=math_random_int_range(0,100); int counter=g_particle_spin_counter_l07; params->unk_0C=spin; g_particle_spin_counter_l07=counter+1; }
 }
 return particle;
}
