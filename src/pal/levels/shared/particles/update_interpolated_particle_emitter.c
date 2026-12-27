#include "common.h"
#include "enums/game_mode.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/moby.h"

#include "pvars/interpolated_particle_emitter.h"
#include "structs/moby.h"

extern int g_current_game_mode_l03;
extern char g_zero_vector_l03[] __attribute__((sda)), g_coll_hit_position_l03[], g_sound_state[];
extern float g_vars_drift_rate_a __attribute__((sda)), g_vars_drift_rate_b __attribute__((sda));

extern void part_spawn_emitter_pair_pal(void *,void *,void *);
extern intPlayMobySound(int,int,void *),fast_dec_word_timer(void *);
extern void gfx_add_draw_callback_first(void *,void *),gfx_draw_glowing_beam_l03(void *);

/* Interpolates the emitter position, keeps it relative to its attachment,
 * emits particles while active, and releases its sound and object after fading. */
void UpdateInterpolatedParticleEmitter_pal(Moby *moby) {
    float offset_step[4], ray_start[4], ray_end[4], hit[12], spawn_vector[4], spawn_velocity[4];
    InterpolatedParticleEmitterVars *beam = moby->pvars;
    char *position, *sound_slot;
    float angle, speed;

    if (g_current_game_mode_l03 == GAME_MODE_CUTSCENE) {
        DeleteMoby(moby);
        return;
    }

    position = moby->position;
    if (beam->parent) {
        moby_transform_point_and_rotation_by_parent(moby, beam->parent, position, moby->rot, position, moby->rot);
        FastVecSub(position, position, (beam->parent) + 0x10);
        vec_transform_by_object_or_given(beam->parent, position, position, 0);
    }
    lerp_vector(offset_step, beam, beam->offset_end, beam->progress);
    FastVecAdd(position, position, offset_step);
    ApproachValue(&beam->progress, 1.0f, beam->progress_step);
    if (beam->parent) {
        matrix_mul_vec3(position, position, (beam->parent) + 0xC0);
        FastVecAdd(position, position, (beam->parent) + 0x10);
    }
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        beam->sound_slot = -1;
        if (beam->progress > 0.5f)
            moby_set_state(moby, 1, -1);
        break;
    case 1:
        qcopy(ray_start, position);
        qcopy(ray_end, position);
        ray_end[2] -= beam->progress * 5.0f;
        make_hit_descriptor(hit, moby, 0x10001, &g_zero_vector_l03, (float)beam->damage);
        if (CollLine(ray_start, ray_end, 0, moby, hit) && !beam->parent) {
            angle = math_random_angle();
            speed = math_random_float_range(0, 0.5f) * (0.020000001f);
            spawn_vector[0] = FastCos(angle) * speed;
            spawn_vector[1] = FastSin(angle) * speed;
            spawn_vector[2] = 0;
            spawn_vector[2] = math_random_float_range(1, 2) * (0.020000001f);
            part_spawn_emitter_pair_pal(moby, g_coll_hit_position_l03, spawn_vector);
        }
        if (!beam->parent && !math_random_int_below(2)) {
            /* Here spawn_vector is the position, somewhere along the beam. */
            qcopy(spawn_vector, position);
            spawn_vector[2] -= math_random_float_range(0, 5);
            vec_random_direction(spawn_velocity, 0, 0.040000003f);
            part_spawn_emitter_pair_pal(moby, spawn_vector, spawn_velocity);
        }
        sound_slot = (char *)(beam->sound_slot * 0x70);
        sound_slot = (char *)((int)sound_slot + (int)g_sound_state);
        if (*(char **)((u8 *)sound_slot + 0x88) != moby || !((unsigned char *)sound_slot)[0x74])
            beam->sound_slot = PlayMobySound(0, 4, moby);
        if (beam->strength < 1)
            ApproachValue(&beam->strength, 1, 0.080000006f);
        if (fast_dec_word_timer((char *)beam + 0x28))
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        ApproachValue(&beam->strength, 0, 0.040000003f);
        if (beam->strength <= 0) {
            int handle = beam->sound_slot;
            if (handle != -1) {
                int offset = handle * 0x70;
                char *slot = g_sound_state + offset;
                if (*(char **)((u8 *)slot + 0x88) == moby && ((unsigned char *)slot)[0x74])
                    snd_stop_voice(handle);
            }
            beam->sound_slot = -1;
            DeleteMoby(moby);
            return;
        }
        break;
    }
    beam->scroll_a += g_vars_drift_rate_a * (0.020000001f);
    if (beam->scroll_a > 1)
        beam->scroll_a -= 1;
    else if (beam->scroll_a < 1)
        beam->scroll_a += 1;
    beam->scroll_b += g_vars_drift_rate_b * (0.020000001f);
    if (beam->scroll_b > 1)
        beam->scroll_b -= 1;
    gfx_add_draw_callback_first(gfx_draw_glowing_beam_l03, moby);
}
