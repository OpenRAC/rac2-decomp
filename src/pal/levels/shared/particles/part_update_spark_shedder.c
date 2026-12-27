#include "names.h"
/* part_update_spark_shedder_pal, the PAL copy of part_update_spark_shedder: the same C, where rename part_spawn_spark becomes part_spawn_spark_pal; scale math_random_int_range(15,30). */
#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern void part_kill(void *);
extern void *part_spawn_spark_pal(void *,void *,int,int,int,int,int,int,float,int);
extern int g_level_frame_count_l00 MACRO_ADDR;
/* Updates a spark shedder: fades it and, every other frame, sheds a new spark (PAL). */
void part_update_spark_shedder_pal(Particle *particle)
{
    float old[4], velocity[4], random[4];
    char *motion=particle->data;
    char *pos;
    char *initial;
    float fraction, length;
    int life;
    if (FastDecTimer((short *)(&particle->timer))) { part_kill(particle); return; }
    initial=particle->position;
    fraction=IntToFloat(particle->timer);
    fraction=fraction/IntToFloat(*(short *)((u8 *)motion + 0x18));
    particle->color=math_lerp_int_fraction(*(int *)((u8 *)motion + 0x14),*(int *)((u8 *)motion + 0x10),fraction);
    FastVecAdd(initial,initial,motion);
    *(float *)((u8 *)motion + 8)-=*(float *)((u8 *)motion + 0xC);
    qcopy(old,initial);
    pos=initial;
    if (particle->position[3]!=0.0f) {
        if (particle->position[3]==2.0f) vec_transform_or_copy(pos,pos);
        particle->position[3]=2.0f;
    }
    if (*(short *)((u8 *)motion + 0x1A) && (g_level_frame_count_l00&1)) {
        *(VecQuad *)random=0;
        random[0]=math_random_float_range(-1.0f,1.0f);
        random[1]=math_random_float_range(-1.0f,1.0f);
        random[2]=math_random_float_range(-1.0f,1.0f);
        vec_copy(velocity, random);
        length=FastVecLength(motion);
        vec_scale_to_length(velocity,velocity,length*math_random_float_range(0.15f,0.25f));
        FastVecAdd(velocity,velocity,motion);
        FastVecScale(velocity,velocity,math_random_float_range(0.75f,0.95f));
        life=PAL_FRAMES(math_random_int_range(15,30));
        part_spawn_spark_pal(pos,velocity,particle->color,*(int *)((u8 *)motion + 0x14),life,0,particle->texture,particle->blend,particle->size,FloatToInt(particle->position[3]));
    } else FastVecScale(motion,motion,0.96f);
}
