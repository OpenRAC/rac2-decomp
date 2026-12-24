#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    f32 burst_speed;
    s32 color; /* it goes from this one to end_color */
    s32 end_color;
    u8 style; /* only passed on to its sparks */
    u8 flags; /* FIREWORK_* */
    u8 generation; /* one more than the shell it came from; from 2 on it does not split */
    u8 life; /* what the timer started with */
    f32 size;
} Firework;

/* Firework.flags. */
#define FIREWORK_FADES 1 /* the last part of its life */
#define FIREWORK_WHITE_FIRST 2 /* starts nearly white and slows down faster */
#define FIREWORK_RISES 4 /* after FIREWORK_WHITE_FIRST; it does not split */
#define FIREWORK_FADES_LONG 8

#define BLEND_SPARKLE 0x48 /* goes to clear at once and then is gone; the others fade */

extern float square_root(float value);
extern int vec_fast_helper_a(void *vector);
extern char *part_spawn_firework_spark(void *position, void *velocity, int color, int end_color, int life, int style,
                                       int generation, float size, int flags, float burst_speed);
extern char g_camera_eye_state[];
extern float g_frame_time_scale MACRO_ADDR;

/* Updates a firework shell. It rises, splits into sparks near the end of its life, then flares and fades out. */
void part_update_firework(Particle *particle)
{
    Firework *firework = (Firework *)particle->data;
    s16 *timer;

    particle->spin++;
    /* KEPT: `!(flags & FIREWORK_FADES)` compiles to another branch. */
    if ((firework->flags ^ FIREWORK_FADES) & FIREWORK_FADES) {
        u8 *style;

        FastVecAdd(particle->position, particle->position, firework->velocity);
        if (firework->flags & FIREWORK_RISES) {
            firework->velocity[2] += 0.0027222224f;
        }
        FastVecScale(firework->velocity, firework->velocity, (firework->flags & FIREWORK_WHITE_FIRST) ? 0.6f : 0.8f);
        style = &firework->style;
        timer = &particle->timer;
        if ((particle->timer == FloatToInt(firework->life * 0.85f)) && (firework->generation < 2)) {
            if (!(firework->flags & FIREWORK_RISES)) {
                int i;
                int life;
                int spark_style;
                float speed_factor;

                i = 4;
                do {
                    --i;
                    life = FloatToInt(firework->life * math_random_float_range(0.9f, 1.1f));
                    spark_style = firework->style;
                    speed_factor = math_random_float_range(0.85f, 1.0f);
                    part_spawn_firework_spark(particle->position, firework->velocity, firework->color,
                                              firework->end_color, life, spark_style, firework->generation + 1,
                                              firework->size, firework->flags, firework->burst_speed * speed_factor);
                } while (i >= 0);
            }
        }
        if (!(firework->flags & FIREWORK_RISES)) {
            float size, duration, linear, quadratic, root, first, second, distance;
            float size_8, size_3, product;

            /* Its size follows a curve over its life: the larger root of a quadratic equation. */
            size = firework->size;
            duration = IntToFloat(firework->life);
            size_8 = size * 8.0f;
            size_3 = size * 3.0f;
            linear = (duration * 8.0f - duration * size_3) / (size * size_8 + size_8);
            quadratic = duration * 3.0f;
            /* KEPT: on two lines, the line label that -g adds between them puts a nop before the divide. */
            quadratic += linear * size_8; quadratic /= size * -8.0f;
            duration -= IntToFloat(particle->timer);
            duration *= 4.0f;
            product = quadratic * duration;
            root = square_root(linear * linear - product);
            first = (-linear + root) / (quadratic + quadratic);
            second = (-linear - root) / (quadratic + quadratic);
            particle->size = first > second ? first : second;
            /* Near the camera it is smaller. */
            distance = fast_vec_dist(particle->position, g_camera_eye_state);
            if (distance < 10.0f) {
                particle->size *= distance * 0.075f + 0.25f;
            }
        }
        if (firework->flags & FIREWORK_WHITE_FIRST) {
            particle->color = FastTweenColor(firework->color, 0x0FFFFFFF, (float)particle->timer / firework->life);
        } else {
            particle->color = FastTweenColor(firework->end_color, firework->color,
                                             (float)particle->timer / firework->life);
        }
        vec_fast_helper_a(style);
        if (FastDecTimer(timer)) {
            u32 flags = firework->flags;

            if (flags & FIREWORK_WHITE_FIRST) {
                float speed_factor;

                firework->life = (particle->timer = firework->life * 3);
                firework->flags = (firework->flags & (0xFF ^ FIREWORK_WHITE_FIRST)) | FIREWORK_RISES;
                speed_factor = math_random_float_range(1.6f, 2.0f);
                vec_scale_to_length(firework->velocity, firework->velocity, firework->burst_speed * speed_factor);
            } else {
                int life;

                firework->color = firework->end_color;
                firework->end_color = (particle->blend == BLEND_SPARKLE) ? 0 : 0x0F2F3F3F;
                flags |= FIREWORK_FADES;
                firework->flags = flags;
                life = math_random_int_range(firework->life * 2, firework->life * 3);
                if (firework->flags & FIREWORK_FADES_LONG) {
                    life *= 5;
                }
                firework->life = life;
                particle->timer = (u8)life;
            }
        }
    } else {
        int fade_frames;
        int change_frames;

        fade_frames = FloatToInt(firework->life * 0.75f) + 1;
        change_frames = FloatToInt(firework->life * 0.25f) + 1;
        firework->velocity[2] += 0.00083333335f;
        FastVecAdd(particle->position, particle->position, firework->velocity);
        FastVecScale(firework->velocity, firework->velocity, 0.98f);
        if (fade_frames < particle->timer) {
            particle->color = FastTweenColor(firework->end_color, firework->color,
                                             (float)(particle->timer - fade_frames) / change_frames);
        } else if (particle->blend == BLEND_SPARKLE) {
            particle->timer = 0;
        } else {
            particle->color = (particle->color & PARTICLE_RGB) | ((particle->timer * 15 / fade_frames) << 24);
        }
        timer = &particle->timer;
        /* When the game runs slowly the timer goes twice as fast. */
        if (g_frame_time_scale > 1.0f) {
            FastDecTimer(timer);
        }
        if (FastDecTimer(timer)) {
            part_kill(particle);
        }
    }
}
