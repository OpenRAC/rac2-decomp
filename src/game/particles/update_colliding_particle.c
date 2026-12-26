/* KEPT: built with -fno-gcse, because retail keeps the position in a second pointer for the collision call. */
#include "common.h"
#include "structs/hero.h"

typedef int TI128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} Vec4 __attribute__((aligned(16)));

/* The type's own data. */
typedef struct {
    Vec4 velocity; /* w is the gravity, 0 for the usual one */
    float r, g, b, alpha; /* 0 to 1; a negative r, g or b: red, not green, fades fastest */
} CollidingData;

/* Particle of structs/particle.h, with a position that can be copied whole. */
typedef struct {
    u8 unk_00[4];
    s32 color;
    u8 spin;
    u8 draw_range;
    s16 timer;
    f32 size;
    TI128 position;
    CollidingData data;
} CollidingParticle;

extern void vec_transform_or_copy(void *out, void *vector);
extern void FastVecAdd(Vec4 *out, Vec4 *a, Vec4 *b);
extern int CollLine(Vec4 *from, Vec4 *to, int flags, int skip, int hit);
extern void vec_clear_128(Vec4 *out);
/* The direction of gravity at a position (assumed). */
extern void gravity_get_up_direction(char *position, char *out, int mode);
extern void FastVecScale(Vec4 *out, Vec4 *vector, float scale);
extern int FastDecTimer(short *timer);
extern void part_kill(void *particle);
extern int gfx_pack_color_floats(float r, float g, float b, float alpha);
extern Vec4 g_coll_hit_position;
extern int g_ground_check_inhibit __attribute__((sda));

/* Updates a flash that falls, shrinks and changes colour. Where it hits something it stops and doubles its size. */
void UpdateCollidingParticle(CollidingParticle *particle)
{
    Vec4 next_position, pull;
    Vec4 *position, *collision_position, *pull_out;
    CollidingData *data;
    float r, g, b;
    int red_fades_first;

    if (!particle) {
        return;
    }
    data = &particle->data;
    r = data->r;
    red_fades_first = 0;
    g = data->g;
    b = data->b;
    if ((r < 0.0f) || (g < 0.0f) || (b < 0.0f)) {
        r = -r;
        red_fades_first = 1;
        g = -g;
        b = -b;
    }
    position = (Vec4 *)&particle->position;
    vec_transform_or_copy(position, position);
    particle->size += -100.0f;
    FastVecAdd(&next_position, position, &data->velocity);
    collision_position = position;
    if ((data->velocity.x != 0.0f) || (data->velocity.y != 0.0f) || (data->velocity.z != 0.0f)) {
        if (CollLine(collision_position, &next_position, 2, (int)g_hero.moby, 0)) {
            particle->position = *(TI128 *)&g_coll_hit_position;
            vec_clear_128(&data->velocity);
            particle->size += particle->size;
        } else {
            particle->position = *(TI128 *)&next_position;
            /* In this mode down is not along z but depends on the place. */
            if (g_ground_check_inhibit) {
                float gravity;

                pull_out = &pull;
                gravity_get_up_direction((char *)collision_position, (char *)pull_out, 0);
                gravity = data->velocity.w;
                /* Its own gravity is negative, as it is made for z. The direction here points down (assumed). */
                if (gravity != 0.0f) {
                    gravity = -gravity;
                } else {
                    gravity = 0.0063f;
                }
                FastVecScale(pull_out, pull_out, gravity);
                FastVecAdd(&data->velocity, &data->velocity, pull_out);
            } else {
                float gravity = data->velocity.w;

                if (gravity != 0.0f) {
                    data->velocity.z += gravity;
                } else {
                    data->velocity.z += -0.0063f;
                }
            }
        }
    }
    if ((data->alpha <= 0.0f) || FastDecTimer(&particle->timer) || (particle->size < 0.0f)
        || (next_position.x < 0.01f) || (next_position.y < 0.01f) || (next_position.z < 0.01f)) {
        part_kill(particle);
        return;
    }
    if (!red_fades_first) {
        r += -0.01f;
        if (r < 0.0f) {
            r = 0.0f;
        }
        g += -0.03001f;
        if (g < 0.0f) {
            g = 0.0f;
        }
    } else {
        g += -0.01f;
        if (g < 0.0f) {
            g = 0.0f;
        }
        r += -0.03001f;
        if (r < 0.0f) {
            r = 0.0f;
        }
    }
    b += -0.05f;
    if (b < 0.0f) {
        b = 0.0f;
    }
    if (data->alpha < 0.0f) {
        data->alpha = 0.0f;
    }
    particle->color = gfx_pack_color_floats(r, g, b, data->alpha);
    if (red_fades_first > 0) {
        data->r = -r;
        data->g = -g;
        data->b = -b;
    } else {
        data->r = r;
        data->g = g;
        data->b = b;
    }
    --particle->spin;
}
