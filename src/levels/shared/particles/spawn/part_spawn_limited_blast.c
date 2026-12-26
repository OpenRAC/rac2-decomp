#include "structs/explosion.h"
#include "names.h"
#include "structs/camera_view.h"
#include "structs/moby.h"
#include "vector_math.h"

#define BLAST_LIMIT 5

typedef int Quad __attribute__((mode(TI)));

extern float g_limited_blast_count __attribute__((sda)); /* how many there are now; -1: not set up yet */
extern s32 g_blast_slot_used[BLAST_LIMIT] MACRO_ADDR;
extern u8 g_camera_l05_state[]; /* a CameraState */

/* Whether a sphere is in view, not further than a distance. */
extern s32 fast_bsphere_check(void *sphere, float distance);
/* An angle from a sine (assumed). */
extern float FastArcSin(float value);
extern void part_spawn_blue_explosion(Moby *moby);

/* Makes a blue explosion with the given counts, turned like parent, and shakes the camera when it is close. Returns its
   moby, or 0 when there are five of them already. */
Moby *part_spawn_limited_blast(float *position, Moby *parent, s32 shake_camera, float scale, s32 puff_count,
                               s32 puff_count_2, s32 puff_count_3, s32 glow_count, s32 trail_count, s32 has_flash,
                               s32 has_shockwave, s32 unk_1C, s32 unk_38, s32 texture)
{
    Quad sphere;
    Quad direction;
    s32 i;
    Moby *moby;
    ExplosionVars *vars;
    float angle;

    if (g_limited_blast_count == -1.0f) {
        for (i = 0; i < BLAST_LIMIT; i++) {
            g_blast_slot_used[i] = 0;
        }
        g_limited_blast_count = 0.0f;
    }
    if (g_limited_blast_count >= 5.0f) {
        return 0;
    }
    for (i = 0; i < BLAST_LIMIT; i++) {
        if (g_blast_slot_used[i] == 0) {
            break;
        }
    }
    /* BUG: the slot stays in use when CreateMoby fails. */
    g_limited_blast_count += 1.0f;
    g_blast_slot_used[i] = 1;
    moby = CreateMoby(4499);
    if (moby != 0) {
        vars = moby->pvars;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->state = 0;
        vars->unk_3C = i;
        qcopy(moby->position, position);
        moby->position[3] = 1.0f;
        qcopy(moby->rot_rows[0], parent->rot_rows[0]);
        qcopy(moby->rot_rows[1], parent->rot_rows[1]);
        qcopy(moby->rot_rows[2], parent->rot_rows[2]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        vars->puff_count = puff_count;
        vars->puff_count_2 = puff_count_2;
        vars->puff_count_3 = puff_count_3;
        vars->glow_count = glow_count;
        vars->scale = scale;
        vars->trail_count = trail_count;
        vars->has_shockwave = has_shockwave;
        vars->texture = texture;
        vars->life = 60;
        vars->timer = 60;
        vars->double_scale = scale + scale;
        vars->quadruple_scale = scale * 4.0f;
        vars->unk_1C = unk_1C;
        vars->unk_38 = unk_38;
        vars->has_flash = has_flash;
        vars->unk_44 = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, moby->position);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (fast_bsphere_check(&sphere, 128.0f) == 1) {
            vars->flash_frames = 25;
            vars->flash_step = 0.04f;
            if ((fast_vec_dist(position, ((CameraState *)g_camera_l05_state)->view.position) < 48.0f)
                && (shake_camera != 0)) {
                CameraView *camera = (CameraView *)g_camera_l05_state;

                camera->shake_timer = 0;
                camera->shake_duration = 40;
                camera->shake = 0.075f;
            }
            if (vars->has_flash != 0) {
                /* Only within 26 degrees of where the camera looks. */
                FastVecSub(&direction, moby->position, ((CameraState *)g_camera_l05_state)->view.position);
                vec_scale_to_length(&direction, &direction, 1.0f);
                angle = FastArcSin(FastVecDot(&direction, ((CameraState *)g_camera_l05_state)->forward));
                if (1.5707964f - angle < 0.45378566f) {
                    vars->has_flash = 1;
                } else {
                    vars->has_flash = 0;
                }
            }
        } else {
            vars->flash_frames = 0;
            vars->has_flash = 0;
        }
        part_spawn_blue_explosion(moby);
    }
    return moby;
}
