#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/particles.h"
/* UpdateParticleTrail_pal, the PAL copy of UpdateParticleTrail: the same C, where rename part_spawn_spark becomes part_spawn_spark_pal; scale math_random_int_range(15,30). */
#include "structs/vector.h"
#include "structs/particle.h"
extern int g_level_frame_count[] __attribute__((sda));
extern void *part_spawn_spark_pal(void *,void *,int,int,int,int,int,int,int,float);
typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
} UpdateParticleTrailP;

/* Trail particle that blends its colour over its life, spawns smaller fading sparks while
   its flag is set, and otherwise slows by 0.96. (PAL: 50 Hz timings) */
void UpdateParticleTrail_pal(Particle *self) {
    Vec4 saved, motion, random;
    UpdateParticleTrailP *p = self->data;
    float ratio, speed;
    int life;
    if (FastDecTimer(&self->timer)) {
        part_kill(self);
        return;
    }
    ratio = IntToFloat(self->timer);
    ratio /= IntToFloat(p->unk_18);
    self->color = color_tween(p->unk_14,p->unk_10,ratio);
    FastVecAdd(self->position,self->position,p);
    p->unk_08 -= p->unk_0C;
    qcopy(&saved,self->position);
    if (self->position[3] != 0.0f) {
        if (self->position[3] == 2.0f)
            vec_transform_or_copy(self->position,self->position);
        self->position[3] = 2.0f;
    }
    if (p->unk_1A && (g_level_frame_count[0]&1)) {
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
        part_spawn_spark_pal(self->position,&motion,self->color,p->unk_14,life,0,self->texture,self->blend,FloatToInt(self->position[3]),self->size);
    } else {
        FastVecScale(p,p,0.96f);
    }
}
