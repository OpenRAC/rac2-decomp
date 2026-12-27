#include "common.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/render.h"
#include "globals/matrixgp.h"
/* water_wave_update_pal, the PAL copy of water_wave_update: the same C, where wrap state[5] (({e}) * 8.0f). */
#include "pvars/water_wave.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern Matrixgp g_water_wave_matrix __attribute__((sda));
/* The initialization uses GP addressing; updates use absolute field addresses. */
extern Matrixgp matrixGP SDATA(D_L12_001AEE40);
extern int g_height_plane_active_l12 __attribute__((sda));
extern int g_level_frame_count_l12[] __attribute__((sda));
extern float g_height_plane_l12[4] __attribute__((aligned(16), sda));
extern float g_water_wave_speed_min SDATA(D_L12_001AEF4C);
extern float g_water_wave_speed_max SDATA(D_L12_001AEF50);
extern void gfx_draw_water_wave_strips(void *);

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
/* Updates the Todano water surface: sets up the wave offsets, then animates the wave matrix and draws it when the hero is near. */
void water_wave_update_pal(Moby *object)
{
    WaterWaveVars *wave_state = object->pvars;
    float wave_a, wave_b, wave_c, wave_d;
    int rows_left, state_id = object->state;
    float *corner;
    switch (state_id) {
    case 0:
        wave_state->phase_a = 0.0f;
        wave_state->phase_b = 0.25f;
        wave_state->phase_c = 0.5f;
        wave_state->phase_d = 0.75f;
        wave_state->unk_20 = 1.0f;
        wave_state->unk_24 = 1.25f;
        wave_state->unk_28 = 1.5f;
        wave_state->unk_2C = 1.75f;
        object->state = 1;
        object->update_dist = 255;
        if (matrixGP.rows[0][0] > 1000.0f) {
            corner = matrixGP.rows[0];
            rows_left = 3;
            do {
                float x = corner[0] * 0.01f;
                float y = corner[1] * 0.01f;
                float z = corner[2] * 0.01f;
                corner[0] = x;
                corner[1] = y;
                corner[2] = z;
                corner += 4;
            } while (--rows_left >= 0);
        }
        break;
    case 1:
        gfx_add_draw_callback_first(gfx_draw_water_wave_strips, object);
        g_height_plane_active_l12 = state_id;
        qcopy(g_height_plane_l12, g_hero.motion.pos);
        g_hero.dive_lockout = 5;
        g_height_plane_l12[3] = 48.0f;
        g_height_plane_l12[2] = FastSin((float)(g_level_frame_count_l12[0] % 360) * 0.017444445f - 3.14f) * 0.25f + 59.5f;
        wave_state->offset += (wave_state->step * 1.2f);
        if (wave_state->offset >= 8.0f) wave_state->offset -= 8.0f;
        wave_a = FastSin(wave_state->phase_a * 3.14159f) * 0.01f;
        wave_b = FastSin(wave_state->phase_b * 3.14159f) * 0.025f;
        wave_c = FastSin(wave_state->phase_c * 3.14159f) * 0.01f;
        wave_d = FastSin(wave_state->phase_d * 3.14159f) * 0.025f;
        g_water_wave_matrix.rows[0][2] += wave_a;
        g_water_wave_matrix.rows[1][2] += wave_b;
        g_water_wave_matrix.rows[2][2] += wave_c;
        g_water_wave_matrix.rows[3][2] += wave_d;
        wave_state->phase_a += 0.01f;
        wave_state->phase_b += 0.01f;
        wave_state->phase_c += 0.01f;
        wave_state->phase_d += 0.01f;
        if (wave_state->phase_a > 2.0f) wave_state->phase_a = 0.0f;
        if (wave_state->phase_b > 2.0f) wave_state->phase_b = 0.0f;
        if (wave_state->phase_c > 2.0f) wave_state->phase_c = 0.0f;
        if (wave_state->phase_d > 2.0f) wave_state->phase_d = 0.0f;
        wave_state->step = math_random_float_range(g_water_wave_speed_min, g_water_wave_speed_max);
        break;
    case 2:
        if (vec_distance_xy(object->position, g_hero.motion.pos) < 64.0f)
            gfx_add_draw_callback_third(gfx_draw_water_wave_strips, object);
        break;
    }
}
