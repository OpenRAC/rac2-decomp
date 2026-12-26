#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PairedSparkEmitterUpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ f32 base_height;
} PairedSparkEmitterUpdateVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct {
    int color;
    int mode;
    char gap[2];
    unsigned char alpha, brightness;
} ExhaustTail;
extern int math_random_int_below(int);
extern int fast_dec_word_timer(char *);
extern int FloatToInt(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern char *part_spawn_spinning_spark_pal(void *, float, float, float, int, void *, float, int, int);
extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);
extern void moby_scale_owner_words_by_angles(void *, void *, void *, float, float, float);
extern float g_exhaust_angle_a __attribute__((sda));
extern float g_exhaust_angle_b __attribute__((sda));
extern float g_exhaust_rate_a __attribute__((sda));
extern float g_exhaust_rate_b __attribute__((sda));
extern float g_exhaust_angle_degrees __attribute__((sda));

/* Spawns glowing exhaust particles behind the object while it is active (PAL: 5/6 start delay). */
void paired_spark_emitter_update_pal(Moby *moby) {
    struct {
        Vec velocity, forward, position, up, side;
    } frame;
    PairedSparkEmitterUpdateVars *vars = moby->pvars;
    char *glow_a, *glow_b, *glow_c;
    if ((unsigned char)moby->state == 0) {
        vars->timer = ((s32)(math_random_int_below(40)) * 5 + 2) / 6;
        moby->state = 1;
        moby->update_dist = 100;
        vars->unk_18 = 0;
        vars->base_height = moby->position[2];
    }
    if ((unsigned char)moby->state == 1) {
        if (fast_dec_word_timer(&vars->timer)) moby->state = 2;
        {
            int angle;
            vec_scale_to_length(&frame.velocity, moby->rot_rows, -0.15f);
            angle = math_random_int_below(16);
            if (math_random_int_below(2)) angle = -angle;
            qcopy(&frame.position, moby->position);
            vec_scale_to_length(&frame.forward, moby->rot_rows, -2.3f);
            FastVecAdd(&frame.position, &frame.position, &frame.forward);
            vec_scale_to_length(&frame.up, moby->rot_rows[2], 0.75f);
            FastVecAdd(&frame.position, &frame.position, &frame.up);
            vec_scale_to_length(&frame.side, moby->rot_rows[1], 0.25f);
            FastVecAdd(&frame.position, &frame.side, &frame.position);
            glow_a = part_spawn_spinning_spark_pal(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (glow_a) {
                ExhaustTail *tail = (ExhaustTail *)(glow_a + 0x20);
                *(short *)(glow_a + 10) = 17;
                glow_a[9] = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            glow_b = part_spawn_spinning_spark_pal(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (glow_b) {
                ExhaustTail *tail = (ExhaustTail *)(glow_b + 0x20);
                /* Retail updates the glow_a particle's header again here. */
                *(short *)(glow_a + 10) = 17;
                glow_a[9] = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            glow_c = part_spawn_spinning_spark_pal(&frame.position, 0.05f, 1.0f, 0.97f,
                16, &frame.velocity, 60000.0f, 0xDFFFFFFF, 0);
            if (glow_c) {
                int brightness;
                ExhaustTail *tail = (ExhaustTail *)(glow_c + 0x20);
                brightness = FloatToInt(4.0f);
                *(short *)(glow_c + 10) = 17;
                glow_c[9] = brightness + 112;
                glow_c[8] = math_random_int_below(255);
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            angle = math_random_int_below(16);
            if (math_random_int_below(2)) angle = -angle;
            vec_scale_to_length(&frame.side, moby->rot_rows[1], -0.5f);
            FastVecAdd(&frame.position, &frame.side, &frame.position);
            glow_a = part_spawn_spinning_spark_pal(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (glow_a) {
                ExhaustTail *tail = (ExhaustTail *)(glow_a + 0x20);
                *(short *)(glow_a + 10) = 17;
                glow_a[9] = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            glow_b = part_spawn_spinning_spark_pal(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (glow_b) {
                ExhaustTail *tail = (ExhaustTail *)(glow_b + 0x20);
                /* Retail updates the glow_a particle's header again here. */
                *(short *)(glow_a + 10) = 17;
                glow_a[9] = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            glow_c = part_spawn_spinning_spark_pal(&frame.position, 0.05f, 1.0f, 0.97f,
                16, &frame.velocity, 60000.0f, 0xDFFFFFFF, 0);
            if (glow_c) {
                int brightness;
                ExhaustTail *tail = (ExhaustTail *)(glow_c + 0x20);
                brightness = FloatToInt(4.0f);
                *(short *)(glow_c + 10) = 17;
                glow_c[9] = brightness + 112;
                glow_c[8] = math_random_int_below(255);
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
        }
    }
    if ((unsigned char)moby->state == 2) {
        math_update_wrapped_angle_offset(moby, (char *)vars + 0xC, vars, g_exhaust_angle_a,
            g_exhaust_angle_b * 0.0003490659f, vars->base_height);
        moby_scale_owner_words_by_angles(moby, (char *)vars + 4, (char *)vars + 8,
            g_exhaust_angle_degrees * 0.017453294f, g_exhaust_rate_a * 0.0003490659f,
            g_exhaust_rate_b * 0.0003490659f);
        {
            int angle;
            vec_scale_to_length(&frame.velocity, moby->rot_rows, -0.15f);
            angle = math_random_int_below(16);
            if (math_random_int_below(2)) angle = -angle;
            qcopy(&frame.position, moby->position);
            vec_scale_to_length(&frame.forward, moby->rot_rows, -2.3f);
            FastVecAdd(&frame.position, &frame.position, &frame.forward);
            vec_scale_to_length(&frame.up, moby->rot_rows[2], 0.75f);
            FastVecAdd(&frame.position, &frame.position, &frame.up);
            vec_scale_to_length(&frame.side, moby->rot_rows[1], 0.25f);
            FastVecAdd(&frame.position, &frame.side, &frame.position);
            glow_a = part_spawn_spinning_spark_pal(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (glow_a) {
                ExhaustTail *tail = (ExhaustTail *)(glow_a + 0x20);
                *(short *)(glow_a + 10) = 17;
                glow_a[9] = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            glow_b = part_spawn_spinning_spark_pal(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (glow_b) {
                ExhaustTail *tail = (ExhaustTail *)(glow_b + 0x20);
                /* Retail updates the glow_a particle's header again here. */
                *(short *)(glow_a + 10) = 17;
                glow_a[9] = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            glow_c = part_spawn_spinning_spark_pal(&frame.position, 0.05f, 1.0f, 0.97f,
                16, &frame.velocity, 60000.0f, 0xDFFFFFFF, 0);
            if (glow_c) {
                int brightness;
                ExhaustTail *tail = (ExhaustTail *)(glow_c + 0x20);
                brightness = FloatToInt(4.0f);
                glow_c[9] = brightness + 112;
                *(short *)(glow_c + 10) = 17;
                glow_c[8] = math_random_int_below(255);
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            angle = math_random_int_below(16);
            if (math_random_int_below(2)) angle = -angle;
            vec_scale_to_length(&frame.side, moby->rot_rows[1], -0.5f);
            FastVecAdd(&frame.position, &frame.side, &frame.position);
            glow_a = part_spawn_spinning_spark_pal(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (glow_a) {
                ExhaustTail *tail = (ExhaustTail *)(glow_a + 0x20);
                *(short *)(glow_a + 10) = 17;
                glow_a[9] = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            glow_b = part_spawn_spinning_spark_pal(&frame.position, 0.1f, 1.0f, 0.9f,
                angle, &frame.velocity, 100000.0f, 0xDF204080, 0);
            if (glow_b) {
                ExhaustTail *tail = (ExhaustTail *)(glow_b + 0x20);
                /* Retail updates the glow_a particle's header again here. */
                *(short *)(glow_a + 10) = 17;
                glow_a[9] = FloatToInt(4.0f) + 112;
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
            glow_c = part_spawn_spinning_spark_pal(&frame.position, 0.05f, 1.0f, 0.97f,
                16, &frame.velocity, 60000.0f, 0xDFFFFFFF, 0);
            if (glow_c) {
                int brightness;
                ExhaustTail *tail = (ExhaustTail *)(glow_c + 0x20);
                brightness = FloatToInt(4.0f);
                *(short *)(glow_c + 10) = 17;
                glow_c[9] = brightness + 112;
                glow_c[8] = math_random_int_below(255);
                tail->mode = 2;
                tail->alpha = 0xDF;
                tail->brightness = (unsigned char)glow_a[10];
            }
        }
    }
}
