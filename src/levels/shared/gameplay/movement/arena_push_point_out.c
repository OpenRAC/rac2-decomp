#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"


extern float g_mothership_surface_radius __attribute__((sda));

/* Same body as mothership_project_point_onto_surface, with this function's own callees. */
extern float g_round_arena_radius __attribute__((sda));
/* Pushes a point away from the center of the round arena by the given extra distance. */
void arena_push_point_out(char *point, float extra) {
    char scratch[16];

    FastVecSub(scratch, point, g_hero.motion.gravity_point);
    vec_scale_to_length(scratch, scratch, extra + g_round_arena_radius);
    FastVecAdd(scratch, scratch, g_hero.motion.gravity_point);
    *(VecQuad *)point = *(VecQuad *)scratch;
}
