#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
/* platform_move_along_path_by_timer_pal, the PAL copy of platform_move_along_path_by_timer: the same C, where the 60 Hz duration becomes (d * 300 + 2) / 6. */
#include "pvars/two_trigger_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern Cuboid *g_cuboids_l17;
extern float g_platform_path_reach_dist __attribute__((sda));
/* Places a platform along its path from its timer: the timer sets how far along the path it is,
   eased with a cosine, and while the player stands on a linked object it holds the timer back. */
void platform_move_along_path_by_timer_pal(Moby *self, int *path, float duration) {
    TwoTriggerPlatformVars *data = self->pvars;
    float weight, part, phase;
    int index;
    float delta[4];
    if (data->cuboid != -1 && data->needs_hero == 1 &&
        IsPointInCuboid(g_hero.motion.pos, data->cuboid) &&
        g_hero.motion.pos[2] <= self->position[2] + 0.05f &&
        vec_distance_xy(self->position, g_cuboids_l17[data->cuboid].position) <= g_platform_path_reach_dist) {
        data->phase -= 1.0f;
        return;
    }
    phase = (data->phase * DEG(180)) / ((duration * 300.0f + 2.0f) * 0.16666667f);
    weight = (1.0f - FastCos(phase)) * 0.5f;
    index = FloatToInt(IntToFloat(path[0] - 1) * weight);
    part = IntToFloat(path[0] - 1) * weight - IntToFloat(index);
    if (index == path[0] - 1) {
        qcopy(self->position, (char *)path + index * 16 + 0x10);
    } else {
        FastVecSub(delta, (char *)path + (index * 16 + 0x20), (char *)path + (index * 16 + 0x10));
        FastVecScale(delta, delta, part);
        FastVecAdd(self->position, delta, (char *)path + (index * 16 + 0x10));
    }
}
