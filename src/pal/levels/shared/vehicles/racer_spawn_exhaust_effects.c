#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/audio.h"
/* racer_spawn_exhaust_effects_pal, the PAL copy of racer_spawn_exhaust_effects: the same C, where rename func_0033BB18 becomes math_random_float_range. */
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/hoverbike_racer.h"

extern const VecQuad g_exhaust_effect_offsets[3];
extern unsigned char g_exhaust_effect_params_a[], g_exhaust_effect_params_b[];
extern int g_exhaust_fade_timer __attribute__((sda));

/* Spawns the exhaust particles at the three exhaust points of the bike; the amount and speed grow
   with the engine strength and fade out when the bike idles (PAL). */
/* `object` is a late copy of the parameter and `moby` a copy of that copy: gcse's copy
   propagation follows one copy per pass, so its PRE pass hashes the addresses off
   `object`'s higher pseudo.  That puts the third vector's reaching register before
   those of moby + 0x10 and moby + 0xc0, the spill-slot order retail has; the next pass
   restores the parameter and leaves no copy in the output. */
void racer_spawn_exhaust_effects_pal(unsigned char *self)
{
    VecQuad offsets[3];
    float velocity[4];
    float point[4], first[4], second[4], third[4];
    HoverbikeRacerVars *vars;
    unsigned char *effect_params;
    float strength, scale, fade, spread;
    int i, handle;

    *(VecQuad *)velocity = 0;
    offsets[0] = g_exhaust_effect_offsets[0];
    offsets[1] = g_exhaust_effect_offsets[1];
    offsets[2] = g_exhaust_effect_offsets[2];
    {
        Moby *object = self;

        vars = object->pvars;
        if (object->command == 3 || object->command == 4) g_exhaust_fade_timer = 0;
        strength = vars->boost_speed * 8.333333f;
        if (strength > 1.0f) strength = 1.0f;
        else if (strength < 0.0f) strength = 0.0f;
        scale = vars->speed * 2.4999998f;
        if (scale > 1.0f) scale = 1.0f;
        else if (scale < 0.5f) scale = 0.5f;
        {
            Moby *m = object;

            for (i = 0; i < 3; i++) {
                if (i == 1) effect_params = g_exhaust_effect_params_b;
                else effect_params = g_exhaust_effect_params_a;
                matrix_mul_vec3(point, &offsets[i], m->rot_rows);
                FastVecAdd(point, point, m->position);
                point[3] = 0.0f;
                qcopy(first, point);
                qcopy(second, point);
                qcopy(third, point);
                spread = strength * 0.01f;
                spread += 0.005f;
                vec_add_random_offset(first, spread);
                vec_add_random_offset(second, spread);
                vec_add_random_offset(third, strength * 0.009f + 0.005f);
                if (strength > 0.0f || g_exhaust_fade_timer > 0 || vars->pad_boost_time > 0) {
                    if (strength == 0.0f && vars->pad_boost_time == 0) {
                        fade = (float)g_exhaust_fade_timer * PER_SEC(2);
                        g_exhaust_fade_timer--;
                    } else {
                        fade = 1.0f;
                        g_exhaust_fade_timer = 30;
                    }
                    spread = strength * 0.01f;
                    spread += 0.01f;
                    vec_add_random_offset(first, spread);
                    vec_add_random_offset(second, spread);
                    velocity[0] = (math_random_float_range(3.0f, 5.25f) + strength * 2.0f) * PAL_SPEED(PER_SEC(1));
                    velocity[0] = -velocity[0];
                    velocity[0] *= scale;
                    velocity[0] *= fade;
                    part_spawn_object_relative_particle(m, first, velocity, effect_params + 0x30, 1);
                    velocity[0] = (math_random_float_range(1.0f, 2.25f) + strength * 3.0f) * PAL_SPEED(PER_SEC(1));
                    velocity[0] = -velocity[0];
                    velocity[0] *= scale;
                    velocity[0] *= fade;
                    part_spawn_object_relative_particle(m, second, velocity, effect_params + 0x40, 1);
                    part_spawn_object_relative_particle(m, point, velocity, effect_params + 0x50, 1);
                } else {
                    handle = vars->boost_voice;
                    if (handle != -1) {
                        VoicePoolRow *record = VOICE_ROW(handle);
                        if ((unsigned char *)record->voice.moby == m && record->voice.state) snd_stop_voice(handle);
                    }
                    vars->boost_voice = -1;
                    velocity[0] = (math_random_float_range(1.5f, 2.5f) + strength * 1.5f) * PAL_SPEED(PER_SEC(1));
                    velocity[0] = -velocity[0];
                    velocity[0] *= scale;
                    part_spawn_object_relative_particle(m, first, velocity, effect_params, 1);
                    velocity[0] = (math_random_float_range(1.5f, 2.5f) + strength * 2.45f) * PAL_SPEED(PER_SEC(1));
                    velocity[0] = -velocity[0];
                    velocity[0] *= scale;
                    part_spawn_object_relative_particle(m, second, velocity, effect_params + 0x10, 1);
                    velocity[0] = (math_random_float_range(1.5f, 2.5f) + strength * 3.25f) * PAL_SPEED(PER_SEC(1));
                    velocity[0] = -velocity[0];
                    velocity[0] *= scale;
                    part_spawn_object_relative_particle(m, third, velocity, effect_params + 0x20, 1);
                }
            }
        }
    }
}
