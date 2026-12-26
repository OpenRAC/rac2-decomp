#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


typedef struct OwnedData {
    char pad0[0x68];
    float f68;
    char pad1[0x120 - 0x6C];
    float f120;
    float f124;
    float f128;
    char pad2[0x130 - 0x12C];
    VecQuad f130;
    VecQuad f140;
} OwnedData;


extern void func_002A6CF0(void *, int, int);
extern float vec_distance_xy(void *, void *);
extern float level_get_water_height();
extern float math_random_angle(void);
extern void moby_set_state(void *, int, int);
extern void moby_init_controller_params(void *, void *, int, int, void *, int, int, int, void *, void *, int);
extern void moby_update_sway(void *, void *, int);
extern char g_camera_l01_position[];
extern float g_water_surface_height_offset __attribute__((sda));
extern long long g_water_surface_param_b __attribute__((sda));
extern long long g_water_surface_param_c __attribute__((sda));
extern long long g_water_surface_param_a __attribute__((sda));
extern char g_str_water_surface_debug[];

/* Updates an object that sits on the water: it waits until water is present, then bobs along and reacts when the camera gets close. */
void water_surface_update(Moby *moby)
{
    Moby *moby_bytes = (char *)moby;
    OwnedData *vars = moby->pvars;
    VecQuad frame[2];

    if (vars == 0) {
        func_002A6CF0(g_str_water_surface_debug, moby->oclass, moby->uid);
        return;
    }
    qcopy(frame, moby_bytes->position);
    qcopy(&frame[1], moby_bytes->rot);
    switch (moby->state) {
    case 0:
        if (level_get_water_height(moby_bytes->position) > 0.0f) {
            vars->f120 = math_random_angle();
            vars->f124 = math_random_angle();
            vars->f128 = 0.02f;
            qcopy(&vars->f130, moby_bytes->rot);
            qzero(&vars->f140);
            moby_set_state(moby, 1, -1);
        }
        moby->position[2] = moby->position[2] + g_water_surface_height_offset;
        moby_init_controller_params(moby, (char *)vars + 0x60, 0, 0, &g_water_surface_param_a, 0, 0, 0, &g_water_surface_param_b, &g_water_surface_param_c, 0);
        return;
    case 1:
        if (moby->in_view != 0 && vec_distance_xy(moby_bytes->position, g_camera_l01_position) < 32.0f) {
            vars->f68 = level_get_water_height() + g_water_surface_height_offset;
            moby_update_sway(moby, (char *)vars + 0x60, 0);
        }
        return;
    }
}
