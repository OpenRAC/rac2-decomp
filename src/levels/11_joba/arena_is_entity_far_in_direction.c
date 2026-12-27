#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"

extern CameraSystem g_camera_l11;


/* Measures the actor's distance to the level's helper and reports whether it is
   past the level's threshold. */
/* Tells whether a character is far enough away and on the right side of the arena. */
s32 arena_is_entity_far_in_direction(Moby *moby) {
    Vec4 reference_dir;
    Vec4 unused_dir;
    Vec4 hero_dir;
    s32 result;

    qcopy(&reference_dir,g_camera_l11.matrix[0]);
    reference_dir.f[2] = 0;
    vec_scale_to_length(&reference_dir, &reference_dir, 1.0f);
    result = 0;
    FastVecSub(&unused_dir, moby->position, g_hero.motion.pos);
    unused_dir.f[2] = 0;
    vec_scale_to_length(&unused_dir, &unused_dir, 1.0f);
    FastVecSub(&hero_dir, moby->position, g_hero.motion.pos);
    hero_dir.f[2] = 0;
    vec_scale_to_length(&hero_dir, &hero_dir, 1.0f);
    if (FastVecDot(&reference_dir,&hero_dir) > 0.81915f) {
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 30.0f) {
            result = 1;
        }
    }
    return result;
}
