#include "structs/particle.h"
#include "structs/particles/flying.h"
#include "vector_math.h"

extern void vec_transform_or_copy(void *out, void *vector);
extern float math_ease_out_quad(float value);
extern float math_square(float value);

/* Updates a flying particle: it speeds up, changes size and goes from orange to its own colour, then fades out over 20
   more frames. */
void part_update_flying(Particle *particle)
{
    float step[4];
    float direction[4];
    Flying *data = (Flying *)particle->data;
    float life_left;
    float fade;
    float start_alpha;
    float progress;
    int color;

    direction[0] = data->direction[0];
    direction[1] = data->direction[1];
    direction[2] = data->direction[2];
    direction[3] = 0;
    vec_transform_or_copy(particle->position, particle->position);
    life_left = IntToFloat(particle->timer) / IntToFloat(data->duration);
    progress = 1.0f - life_left;
    if (data->is_fading == 0) {
        color = FastTweenColor(0x103080, data->color, progress);
        particle->color = color | (data->alpha << 24);
        particle->size = data->size_start + (data->size_end - data->size_start) * progress;
        FastVecScale(step, direction, data->speed * math_ease_out_quad(progress));
    } else {
        start_alpha = IntToFloat(data->alpha);
        fade = IntToFloat(data->alpha);
        fade = fade * math_square(progress);
        particle->color = data->color | (FloatToInt(start_alpha - fade) << 24);
        FastVecScale(step, direction, data->speed);
    }
    FastVecAdd(particle->position, step, particle->position);
    particle->spin += data->spin_speed;
    if (FastDecTimer(&particle->timer)) {
        if (data->is_fading == 0) {
            data->is_fading = 1;
            data->duration = 20;
            particle->timer = 20;
        } else {
            part_kill(particle);
        }
    }
}
