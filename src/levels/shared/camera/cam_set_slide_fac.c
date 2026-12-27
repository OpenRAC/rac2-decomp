#include "common.h"

extern float g_cam_slide_fac;

/* Sets how strongly the camera slides along walls. */
void cam_set_slide_fac(float value)
{
    g_cam_slide_fac = value;
}
