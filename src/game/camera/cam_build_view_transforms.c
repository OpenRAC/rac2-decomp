#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
/* cam_build_view_transforms in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections
 * -fmove-all-movables). The loop's first pass needs the constant 3 and the copy addresses hoisted
 * together: with the default heuristic the 56-insn loop leaves 3 for the second pass, which gives
 * it the shortest life and $s1 instead of the copy source.
 */

extern char *g_sky_definition_bytes;
extern char g_sky_shell_matrix[] __attribute__((sda));
extern char g_sky_shell_position[] __attribute__((sda));
extern char g_sky_shell_matrix_translation[] __attribute__((sda));
extern float g_sky_shell_base_yaw __attribute__((sda));
extern int g_vram_zbuffer_address;

/* Builds the transform for each view, hands each to the view routine, then finishes the render setup. */
void cam_build_view_transforms(void)
{
    float vec[4];
    int i = 0;

    gfx_resident_table_reset();
    *(short *)(g_sky_definition_bytes + 4) = 0;
    set_identity_matrix(g_sky_shell_matrix);
    vec_clear_128(vec);
    for (; i < *(short *)(g_sky_definition_bytes + 6); i++) {
        switch (i) {
        case 0:
            vec[1] = 0;
            vec[2] = g_sky_shell_base_yaw;
        case 1:
            vec[1] = 0;
            vec[2] = FastAddRotations(g_sky_shell_base_yaw, 0);
            break;
        case 2:
            vec[1] = -0.075f;
            vec[2] = FastAddRotations(g_sky_shell_base_yaw, -0.15f);
            break;
        case 3:
            vec[0] = -0.06f;
            vec[1] = 0.05f;
            vec[2] = FastAddRotations(g_sky_shell_base_yaw, 0.125f);
            break;
        }
        euler_to_matrix_ee(g_sky_shell_matrix, vec);
        qcopy(g_sky_shell_matrix_translation, g_sky_shell_position);
        gfx_process_view_entry(i);
    }
    gfx_link_packet_chain();
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_ZBUF, GS_ZBUF_24(g_vram_zbuffer_address));
}
