#include "common.h"
#include "vector_math.h"
#include "game/math.h"
/* cam_update_view_rotation in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections). */


extern float *g_sky_shell_heights;
extern int g_view_matrix[] __attribute__((sda));
extern float g_sky_shell_angles[];

/* Blends the rotation of one view toward its target and passes it on as a transform. */
void cam_update_view_rotation(int viewIndex)
{
    float buf[3];

    ((float *)g_sky_shell_angles)[viewIndex * 3] =
        FastAddRotations(((float *)g_sky_shell_angles)[viewIndex * 3], g_sky_shell_heights[viewIndex * 3]);
    ((float *)((char *)g_sky_shell_angles + 4))[viewIndex * 3] =
        FastAddRotations(((float *)((char *)g_sky_shell_angles + 4))[viewIndex * 3], g_sky_shell_heights[viewIndex * 3 + 1]);
    ((float *)((char *)g_sky_shell_angles + 8))[viewIndex * 3] =
        FastAddRotations(((float *)((char *)g_sky_shell_angles + 8))[viewIndex * 3], g_sky_shell_heights[viewIndex * 3 + 2]);
    buf[0] = ((float *)g_sky_shell_angles)[viewIndex * 3];
    buf[1] = ((float *)((char *)g_sky_shell_angles + 4))[viewIndex * 3];
    buf[2] = ((float *)((char *)g_sky_shell_angles + 8))[viewIndex * 3];
    euler_to_matrix_ee(g_view_matrix, buf);
}
