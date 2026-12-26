#include "common.h"
#include "structs/moby.h"

typedef int TI __attribute__((mode(TI)));
typedef union { TI q; float f[4]; } Vector;

extern void vec_random_direction(void *, float, float);
extern void FastVecAdd(void *, void *, void *);
extern float math_random_angle(void);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern char *cam_moby_create(char *, int, int, int, void *, void *, void *, unsigned char, float, float);
extern void glow_fade_update(char *);
extern void set_moby_color(char *, unsigned long, unsigned long, unsigned long);

/* Spawn count effects around origin, tinted by color (0xAABBGGRR). */
void SpawnTintedEffects(char *owner, void *origin, int count, int mode,
                       void *velocity_origin, int color, Vector *fixed_rotation,
                       float radius, float speed, float low_scale, float high_scale)
{
    Vector velocity, position, rotation, random_rotation;
    Moby *effect;
    char *payload;
    int kind, variant;
    int red, green, blue, alpha_or_tinted;
    u32 packed_tint;
    int i;
    float life;
    for (i = 0; i < count; i++) {
        vec_random_direction(&velocity, 0.0f, speed * 0.016666668f);
        FastVecAdd(&velocity, &velocity, velocity_origin);
        vec_random_direction(&position, 0.0f, radius);
        FastVecAdd(&position, &position, origin);
        random_rotation.q = 0;
        random_rotation.f[0] = math_random_angle();
        random_rotation.f[2] = math_random_angle();
        rotation.q = random_rotation.q;
        if (fixed_rotation != 0)
            qcopy(&rotation, fixed_rotation);
        kind = mode ? 2 : 1;
        variant = math_random_int_below(4);
        life = math_random_float_range(10.0f, 20.0f);
        effect = cam_moby_create(owner, kind, 0x43e /* moby class 1086 */, variant, &position, &rotation, &velocity,
                               0xff, 180.0f, life);
        if (effect != 0) {
            *(void (**)(char *))&effect->update = glow_fade_update;
            red = color & 0xff;
            alpha_or_tinted = (unsigned int)color >> 24;
            effect->scale = *(float *)(effect->pclass + 0x24)
                                        * math_random_float_range(low_scale, high_scale);
            blue = (color >> 16) & 0xff;
            green = (color >> 8) & 0xff;
            payload = effect->pvars;
            set_moby_color(effect, red, green, blue);
            ((unsigned char *)effect)[0x23] = alpha_or_tinted;
            /* The top byte of the packed color becomes 1 for a tinted color and 0 for a gray
               one. */
            if (red != green || red != blue)
                alpha_or_tinted = 1;
            else
                alpha_or_tinted = 0;
            packed_tint = alpha_or_tinted << 24;
            packed_tint |= blue << 16;
            packed_tint |= green << 8;
            packed_tint |= red;
            *(u32 *)(payload + 0x50) = packed_tint;
        }
    }
}
