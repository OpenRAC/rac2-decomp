#include "common.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"


extern float IntToFloat(int);
extern int FloatToInt(float);
extern int FastTweenColor(float, int, int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} PartUpdateDriftPal2P;

/* Drifting particle that tweens its colour and size over its life, then fades out in a
   short final phase. */
void part_update_drift_pal_2(Particle *self) {
    float a[4];
    float b[4];
    PartUpdateDriftPal2P *p = self->data;
    float t, f20, f21, f22;
    int color;

    b[0] = *(float *)(self->data);
    b[1] = p->unk_04;
    b[2] = p->unk_08;
    b[3] = 0;
    vec_transform_or_copy(self->position, self->position);
    t = IntToFloat(self->timer) / IntToFloat(p->unk_11);
    f22 = 1.0f - t;
    if (p->unk_13 == 0) {
        color = FastTweenColor(f22, 0x103080, p->unk_0C);
        self->color = color | (p->unk_12 << 24);
        self->size = p->unk_14 + (p->unk_18 - p->unk_14) * f22;
        FastVecScale(a, b, p->unk_1C * math_ease_out_quad(f22));
    } else {
        f21 = IntToFloat(p->unk_12);
        f20 = IntToFloat(p->unk_12);
        f20 = f20 * math_square(f22);
        self->color = p->unk_0C | (FloatToInt(f21 - f20) << 24);
        FastVecScale(a, b, p->unk_1C);
    }
    FastVecAdd(self->position, a, self->position);
    self->spin = self->spin + p->unk_10;
    if (FastDecTimer((u8 *)self + 0xA) != 0) {
        if (p->unk_13 == 0) {
            p->unk_13 = 1;
            p->unk_11 = 0x11;
            self->timer = 0x11;
        } else {
            part_kill(self);
        }
    }
}
