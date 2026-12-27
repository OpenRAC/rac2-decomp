#include "common.h"
#include "structs/particle.h"
#include "pvars/homing_shot2748.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
extern Particle *SpawnSpinningSparkParticle(void *,float,float,float,float,int,void *,int,int);
/* moby_destroy_effects_with_burst_pal, the PAL copy of moby_destroy_effects_with_burst: the same C, where two random
   float ranges grow by 6/5, the 10 to 15 range and the 50 to 80 value shrink by 5/6, and the
   divisor, counter and base colour are set before the loop in retail's order. */
/* Destroys a shot: kills its trail particles, optionally throws sparks, and puffs out three spinning smoke sparks. */
void moby_destroy_effects_with_burst_pal(Moby *moby,int sparks) {
    HomingShot2748Vars *vars;
    unsigned char **effect_slot;
    int i=16, j, color, sign, divisor, base_color;
    union { VecQuad q; float f[4]; } work;
    Particle *puff;
    unsigned char *puff_data;
    vars=moby->pvars;
    effect_slot=(unsigned char **)&vars->target;
    for(;i>=0;i--,effect_slot++) {
        if(*effect_slot)part_kill(*effect_slot);
        *effect_slot=0;
    }
    if(sparks) {
        union { VecQuad q; float f[4]; } spark_vec;
        float *velocity=spark_vec.f;
        for(i=4;i>=0;i--) {
            spark_vec.q=0;
            spark_vec.f[0]=math_random_float_range(-1,1);
            spark_vec.f[1]=math_random_float_range(-1,1);
            spark_vec.f[2]=math_random_float_range(-1,1);
            work.q=spark_vec.q;
            vec_scale_to_length(velocity,&work,math_random_float_range(0.060000002f,0.120000005f));
            part_spawn_velocity_particle(moby->position,velocity,0x7F2F4F6F,math_random_int_range(8,12),35000.0f);
        }
    }
    divisor=6; j=2; base_color=0x606060;
    for(;j>=0;j--) {
        color=(math_random_int_range(32,128)<<24)|base_color;
        sign=math_random_int_below(2)?-1:1;
        work.q=0; work.f[2]=1; work.f[3]=1;
        work.f[2]=math_random_float_range(0.01f,0.025f)*1.2f;
        puff=SpawnSpinningSparkParticle(moby->position,0.2f,1,1.02f,140000.0f,sign,&work,color,0);
        if(puff) {
            puff_data=puff->data;
            puff->timer=(math_random_int_range(50,80)*5+2)/divisor;
            *(int *)(puff_data+4)=2;
            puff_data[0xA]=color>>24;
            puff_data[0xB]=*(unsigned char *)&puff->timer;
            if(math_random_int_below(2))puff->blend=0x44;
        }
    }
}
