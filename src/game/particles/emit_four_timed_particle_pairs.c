#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* The part of the moby's own data that this file uses. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x57];
    /* 0x57 */ u8 uses_second_colors;
    /* 0x58 */ s16 timers[4]; /* frames left for each pair */
    /* 0x60 */ f32 angles[4]; /* 0 to 255 */
} PairVars;

#define PAIR_TEXTURE 62

extern Particle *part_spawn_fading(float *position, int color, int spin, int color_index, int unk_flag, int timer,
                                   int mode, float size);
extern float g_camera_eye_state[];
extern int g_nanotech_duration __attribute__((sda)); /* what the timers start with */
extern unsigned int g_spark_color_a_from __attribute__((sda));
extern unsigned int g_spark_color_a_to __attribute__((sda));
extern unsigned int g_spark_color_b_from __attribute__((sda));
extern unsigned int g_spark_color_b_to __attribute__((sda));
extern int g_spark_param_a __attribute__((sda));
extern int g_spark_param_b __attribute__((sda));
extern float g_spark_spin_table[4] __attribute__((sda)); /* added to the angle each frame */
extern float g_spark_size_table[4] __attribute__((sda));
extern float g_spark_height_table[4] __attribute__((sda));
extern unsigned char *g_particle_texture_table[];

/* KEPT: each entry is reached by its byte offset from a base pointer made anew at every access. An index, or one shared
   pointer, changes the bytes. */
static __inline__ float *PairAngle(PairVars *vars, int offset)
{
    float *angles = vars->angles;

    return (float *)((char *)angles + offset);
}

static __inline__ short *PairTimer(PairVars *vars, int offset)
{
    short *timers = vars->timers;

    return (short *)((char *)timers + offset);
}

#define ANGLE(offset) (*PairAngle(vars, (offset)))
#define TIMER(offset) (*PairTimer(vars, (offset)))
#define ENTRY(table, offset) (*(float *)((offset) + (char *)(table)))

/* Spawns four pairs of particles, a coloured and a white one, in a row behind the moby as seen from the camera, while
   their timers run. Each pair spins, grows and fades with its timer. Returns 1 while a timer is above 48. */
int EmitFourTimedParticlePairs(Moby *moby)
{
    float position[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    int count;
    int active = 0;
    PairVars *vars = moby->pvars;
    short *timer = vars->timers;
    int float_offset = 0;
    int timer_offset = 0;
    float base_z;
    float time_spent;
    float mix;
    float duration;
    int full_alpha;
    int color;
    int alpha;
    Particle *particle;

    FastVecSub(position, g_camera_eye_state, moby->position);
    vec_scale_to_length(position, position, -0.3f);
    vec_scale_to_length(step, position, 0.1f);
    count = 3;
    FastVecAdd(position, position, moby->position);
    base_z = position[2];
    do {
        if (FastDecTimer(timer) == 0) {
            if (TIMER(timer_offset) >= 49) {
                active = 1;
            }
            ANGLE(float_offset) += ENTRY(g_spark_spin_table, float_offset);
            if (ANGLE(float_offset) >= 255.0f) {
                ANGLE(float_offset) -= 255.0f;
            } else if (ANGLE(float_offset) <= 0.0f) {
                ANGLE(float_offset) += 255.0f;
            }

            mix = math_fabs(0.5f - IntToFloat(255 - TIMER(timer_offset)) * 0.003921569f /* 1/255 */);
            if (vars->uses_second_colors) {
                color = FastTweenColor(g_spark_color_b_from, g_spark_color_b_to, mix);
            } else {
                color = FastTweenColor(g_spark_color_a_from, g_spark_color_a_to, mix);
            }
            full_alpha = color >> 24;
            duration = IntToFloat(g_nanotech_duration);
            time_spent = 1.0f - (float)TIMER(timer_offset) / duration;
            alpha = FloatToInt(IntToFloat(full_alpha) * (1.0f - time_spent)) << 24;
            color = alpha | (color & PARTICLE_RGB);

            position[2] = base_z + ENTRY(g_spark_height_table, float_offset);
            particle = part_spawn_fading(position, color, FloatToInt(ANGLE(float_offset)) & 255, g_spark_param_b, 0,
                                         2, 1, ENTRY(g_spark_size_table, float_offset) * time_spent);
            if (particle != 0) {
                particle->texture = g_particle_texture_table[PAIR_TEXTURE][0];
            }
            particle = part_spawn_fading(position, alpha | 0xFFFFFF, FloatToInt(ANGLE(float_offset)) & 255,
                                         g_spark_param_b, g_spark_param_a, 2, 1,
                                         ENTRY(g_spark_size_table, float_offset) * 0.7f * time_spent);
            if (particle != 0) {
                particle->texture = g_particle_texture_table[PAIR_TEXTURE][0];
            }
            FastVecAdd(position, position, step);
        }
        float_offset += sizeof(float);
        timer_offset += sizeof(short);
        timer++;
    } while (--count >= 0);
    return active;
}
