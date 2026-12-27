#include "common.h"
#include "units.h"
#include "pvars/paired_spark_emitter.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "structs/particle.h"

typedef struct {
    int color;
    int mode;
    char gap[2];
    unsigned char alpha, brightness;
} ExhaustTail;

/* The integer and FP argument banks retain their independent EE ABI order. */
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);
extern float g_exhaust_angle_a __attribute__((sda));
extern float g_exhaust_angle_b __attribute__((sda));
extern float g_exhaust_rate_a __attribute__((sda));
extern float g_exhaust_rate_b __attribute__((sda));
extern float g_exhaust_angle_degrees __attribute__((sda));

/* Spawns glowing exhaust particles behind the object while it is active. */
void UpdatePairedSparkEmitter(Moby *obj) {
    struct {
        Vec4 velocity, forward, position, up, side;
    } frame;
    PairedSparkEmitterVars *ctx = obj->pvars;
    Particle *first;
    Particle *second;
    Particle *child;
    if ((unsigned char)obj->state == 0) {
        ctx->timer = math_random_int_below(40);
        obj->state = 1;
        obj->update_dist = 100;
        ctx->unk_18 = 0;
        ctx->base_height = obj->position[2];
    }
    if ((unsigned char)obj->state == 1) {
        if (fast_dec_word_timer(&ctx->timer)) obj->state = 2;
        {
            int angle;
            vec_scale_to_length(&frame.velocity, obj->rot_rows, -0.15f);
            angle = math_random_int_below(16);
            if (math_random_int_below(2)) angle = -angle;
            qcopy(&frame.position, obj->position);
            vec_scale_to_length(&frame.forward, obj->rot_rows, -2.3f);
            FastVecAdd(&frame.position, &frame.position, &frame.forward);
            vec_scale_to_length(&frame.up, obj->rot_rows[2], 0.75f);
            FastVecAdd(&frame.position, &frame.position, &frame.up);
            vec_scale_to_length(&frame.side, obj->rot_rows[1], 0.25f);
            FastVecAdd(&frame.position, &frame.side, &frame.position);
            first = SpawnSpinningSparkParticle(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (first) {
                ExhaustTail *tail = (ExhaustTail *)first->data;
                first->timer = 20;
                first->draw_range = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            second = SpawnSpinningSparkParticle(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (second) {
                ExhaustTail *tail = (ExhaustTail *)second->data;
                /* Retail updates the first particle's header again here. */
                first->timer = 20;
                first->draw_range = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            child = SpawnSpinningSparkParticle(&frame.position, 0.05f, 1.0f, 0.97f,
                16, &frame.velocity, 60000.0f, 0xDFFFFFFF, 0);
            if (child) {
                int brightness;
                ExhaustTail *tail = (ExhaustTail *)child->data;
                brightness = FloatToInt(4.0f);
                child->timer = 20;
                child->draw_range = brightness + 112;
                child->spin = math_random_int_below(255);
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            angle = math_random_int_below(16);
            if (math_random_int_below(2)) angle = -angle;
            vec_scale_to_length(&frame.side, obj->rot_rows[1], -0.5f);
            FastVecAdd(&frame.position, &frame.side, &frame.position);
            first = SpawnSpinningSparkParticle(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (first) {
                ExhaustTail *tail = (ExhaustTail *)first->data;
                first->timer = 20;
                first->draw_range = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            second = SpawnSpinningSparkParticle(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (second) {
                ExhaustTail *tail = (ExhaustTail *)second->data;
                /* Retail updates the first particle's header again here. */
                first->timer = 20;
                first->draw_range = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            child = SpawnSpinningSparkParticle(&frame.position, 0.05f, 1.0f, 0.97f,
                16, &frame.velocity, 60000.0f, 0xDFFFFFFF, 0);
            if (child) {
                int brightness;
                ExhaustTail *tail = (ExhaustTail *)child->data;
                brightness = FloatToInt(4.0f);
                child->timer = 20;
                child->draw_range = brightness + 112;
                child->spin = math_random_int_below(255);
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
        }
    }
    if ((unsigned char)obj->state == 2) {
        moby_bob(obj, &ctx->bob_phase, ctx, g_exhaust_angle_a,
            g_exhaust_angle_b * DEG_PER_SEC(1), ctx->base_height);
        moby_wobble(obj, &ctx->wobble_phase, &ctx->wobble_turn,
            g_exhaust_angle_degrees * DEG(1), g_exhaust_rate_a * DEG_PER_SEC(1),
            g_exhaust_rate_b * DEG_PER_SEC(1));
        {
            int angle;
            vec_scale_to_length(&frame.velocity, obj->rot_rows, -0.15f);
            angle = math_random_int_below(16);
            if (math_random_int_below(2)) angle = -angle;
            qcopy(&frame.position, obj->position);
            vec_scale_to_length(&frame.forward, obj->rot_rows, -2.3f);
            FastVecAdd(&frame.position, &frame.position, &frame.forward);
            vec_scale_to_length(&frame.up, obj->rot_rows[2], 0.75f);
            FastVecAdd(&frame.position, &frame.position, &frame.up);
            vec_scale_to_length(&frame.side, obj->rot_rows[1], 0.25f);
            FastVecAdd(&frame.position, &frame.side, &frame.position);
            first = SpawnSpinningSparkParticle(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (first) {
                ExhaustTail *tail = (ExhaustTail *)first->data;
                first->timer = 20;
                first->draw_range = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            second = SpawnSpinningSparkParticle(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (second) {
                ExhaustTail *tail = (ExhaustTail *)second->data;
                /* Retail updates the first particle's header again here. */
                first->timer = 20;
                first->draw_range = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            child = SpawnSpinningSparkParticle(&frame.position, 0.05f, 1.0f, 0.97f,
                16, &frame.velocity, 60000.0f, 0xDFFFFFFF, 0);
            if (child) {
                int brightness;
                ExhaustTail *tail = (ExhaustTail *)child->data;
                brightness = FloatToInt(4.0f);
                child->draw_range = brightness + 112;
                child->timer = 20;
                child->spin = math_random_int_below(255);
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            angle = math_random_int_below(16);
            if (math_random_int_below(2)) angle = -angle;
            vec_scale_to_length(&frame.side, obj->rot_rows[1], -0.5f);
            FastVecAdd(&frame.position, &frame.side, &frame.position);
            first = SpawnSpinningSparkParticle(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (first) {
                ExhaustTail *tail = (ExhaustTail *)first->data;
                first->timer = 20;
                first->draw_range = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            second = SpawnSpinningSparkParticle(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (second) {
                ExhaustTail *tail = (ExhaustTail *)second->data;
                /* Retail updates the first particle's header again here. */
                first->timer = 20;
                first->draw_range = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
            child = SpawnSpinningSparkParticle(&frame.position, 0.05f, 1.0f, 0.97f,
                16, &frame.velocity, 60000.0f, 0xDFFFFFFF, 0);
            if (child) {
                int brightness;
                ExhaustTail *tail = (ExhaustTail *)child->data;
                brightness = FloatToInt(4.0f);
                child->timer = 20;
                child->draw_range = brightness + 112;
                child->spin = math_random_int_below(255);
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)*(char *)&first->timer;
            }
        }
    }
}
