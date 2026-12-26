#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
typedef struct EffectState98 {
    short timer, duration, delay, pad6;
    float scale2, scale4, fade, scale;
    int visible, pad1c, a2, a3, a4, a5, a6, pad34, pad38, a7;
} EffectState98;
extern CameraSystem g_camera_l05_state;
extern void EmitScaledParticleBurst(void *, void *);
/* Creates an explosion effect moby (class 0x12E8) at `position`, facing the hero, with the given
   size and particle counts, and emits its particle burst. If it is on screen and within 48 units
   of the hero, `shake` starts a camera shake. Returns the moby, or 0. */
char *space_explosion_emit_burst(void *position, int shake, int debris_count, int smoke_count, int a4, int spark_count, int a6, int alternate_sparks, float size)
{
    float to_hero[4], normal[4], bounds[4], from_hero[4];
    Moby *moby;
    EffectState98 *pvars;
    moby = CreateMoby(0x12e8);
    if (moby) {
        pvars = moby->pvars;
        moby->update_dist = 0xff;
        moby->draw_dist = 0xff;
        moby->state = 0;
        qcopy(moby->position, position);
        moby->position[3] = 1.0f;
        FastVecSub(to_hero, g_camera_l05_state.pos, moby->position);
        vec_scale_to_length(to_hero, to_hero, 1.0f);
        gravity_get_up_direction(moby->position, normal, 1);
        qcopy(moby->rot_rows, to_hero);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, normal);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        pvars->duration = pvars->timer = 60;
        pvars->scale2 = size * 2.0f;
        pvars->scale4 = size * 4.0f;
        pvars->a2 = debris_count;
        pvars->a3 = smoke_count;
        pvars->a4 = a4;
        pvars->a5 = spark_count;
        pvars->a6 = a6;
        pvars->a7 = alternate_sparks;
        pvars->scale = size;
        qcopy(bounds, moby->position);
        bounds[3] = size * 3.0f;
        if (fast_bsphere_check(bounds, 128.0f) == 1) {
            pvars->delay = 10;
            pvars->fade = 0.1f;
            if (fast_vec_dist(position, g_camera_l05_state.pos) < 48.0f && shake) {
                CameraSystem *camera = (char *)&g_camera_l05_state;
                camera->shake[0].frames_max = 0;
                camera->shake[0].frames = 40;
                camera->shake[0].amplitude = 0.075f;
            }
            if (pvars->visible) {
                FastVecSub(from_hero, moby->position, g_camera_l05_state.pos);
                vec_scale_to_length(from_hero, from_hero, 1.0f);
                if ((PI / 2) - FastArcSin(FastVecDot(from_hero, g_camera_l05_state.matrix[0])) < DEG(26))
                    pvars->visible = 1;
                else
                    pvars->visible = 0;
            }
        } else {
            pvars->delay = 0;
            pvars->visible = 0;
        }
        EmitScaledParticleBurst(moby, normal);
    }
    return moby;
}
