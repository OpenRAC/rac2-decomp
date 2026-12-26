#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
/* debris_l20_spawn_piece_pal, the PAL copy of debris_l20_spawn_piece: the same C, where scale math_random_int_range(g_debris_l20_life_min, g_debris_l20_life_max). */
#include "pvars/yeedil_debris.h"
#include "structs/moby.h"


extern float g_debris_l20_scale_max __attribute__((nosda));
extern float g_debris_l20_angle_max __attribute__((nosda));
extern float g_debris_speed_max __attribute__((nosda));
extern int g_debris_l20_life_max __attribute__((nosda));

extern float g_debris_l20_scale_min __attribute__((sda));
extern float g_debris_l20_angle_min __attribute__((sda));
extern int g_debris_l20_life_min __attribute__((sda));
extern float g_debris_speed_min __attribute__((sda));

/* Creates a small piece of debris (moby class 4698) at the given place with a random size and spin (PAL: lifetime scaled to 50 Hz). Returns the new object. */
char *debris_l20_spawn_piece_pal(char *parent, char *position, char *rotation, char *velocity) {
    Moby *debris = (char *)CreateMoby(0x125A);
    YeedilDebrisVars *state;
    float value;

    if (debris != 0) {
        state = debris->pvars;
        moby_init_child_from_parent(debris, parent);
        value = math_random_float_range(g_debris_l20_scale_min, g_debris_l20_scale_max);
        debris->scale = debris->pclass->scale * value;
        qcopy(debris->position, position);
        qcopy(debris->rot, rotation);
        qcopy(state, velocity);
        refresh_moby_spatial_bounds(debris);
        vec_random_direction((float *)state->spin, g_debris_l20_angle_min * 0.0003490659f,
                      g_debris_l20_angle_max * 0.0003490659f);
        value = math_random_float_range(g_debris_speed_min, g_debris_speed_max);
        *(float *)((char *)state + 0x20) = value * 0.00040000002f;
        state->timer = (((int)(math_random_int_range(g_debris_l20_life_min, g_debris_l20_life_max)) * 5 + 2) / 6);
    }
    return debris;
}
