#include "include_asm.h"
#include "names.h"

extern int math_fast_float_d(void *);

extern int FastDecTimer(void *);

extern float IntToFloat(int);

extern int FloatToInt(float value);

extern void FastVecAdd(void *dst, void *left, void *right);

extern void vec_transform_or_copy(void *dst, void *src);

extern void part_kill(void *object);

/* vcopy: copies an xyz vector and clears the w word (RAC1's vcopy_273090). */
static __inline__ void vcopy_L00_0033EE38(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    *(int *)&d[3] = 0;
}

/* Particle update (the RAC1 update_moving_size_alpha_tween_particle family): ramps the size at
   +0x0C and the alpha byte of +0x04 over the particle's life, moves it by its velocity and
   kills it when it leaves the 2..1021 world box or its timer runs out. The division sits on
   its own source line: this -g unit's line label gives the two nops retail has before div.s. */
void UpdateMovingSizeAlphaTweenParticle(char *particle)
{
    char *payload = particle + 0x20;
    float ratio;
    float velocity[4] __attribute__((aligned(16)));
    int alpha;

    particle[8] += payload[0xA];
    if (math_fast_float_d(particle + 0x38)) {
        if (*(short *)(payload + 8) - *(short *)(particle + 0xA) < *(short *)(payload + 0x1E)) {
            int full_alpha;
            int half_alpha;
            ratio = (float)(*(short *)(payload + 8) - *(short *)(particle + 0xA)) * 0.2f;
            *(float *)(particle + 0xC) = *(float *)(payload + 4) + ((*(float *)(particle + 0x20) + *(float *)(payload + 4)) * 0.5f - *(float *)(payload + 4)) * ratio;
            half_alpha = (unsigned char)payload[0xB] >> 1;
            full_alpha = (unsigned char)payload[0xB];
            alpha = FloatToInt((float)full_alpha + (float)(half_alpha - full_alpha) * ratio);
        } else {
            ratio = IntToFloat(*(short *)(payload + 8) - 6);
            ratio = (float)*(short *)(particle + 0xA) / ratio;
            *(float *)(particle + 0xC) = *(float *)(particle + 0x20) + ((*(float *)(particle + 0x20) + *(float *)(payload + 4)) * 0.5f - *(float *)(particle + 0x20)) * ratio;
            alpha = FloatToInt((float)((unsigned char)payload[0xB] >> 1) * ratio);
        }
        *(int *)(particle + 4) = (alpha << 24) | (*(int *)(particle + 4) & 0xFFFFFF);
        vcopy_L00_0033EE38(velocity, (float *)(payload + 0xC));
        FastVecAdd(particle + 0x10, particle + 0x10, velocity);
        if (*(float *)(particle + 0x10) < 2.0f || *(float *)(particle + 0x10) > 1021.0f ||
            *(float *)(particle + 0x14) < 2.0f || *(float *)(particle + 0x14) > 1021.0f ||
            *(float *)(particle + 0x18) < 2.0f || *(float *)(particle + 0x18) > 1021.0f ||
            FastDecTimer(particle + 0xA)) {
            part_kill(particle);
            return;
        }
    }
    if (*(float *)(particle + 0x1C) != 0.0f) {
        if (*(float *)(particle + 0x1C) == 2.0f)
            vec_transform_or_copy(particle + 0x10, particle + 0x10);
        *(float *)(particle + 0x1C) = 2.0f;
    }
}
