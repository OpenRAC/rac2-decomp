#include "common.h"
#include "units.h"
#include "pvars/smolg_part_burst.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"

extern float g_burst_speed_scale_l17 __attribute__((sda)), g_burst_jitter_scale __attribute__((sda));
extern void *part_spawn_scaled_smoke(void *, void *, int, void *, int, int);
/* Updates the moby that sprays a burst of randomly scattered particles: it waits, sprays for a
   while, then stops its sound and starts over. */
void part_burst_update(Moby *obj)
{
    float matrix[16];
    Vec4 position, velocity, step, jitter, random;
    SmolgPartBurstVars *state = obj->pvars;
    switch (obj->state) {
    case 0:
        state->timer = state->third_delay;
        obj->update_dist = 255;
        obj->state = 1;
        obj->position[2] -= 3.0f;
        break;
    case 1:
        state->next_group = -1;
        if (fast_dec_word_timer(&state->timer)) {
            state->timer = state->first_delay;
            obj->state = 2;
        }
        break;
    case 2:
        random.q = 0;
        random.f[0] = math_random_float_range(-1.0f, 1.0f);
        random.f[1] = math_random_float_range(-1.0f, 1.0f);
        random.f[2] = math_random_float_range(-1.0f, 1.0f);
        jitter.q = random.q;
        qcopy(&position, obj->position);
        euler_to_matrix(matrix, obj->rot);
        vec_clear_128(&velocity);
        velocity.f[0] = state->speed * (g_burst_speed_scale_l17 * 3.0f) * PER_SEC(1);
        FastVecScale(&jitter, &jitter, velocity.f[0] * g_burst_jitter_scale);
        transform_vector(&velocity, &velocity, matrix);
        add_vectors(&random, &velocity, &jitter);
        if (state->timer >= 10 || math_random_int_below(10 - state->timer) == 0) {
            FastVecScale(&step, &velocity, 0.33f);
            part_spawn_scaled_smoke(&position, &velocity, 0x40, obj, 0x80, 0x1FF);
        }
        if (state->timer >= 10 || math_random_int_below(10 - state->timer) == 0) {
            FastVecAdd(&position, &position, &step);
            part_spawn_scaled_smoke(&position, &velocity, 0x40, obj, 0x80, 0x1FF);
        }
        if (fast_dec_word_timer(&state->timer)) {
            int index;
            state->timer = state->second_delay;
            obj->state = 1;
            index = state->next_group;
            if (index != -1) {
                VoicePoolRow *slot = VOICE_ROW(index);
                if ((char *)slot->voice.moby == obj && slot->voice.state)
                    snd_stop_voice(index);
            }
            state->next_group = -1;
        }
        break;
    }
}
