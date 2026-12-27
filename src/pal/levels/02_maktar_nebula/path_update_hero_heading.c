#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/camera.h"
#include "vector_math.h"

#include "pvars/maktar_path_follower.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} PathUpdateHeroHeadingP1;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} PathUpdateHeroHeadingP0;

extern CameraSystem g_camera_l02;
extern LevelPath *g_paths_l02[];
extern float g_path_heading_easing_scale __attribute__((sda));

/* Updates the heading (float at +0x38 of the actor's state) from the path g_paths_l02[*state]:
   its first word is the point count and its 16-byte points start at +0x10. The segment runs from
   point i (the index at +0x30, one back when it is the last point) to point j (i plus the
   lookahead at +0x3C, at most the last point). The segment's angle (fast_arc_tan) minus the
   angle of the hero's direction vector (floats at +0x160 of its state, the pointer at +0x70 of the
   object at g_camera_eye_l02 + 0x50) turned by pi, wrapped by FastAddRotations and fast_subtract_rotations, clears
   the heading when it is under about a tenth of a degree; otherwise math_approach_target_with_braking eases the
   heading towards it, weighted by the progress (+0x34, minus 6, over 8, at least 0). The heading
   is then copied into the hero's state at +0x1D4, +0x1DC gets 1.0 and, from a progress of 0.9, the
   two shared calls run. Nothing happens while the hero's halfword at +0x86 is not 0. */
void path_update_hero_heading_pal(Moby *actor) {
    Camera *hero = g_camera_l02.current;
    MaktarPathFollowerVars *state;
    char *hero_vars;
    Camera *cam_vars;
    float *dir;
    LevelPath *path;
    float scale;
    float segment_angle;
    float hero_angle;
    float easing;
    int last;
    int i;
    int j;

    if (hero->id != 0)
        return;
    state = actor->pvars;
    hero_vars = hero->state_buf;
    cam_vars = (Camera *)(hero_vars + 0x1C0);
    dir = (float *)(hero_vars + 0x160);
    path = g_paths_l02[state->path];
    scale = (*(f32 *)&state->unk_034 - 6.0f) * 0.125f;
    if (scale < 0.0f)
        scale = 0.0f;
    last = path->count - 1;
    i = state->from_index;
    if (i == last)
        i--;
    j = i + state->look_ahead_points;
    if (j > last)
        j = last;
    {
        PathUpdateHeroHeadingP0 *p0 = (char *)((u8 *)path + (i) * 16);
        PathUpdateHeroHeadingP1 *p1 = (char *)((u8 *)path + (j) * 16);

        segment_angle = fast_arc_tan(p1->unk_10 - p0->unk_10,
                           p1->unk_14 - p0->unk_14);
    }
    hero_angle = fast_arc_tan(dir[0], dir[1]);
    hero_angle = FastAddRotations(hero_angle, PI);
    segment_angle = fast_subtract_rotations(segment_angle, hero_angle);
    if (math_fabs(segment_angle) < DEG_PER_SEC(6)) {
        state->heading = 0.0f;
    } else {
        easing = scale * g_path_heading_easing_scale;
        math_approach_target_with_braking(&state->heading, segment_angle, (easing + 0.5f) * PAL_ACCEL(PER_SEC_SQ(1)),
                      (easing + 0.5f) * PAL_ACCEL(PER_SEC_SQ(1)), easing * PAL_SPEED(PER_SEC(1)));
    }
    cam_vars->basis[1][3] = 1.0f;
    cam_vars->basis[1][1] = state->heading;
    if (scale >= 0.9f) {
        set_follow_camera_orbit_clamp_mode(0);
        follow_camera_start_slide();
    }
}
