#include "names.h"
/* KEPT: built with -g (config/cflags.txt), for the nop that its line label puts before the divide. */
#include "structs/particle.h"
#include "structs/moby.h"

typedef unsigned int Quad __attribute__((mode(TI)));

/* KEPT: vector_math.h is not used, as the scale comes first here; it goes to a register of its own. */
extern void FastVecScale(float scale, void *out, void *vector);
extern void FastVecSub(void *out, void *a, void *b);
extern void FastVecAdd(void *out, void *a, void *b);
extern void vec_scale_to_length(void *out, void *vector, float length);
extern float math_random_signed_float_range(float low, float high);
extern float math_random_float_range(float low, float high);
extern int math_random_int_range(int low, int high);
extern int func_1163B0(void); /* rand */
extern float IntToFloat(int value);
extern int FloatToInt(float value);

/* The own data of the shot, as far as it is read here. */
typedef struct {
    u8 unk_00[0x18];
    /* 0x18 */ f32 trail_length; /* also its speed (assumed) */
} ShotVars;

typedef struct {
    u8 unk_00[0x5C];
    /* 0x5C */ u8 *trail_pictures;
} EffectDefinitions;

#define ALPHA_LIGHT 64
#define ALPHA_DARK 32

extern char g_hero_state_block[]; /* a vector that points up (assumed) */
extern EffectDefinitions g_part_tex_l00_by_type;
extern Particle *part_spawn_cloud(void *position, void *velocity, int life, int alpha, int rgb, int spin_speed,
                                  float size, float size_step, float velocity_scale, float up_speed, float carry);

/* Leaves a line of light and dark clouds that sink, from the last position of a shot towards the one it has now. The
   line is as long as its pvars say, with ten clouds to a unit. */
void part_emit_shot_trail(Moby *moby, void *previous_position)
{
    float start_position[4], velocity[4], position[4], step[4];
    float trail_length, size_step, spacing;
    float *start = start_position;
    float *place;
    float *velocity_in;
    int clouds_left, spin_speed, life, alpha, color;
    Particle *particle;

    *(Quad *)start = *(Quad *)previous_position;
    trail_length = ((ShotVars *)moby->pvars)->trail_length;
    clouds_left = FloatToInt(trail_length * 10.0f);
    place = position;
    qcopy(place, start);
    FastVecSub(step, moby->position, start_position);
    spacing = IntToFloat(clouds_left);
    spacing = trail_length / spacing;
    vec_scale_to_length(step, step, spacing);
    if (clouds_left > 0) {
        do {
            spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
            FastVecScale(-(math_random_float_range(0.2f, 1.0f) * (1.0f / 60.0f)), velocity, g_hero_state_block);
            life = math_random_int_range(30, 45);
            size_step = math_random_float_range(200.0f, 1000.0f);
            if (func_1163B0() & 2) {
                alpha = ALPHA_DARK;
                color = 0x404040;
                size_step += size_step;
            } else {
                alpha = ALPHA_LIGHT;
                color = 0x7F7F7F;
            }
            velocity_in = velocity;
            particle = part_spawn_cloud(place, velocity_in, life, alpha, color, spin_speed, PARTICLE_SIZE_ONE * 0.1f,
                                        size_step, 1.0f, 0, 0);
            FastVecAdd(place, place, step);
            if (particle) {
                particle->texture = g_part_tex_l00_by_type.trail_pictures[0];
                particle->blend = alpha == ALPHA_LIGHT ? PARTICLE_ADDS : PARTICLE_BLENDS;
            }
            clouds_left--;
        } while (clouds_left);
    }
}
