#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern void pushable_moby_update_pal(void *, void *, int, float, float, float);
extern float IntToFloat(int);
extern int PulseColor(int, int, float);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern char *g_target_moby NOT_SDA;
extern int g_current_map_index;
extern unsigned short g_path_platform_id NOT_SDA;
extern int g_oozla_intro_stage __attribute__((sda));
extern int g_platform_pulse_color_a __attribute__((sda));
extern int g_platform_pulse_color_b;

/* Moves a path-following moby along its route and carries anything riding on it (PAL: 50 Hz pulse). */
void path_platform_update_pal(Moby *moby) {
    float pos[4], rot[4], delta[4];
    char *vars = moby->pvars;
    qcopy_nc(pos, moby->position);
    qcopy_nc(rot, moby->rot);
    switch ((unsigned char)moby->state) {
    case 0:
    moby->flags |= 0x1000;
    *(int *)(vars + 0xDC) |= 1;
    moby->state = 1;
    if (moby->oclass == 0xE2A /* moby class 3626 */) *(float *)(vars + 0x88) = 12.0f;
    break;
    case 1: {
    float scale = moby->scale/ *(float *)(moby->pclass + 0x24);
    pushable_moby_update_pal(moby, vars + 0x50, *(int *)(vars + 0xE0), *(float *)(vars + 0xEC)*scale, *(float *)(vars + 0xE4)*scale, *(float *)(vars + 0xE8)*scale);
    if (g_target_moby == moby && g_current_map_index == 2) g_path_platform_id = 0xFFFF;
    break;
    }
    }
    if ((unsigned char)moby->in_view) {
    float angle = IntToFloat(g_oozla_intro_stage%50);
    angle = angle*6.2831854820251465f/IntToFloat(50)-3.1415927410125732f;
    moby->glow_color = PulseColor(g_platform_pulse_color_a, g_platform_pulse_color_b, angle);
    }
    FastVecSub(delta, moby->position, pos);
    mat_combine_and_store(vars + 0xA0, delta, rot, moby->rot);
}
