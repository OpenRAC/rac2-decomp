#include "common.h"

/* gfx_update_frame_time_scales in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -g). */

extern float g_fov_tangent_alt;

extern float g_tfrag_scale __attribute__((sda));

extern float g_tfrag_scale_params_alt[];

extern void SetTfragDists(int);

/* Works out three scale values from the frame time, using a limit between 1 and 4, then updates the display. */
void gfx_update_frame_time_scales(int force)
{
    float value = 0.62f / g_fov_tangent_alt;
    float base;
    float fourValue;
    float sixValue;
    float twice;

    if (value < 1.0f)
        value = 1.0f;
    if (4.0f < value)
        value = 4.0f;
    if (force)
        value = 1.0f;
    base = g_tfrag_scale;
    fourValue = value * 4.0f;
    twice = base + base;
    sixValue = value * 6.0f;
    g_tfrag_scale_params_alt[1] = base * fourValue;
    g_tfrag_scale_params_alt[2] = twice * value;
    g_tfrag_scale_params_alt[0] = base * sixValue;
    SetTfragDists(force);
}
