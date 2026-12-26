#include "common.h"
#include "enums/level.h"
#include "structs/vector.h"

extern int g_current_map_index MACRO_ADDR;

extern int D_001A79F0_alt MACRO_ADDR;

extern VecQuad g_ship_saved_matrix_row0 MACRO_ADDR;

extern VecQuad g_ship_saved_matrix_row1 MACRO_ADDR;

extern VecQuad g_ship_saved_matrix_row2 MACRO_ADDR;

extern float ref_L05_004431A0_00(float);

extern void ref_L05_004431A0_01(void *, void *, float);

extern void ref_L05_004431A0_02(void *, void *, void *);

/* Rotates the ship's three direction vectors by the turn amounts from the steering, then saves them. */
void ship_apply_steering_rotation(void *obj, float *yaw_rate, float *pitch_rate)
{
    void *ship = obj;
    float *yaw_ptr = yaw_rate;
    float *pitch_ptr = pitch_rate;
    VecQuad scratch;
    float epsilon;

    if (g_current_map_index != LEVEL_YEEDIL) {
        epsilon = 1e-5f;
        if (epsilon < ref_L05_004431A0_00(*yaw_ptr)) {
            ref_L05_004431A0_01(&scratch, (char *)ship + 0x20, *yaw_ptr);
            ref_L05_004431A0_02(ship, ship, &scratch);
            ref_L05_004431A0_02((char *)ship + 0x10, (char *)ship + 0x10, &scratch);
        }
        if (D_001A79F0_alt != 20 && D_001A79F0_alt != 15) {
            if (epsilon < ref_L05_004431A0_00(*pitch_ptr)) {
                ref_L05_004431A0_01(&scratch, (char *)ship + 0x10, *pitch_ptr);
                ref_L05_004431A0_02(ship, ship, &scratch);
                ref_L05_004431A0_02((char *)ship + 0x20, (char *)ship + 0x20, &scratch);
            }
        }
    }
    qcopy(&g_ship_saved_matrix_row0, obj);
    qcopy(&g_ship_saved_matrix_row1, (char *)ship + 0x10);
    qcopy(&g_ship_saved_matrix_row2, (char *)ship + 0x20);
}
