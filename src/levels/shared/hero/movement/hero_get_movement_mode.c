#include "common.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/camera.h"
#include "vector_math.h"

extern s32 g_hero_locked_flag __attribute__((sda));
extern volatile u8 g_status_flag_b[4] __attribute__((sda));
extern s32 D_L00_001A8FF4_1 __attribute__((sda));

#ifndef RAC2_T_FAMILYC94396F4VECTOR_FC94396F4
#define RAC2_T_FAMILYC94396F4VECTOR_FC94396F4
#endif
#ifndef RAC2_T_FAMILYC94396F4STATE_FC94396F4
#define RAC2_T_FAMILYC94396F4STATE_FC94396F4
#endif

/* Measured partial layouts; original type and game roles are unknown. */
/* resident mode predicate: returns 0, 1 or 2 from the resident state words */
s32 hero_get_movement_mode(void) {
    s32 result = g_hero.magnet_mode;
    if (g_hero_locked_flag != 0 && D_L00_001A8FF4_1 == 0) result = 2;
    if (D_L00_001A8FF4_1 != 0 || g_hero.state.current == 59 ||
        (g_hero.state.current == HERO_STATE_MAGNET_JUMP && g_hero.on_slip_ground == 0) ||
        g_hero.state.current == HERO_STATE_MAGNET_ATTACK || g_hero.ground_tilt_timer != 0 ||
        (g_hero.on_magnet_ground != 0 && g_status_flag_b[3] != 0 &&
         g_hero.state.current == HERO_STATE_IDLE && g_hero.air_frames < 4)) result = 1;
    if (result == 1 && g_hero.on_slip_ground != 0) result = 0;
    return result;
}
/* Dispatches a shared mode to update the destination Z component or compose two temporary transforms through the measured helper sequence. */
void hero_apply_mode_transform(Vec3f *destination,
                                      Vec3f *source,
                                      f32 parameter)
{
    u8 first[16];
    u8 second[16];
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        destination->z = source->z - parameter;
        return;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
        vec_scale_to_length(first, g_hero.ground_normal, -parameter);
        cam_set_view_space_vector_length(second, source, 0.0f);
        cam_set_view_space_height(destination, destination, 0.0f);
        FastVecAdd(destination, destination, second);
        FastVecAdd(destination, destination, first);
        return;
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        if (g_hero.state.current == 58 && g_hero.air_frames == 0) {
            vec_scale_to_length(first, g_hero.ground_normal, -parameter);
        } else {
            vec_scale_to_length(first, g_hero.gravity_dir, parameter);
        }
        cam_set_view_space_vector_length(second, source, 0.0f);
        cam_set_view_space_height(destination, destination, 0.0f);
        FastVecAdd(destination, destination, second);
        FastVecAdd(destination, destination, first);
        return;
    default:
        return;
    }
}
/* Fills a three-float record from two helper results scaled by a factor and a third float argument, then runs a setup routine on the record with a bound data root and, when the flag argument is non-zero, a second routine with that root plus 128. */
void hero_build_relative_offset(float *p, int flag, float scale, float value, float height)
{
    p[0] = FastCos(value) * scale;
    p[1] = FastSin(value) * scale;
    p[2] = height;
    transform_vector(p, p, &g_hero);
    if (flag != 0)
        FastVecAdd(p, p, g_hero.motion.pos);
}

/* Runs the record setup on the three-float destination, fills it from the three float arguments, then binds it to the resident root and, when the flag argument is non-zero, to that root plus 128. */
void hero_build_relative_point(float *p, int flag, float x, float y, float z)
{
    vec_clear_128(p);
    p[0] = x;
    p[1] = y;
    p[2] = z;
    transform_vector(p, p, &g_hero);
    if (flag != 0)
        FastVecAdd(p, p, g_hero.motion.pos);
}
/* Applies the shared destination/source transform with the opposite amount. */
/* rac1-decomp src/overlays/shared/hero_mapped_animations.c: offset_hero_position_against_gravity() */
void hero_apply_mode_transform_reversed(float *dst, float *src, float h) {
    hero_apply_mode_transform(dst, src, -h);
}
