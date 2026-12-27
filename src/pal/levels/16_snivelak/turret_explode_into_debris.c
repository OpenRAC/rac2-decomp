#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"

extern char *part_spawn_blast_effect_moby_pal(char *, char *, char *, f32);
extern Moby *cam_moby_create_pal(char *, s32, s32, s32, char *, char *, char *, s32, f32, f32);
extern Vec4 g_camera_eye_alt2;

/* lays the object's ten measurement points out along a ring and asks the engine to arm them */
void turret_explode_into_debris_pal(Moby *moby) {
    char buf0[0x10];
    char buf1[0x10];
    f32 speed;
    f32 size;
    s16 classId;
    s32 i;

    FastVecSub(buf0, &g_camera_eye_alt2, moby->position);
    vec_scale_to_length(buf0, buf0, 1.0f);
    part_spawn_blast_effect_moby_pal(moby, moby->position, buf0, 0.0f);
    PlayMobySound(0, 0, moby);
    for (i = 0; i < 5; i++) {
        vec_random_direction(buf1, PAL_SPEED(PER_SEC(5)), 0.3f);
        *(f32 *)(buf1 + 8) = math_fabs(*(f32 *)(buf1 + 8));
        classId = moby->oclass;
        speed = math_random_signed_float_range(90.0f, 180.0f);
        size = math_random_float_range(10.0f, 20.0f);
        cam_moby_create_pal(moby, 2, classId, i, moby->position, moby->rot, buf1, 0xFF, speed, size);
    }
}
