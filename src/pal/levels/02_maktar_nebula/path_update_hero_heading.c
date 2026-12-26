#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/camera.h"
#include "vector_math.h"

#include "pvars/maktar_path_follower.h"
#include "structs/moby.h"

extern char g_camera_l02_position;
extern char *g_route_polygons[];
extern float g_path_heading_easing_scale __attribute__((sda));
extern char *g_route_polygons[];
extern char *g_route_polygons[];

/* Updates the heading (float at +0x38 of the actor's state) from the path g_route_polygons[*state]:
   its first word is the point count and its 16-byte points start at +0x10. The segment runs from
   point i (the index at +0x30, one back when it is the last point) to point j (i plus the
   lookahead at +0x3C, at most the last point). The segment's angle (fast_arc_tan) minus the
   angle of the hero's direction vector (floats at +0x160 of its state, the pointer at +0x70 of the
   object at g_camera_l02_position + 0x50) turned by pi, wrapped by FastAddRotations and fast_subtract_rotations, clears
   the heading when it is under about a tenth of a degree; otherwise math_approach_target_with_braking eases the
   heading towards it, weighted by the progress (+0x34, minus 6, over 8, at least 0). The heading
   is then copied into the hero's state at +0x1D4, +0x1DC gets 1.0 and, from a progress of 0.9, the
   two shared calls run. Nothing happens while the hero's halfword at +0x86 is not 0. */
void path_update_hero_heading_pal(Moby *moby) {
    char *hero = *(char **)(&g_camera_l02_position + 0x50);
    MaktarPathFollowerVars *state;
    char *hero_state;
    char *cam_state;
    float *hero_dir;
    char *path;
    float scale;
    float path_angle;
    float hero_angle;
    float ease_weight;
    int last;
    int from_index;
    int to_index;

    if (*(short *)(hero + 0x86) != 0)
        return;
    state = moby->pvars;
    hero_state = *(char **)(hero + 0x70);
    cam_state = hero_state + 0x1C0;
    hero_dir = (float *)(hero_state + 0x160);
    path = g_route_polygons[state->path];
    scale = (*(f32 *)&state->unk_034 - 6.0f) * 0.125f;
    if (scale < 0.0f)
        scale = 0.0f;
    last = *(int *)path - 1;
    from_index = state->from_index;
    if (from_index == last)
        from_index--;
    to_index = from_index + state->unk_03C;
    if (to_index > last)
        to_index = last;
    {
        char *from_point = path + from_index * 16;
        char *to_point = path + to_index * 16;

        path_angle = fast_arc_tan(*(float *)(to_point + 0x10) - *(float *)(from_point + 0x10),
                           *(float *)(to_point + 0x14) - *(float *)(from_point + 0x14));
    }
    hero_angle = fast_arc_tan(hero_dir[0], hero_dir[1]);
    hero_angle = FastAddRotations(hero_angle, PI);
    path_angle = fast_subtract_rotations(path_angle, hero_angle);
    if (math_fabs(path_angle) < DEG_PER_SEC(6)) {
        state->unk_038 = 0.0f;
    } else {
        ease_weight = scale * g_path_heading_easing_scale;
        math_approach_target_with_braking(&state->unk_038, path_angle, (ease_weight + 0.5f) * PAL_ACCEL(PER_SEC_SQ(1)),
                      (ease_weight + 0.5f) * PAL_ACCEL(PER_SEC_SQ(1)), ease_weight * PAL_SPEED(PER_SEC(1)));
    }
    *(float *)(cam_state + 0x1C) = 1.0f;
    *(float *)(cam_state + 0x14) = state->unk_038;
    if (scale >= 0.9f) {
        set_follow_camera_orbit_clamp_mode(0);
        follow_camera_start_slide();
    }
}
