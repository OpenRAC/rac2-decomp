#include "names.h"
/* func_PAL_L12_0038C940, the PAL copy of func_L12_00389BC0: the same C, where wrap state[5] (({e}) * 8.0f). */
#include "common.h"
#include "pvars/water_wave.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct { float rows[4][4]; } TodanoMatrix;
extern TodanoMatrix g_water_wave_matrix __attribute__((sda));
/* The initialization uses GP addressing; updates use absolute field addresses. */
extern TodanoMatrix matrixGP SDATA(D_L12_001AEE40);
extern int g_water_wave_state_id __attribute__((sda));
extern int g_frame_l12_counter[] __attribute__((sda));
extern float g_water_wave_position[4] __attribute__((aligned(16), sda));
extern float g_water_wave_speed_min SDATA(D_L12_001AEF4C);
extern float g_water_wave_speed_max SDATA(D_L12_001AEF50);
extern void gfx_draw_water_wave_strips(void *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern float vec_distance_xy(void *, void *);

typedef struct { char pad[0x18]; char *hit; int count; Vec4 point; char gap[0x10]; Vec4 normal; } Collision;
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern Collision g_collision_l12_result;
extern WeaponRow g_item_l12_material_table[];
extern float math_random_float_range(float, float);
extern float FastSin(float);
/* func_L12_002CF7B0 is in the sibling file L12_002CF7B0-decider.c (its own profile). */

/* func_L12_002FFF88 is in the sibling file L12_002CF7B0-g8.c: it reads a
   small-data global through $gp. */

/* func_L12_00300410 is in the sibling file L12_00300410-g8.c. */

/* func_L12_0035A838 is defined in L12_0035A838-g8.c (it reads its list through $gp). */

/* func_L12_00388038 is in the sibling file L12_002CF7B0-g8.c: its body
   reads a small-data global through $gp. */

/* func_L12_00388090 is defined in L12_00388090-flags-g8.c. */

/* func_L12_00389988 is defined in L12_00389988-g64.c. */

/* Updates the Todano water surface: sets up the wave offsets, then animates the wave matrix and draws it when the hero is near. */
void water_wave_update_pal(Moby *moby)
{
    WaterWaveVars *wave_state = moby->pvars;
    float wave_a, wave_b, wave_c, wave_d;
    int row_count, state_id = moby->state;
    float *vec;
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
        moby->state = 1;
        moby->update_dist = 255;
        if (matrixGP.rows[0][0] > 1000.0f) {
            vec = matrixGP.rows[0];
            row_count = 3;
            do {
                float x = vec[0] * 0.01f;
                float y = vec[1] * 0.01f;
                float z = vec[2] * 0.01f;
                vec[0] = x;
                vec[1] = y;
                vec[2] = z;
                vec += 4;
            } while (--row_count >= 0);
        }
        break;
    case 1:
        gfx_add_draw_callback_first(gfx_draw_water_wave_strips, moby);
        g_water_wave_state_id = state_id;
        qcopy(g_water_wave_position, g_hero.motion.pos);
        g_hero.dive_lockout = 5;
        g_water_wave_position[3] = 48.0f;
        g_water_wave_position[2] = FastSin((float)(g_frame_l12_counter[0] % 360) * 0.01744444482028484344482421875f - 3.14f) * 0.25f + 59.5f;
        wave_state->offset += ((wave_state->step) * 1.2f);
        if (wave_state->offset >= 8.0f) wave_state->offset -= 8.0f;
        wave_a = FastSin(wave_state->phase_a * 3.141590118408203125f) * 0.01f;
        wave_b = FastSin(wave_state->phase_b * 3.141590118408203125f) * 0.025f;
        wave_c = FastSin(wave_state->phase_c * 3.141590118408203125f) * 0.01f;
        wave_d = FastSin(wave_state->phase_d * 3.141590118408203125f) * 0.025f;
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
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 64.0f)
            gfx_add_draw_callback_third(gfx_draw_water_wave_strips, moby);
        break;
    }
}

/* func_L12_00389F80 uses small data in L12_002CF7B0-g8.c. */

