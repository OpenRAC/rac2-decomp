#include "names.h"
/* part_update_spark_shedder_pal, the PAL copy of part_update_spark_shedder: the same C, where rename part_spawn_spark becomes part_spawn_spark_pal; scale math_random_int_range(15,30). */
#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particles/spark_trail.h"

extern void *part_spawn_spark_pal(void *,void *,int,int,int,int,int,int,float,int);
extern int g_level_frame_count_l00 MACRO_ADDR;
/* Updates a spark shedder: fades it and, every other frame, sheds a new spark (PAL). */
void part_update_spark_shedder_pal(Particle *particle)
{
    float old_position[4], trail_velocity[4], direction[4];
    SparkMotion *spark=particle->data;
    char *pos;
    char *place;
    float life_ratio, speed;
    int life;
    if (FastDecTimer((short *)(&particle->timer))) { part_kill(particle); return; }
    place=particle->position;
    life_ratio=IntToFloat(particle->timer);
    life_ratio=life_ratio/IntToFloat(*(short *)((u8 *)spark + 0x18));
    particle->color=math_lerp_int_fraction(*(int *)((u8 *)spark + 0x14),*(int *)((u8 *)spark + 0x10),life_ratio);
    FastVecAdd(place,place,spark);
    spark->velocity[2]-=spark->gravity;
    qcopy(old_position,place);
    pos=place;
    if (particle->position[3]!=0.0f) {
        if (particle->position[3]==2.0f) vec_transform_or_copy(pos,pos);
        particle->position[3]=2.0f;
    }
    if (*(short *)((u8 *)spark + 0x1A) && (g_level_frame_count_l00&1)) {
        *(VecQuad *)direction=0;
        direction[0]=math_random_float_range(-1.0f,1.0f);
        direction[1]=math_random_float_range(-1.0f,1.0f);
        direction[2]=math_random_float_range(-1.0f,1.0f);
        vec_copy(trail_velocity, direction);
        speed=FastVecLength(spark);
        vec_scale_to_length(trail_velocity,trail_velocity,speed*math_random_float_range(0.15f,0.25f));
        FastVecAdd(trail_velocity,trail_velocity,spark);
        FastVecScale(trail_velocity,trail_velocity,math_random_float_range(0.75f,0.95f));
        life=PAL_FRAMES(math_random_int_range(15,30));
        part_spawn_spark_pal(pos,trail_velocity,particle->color,*(int *)((u8 *)spark + 0x14),life,0,particle->texture,particle->blend,particle->size,FloatToInt(particle->position[3]));
    } else FastVecScale(spark,spark,0.96f);
}
