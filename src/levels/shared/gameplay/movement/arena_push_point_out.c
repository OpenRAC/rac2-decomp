#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern float g_mothership_surface_radius __attribute__((sda));
extern void FastVecSub(char *dst, char *src, char *arg);
extern void vec_scale_to_length(char *dst, char *src, float arg);
extern void FastVecAdd(char *dst, char *src, char *arg);

/* Same body as func_L23_00418650, with this function's own callees. */
extern float g_round_arena_radius __attribute__((sda));
/* Pushes a point away from the center of the round arena by the given extra distance. */
void arena_push_point_out(char *point, float extra) {
    char scratch[16];

    FastVecSub(scratch, point, g_hero.motion.gravity_point);
    vec_scale_to_length(scratch, scratch, extra + g_round_arena_radius);
    FastVecAdd(scratch, scratch, g_hero.motion.gravity_point);
    *(VecQuad *)point = *(VecQuad *)scratch;
}
