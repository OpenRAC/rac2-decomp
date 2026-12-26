#include "include_asm.h"



#include "common.h"
#include "pvars/space_explosion.h"
#include "structs/moby.h"
extern float math_random_float_range(float a, float b);
extern float g_emitter_vertex_offsets[][4][137][4];
extern float g_emitter_vertex_speeds[][4][137];
extern float g_emitter_group_positions[][4][4];
extern int g_emitter_group_timers[][4], g_emitter_group_alphas[][4], g_emitter_group_fade_rates[][4];
extern float g_glow_effect_scales[] __attribute__((sda)), g_glow_effect_sizes[] __attribute__((sda));
extern float g_glow_effect_angles_a[] __attribute__((sda)), g_glow_effect_angles_b[] __attribute__((sda));
extern int g_glow_effect_alphas[] __attribute__((sda)), g_glow_effect_timers[] __attribute__((sda));
extern int g_glow_effect_blends[] __attribute__((sda));
extern int func_001163B0(void);
extern void vec_clear_128(void *);

/* Clears the four emitters' 137 vectors of the object's slot, gives each a random speed, and
   starts the emitters around the object's position with random fades and lifetimes. */
void part_reset_emitter_slot_effect_pal(Moby *obj)
{
    SpaceExplosionVars *state = obj->pvars;
    char *position = obj->position;
    int i, j;
    float *emitter_pos;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 137; j++) {
            float speed = math_random_float_range(0.5f, 4.0f);

            vec_clear_128(g_emitter_vertex_offsets[state->unk_00][i][j]);
            g_emitter_vertex_speeds[state->unk_00][i][j] = speed;
        }
        /* This slot and the actor position do not contain the private index. */
        qcopy_nc(g_emitter_group_positions[state->unk_00][i], position);
        g_emitter_group_timers[state->unk_00][i] = 5;
        g_emitter_group_alphas[state->unk_00][i] = func_001163B0() % 128 + 128;
        g_emitter_group_fade_rates[state->unk_00][i] = func_001163B0() % 2 + 6;
        {
            float jitter = math_random_float_range(0.0f, 0.5f) + -0.25f;
            int offset = i * 16 + state->unk_00 * 64;

            emitter_pos = (float *)((char *)g_emitter_group_positions + offset);
            emitter_pos[0] += jitter;
        }
        {
            float jitter = math_random_float_range(0.0f, 0.5f) + -0.25f;
            int offset = i * 16 + state->unk_00 * 64;

            emitter_pos = (float *)((char *)g_emitter_group_positions + offset);
            emitter_pos[1] += jitter;
        }
        {
            float jitter = math_random_float_range(0.0f, 0.5f) + -0.25f;
            int offset = i * 16 + state->unk_00 * 64;

            emitter_pos = (float *)((char *)g_emitter_group_positions + offset);
            emitter_pos[2] += jitter;
        }
    }
    g_glow_effect_scales[state->unk_00] = 0.01f;
    g_glow_effect_alphas[state->unk_00] = 128;
    g_glow_effect_sizes[state->unk_00] = 0.1f;
    g_glow_effect_timers[state->unk_00] = 5;
    g_glow_effect_blends[state->unk_00] = 128;
    g_glow_effect_angles_a[state->unk_00] = 0.0f;
    g_glow_effect_angles_b[state->unk_00] = 0.0f;
}

