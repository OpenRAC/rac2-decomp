#include "common.h"
#include "pal_units.h"
#include "game/hero.h"
#include "vector_math.h"
#include "structs/vector.h"

#include "structs/hero.h"

typedef struct {
    int a;
    int b;
    float c;
    float d;
} WordVec;

typedef struct {
    u8 pad000[0x80];
    u8 area080[0x218 - 0x80];
    short h218;
    u8 pad21a[0x2a0 - 0x21a];
    VecQuad q2A0;
    u8 pad2b0[0x2c0 - 0x2b0];
    u8 area2C0[0x31c - 0x2c0];
    float f31C;
    u8 pad320[0x34e - 0x320];
    short h34E;
    u8 pad350[0x22c3 - 0x350];
    u8 b22C3;
} ResidentState;

/* initialises three 16-byte records, folds a resident 32-byte quad into the first of them, then for the stored mode 2 runs a four-argument fallback and for mode 1 with a short or low field re-copies the resident quad; finally scales and copies the two remaining records through three more calls */
void hero_update_lean_reference_pal(void)
{
    u8 tilted_matrix[64];
    WordVec target_up, old_center_offset, new_center_offset;
    float hi = PAL_ACCEL(0.035f);
    float lo = PAL_ACCEL(0.3f);
    *(VecQuad *)&target_up = 0;
    *(VecQuad *)&old_center_offset = 0;
    *(VecQuad *)&new_center_offset = 0;
    target_up.c = 1.0f;
    old_center_offset.c = 0.8f;
    new_center_offset.c = 0.8f;
    transform_vector(&old_center_offset, &old_center_offset, ((ResidentState *)&g_hero));
    vec_copy(&target_up, g_hero.ground_normal);
    if (g_hero.gravity_mode == HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
        FastVecScale(&target_up, g_hero.gravity_dir, -1.0f);
    }
    if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL && (g_hero.air_frames < 8 || g_hero.ground_distance < 1.0f))
        vec_copy(&target_up, g_hero.ground_normal);
    if (g_hero.air_frames != 0 && g_hero.ground_tilt_timer != 0) {
        lo = PAL_ACCEL(0.001f);
        hi = lo;
    }
    hero_apply_reference_tilt_rotation(&target_up, tilted_matrix, 0, hi, lo, 0.0f);
    if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL && g_hero.air_frames != 0) {
        transform_vector(&new_center_offset, &new_center_offset, tilted_matrix);
        FastVecSub(g_hero.motion.pos, g_hero.motion.pos, &new_center_offset);
        FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, &old_center_offset);
    }
}
