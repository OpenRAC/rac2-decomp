#include "common.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"


extern float IntToFloat(int);
extern int FloatToInt(float);
extern int FastTweenColor(float, int, int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Drifting particle that tweens its colour and size over its life, then fades out in a
   short final phase. */
void part_update_drift_pal_2(Particle *self) {
    float a[4];
    float b[4];
    char *p = self->data;
    float t, f20, f21, f22;
    int color;

    b[0] = *(float *)(self->data);
    b[1] = *(float *)(p + 4);
    b[2] = *(float *)(p + 8);
    b[3] = 0;
    vec_transform_or_copy(self->position, self->position);
    t = IntToFloat(self->timer) / IntToFloat(*(unsigned char *)(p + 0x11));
    f22 = 1.0f - t;
    if (*(unsigned char *)(p + 0x13) == 0) {
        color = FastTweenColor(f22, 0x103080, *(int *)(p + 0xC));
        self->color = color | (*(unsigned char *)(p + 0x12) << 24);
        self->size = *(float *)(p + 0x14) + (*(float *)(p + 0x18) - *(float *)(p + 0x14)) * f22;
        FastVecScale(a, b, *(float *)(p + 0x1C) * math_ease_out_quad(f22));
    } else {
        f21 = IntToFloat(*(unsigned char *)(p + 0x12));
        f20 = IntToFloat(*(unsigned char *)(p + 0x12));
        f20 = f20 * math_square(f22);
        self->color = *(int *)(p + 0xC) | (FloatToInt(f21 - f20) << 24);
        FastVecScale(a, b, *(float *)(p + 0x1C));
    }
    FastVecAdd(self->position, a, self->position);
    self->spin = self->spin + *(unsigned char *)(p + 0x10);
    if (FastDecTimer((u8 *)self + 0xA) != 0) {
        if (*(unsigned char *)(p + 0x13) == 0) {
            *(unsigned char *)(p + 0x13) = 1;
            *(unsigned char *)(p + 0x11) = 0x11;
            self->timer = 0x11;
        } else {
            part_kill(self);
        }
    }
}
