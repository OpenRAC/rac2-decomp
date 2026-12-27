#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
/* debris_spawn_piece_l20_pal, the PAL copy of debris_spawn_piece_l20: the same C, where scale math_random_int_range(g_debris_life_min_l20, g_debris_life_max_l20). */
#include "moby_classes.h"
#include "pvars/yeedil_debris.h"
#include "structs/moby.h"

extern float g_debris_scale_max_l20 __attribute__((nosda));
extern float g_debris_angle_max_l20 __attribute__((nosda));
extern float g_debris_speed_max __attribute__((nosda));
extern int g_debris_life_max_l20 __attribute__((nosda));

extern float g_debris_scale_min_l20 __attribute__((sda));
extern float g_debris_angle_min_l20 __attribute__((sda));
extern int g_debris_life_min_l20 __attribute__((sda));
extern float g_debris_speed_min __attribute__((sda));

/* Creates a small piece of debris (moby class 4698) at the given place with a random size and spin (PAL: lifetime scaled to 50 Hz). Returns the new object. */
char *debris_spawn_piece_l20_pal(char *owner, char *position, char *rotation, char *velocity) {
    Moby *obj = (char *)CreateMoby(MOBY_CLASS_DEBRIS);
    YeedilDebrisVars *state;
    float f;

    if (obj != 0) {
        state = (YeedilDebrisVars *)obj->pvars;
        moby_init_child_from_parent(obj, owner);
        f = math_random_float_range(g_debris_scale_min_l20, g_debris_scale_max_l20);
        obj->scale = obj->pclass->scale * f;
        qcopy(obj->position, position);
        qcopy(obj->rot, rotation);
        qcopy(state, velocity);
        refresh_moby_spatial_bounds(obj);
        vec_random_direction((float *)state->spin, g_debris_angle_min_l20 * PAL_SPEED(DEG_PER_SEC(1)),
                      g_debris_angle_max_l20 * PAL_SPEED(DEG_PER_SEC(1)));
        f = math_random_float_range(g_debris_speed_min, g_debris_speed_max);
        *(float *)((char *)state + 0x20) = f * 0.00040000002f;
        state->timer = PAL_FRAMES(math_random_int_range(g_debris_life_min_l20, g_debris_life_max_l20));
    }
    return obj;
}
