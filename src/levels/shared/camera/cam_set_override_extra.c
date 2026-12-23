#include "names.h"


extern float g_cam_override_extra;

/* Stores a camera value in a global. */
void cam_set_override_extra(float value)
{
    g_cam_override_extra = value;
}
