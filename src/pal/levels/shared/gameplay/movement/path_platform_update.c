#include "common.h"
#include "units.h"
#include "game/hero.h"
#include "game/moby.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/path_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void pushable_moby_update_pal(void *, void *, int, float, float, float);
extern int g_current_map_index;
extern unsigned short g_path_platform_id NOT_SDA;
extern int g_level_frame_count_l01 __attribute__((sda));
extern int g_platform_pulse_color_a __attribute__((sda));
extern int g_platform_pulse_color_b;

/* Moves a path-following moby along its route and carries anything riding on it (PAL: 50 Hz pulse). */
void path_platform_update_pal(Moby *moby) {
    float pos[4], rot[4], delta[4];
    PathPlatformVars *vars = moby->pvars;
    qcopy_nc(pos, moby->position);
    qcopy_nc(rot, moby->rot);
    switch ((unsigned char)moby->state) {
    case 0:
    moby->flags |= MOBY_IS_TARGET;
    vars->ride.flags |= 1;
    moby->state = 1;
    if (moby->oclass == MOBY_CLASS_PATH_PLATFORM) vars->push.use_distance = 12.0f;
    break;
    case 1: {
    float scale = moby->scale/ moby->pclass->scale;
    pushable_moby_update_pal(moby, &vars->push, vars->path, vars->offset_x*scale, vars->offset_y*scale, vars->offset_z*scale);
    if (g_hero.lock_moby == moby && g_current_map_index == LEVEL_MAKTAR_NEBULA) g_path_platform_id = 0xFFFF;
    break;
    }
    }
    if ((unsigned char)moby->in_view) {
    float angle = IntToFloat(g_level_frame_count_l01%50);
    angle = angle*(2 * PI)/IntToFloat(50)-PI;
    moby->glow_color = PulseColor(g_platform_pulse_color_a, g_platform_pulse_color_b, angle);
    }
    FastVecSub(delta, moby->position, pos);
    moby_ride_from_poses(&vars->ride, delta, rot, moby->rot);
}
