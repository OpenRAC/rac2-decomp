#include "common.h"
#include "structs/particles/firework.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

extern CameraSystem g_camera;
extern char *part_spawn_firework_spark(void *,void *,int,int,int,int,int,float,int,float);
extern float g_frame_time_scale MACRO_ADDR;
/* Updates a firework rocket or burst particle: it rises and splits into sparks, fades its colour, and dies after its life runs out (PAL: 50 Hz timings). */
void part_update_firework_pal(char *p)
{
    char *firework=p+32;
    short *remaining;
    p[8]=(unsigned char)p[8]+1;
    if (((firework[0x19]^FIREWORK_FADES)&FIREWORK_FADES)) {
        char *timer;
        FastVecAdd(p+16,p+16,firework);
        if(firework[0x19]&4) *(float *)(firework+8)+=0.00392f;
        FastVecScale(firework,firework,(firework[0x19]&FIREWORK_WHITE_FIRST)?0.6f:0.8f);
        timer = p + 56;
        remaining = (short *)(p + 10);
        if(*(short *)(p+0xA)==FloatToInt((unsigned char)firework[0x1b]*0.85f) && (unsigned char)firework[0x1a]<2) {
            if(!(firework[0x19]&FIREWORK_RISES)) {
                int i, life, style;
                float size;
                i=4;
                do {
                    --i;
                    life=FloatToInt((unsigned char)firework[0x1b]*math_random_float_range(0.9f,1.1f));
                    style=(unsigned char)firework[0x18];
                    size=math_random_float_range(0.85f,1.0f);
                    part_spawn_firework_spark(p+16,firework,*(int *)(firework+0x10),*(int *)(firework+0x14),life,style,(unsigned char)firework[0x1a]+1,*(float *)(firework+0x1C),(unsigned char)firework[0x19],*(float *)(firework+0xC)*size);
                }while(i>=0);
            }
        }
        {
            if(!(firework[0x19]&FIREWORK_RISES)) {
                float size, duration, linear, quadratic, root, first, second, b;
                float size_8, size_3, product;
                size = *(float *)(firework + 0x1C);
                duration = IntToFloat((unsigned char)firework[0x1b]);
size_8 = size * 8.0f;
size_3 = size * 3.0f;
linear = (duration * 8.0f - duration * size_3) / (size * size_8 + size_8);
quadratic = duration * 3.0f;
                quadratic += linear * size_8; quadratic /= size * -8.0f;
                duration -= IntToFloat(*(short *)(p + 0xA));
                duration *= 4.0f;
                product = quadratic * duration;
                root = square_root(linear * linear - product);
                first = (-linear + root) / (quadratic + quadratic);
second = (-linear - root) / (quadratic + quadratic);
*(float *)(p + 0xC) = first > second ? first : second;
                b=fast_vec_dist(p+16,(char *)g_camera.pos);
                if(b<10.0f) *(float *)(p+0xC)*=b*0.075f+0.25f;
            }
        }
        if(firework[0x19]&2) *(int *)(p+4)=FastTweenColor(*(int *)(firework+0x10),0x0fffffff,(float)*(short *)(p+0xA)/(unsigned char)firework[0x1b]);
        else *(int *)(p+4)=FastTweenColor(*(int *)(firework+0x14),*(int *)(firework+0x10),(float)*(short *)(p+0xA)/(unsigned char)firework[0x1b]);
        fast_dec_byte_timer(timer);
        if(FastDecTimer(remaining)) {
            unsigned int flags = (unsigned char)firework[0x19];
            if(flags&FIREWORK_WHITE_FIRST) {
                float size;
                firework[0x1b] = (*(short *)(p+0xA) = (unsigned char)firework[0x1b]*3);
                firework[0x19]=(firework[0x19]&0xfd)|FIREWORK_RISES;
                size=math_random_float_range(1.6f,2.0f);
                vec_scale_to_length(firework,firework,*(float *)(firework+0xC)*size);
            } else {
                int life;
*(int *)(firework+0x10)=*(int *)(firework+0x14);
*(int *)(firework+0x14)=((unsigned char)p[3]==0x48)?0:0x0f2f3f3f;
flags|=FIREWORK_FADES; firework[0x19]=flags;
life=math_random_int_range((unsigned char)firework[0x1b]*2,(unsigned char)firework[0x1b]*3);
                if(firework[0x19]&8) life*=5;
                firework[0x1b]=life;
                *(short *)(p+0xA)=(unsigned char)life;
            }
        }
    } else {
        int i, life;
        i=FloatToInt((unsigned char)firework[0x1b]*0.75f)+1;
        life=FloatToInt((unsigned char)firework[0x1b]*0.25f)+1;
        *(float *)(firework+8)+=0.0012f;
        FastVecAdd(p+16,p+16,firework);
        FastVecScale(firework,firework,0.98f);
        if(i<*(short *)(p+0xA)) *(int *)(p+4)=FastTweenColor(*(int *)(firework+0x14),*(int *)(firework+0x10),(float)(*(short *)(p+0xA)-i)/life);
        else if((unsigned char)p[3]==0x48) *(short *)(p+0xA)=0;
        else *(int *)(p+4)=(*(int *)(p+4)&PARTICLE_RGB)|((*(short *)(p+0xA)*15/i)<<24);
        remaining = (short *)(p + 10);
        if(g_frame_time_scale>1.0f) FastDecTimer(remaining);
        if(FastDecTimer(remaining)) part_kill(p);
    }
}

#include "common.h"
#include "game/particles.h"
#include "structs/particles/simple_types.h"
#include "structs/moby.h"

typedef struct {
    u8 spin_speed;
    u8 unk_01[3];
    s32 is_fading; /* 0: it stays on its anchor */
    Moby *anchor;
} AnchoredFade;

extern unsigned char *g_part_tex_flash, *g_part_tex_white_flash;

/* Spawns a short-lived flash particle at a jittered position with a random spin direction and a random speed. */
char *part_spawn_flash_pal(char *pos, int spin, int color, float spread, float low, float high, float accel, float size)
{
    Particle *particle = part_alloc(13);
    FlashData *motion;
    if (particle) {
        qcopy(particle->position, pos);
        motion = (FlashData *)particle->data;
        particle->color = color;
        particle->draw_range = FloatToInt(4.0f) + 64;
        particle->blend = 0x48;
        *(float *)((char *)particle + 0xC) = size;
        particle->shape = 0;
        particle->spin = 0;
        particle->texture = g_part_tex_flash[0];
        particle->position[0] += math_random_signed_float_range(0.0f, spread);
        particle->position[1] += math_random_signed_float_range(0.0f, spread);
        particle->position[2] += math_random_signed_float_range(0.0f, spread);
        particle->timer = 8;
        motion->fades_out = 0;
        if (math_random_int_below(2))
            motion->spin = spin;
        else
            motion->spin = -spin;
        motion->color = color & 0xffffff;
        motion->growth = math_random_float_range(low, high);
        motion->rise = accel;
    }
    return particle;
}

/* Updates a flash particle: it fades in, then holds and fades out again until it expires. */
void part_update_flash_pal(char *particle)
{
    char *q = particle + 32;
    int expired;
    int alpha_byte;
    float fade_scale;

    *(unsigned char *)(particle + 8) = *(unsigned char *)(particle + 8) + *(unsigned char *)(q + 8);
    *(float *)(particle + 0x18) = *(float *)(particle + 0x18) + *(float *)(q + 0x10);
    *(float *)(particle + 0xC) = *(float *)(particle + 0xC) * *(float *)(q + 0xC);
    if (*(int *)(q + 4) == 0) {
        expired = FastDecTimer(particle + 10);
        if (expired != 0) {
            *(int *)(q + 4) = 1;
            *(short *)(particle + 0xA) = 25;
            *(int *)(particle + 4) = *(int *)(q + 0x14) | 0x7f000000;
        } else {
            fade_scale = (float)(8 - *(short *)(particle + 0xA)) * 12.0f;
            alpha_byte = FloatToInt(fade_scale);
            *(int *)(particle + 4) = ((alpha_byte + 32) << 24) | *(int *)(q + 0x14);
        }
    } else {
        expired = FastDecTimer(particle + 10);
        if (expired != 0) {
            part_kill(particle);
        } else {
            fade_scale = (float)*(short *)(particle + 0xA) * 5.08f;
            alpha_byte = FloatToInt(fade_scale);
            *(int *)(particle + 4) = (alpha_byte << 24) | *(int *)(q + 0x14);
        }
    }
}

/* Particle tick: drift the position along its anchor, or fade out. */
void part_update_anchored_fade_pal(Particle *particle)
{
    AnchoredFade *data = (AnchoredFade *)particle->data;

    particle->spin += data->spin_speed;
    if (data->is_fading == 0) {
        float to_camera[4] __attribute__((aligned(16)));

        qcopy(particle->position, data->anchor->position);
        FastVecSub(to_camera, g_camera.pos, particle->position);
        vec_scale_to_length(to_camera, to_camera, 0.01f);
        FastVecAdd(particle->position, particle->position, to_camera);
    } else if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    } else {
        particle->color = (FloatToInt(particle->timer * 25.4f) << 24) | PARTICLE_RGB;
    }
}
