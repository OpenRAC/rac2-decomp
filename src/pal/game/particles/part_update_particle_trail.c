#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/particles.h"
/* part_update_particle_trail_pal, the PAL copy of UpdateParticleTrail: the same C, where rename part_spawn_spark becomes part_spawn_spark_pal; scale math_random_int_range(15,30). */
#include "structs/vector.h"
extern int g_level_frame_count[] __attribute__((sda));
extern void *part_spawn_spark_pal(void *,void *,int,int,int,int,int,int,int,float);
/* Trail particle that blends its colour over its life, spawns smaller fading sparks while
   its flag is set, and otherwise slows by 0.96. (PAL: 50 Hz timings) */
void part_update_particle_trail_pal(char *self) {
    Vec4 saved, motion, random;
    char *p = self + 0x20;
    float ratio, speed;
    int life;
    if (FastDecTimer((short *)(self + 0xA))) {
        part_kill(self);
        return;
    }
    ratio = IntToFloat(*(short *)(self+0xA));
    ratio /= IntToFloat(*(short *)(p+0x18));
    *(int *)(self+4) = color_tween(*(int *)(p+0x14),*(int *)(p+0x10),ratio);
    FastVecAdd(self+0x10,self+0x10,p);
    *(float *)(p+8) -= *(float *)(p+0xC);
    qcopy(&saved,self+0x10);
    if (*(float *)(self+0x1C) != 0.0f) {
        if (*(float *)(self+0x1C) == 2.0f)
            vec_transform_or_copy(self+0x10,self+0x10);
        *(float *)(self+0x1C) = 2.0f;
    }
    if (*(short *)(p+0x1A) && (g_level_frame_count[0]&1)) {
        random.q = 0;
        random.f[0] = math_random_float_range(-1.0f,1.0f);
        random.f[1] = math_random_float_range(-1.0f,1.0f);
        random.f[2] = math_random_float_range(-1.0f,1.0f);
        motion.q = random.q;
        speed = FastVecLength(p);
        vec_scale_to_length(&motion,&motion,speed*math_random_float_range(0.15f,0.25f));
        FastVecAdd(&motion,&motion,p);
        FastVecScale(&motion,&motion,math_random_float_range(0.75f,0.95f));
        life = PAL_FRAMES(math_random_int_range(15,30));
        part_spawn_spark_pal(self+0x10,&motion,*(int *)(self+4),*(int *)(p+0x14),life,0,*(unsigned char *)(self+2),*(unsigned char *)(self+3),FloatToInt(*(float *)(self+0x1C)),*(float *)(self+0xC));
    } else {
        FastVecScale(p,p,0.96f);
    }
}
