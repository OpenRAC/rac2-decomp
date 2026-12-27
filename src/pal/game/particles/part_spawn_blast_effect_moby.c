#include "common.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/timed_particle_emitter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"

/* part_spawn_blast_effect_moby_pal, the PAL copy of part_spawn_blast_effect_moby: the same C, where the small-data timers
   are ints scaled for 50 Hz, and each float goes straight to its field ahead of the next scale. */
extern void part_emit_blast_and_shake_pal(void *, void *);
extern CameraSystem g_camera;
extern float g_blast_moby_height_limit __attribute__((sda));
extern int g_blast_moby_first_id_a __attribute__((sda)), g_blast_moby_second_id __attribute__((sda));
extern int g_blast_moby_first_id_b __attribute__((sda)), g_blast_moby_first_id_c __attribute__((sda));
extern int g_blast_moby_state_short_a __attribute__((sda)), g_blast_moby_state_short_b __attribute__((sda));
extern int g_blast_moby_state_word __attribute__((sda)), g_blast_moby_extra_word __attribute__((sda));
/* Creates the blast effect moby at position facing direction and sets its timers (PAL: 50 Hz timers). */
Moby *part_spawn_blast_effect_moby_pal(int unused, float *position, float *direction, float ground_height)
{
    float up[4], offset[4], sphere[4];
    Moby *moby = CreateMoby(MOBY_CLASS_TIMED_PARTICLE_EMITTER);
    TimedParticleEmitterVars *blast;
    int extra_time;

    if (moby) {
        moby->update_dist = 255;
        moby->draw_dist = 255;
        blast = moby->pvars;
        moby->state = 0;
        qcopy(moby->position, position);
        moby->position[3] = 1.0f;
        gravity_get_up_direction(moby->position, up, 1);
        qcopy(moby->rot_rows[0], direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows[0], up);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows[0]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        FastVecScale(offset, moby->rot_rows[0], 0.5f);
        FastVecAdd(moby->position, moby->position, offset);
        if (ground_height != 0.0f) {
            if (g_blast_moby_height_limit * 1.5f <= moby->position[2] - ground_height) {
                ground_height = 0.0f;
            }
        }
        blast->height = ground_height;
        blast->angles = math_random_angle();
        blast->unk_04 = math_random_angle();
        blast->unk_08 = math_random_angle();
        blast->unk_0C = math_random_angle();
        blast->unk_10 = math_random_angle();
        blast->unk_14 = math_random_angle();
        blast->first_time = PAL_FRAMES(g_blast_moby_first_id_a);
        blast->second_time = PAL_FRAMES(g_blast_moby_second_id);
        blast->first_rate = 1.0f / IntToFloat(blast->first_time);
        blast->second_rate = 1.0f / IntToFloat(blast->second_time);
        blast->first_rest = blast->first_time - PAL_FRAMES(g_blast_moby_first_id_b);
        blast->first_rest_rate = 1.0f / IntToFloat(blast->first_rest);
        blast->second_rest = blast->second_time - PAL_FRAMES(g_blast_moby_first_id_c);
        blast->second_rest_rate = 1.0f / IntToFloat(blast->second_rest);
        if (CollLine(moby->position, g_camera.pos, 18, 0, 0)) {
            blast->seen_time = 0;
        } else {
            blast->seen_time = PAL_FRAMES(g_blast_moby_state_short_a);
            blast->seen_rate = 1.0f / IntToFloat(blast->seen_time);
            qcopy(sphere, moby->position);
            sphere[3] = 1.0f;
            if (fast_bsphere_check(sphere, 128.0f) == 1) {
                blast->near_time = PAL_FRAMES(g_blast_moby_state_short_b);
                blast->near_rate = 1.0f / IntToFloat(blast->near_time);
                blast->shake_time = PAL_FRAMES(g_blast_moby_state_word);
                blast->shake_rate = 1.0f / IntToFloat(blast->shake_time);
                extra_time = PAL_FRAMES(g_blast_moby_extra_word);
                blast->shake_time += extra_time;
            } else {
                blast->near_time = 0;
                blast->shake_time = 0;
            }
        }
        part_emit_blast_and_shake_pal(moby, up);
    }
    return moby;
}
