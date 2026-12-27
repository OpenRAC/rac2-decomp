#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/explosion.h"
#include "structs/camera_view.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/camera.h"

#define BLAST_LIMIT 5


extern float g_limited_blast_count __attribute__((sda)); /* how many there are now; -1: not set up yet */
extern s32 g_blast_slot_used[BLAST_LIMIT] MACRO_ADDR;
extern CameraSystem g_camera_l05;

/* Whether a sphere is in view, not further than a distance. */
/* An angle from a sine (assumed). */
extern void part_spawn_blue_explosion(Moby *moby);

/* Makes a blue explosion with the given counts, turned like parent, and shakes the camera when it is close. Returns its
   moby, or 0 when there are five of them already. */
Moby *part_spawn_limited_blast(float *position, Moby *parent, s32 shake_camera, float scale, s32 puff_count,
                               s32 puff_count_2, s32 puff_count_3, s32 glow_count, s32 trail_count, s32 has_flash,
                               s32 has_shockwave, s32 unk_1C, s32 unk_38, s32 texture)
{
    VecQuad sphere;
    VecQuad direction;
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
    moby = CreateMoby(MOBY_CLASS_EXPANDING_EFFECT);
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
            if ((fast_vec_dist(position, g_camera_l05.pos) < 48.0f)
                && (shake_camera != 0)) {
                CameraSystem *camera = &g_camera_l05;

                camera->shake[0].frames_max = 0;
                camera->shake[0].frames = 40;
                camera->shake[0].amplitude = 0.075f;
            }
            if (vars->has_flash != 0) {
                /* Only within 26 degrees of where the camera looks. */
                FastVecSub(&direction, moby->position, g_camera_l05.pos);
                vec_scale_to_length(&direction, &direction, 1.0f);
                angle = FastArcSin(FastVecDot(&direction, g_camera_l05.matrix[0]));
                if ((PI / 2) - angle < DEG(26)) {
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
