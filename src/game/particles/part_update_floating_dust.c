#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "structs/particles/floating_dust.h"
#include "vector_math.h"
#include "game/math.h"

extern int g_level_frame_count __attribute__((sda));
extern CameraSystem g_camera;

/* Updates a floating speck of dust: it slows down, sinks and sways, a hero who moves close by pushes it away, and it
   fades out at the end of its life. */
void part_update_floating_dust(Particle *particle)
{
    FloatingDust *dust;
    float *position = particle->position;
    char *hero_position;
    Hero *hero;
    float push[4];
    float push_origin[4];
    float amount;
    float fade_time;

    dust = (FloatingDust *)particle->data;
    vec_transform_or_copy(position, position);
    FastVecScale(dust->velocity, dust->velocity, 0.9f);
    dust->velocity[2] -= dust->gravity;
    FastVecAdd(position, position, dust->velocity);

    hero_position = &g_hero.motion;
    if (fast_vec_dist(position, hero_position) < 1.05f) {
        hero = (Hero *)(hero_position - 0x80);
        if (hero->motion.full_speed != 0) {
            qcopy(push_origin, hero_position);
            FastVecSub(push, position, push_origin);
            amount = math_random_float_range(0.1f, 2.0f);
            vec_scale_to_length(push, push, hero->motion.full_speed * 0.2f + amount * PER_SEC(1) * 0.15f);
            particle->spin += (int)(dust->spin_speed * hero->motion.full_speed * 0.5f);
            FastVecAdd(position, position, push);
        }
    }

    if (g_level_frame_count % 10 == 0) {
        dust->sway_angle = FastAddRotations(dust->sway_angle, 1.0f);
        amount = FastSin(dust->sway_angle);
        vec_scale_to_length(push, &g_camera, amount * 0.0075f);
        FastVecAdd(dust->velocity, dust->velocity, push);
    }

    /* Dust with a long fade is darker and more solid. */
    if (dust->fade_time >= 160) {
        if (particle->timer < dust->fade_time) {
            amount = IntToFloat(particle->timer);
            fade_time = IntToFloat(dust->fade_time);
            amount /= fade_time;
            particle->color = (FloatToInt(amount * 128.0f) << 24) | 0x353535;
        } else {
            particle->color = 0x9F353535;
        }
    } else {
        if (particle->timer < dust->fade_time) {
            amount = IntToFloat(particle->timer);
            fade_time = IntToFloat(dust->fade_time);
            amount /= fade_time;
            particle->color = (FloatToInt(amount * 64.0f) << 24) | 0x909090;
        } else {
            particle->color = 0x40909090;
        }
    }
    particle->spin += dust->spin_speed;
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}
